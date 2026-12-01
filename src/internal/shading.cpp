#include "shading.hpp"

#include "icc.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <cstring>
#include <limits>
#include <map>
#include <stdexcept>
#include <variant>

namespace foundation::shading {

namespace {

using objects::Array;
using objects::Dict;
using objects::Stream;
using objects::Value;

constexpr double kPi = 3.14159265358979323846;

// --- object helpers ---

const Value* Get(const Dict& d, const std::string& key) {
    for (const auto& [k, v] : d.entries) {
        if (k == key) return &v;
    }
    return nullptr;
}

const Value* Res(const Context& ctx, const Value* v) { return v ? ctx.resolve(*v) : nullptr; }

bool IsNumber(const Value& v) {
    return std::holds_alternative<std::int64_t>(v.v) || std::holds_alternative<double>(v.v);
}

double Num(const Value& v, double dflt = 0.0) {
    if (const auto* i = std::get_if<std::int64_t>(&v.v)) return static_cast<double>(*i);
    if (const auto* d = std::get_if<double>(&v.v)) return *d;
    return dflt;
}

double DictNum(const Context& ctx, const Dict& d, const std::string& key, double dflt) {
    const Value* v = Res(ctx, Get(d, key));
    return (v && IsNumber(*v)) ? Num(*v) : dflt;
}

std::vector<double> Nums(const Context& ctx, const Value* v) {
    std::vector<double> out;
    const Value* r = Res(ctx, v);
    const auto* a = r ? std::get_if<Array>(&r->v) : nullptr;
    if (!a) return out;
    for (const auto& it : a->items) {
        const Value* e = ctx.resolve(it);
        out.push_back(e ? Num(*e) : 0.0);
    }
    return out;
}

const Dict* DictOf(const Value* v) {
    if (!v) return nullptr;
    if (const auto* s = std::get_if<Stream>(&v->v)) return &s->header;
    return std::get_if<Dict>(&v->v);
}

// --- PDF functions (§7.10) ---

struct Common {
    std::vector<double> domain, range;
    std::vector<double> ClampIn(std::span<const double> in) const {
        std::vector<double> x(in.begin(), in.end());
        for (std::size_t i = 0; i < x.size() && 2 * i + 1 < domain.size(); ++i) {
            x[i] = std::clamp(x[i], std::min(domain[2 * i], domain[2 * i + 1]),
                              std::max(domain[2 * i], domain[2 * i + 1]));
        }
        return x;
    }
    void ClampOut(std::vector<double>& y) const {
        for (std::size_t j = 0; j < y.size() && 2 * j + 1 < range.size(); ++j) {
            y[j] = std::clamp(y[j], std::min(range[2 * j], range[2 * j + 1]),
                              std::max(range[2 * j], range[2 * j + 1]));
        }
    }
};

double Interp(double x, double xmin, double xmax, double ymin, double ymax) {
    return (xmax != xmin) ? ymin + (x - xmin) * (ymax - ymin) / (xmax - xmin) : ymin;
}

// Type 0: a table of samples, multilinear interpolation (§7.10.2).
class SampledFunction : public Function, public Common {
public:
    std::vector<int> size;
    std::vector<double> encode, decode;
    int nout = 0;
    std::vector<double> samples;  // normalised to [0, 1]

    std::vector<double> Eval(std::span<const double> in_raw) const override {
        const std::vector<double> in = ClampIn(in_raw);
        const std::size_t m = size.size();
        std::vector<double> e(m);
        for (std::size_t i = 0; i < m; ++i) {
            const double x = i < in.size() ? in[i] : 0.0;
            double v = Interp(x, domain[2 * i], domain[2 * i + 1], encode[2 * i], encode[2 * i + 1]);
            e[i] = std::clamp(v, 0.0, static_cast<double>(size[i] - 1));
        }
        std::vector<double> out(static_cast<std::size_t>(nout), 0.0);
        // Visit the 2^m corners of the enclosing cell.
        const std::size_t corners = std::size_t{1} << m;
        for (std::size_t c = 0; c < corners; ++c) {
            double w = 1.0;
            std::size_t index = 0, stride = 1;
            for (std::size_t i = 0; i < m; ++i) {
                const int lo = static_cast<int>(std::floor(e[i]));
                const int hi = std::min(lo + 1, size[i] - 1);
                const double f = e[i] - lo;
                const bool up = (c >> i) & 1;
                w *= up ? f : 1.0 - f;
                index += static_cast<std::size_t>(up ? hi : lo) * stride;
                stride *= static_cast<std::size_t>(size[i]);
            }
            if (w == 0.0) continue;
            for (int j = 0; j < nout; ++j) out[static_cast<std::size_t>(j)] += w * samples[index * static_cast<std::size_t>(nout) + static_cast<std::size_t>(j)];
        }
        for (int j = 0; j < nout; ++j) {
            const auto ju = static_cast<std::size_t>(j);
            out[ju] = decode[2 * ju] + out[ju] * (decode[2 * ju + 1] - decode[2 * ju]);
        }
        ClampOut(out);
        return out;
    }
};

// Type 2: exponential interpolation (§7.10.3).
class ExponentialFunction : public Function, public Common {
public:
    std::vector<double> c0, c1;
    double n = 1.0;
    std::vector<double> Eval(std::span<const double> in_raw) const override {
        const std::vector<double> in = ClampIn(in_raw);
        const double x = in.empty() ? 0.0 : in[0];
        const double xn = (x < 0.0 && n != std::floor(n)) ? 0.0 : std::pow(x, n);
        std::vector<double> out(c0.size());
        for (std::size_t j = 0; j < c0.size(); ++j) out[j] = c0[j] + xn * (c1[j] - c0[j]);
        ClampOut(out);
        return out;
    }
};

// Type 3: stitching (§7.10.4).
class StitchingFunction : public Function, public Common {
public:
    std::vector<std::shared_ptr<const Function>> funcs;
    std::vector<double> bounds, encode;
    std::vector<double> Eval(std::span<const double> in_raw) const override {
        const std::vector<double> in = ClampIn(in_raw);
        const double x = in.empty() ? 0.0 : in[0];
        std::size_t k = 0;
        while (k < bounds.size() && x >= bounds[k]) ++k;
        if (k >= funcs.size()) k = funcs.size() - 1;
        const double lo = (k == 0) ? domain[0] : bounds[k - 1];
        const double hi = (k >= bounds.size()) ? domain[1] : bounds[k];
        const double t = Interp(x, lo, hi, encode[2 * k], encode[2 * k + 1]);
        std::vector<double> out = funcs[k]->Eval1(t);
        ClampOut(out);
        return out;
    }
};

// An array of 1-output functions, outputs concatenated (§8.7.4.5.1).
class ArrayFunction : public Function {
public:
    std::vector<std::shared_ptr<const Function>> funcs;
    std::vector<double> Eval(std::span<const double> in) const override {
        std::vector<double> out;
        for (const auto& f : funcs) {
            const auto y = f->Eval(in);
            out.insert(out.end(), y.begin(), y.end());
        }
        return out;
    }
};

// Type 4: PostScript calculator (§7.10.5).
class CalculatorFunction : public Function, public Common {
public:
    struct Op {
        std::string name;        // operator, "#" for a number, "{}" for a procedure
        double num = 0.0;
        bool is_bool = false;
        int then_proc = -1, else_proc = -1;  // indices into procs
    };
    std::vector<std::vector<Op>> procs;  // procs[0] is the main program

    struct Val { double v; bool b; };

    std::vector<double> Eval(std::span<const double> in_raw) const override {
        const std::vector<double> in = ClampIn(in_raw);
        std::vector<Val> st;
        st.reserve(32);
        for (double x : in) st.push_back({x, false});
        Run(0, st, 0);
        const std::size_t nout = range.size() / 2;
        std::vector<double> out(nout, 0.0);
        for (std::size_t j = 0; j < nout && j < st.size(); ++j) out[nout - 1 - j] = st[st.size() - 1 - j].v;
        ClampOut(out);
        return out;
    }

private:
    void Run(int proc, std::vector<Val>& st, int depth) const {
        if (depth > 50) throw std::runtime_error("calculator: nesting too deep");
        auto pop = [&]() -> Val {
            if (st.empty()) throw std::runtime_error("calculator: stack underflow");
            Val v = st.back();
            st.pop_back();
            return v;
        };
        auto num = [](double x) { return Val{x, false}; };
        auto boolean = [](bool x) { return Val{x ? 1.0 : 0.0, true}; };
        for (const Op& op : procs[static_cast<std::size_t>(proc)]) {
            const std::string& n = op.name;
            if (n == "#") { st.push_back({op.num, op.is_bool}); continue; }
            if (n == "if") {
                const Val c = pop();
                if (c.v != 0.0) Run(op.then_proc, st, depth + 1);
                continue;
            }
            if (n == "ifelse") {
                const Val c = pop();
                Run(c.v != 0.0 ? op.then_proc : op.else_proc, st, depth + 1);
                continue;
            }
            if (st.size() > 1000) throw std::runtime_error("calculator: stack overflow");
            if (n == "add") { const Val b = pop(), a = pop(); st.push_back(num(a.v + b.v)); }
            else if (n == "sub") { const Val b = pop(), a = pop(); st.push_back(num(a.v - b.v)); }
            else if (n == "mul") { const Val b = pop(), a = pop(); st.push_back(num(a.v * b.v)); }
            else if (n == "div") { const Val b = pop(), a = pop(); st.push_back(num(b.v != 0 ? a.v / b.v : 0.0)); }
            else if (n == "idiv") {
                const Val b = pop(), a = pop();
                const auto bi = static_cast<std::int64_t>(b.v);
                st.push_back(num(bi ? static_cast<double>(static_cast<std::int64_t>(a.v) / bi) : 0.0));
            } else if (n == "mod") {
                const Val b = pop(), a = pop();
                const auto bi = static_cast<std::int64_t>(b.v);
                st.push_back(num(bi ? static_cast<double>(static_cast<std::int64_t>(a.v) % bi) : 0.0));
            }
            else if (n == "neg") st.push_back(num(-pop().v));
            else if (n == "abs") st.push_back(num(std::fabs(pop().v)));
            else if (n == "ceiling") st.push_back(num(std::ceil(pop().v)));
            else if (n == "floor") st.push_back(num(std::floor(pop().v)));
            else if (n == "round") st.push_back(num(std::floor(pop().v + 0.5)));
            else if (n == "truncate" || n == "cvi") st.push_back(num(std::trunc(pop().v)));
            else if (n == "cvr") st.push_back(num(pop().v));
            else if (n == "sqrt") st.push_back(num(std::sqrt(std::max(0.0, pop().v))));
            else if (n == "sin") st.push_back(num(std::sin(pop().v * kPi / 180.0)));
            else if (n == "cos") st.push_back(num(std::cos(pop().v * kPi / 180.0)));
            else if (n == "atan") {
                const Val b = pop(), a = pop();
                double d = std::atan2(a.v, b.v) * 180.0 / kPi;
                if (d < 0) d += 360.0;
                st.push_back(num(d));
            }
            else if (n == "exp") { const Val b = pop(), a = pop(); st.push_back(num(std::pow(a.v, b.v))); }
            else if (n == "ln") st.push_back(num(std::log(pop().v)));
            else if (n == "log") st.push_back(num(std::log10(pop().v)));
            else if (n == "eq") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v == b.v)); }
            else if (n == "ne") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v != b.v)); }
            else if (n == "gt") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v > b.v)); }
            else if (n == "ge") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v >= b.v)); }
            else if (n == "lt") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v < b.v)); }
            else if (n == "le") { const Val b = pop(), a = pop(); st.push_back(boolean(a.v <= b.v)); }
            else if (n == "and" || n == "or" || n == "xor") {
                const Val b = pop(), a = pop();
                if (a.b && b.b) {
                    const bool x = a.v != 0, y = b.v != 0;
                    st.push_back(boolean(n == "and" ? (x && y) : n == "or" ? (x || y) : (x != y)));
                } else {
                    const auto x = static_cast<std::int64_t>(a.v), y = static_cast<std::int64_t>(b.v);
                    st.push_back(num(static_cast<double>(n == "and" ? (x & y) : n == "or" ? (x | y) : (x ^ y))));
                }
            } else if (n == "not") {
                const Val a = pop();
                st.push_back(a.b ? boolean(a.v == 0) : num(static_cast<double>(~static_cast<std::int64_t>(a.v))));
            } else if (n == "bitshift") {
                const Val b = pop(), a = pop();
                const auto x = static_cast<std::int64_t>(a.v);
                const auto s = static_cast<int>(b.v);
                st.push_back(num(static_cast<double>(s >= 0 ? (x << std::min(s, 62)) : (x >> std::min(-s, 62)))));
            }
            else if (n == "true") st.push_back(boolean(true));
            else if (n == "false") st.push_back(boolean(false));
            else if (n == "dup") { const Val a = pop(); st.push_back(a); st.push_back(a); }
            else if (n == "pop") pop();
            else if (n == "exch") { const Val b = pop(), a = pop(); st.push_back(b); st.push_back(a); }
            else if (n == "copy") {
                const auto k = static_cast<std::size_t>(std::max(0.0, pop().v));
                if (k > st.size()) throw std::runtime_error("calculator: copy underflow");
                const std::size_t base = st.size() - k;
                for (std::size_t i = 0; i < k; ++i) st.push_back(st[base + i]);
            } else if (n == "index") {
                const auto k = static_cast<std::size_t>(std::max(0.0, pop().v));
                if (k >= st.size()) throw std::runtime_error("calculator: index underflow");
                st.push_back(st[st.size() - 1 - k]);
            } else if (n == "roll") {
                const auto j = static_cast<std::int64_t>(pop().v);
                const auto k = static_cast<std::int64_t>(pop().v);
                if (k < 0 || static_cast<std::size_t>(k) > st.size()) throw std::runtime_error("calculator: roll");
                if (k > 0) {
                    auto first = st.end() - k;
                    const std::int64_t s = ((j % k) + k) % k;
                    std::rotate(first, st.end() - s, st.end());
                }
            } else {
                throw std::runtime_error("calculator: unknown operator " + n);
            }
        }
    }
};

// Tokenise and compile a calculator program "{ ... }".
std::shared_ptr<CalculatorFunction> CompileCalculator(const std::string& src) {
    auto f = std::make_shared<CalculatorFunction>();
    std::size_t pos = 0;
    auto next_token = [&]() -> std::string {
        while (pos < src.size()) {
            const char c = src[pos];
            if (c == '%') {
                while (pos < src.size() && src[pos] != '\n' && src[pos] != '\r') ++pos;
            } else if (std::isspace(static_cast<unsigned char>(c))) {
                ++pos;
            } else {
                break;
            }
        }
        if (pos >= src.size()) return {};
        if (src[pos] == '{' || src[pos] == '}') return std::string(1, src[pos++]);
        const std::size_t start = pos;
        while (pos < src.size() && !std::isspace(static_cast<unsigned char>(src[pos])) && src[pos] != '{' &&
               src[pos] != '}') {
            ++pos;
        }
        return src.substr(start, pos - start);
    };
    // Parse a procedure body after its '{'; returns its index.
    std::function<int()> parse_proc = [&]() -> int {
        const int idx = static_cast<int>(f->procs.size());
        f->procs.emplace_back();
        std::vector<int> pending;  // procedures waiting for if/ifelse
        for (;;) {
            const std::string t = next_token();
            if (t.empty()) throw std::runtime_error("calculator: unterminated procedure");
            if (t == "}") break;
            if (t == "{") {
                pending.push_back(parse_proc());
                continue;
            }
            CalculatorFunction::Op op;
            if (t == "if") {
                if (pending.empty()) throw std::runtime_error("calculator: if without procedure");
                op.name = "if";
                op.then_proc = pending.back();
                pending.pop_back();
            } else if (t == "ifelse") {
                if (pending.size() < 2) throw std::runtime_error("calculator: ifelse without procedures");
                op.name = "ifelse";
                op.else_proc = pending.back();
                pending.pop_back();
                op.then_proc = pending.back();
                pending.pop_back();
            } else {
                char* end = nullptr;
                const double v = std::strtod(t.c_str(), &end);
                if (end && *end == '\0') {
                    op.name = "#";
                    op.num = v;
                } else {
                    op.name = t;
                }
            }
            f->procs[static_cast<std::size_t>(idx)].push_back(op);
        }
        return idx;
    };
    if (next_token() != "{") throw std::runtime_error("calculator: program must start with {");
    parse_proc();
    return f;
}

std::shared_ptr<const Function> LoadFunction(const Context& ctx, const Value& v, int depth) {
    if (depth > 10) return nullptr;
    const Value* r = ctx.resolve(v);
    if (!r) return nullptr;
    if (const auto* arr = std::get_if<Array>(&r->v)) {
        auto af = std::make_shared<ArrayFunction>();
        for (const auto& it : arr->items) {
            auto f = LoadFunction(ctx, it, depth + 1);
            if (!f) return nullptr;
            af->funcs.push_back(std::move(f));
        }
        return af->funcs.empty() ? nullptr : af;
    }
    const Dict* d = DictOf(r);
    if (!d) return nullptr;
    const int type = static_cast<int>(DictNum(ctx, *d, "FunctionType", -1));
    const auto domain = Nums(ctx, Get(*d, "Domain"));
    const auto range = Nums(ctx, Get(*d, "Range"));
    if (domain.size() < 2) return nullptr;
    try {
        if (type == 0) {
            const auto* st = std::get_if<Stream>(&r->v);
            if (!st || range.size() < 2) return nullptr;
            auto f = std::make_shared<SampledFunction>();
            f->domain = domain;
            f->range = range;
            for (double s : Nums(ctx, Get(*d, "Size"))) f->size.push_back(std::max(1, static_cast<int>(s)));
            const std::size_t m = domain.size() / 2;
            if (f->size.size() != m || m == 0 || m > 8) return nullptr;
            f->nout = static_cast<int>(range.size() / 2);
            f->encode = Nums(ctx, Get(*d, "Encode"));
            if (f->encode.size() < 2 * m) {
                f->encode.clear();
                for (int s : f->size) { f->encode.push_back(0); f->encode.push_back(s - 1); }
            }
            f->decode = Nums(ctx, Get(*d, "Decode"));
            if (f->decode.size() < range.size()) f->decode = range;
            const int bps = static_cast<int>(DictNum(ctx, *d, "BitsPerSample", 8));
            if (bps < 1 || bps > 32) return nullptr;
            std::size_t count = static_cast<std::size_t>(f->nout);
            for (int s : f->size) {
                count *= static_cast<std::size_t>(s);
                if (count > (std::size_t{1} << 24)) return nullptr;
            }
            const auto data = ctx.decode(*st);
            f->samples.resize(count);
            const double maxv = std::ldexp(1.0, bps) - 1.0;
            std::size_t bit = 0;
            for (std::size_t i = 0; i < count; ++i) {
                std::uint64_t v = 0;
                for (int b = 0; b < bps; ++b, ++bit) {
                    const std::size_t byte = bit / 8;
                    const int on = byte < data.size()
                        ? (std::to_integer<int>(data[byte]) >> (7 - bit % 8)) & 1 : 0;
                    v = (v << 1) | static_cast<std::uint64_t>(on);
                }
                f->samples[i] = static_cast<double>(v) / maxv;
            }
            return f;
        }
        if (type == 2) {
            auto f = std::make_shared<ExponentialFunction>();
            f->domain = domain;
            f->range = range;
            f->c0 = Nums(ctx, Get(*d, "C0"));
            f->c1 = Nums(ctx, Get(*d, "C1"));
            if (f->c0.empty()) f->c0 = {0.0};
            if (f->c1.empty()) f->c1 = {1.0};
            f->c0.resize(std::max(f->c0.size(), f->c1.size()), 0.0);
            f->c1.resize(f->c0.size(), 0.0);
            f->n = DictNum(ctx, *d, "N", 1.0);
            return f;
        }
        if (type == 3) {
            auto f = std::make_shared<StitchingFunction>();
            f->domain = domain;
            f->range = range;
            const Value* fv = Res(ctx, Get(*d, "Functions"));
            const auto* fa = fv ? std::get_if<Array>(&fv->v) : nullptr;
            if (!fa || fa->items.empty()) return nullptr;
            for (const auto& it : fa->items) {
                auto sub = LoadFunction(ctx, it, depth + 1);
                if (!sub) return nullptr;
                f->funcs.push_back(std::move(sub));
            }
            f->bounds = Nums(ctx, Get(*d, "Bounds"));
            f->encode = Nums(ctx, Get(*d, "Encode"));
            if (f->encode.size() < 2 * f->funcs.size()) {
                f->encode.clear();
                for (std::size_t k = 0; k < f->funcs.size(); ++k) { f->encode.push_back(0); f->encode.push_back(1); }
            }
            return f;
        }
        if (type == 4) {
            const auto* st = std::get_if<Stream>(&r->v);
            if (!st || range.size() < 2) return nullptr;
            const auto data = ctx.decode(*st);
            std::string src(data.size(), ' ');
            for (std::size_t i = 0; i < data.size(); ++i) src[i] = static_cast<char>(data[i]);
            auto f = CompileCalculator(src);
            f->domain = domain;
            f->range = range;
            return f;
        }
    } catch (const std::exception&) {
        return nullptr;
    }
    return nullptr;
}

// --- colour spaces (§8.6) ---

class DeviceSpace : public ColorSpace {
public:
    explicit DeviceSpace(int n) : n_(n) {}
    int Components() const override { return n_; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override {
        auto at = [&](std::size_t i) { return i < c.size() ? std::clamp(c[i], 0.0, 1.0) : 0.0; };
        if (n_ == 1) return {at(0), at(0), at(0)};
        if (n_ == 4) {
            const double comp[4] = {at(0), at(1), at(2), at(3)};
            return colorspace::ToSrgb(colorspace::Family::DeviceCMYK, std::span<const double>(comp, 4));
        }
        return {at(0), at(1), at(2)};
    }

private:
    int n_;
};

// CIE L*a*b* (§8.6.5.4): XYZ relative to /WhitePoint, Bradford-adapted to
// D50 and converted to sRGB (relative colorimetric).
class LabSpace : public ColorSpace {
public:
    icc::Xyz white{0.9505, 1.0, 1.089};
    std::array<double, 4> range{-100, 100, -100, 100};
    int Components() const override { return 3; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override {
        const double L = c.size() > 0 ? std::clamp(c[0], 0.0, 100.0) : 0.0;
        const double a = c.size() > 1 ? std::clamp(c[1], range[0], range[1]) : 0.0;
        const double b = c.size() > 2 ? std::clamp(c[2], range[2], range[3]) : 0.0;
        return icc::D50XyzToSrgb(icc::AdaptToD50(icc::LabToXyz(L, a, b, white), white));
    }
};

// /CalGray and /CalRGB (§8.6.5.2, §8.6.5.3).
class CalGraySpace : public ColorSpace {
public:
    icc::CalGray cal;
    int Components() const override { return 1; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override { return cal.ToSrgb(c.empty() ? 0.0 : c[0]); }
};

class CalRgbSpace : public ColorSpace {
public:
    icc::CalRgb cal;
    int Components() const override { return 3; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override { return cal.ToSrgb(c); }
};

// /ICCBased with a profile this code evaluates (§8.6.5.5). Components are
// normalised through /Range before they reach the profile.
class IccSpace : public ColorSpace {
public:
    std::shared_ptr<const icc::Profile> profile;
    std::vector<double> range;  // 2 per component
    int Components() const override { return profile->Components(); }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override {
        std::array<double, 16> v{};
        const int n = Components();
        for (int i = 0; i < n && i < 16; ++i) {
            const auto iu = static_cast<std::size_t>(i);
            const double x = iu < c.size() ? c[iu] : 0.0;
            const double lo = 2 * iu + 1 < range.size() ? range[2 * iu] : 0.0;
            const double hi = 2 * iu + 1 < range.size() ? range[2 * iu + 1] : 1.0;
            v[iu] = hi != lo ? (x - lo) / (hi - lo) : 0.0;
        }
        return profile->ToSrgb(std::span<const double>(v.data(), static_cast<std::size_t>(n)));
    }
};

class IndexedSpace : public ColorSpace {
public:
    std::shared_ptr<const ColorSpace> base;
    int hival = 0;
    std::vector<std::uint8_t> lookup;
    int Components() const override { return 1; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override {
        const int n = base->Components();
        const int i = std::clamp(static_cast<int>(std::lround(c.empty() ? 0.0 : c[0])), 0, hival);
        std::vector<double> comps(static_cast<std::size_t>(n), 0.0);
        for (int k = 0; k < n; ++k) {
            const std::size_t at = static_cast<std::size_t>(i * n + k);
            comps[static_cast<std::size_t>(k)] = at < lookup.size() ? lookup[at] / 255.0 : 0.0;
        }
        return base->ToRgb(comps);
    }
};

// Separation and DeviceN: the tint transform maps the colorants to the
// alternate space (§8.6.6.4, §8.6.6.5).
class TintSpace : public ColorSpace {
public:
    int n = 1;
    std::shared_ptr<const ColorSpace> alt;
    std::shared_ptr<const Function> tint;
    int Components() const override { return n; }
    colorspace::ColorRgb ToRgb(std::span<const double> c) const override {
        std::vector<double> in(c.begin(), c.end());
        in.resize(static_cast<std::size_t>(n), 0.0);
        return alt->ToRgb(tint->Eval(in));
    }
};

std::shared_ptr<const ColorSpace> LoadSpace(const Context& ctx, const Value& v, int depth) {
    if (depth > 6) return nullptr;
    const Value* r = ctx.resolve(v);
    if (!r) return nullptr;
    if (const auto* name = std::get_if<std::string>(&r->v)) {
        if (*name == "DeviceGray" || *name == "G") return std::make_shared<DeviceSpace>(1);
        if (*name == "DeviceRGB" || *name == "RGB") return std::make_shared<DeviceSpace>(3);
        if (*name == "DeviceCMYK" || *name == "CMYK") return std::make_shared<DeviceSpace>(4);
        return nullptr;
    }
    const auto* arr = std::get_if<Array>(&r->v);
    if (!arr || arr->items.empty()) return nullptr;
    const Value* fam_v = ctx.resolve(arr->items[0]);
    const auto* fam = fam_v ? std::get_if<std::string>(&fam_v->v) : nullptr;
    if (!fam) return nullptr;
    const std::string& f = *fam;
    if (f == "DeviceGray" || f == "G") return std::make_shared<DeviceSpace>(1);
    if (f == "DeviceRGB" || f == "RGB") return std::make_shared<DeviceSpace>(3);
    if (f == "DeviceCMYK" || f == "CMYK") return std::make_shared<DeviceSpace>(4);
    if (f == "CalGray" || f == "CalRGB") {
        const Dict* d = arr->items.size() >= 2 ? DictOf(ctx.resolve(arr->items[1])) : nullptr;
        icc::Xyz white{0.9505, 1.0, 1.089};
        if (d) {
            const auto wp = Nums(ctx, Get(*d, "WhitePoint"));
            if (wp.size() >= 3 && wp[0] > 0 && wp[1] > 0 && wp[2] > 0) white = {wp[0], wp[1], wp[2]};
        }
        if (f == "CalGray") {
            auto cg = std::make_shared<CalGraySpace>();
            cg->cal.white = white;
            if (d) cg->cal.gamma = DictNum(ctx, *d, "Gamma", 1.0);
            return cg;
        }
        auto cr = std::make_shared<CalRgbSpace>();
        cr->cal.white = white;
        if (d) {
            const auto g = Nums(ctx, Get(*d, "Gamma"));
            if (g.size() >= 3) cr->cal.gamma = {g[0], g[1], g[2]};
            const auto m = Nums(ctx, Get(*d, "Matrix"));
            if (m.size() >= 9) std::copy_n(m.begin(), 9, cr->cal.matrix.begin());
        }
        return cr;
    }
    if (f == "Lab") {
        auto lab = std::make_shared<LabSpace>();
        if (arr->items.size() >= 2) {
            if (const Dict* d = DictOf(ctx.resolve(arr->items[1]))) {
                const auto wp = Nums(ctx, Get(*d, "WhitePoint"));
                if (wp.size() >= 3 && wp[0] > 0 && wp[1] > 0 && wp[2] > 0) lab->white = {wp[0], wp[1], wp[2]};
                const auto rg = Nums(ctx, Get(*d, "Range"));
                if (rg.size() >= 4) lab->range = {rg[0], rg[1], rg[2], rg[3]};
            }
        }
        return lab;
    }
    if (f == "ICCBased" && arr->items.size() >= 2) {
        const Value* sv = ctx.resolve(arr->items[1]);
        const Dict* d = DictOf(sv);
        if (!d) return nullptr;
        const int n_decl = static_cast<int>(DictNum(ctx, *d, "N", 0));
        if (const auto* st = std::get_if<Stream>(&sv->v)) {
            const auto bytes = ctx.decode(*st);
            auto profile = icc::Profile::ParseCached(bytes);
            if (profile && (n_decl == 0 || profile->Components() == n_decl)) {
                auto s = std::make_shared<IccSpace>();
                s->profile = std::move(profile);
                s->range = Nums(ctx, Get(*d, "Range"));
                return s;
            }
        }
        if (const Value* alt = Get(*d, "Alternate")) {
            if (auto s = LoadSpace(ctx, *alt, depth + 1)) return s;
        }
        const int n = static_cast<int>(DictNum(ctx, *d, "N", 3));
        return std::make_shared<DeviceSpace>(n == 1 ? 1 : n == 4 ? 4 : 3);
    }
    if ((f == "Indexed" || f == "I") && arr->items.size() >= 4) {
        auto idx = std::make_shared<IndexedSpace>();
        idx->base = LoadSpace(ctx, arr->items[1], depth + 1);
        if (!idx->base) return nullptr;
        const Value* hv = ctx.resolve(arr->items[2]);
        idx->hival = hv ? static_cast<int>(Num(*hv)) : 0;
        const Value* lv = ctx.resolve(arr->items[3]);
        if (lv) {
            if (const auto* s = std::get_if<objects::String>(&lv->v)) {
                for (auto b : s->bytes) idx->lookup.push_back(std::to_integer<std::uint8_t>(b));
            } else if (const auto* st = std::get_if<Stream>(&lv->v)) {
                for (auto b : ctx.decode(*st)) idx->lookup.push_back(std::to_integer<std::uint8_t>(b));
            }
        }
        return idx;
    }
    if ((f == "Separation" || f == "DeviceN") && arr->items.size() >= 4) {
        auto ts = std::make_shared<TintSpace>();
        if (f == "DeviceN") {
            const Value* names = ctx.resolve(arr->items[1]);
            const auto* na = names ? std::get_if<Array>(&names->v) : nullptr;
            if (!na || na->items.empty()) return nullptr;
            ts->n = static_cast<int>(na->items.size());
        }
        ts->alt = LoadSpace(ctx, arr->items[2], depth + 1);
        ts->tint = LoadFunction(ctx, arr->items[3], 0);
        if (!ts->alt || !ts->tint) return nullptr;
        return ts;
    }
    if (f == "Pattern") return nullptr;
    return nullptr;
}

// --- painting ---

struct Vertex {
    double x, y;              // device space
    std::vector<double> c;    // colour components, or {t} with a function
};

// A device-space colour buffer: per pixel the interpolated components and
// whether the shading covers it.
struct Canvas {
    std::int32_t x0, y0, x1, y1;
    int nc;
    std::vector<float> comps;
    std::vector<std::uint8_t> covered;
    Canvas(std::int32_t ax0, std::int32_t ay0, std::int32_t ax1, std::int32_t ay1, int n)
        : x0(ax0), y0(ay0), x1(ax1), y1(ay1), nc(n) {
        const std::size_t area = static_cast<std::size_t>(std::max(0, x1 - x0)) * static_cast<std::size_t>(std::max(0, y1 - y0));
        comps.assign(area * static_cast<std::size_t>(n), 0.0f);
        covered.assign(area, 0);
    }
    std::size_t Index(std::int32_t x, std::int32_t y) const {
        return static_cast<std::size_t>(y - y0) * static_cast<std::size_t>(x1 - x0) + static_cast<std::size_t>(x - x0);
    }
};

// Gouraud-shade a triangle: pixels whose centres fall inside take the
// barycentric blend of the vertex colours (§8.7.4.5.5).
void FillTriangle(Canvas& cv, const Vertex& a, const Vertex& b, const Vertex& c) {
    const double area = (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
    if (std::fabs(area) < 1e-12) return;
    const double minx = std::min({a.x, b.x, c.x}), maxx = std::max({a.x, b.x, c.x});
    const double miny = std::min({a.y, b.y, c.y}), maxy = std::max({a.y, b.y, c.y});
    const auto px0 = std::max(cv.x0, static_cast<std::int32_t>(std::floor(minx)));
    const auto px1 = std::min(cv.x1, static_cast<std::int32_t>(std::ceil(maxx)) + 1);
    const auto py0 = std::max(cv.y0, static_cast<std::int32_t>(std::floor(miny)));
    const auto py1 = std::min(cv.y1, static_cast<std::int32_t>(std::ceil(maxy)) + 1);
    const double eps = 1e-9;
    for (std::int32_t py = py0; py < py1; ++py) {
        const double y = py + 0.5;
        for (std::int32_t px = px0; px < px1; ++px) {
            const double x = px + 0.5;
            const double w0 = ((b.x - x) * (c.y - y) - (c.x - x) * (b.y - y)) / area;
            const double w1 = ((c.x - x) * (a.y - y) - (a.x - x) * (c.y - y)) / area;
            const double w2 = 1.0 - w0 - w1;
            if (w0 < -eps || w1 < -eps || w2 < -eps) continue;
            const std::size_t i = cv.Index(px, py);
            cv.covered[i] = 1;
            for (int k = 0; k < cv.nc; ++k) {
                const auto ku = static_cast<std::size_t>(k);
                cv.comps[i * static_cast<std::size_t>(cv.nc) + ku] =
                    static_cast<float>(w0 * a.c[ku] + w1 * b.c[ku] + w2 * c.c[ku]);
            }
        }
    }
}

// Bit reader for mesh data (§8.7.4.5.5): big-endian, values scaled by
// the /Decode ranges.
class MeshReader {
public:
    MeshReader(std::vector<std::byte> d) : d_(std::move(d)) {}
    bool HasData() const { return bit_ < d_.size() * 8; }
    std::uint64_t Bits(int n) {
        std::uint64_t v = 0;
        for (int i = 0; i < n; ++i, ++bit_) {
            const std::size_t byte = bit_ / 8;
            if (byte >= d_.size()) throw std::out_of_range("mesh data exhausted");
            v = (v << 1) | static_cast<std::uint64_t>((std::to_integer<int>(d_[byte]) >> (7 - bit_ % 8)) & 1);
        }
        return v;
    }
    double Scaled(int n, double dmin, double dmax) {
        const double maxv = std::ldexp(1.0, n) - 1.0;
        return dmin + static_cast<double>(Bits(n)) * (dmax - dmin) / maxv;
    }
    void Align() { bit_ = (bit_ + 7) / 8 * 8; }

private:
    std::vector<std::byte> d_;
    std::size_t bit_ = 0;
};

struct MeshParams {
    int bpc = 8, bpcomp = 8, bpflag = 8;
    std::vector<double> decode;
    int ncomp = 1;
    transform::Matrix to_device;
};

Vertex ReadVertex(MeshReader& r, const MeshParams& p) {
    Vertex v;
    const double x = r.Scaled(p.bpc, p.decode[0], p.decode[1]);
    const double y = r.Scaled(p.bpc, p.decode[2], p.decode[3]);
    const auto d = transform::Apply(p.to_device, {x, y});
    v.x = d.x;
    v.y = d.y;
    for (int k = 0; k < p.ncomp; ++k) {
        const auto ku = static_cast<std::size_t>(k);
        v.c.push_back(r.Scaled(p.bpcomp, p.decode[4 + 2 * ku], p.decode[5 + 2 * ku]));
    }
    return v;
}

std::vector<double> ReadColour(MeshReader& r, const MeshParams& p) {
    std::vector<double> c;
    for (int k = 0; k < p.ncomp; ++k) {
        const auto ku = static_cast<std::size_t>(k);
        c.push_back(r.Scaled(p.bpcomp, p.decode[4 + 2 * ku], p.decode[5 + 2 * ku]));
    }
    return c;
}

transform::Point ReadPoint(MeshReader& r, const MeshParams& p) {
    const double x = r.Scaled(p.bpc, p.decode[0], p.decode[1]);
    const double y = r.Scaled(p.bpc, p.decode[2], p.decode[3]);
    return transform::Apply(p.to_device, {x, y});
}

// Type 4: free-form triangle mesh (§8.7.4.5.5).
void PaintFreeForm(Canvas& cv, MeshReader& r, const MeshParams& p) {
    std::vector<Vertex> recent;
    int left = 0;  // vertices still to read for the current triangle
    std::vector<Vertex> tri;
    while (r.HasData()) {
        const auto flag = static_cast<int>(r.Bits(p.bpflag));
        Vertex v = ReadVertex(r, p);
        r.Align();
        if (left == 0) {
            if (flag == 0) {
                tri.clear();
                left = 3;
            } else if (flag == 1 && recent.size() >= 2) {
                tri = {recent[recent.size() - 2], recent.back()};
                left = 1;
            } else if (flag == 2 && recent.size() >= 3) {
                tri = {recent[recent.size() - 3], recent.back()};
                left = 1;
            } else {
                return;  // malformed
            }
        }
        tri.push_back(v);
        --left;
        if (left == 0) {
            FillTriangle(cv, tri[0], tri[1], tri[2]);
            recent = tri;
        }
    }
}

// Type 5: lattice-form triangle mesh (§8.7.4.5.6).
void PaintLattice(Canvas& cv, MeshReader& r, const MeshParams& p, int per_row) {
    if (per_row < 2) return;
    std::vector<Vertex> prev, row;
    while (r.HasData()) {
        row.clear();
        try {
            for (int i = 0; i < per_row; ++i) row.push_back(ReadVertex(r, p));
        } catch (const std::out_of_range&) {
            break;
        }
        if (!prev.empty()) {
            for (int i = 0; i + 1 < per_row; ++i) {
                const auto iu = static_cast<std::size_t>(i);
                FillTriangle(cv, prev[iu], prev[iu + 1], row[iu]);
                FillTriangle(cv, prev[iu + 1], row[iu + 1], row[iu]);
            }
        }
        prev = row;
    }
}

// Types 6 and 7: Coons and tensor-product patch meshes (§8.7.4.5.7,
// §8.7.4.5.8). Points are indexed p[row][col] with p[0][0] at the patch
// corner where colour 1 applies, p[0][3] at colour 2, p[3][3] at colour 3
// and p[3][0] at colour 4; the surface is S(u, v) = sum p[i][j] B_i(v)
// B_j(u).
void PaintPatches(Canvas& cv, MeshReader& r, const MeshParams& p, bool tensor) {
    using P = transform::Point;
    // Boundary order of the 12 points (spec: p11 p12 p13 p14 p24 p34 p44
    // p43 p42 p41 p31 p21), then the tensor interior (p22 p23 p33 p32).
    static constexpr int kOrder[16][2] = {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {3, 2},
                                          {3, 1}, {3, 0}, {2, 0}, {1, 0}, {1, 1}, {1, 2}, {2, 2}, {2, 1}};
    P prev_pts[4][4]{};
    std::vector<double> prev_col[4];
    bool have_prev = false;
    while (r.HasData()) {
        P pts[4][4]{};
        std::vector<double> col[4];
        int flag;
        try {
            flag = static_cast<int>(r.Bits(p.bpflag));
            int first_point = 0, first_colour = 0;
            if (flag != 0) {
                if (!have_prev || flag > 3) return;
                // The new patch's first edge (p11..p14) and colours 1-2 are
                // an edge of the previous patch.
                static constexpr int kEdge[4][4] = {{0, 0, 0, 0}, {3, 4, 5, 6}, {6, 7, 8, 9}, {9, 10, 11, 0}};
                static constexpr int kCol[4][2] = {{0, 0}, {1, 2}, {2, 3}, {3, 0}};
                for (int k = 0; k < 4; ++k) {
                    const int src = kEdge[flag][k];
                    pts[kOrder[k][0]][kOrder[k][1]] = prev_pts[kOrder[src][0]][kOrder[src][1]];
                }
                col[0] = prev_col[kCol[flag][0]];
                col[1] = prev_col[kCol[flag][1]];
                first_point = 4;
                first_colour = 2;
            }
            const int npts = tensor ? 16 : 12;
            for (int k = first_point; k < npts; ++k) pts[kOrder[k][0]][kOrder[k][1]] = ReadPoint(r, p);
            for (int k = first_colour; k < 4; ++k) col[k] = ReadColour(r, p);
            r.Align();
        } catch (const std::out_of_range&) {
            break;
        }
        if (!tensor) {
            // Interior control points of a Coons patch (§8.7.4.5.8).
            auto comb = [](std::initializer_list<std::pair<double, P>> terms) {
                P out{0, 0};
                for (const auto& [w, q] : terms) { out.x += w * q.x / 9.0; out.y += w * q.y / 9.0; }
                return out;
            };
            const auto& q = pts;
            pts[1][1] = comb({{-4, q[0][0]}, {6, q[0][1]}, {6, q[1][0]}, {-2, q[0][3]}, {-2, q[3][0]},
                              {3, q[3][1]}, {3, q[1][3]}, {-1, q[3][3]}});
            pts[1][2] = comb({{-4, q[0][3]}, {6, q[0][2]}, {6, q[1][3]}, {-2, q[0][0]}, {-2, q[3][3]},
                              {3, q[1][0]}, {3, q[3][2]}, {-1, q[3][0]}});
            pts[2][1] = comb({{-4, q[3][0]}, {6, q[3][1]}, {6, q[2][0]}, {-2, q[3][3]}, {-2, q[0][0]},
                              {3, q[0][1]}, {3, q[2][3]}, {-1, q[0][3]}});
            pts[2][2] = comb({{-4, q[3][3]}, {6, q[3][2]}, {6, q[2][3]}, {-2, q[3][0]}, {-2, q[0][3]},
                              {3, q[0][2]}, {3, q[2][0]}, {-1, q[0][0]}});
        }
        // Subdivide into a grid fine enough for the patch's device size.
        double extent = 0;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j + 1 < 4; ++j) {
                extent += std::hypot(pts[i][j + 1].x - pts[i][j].x, pts[i][j + 1].y - pts[i][j].y);
                extent += std::hypot(pts[j + 1][i].x - pts[j][i].x, pts[j + 1][i].y - pts[j][i].y);
            }
        }
        const int n = std::clamp(static_cast<int>(extent / 16.0), 4, 64);
        auto bern = [](double t, double out[4]) {
            const double s = 1 - t;
            out[0] = s * s * s; out[1] = 3 * t * s * s; out[2] = 3 * t * t * s; out[3] = t * t * t;
        };
        std::vector<Vertex> grid(static_cast<std::size_t>((n + 1) * (n + 1)));
        for (int a = 0; a <= n; ++a) {
            const double v = static_cast<double>(a) / n;
            double bv[4];
            bern(v, bv);
            for (int b = 0; b <= n; ++b) {
                const double u = static_cast<double>(b) / n;
                double bu[4];
                bern(u, bu);
                Vertex& g = grid[static_cast<std::size_t>(a * (n + 1) + b)];
                g.x = g.y = 0;
                for (int i = 0; i < 4; ++i) {
                    for (int j = 0; j < 4; ++j) {
                        g.x += pts[i][j].x * bv[i] * bu[j];
                        g.y += pts[i][j].y * bv[i] * bu[j];
                    }
                }
                g.c.assign(static_cast<std::size_t>(p.ncomp), 0.0);
                for (int k = 0; k < p.ncomp; ++k) {
                    const auto ku = static_cast<std::size_t>(k);
                    g.c[ku] = (1 - u) * (1 - v) * col[0][ku] + u * (1 - v) * col[1][ku] + u * v * col[2][ku] +
                              (1 - u) * v * col[3][ku];
                }
            }
        }
        for (int a = 0; a < n; ++a) {
            for (int b = 0; b < n; ++b) {
                const Vertex& v00 = grid[static_cast<std::size_t>(a * (n + 1) + b)];
                const Vertex& v01 = grid[static_cast<std::size_t>(a * (n + 1) + b + 1)];
                const Vertex& v10 = grid[static_cast<std::size_t>((a + 1) * (n + 1) + b)];
                const Vertex& v11 = grid[static_cast<std::size_t>((a + 1) * (n + 1) + b + 1)];
                FillTriangle(cv, v00, v01, v10);
                FillTriangle(cv, v01, v11, v10);
            }
        }
        std::copy(&pts[0][0], &pts[0][0] + 16, &prev_pts[0][0]);
        for (int k = 0; k < 4; ++k) prev_col[k] = col[k];
        have_prev = true;
    }
}

}  // namespace

std::shared_ptr<const Function> Function::Load(const Context& ctx, const objects::Value& v) {
    return LoadFunction(ctx, v, 0);
}

std::shared_ptr<const ColorSpace> ColorSpace::Load(const Context& ctx, const objects::Value& v) {
    return LoadSpace(ctx, v, 0);
}

bool Paint(const Context& ctx, const objects::Value& shading_v, rasterizer::Raster& dst,
           const transform::Matrix& to_device, const rasterizer::ClipRect& bounds_in,
           const std::function<double(std::uint32_t, std::uint32_t)>& coverage, double alpha,
           bool use_background) {
    const Value* sv = ctx.resolve(shading_v);
    const Dict* sd = DictOf(sv);
    if (!sd) return false;
    const int type = static_cast<int>(DictNum(ctx, *sd, "ShadingType", 0));
    const Value* cs_v = Get(*sd, "ColorSpace");
    if (!cs_v) return false;
    const auto cs = ColorSpace::Load(ctx, *cs_v);
    if (!cs) return false;
    std::shared_ptr<const Function> func;
    if (const Value* fv = Get(*sd, "Function")) {
        func = Function::Load(ctx, *fv);
        if (!func) return false;
    }
    const auto inv = transform::Inverse(to_device);
    if (!inv) return false;

    rasterizer::ClipRect bounds = bounds_in;
    bounds.x0 = std::max(bounds.x0, 0);
    bounds.y0 = std::max(bounds.y0, 0);
    bounds.x1 = std::min(bounds.x1, static_cast<std::int32_t>(dst.width));
    bounds.y1 = std::min(bounds.y1, static_cast<std::int32_t>(dst.height));
    if (bounds.x0 >= bounds.x1 || bounds.y0 >= bounds.y1) return true;

    // /BBox clips in shading space (§8.7.4.3).
    const auto bbox = Nums(ctx, Get(*sd, "BBox"));
    auto in_bbox = [&](const transform::Point& sp) {
        if (bbox.size() < 4) return true;
        return sp.x >= std::min(bbox[0], bbox[2]) && sp.x <= std::max(bbox[0], bbox[2]) &&
               sp.y >= std::min(bbox[1], bbox[3]) && sp.y <= std::max(bbox[1], bbox[3]);
    };
    std::optional<colorspace::ColorRgb> background;
    if (use_background) {
        const auto bg = Nums(ctx, Get(*sd, "Background"));
        if (!bg.empty()) background = cs->ToRgb(bg);
    }

    // Colour of a component vector (through the function when present).
    auto colour_of = [&](std::span<const double> comps) {
        if (func) return cs->ToRgb(func->Eval(comps));
        return cs->ToRgb(comps);
    };

    // Axial/radial and mesh shadings with a function take a single t:
    // bake a 256-entry ramp over the t range so pixels interpolate it.
    std::vector<colorspace::ColorRgb> ramp;
    double t0 = 0, t1 = 1;
    auto bake_ramp = [&](double a, double b) {
        t0 = a;
        t1 = b;
        ramp.resize(256);
        for (int k = 0; k < 256; ++k) {
            const double t = a + (b - a) * k / 255.0;
            ramp[static_cast<std::size_t>(k)] = colour_of(std::span<const double>(&t, 1));
        }
    };
    auto ramp_at = [&](double t) {
        const double f = (t1 != t0) ? std::clamp((t - t0) / (t1 - t0), 0.0, 1.0) * 255.0 : 0.0;
        const int lo = static_cast<int>(f);
        const int hi = std::min(lo + 1, 255);
        const double w = f - lo;
        const auto& A = ramp[static_cast<std::size_t>(lo)];
        const auto& B = ramp[static_cast<std::size_t>(hi)];
        return colorspace::ColorRgb{A.r + (B.r - A.r) * w, A.g + (B.g - A.g) * w, A.b + (B.b - A.b) * w};
    };

    auto put = [&](std::uint32_t px, std::uint32_t py, const colorspace::ColorRgb& rgb) {
        double eff = alpha;
        if (coverage) eff *= coverage(px, py);
        if (eff <= 0.0) return;
        const std::size_t idx = (static_cast<std::size_t>(py) * dst.width + px) * 4u;
        const double inv_eff = 1.0 - eff;
        dst.pixels[idx + 0] = colorspace::Quantize(rgb.r * eff + dst.pixels[idx + 0] / 255.0 * inv_eff);
        dst.pixels[idx + 1] = colorspace::Quantize(rgb.g * eff + dst.pixels[idx + 1] / 255.0 * inv_eff);
        dst.pixels[idx + 2] = colorspace::Quantize(rgb.b * eff + dst.pixels[idx + 2] / 255.0 * inv_eff);
        dst.pixels[idx + 3] = colorspace::Quantize(eff + dst.pixels[idx + 3] / 255.0 * inv_eff);
    };

    if (type == 1 || type == 2 || type == 3) {
        // Evaluated per pixel in shading space.
        std::vector<double> domain = Nums(ctx, Get(*sd, "Domain"));
        std::vector<double> coords = Nums(ctx, Get(*sd, "Coords"));
        bool ext0 = false, ext1 = false;
        if (const Value* ev = Res(ctx, Get(*sd, "Extend"))) {
            if (const auto* ea = std::get_if<Array>(&ev->v); ea && ea->items.size() >= 2) {
                if (const auto* b = std::get_if<bool>(&ea->items[0].v)) ext0 = *b;
                if (const auto* b = std::get_if<bool>(&ea->items[1].v)) ext1 = *b;
            }
        }
        transform::Matrix dom_inv = transform::Identity();
        if (type == 1) {
            if (!func) return false;
            if (domain.size() < 4) domain = {0, 1, 0, 1};
            const auto mtx = Nums(ctx, Get(*sd, "Matrix"));
            if (mtx.size() >= 6) {
                const auto mi = transform::Inverse({mtx[0], mtx[1], mtx[2], mtx[3], mtx[4], mtx[5]});
                if (!mi) return false;
                dom_inv = *mi;
            }
        } else {
            if (!func) return false;
            if (domain.size() < 2) domain = {0, 1};
            if ((type == 2 && coords.size() < 4) || (type == 3 && coords.size() < 6)) return false;
            bake_ramp(domain[0], domain[1]);
        }
        for (std::int32_t py = bounds.y0; py < bounds.y1; ++py) {
            for (std::int32_t px = bounds.x0; px < bounds.x1; ++px) {
                if (coverage && coverage(static_cast<std::uint32_t>(px), static_cast<std::uint32_t>(py)) <= 0.0) continue;
                const auto sp = transform::Apply(*inv, {px + 0.5, py + 0.5});
                bool hit = in_bbox(sp);
                colorspace::ColorRgb rgb{0, 0, 0};
                if (hit && type == 1) {
                    const auto dp = transform::Apply(dom_inv, sp);
                    hit = dp.x >= domain[0] && dp.x <= domain[1] && dp.y >= domain[2] && dp.y <= domain[3];
                    if (hit) {
                        const double in[2] = {dp.x, dp.y};
                        rgb = colour_of(std::span<const double>(in, 2));
                    }
                } else if (hit && type == 2) {
                    // Axial (§8.7.4.5.3): project onto the axis.
                    const double dx = coords[2] - coords[0], dy = coords[3] - coords[1];
                    const double den = dx * dx + dy * dy;
                    double s = den > 0 ? ((sp.x - coords[0]) * dx + (sp.y - coords[1]) * dy) / den : 0.0;
                    if (s < 0) { if (!ext0) hit = false; s = 0; }
                    if (s > 1) { if (!ext1) hit = false; s = 1; }
                    if (hit) rgb = ramp_at(domain[0] + s * (domain[1] - domain[0]));
                } else if (hit && type == 3) {
                    // Radial (§8.7.4.5.4): the largest s in range with
                    // the point on circle(s) of non-negative radius.
                    const double x0 = coords[0], y0 = coords[1], r0 = coords[2];
                    const double cdx = coords[3] - x0, cdy = coords[4] - y0, dr = coords[5] - r0;
                    const double qx = sp.x - x0, qy = sp.y - y0;
                    const double A = cdx * cdx + cdy * cdy - dr * dr;
                    const double B = qx * cdx + qy * cdy + r0 * dr;
                    const double C = qx * qx + qy * qy - r0 * r0;
                    double best = std::numeric_limits<double>::quiet_NaN();
                    auto consider = [&](double s) {
                        if (r0 + s * dr < 0) return;
                        if ((s < 0 && !ext0) || (s > 1 && !ext1)) return;
                        if (std::isnan(best) || s > best) best = s;
                    };
                    if (std::fabs(A) < 1e-12) {
                        if (std::fabs(B) > 1e-12) consider(C / (2 * B));
                    } else {
                        const double disc = B * B - A * C;
                        if (disc >= 0) {
                            const double sq = std::sqrt(disc);
                            consider((B + sq) / A);
                            consider((B - sq) / A);
                        }
                    }
                    if (std::isnan(best)) hit = false;
                    else rgb = ramp_at(domain[0] + std::clamp(best, 0.0, 1.0) * (domain[1] - domain[0]));
                }
                if (hit) put(static_cast<std::uint32_t>(px), static_cast<std::uint32_t>(py), rgb);
                else if (background) put(static_cast<std::uint32_t>(px), static_cast<std::uint32_t>(py), *background);
            }
        }
        return true;
    }

    if (type >= 4 && type <= 7) {
        const auto* st = std::get_if<Stream>(&sv->v);
        if (!st) return false;
        MeshParams mp;
        mp.bpc = static_cast<int>(DictNum(ctx, *sd, "BitsPerCoordinate", 0));
        mp.bpcomp = static_cast<int>(DictNum(ctx, *sd, "BitsPerComponent", 0));
        mp.bpflag = static_cast<int>(DictNum(ctx, *sd, "BitsPerFlag", 8));
        mp.decode = Nums(ctx, Get(*sd, "Decode"));
        mp.ncomp = func ? 1 : cs->Components();
        mp.to_device = to_device;
        if (mp.bpc < 1 || mp.bpc > 32 || mp.bpcomp < 1 || mp.bpcomp > 16 || mp.bpflag < 0 || mp.bpflag > 8) return false;
        if (mp.decode.size() < static_cast<std::size_t>(4 + 2 * mp.ncomp)) return false;
        if (func) bake_ramp(mp.decode[4], mp.decode[5]);

        Canvas cv(bounds.x0, bounds.y0, bounds.x1, bounds.y1, mp.ncomp);
        MeshReader reader(ctx.decode(*st));
        try {
            if (type == 4) PaintFreeForm(cv, reader, mp);
            else if (type == 5) PaintLattice(cv, reader, mp, static_cast<int>(DictNum(ctx, *sd, "VerticesPerRow", 0)));
            else PaintPatches(cv, reader, mp, type == 7);
        } catch (const std::out_of_range&) {
            // Truncated mesh data: paint what was read.
        }
        std::vector<double> comps(static_cast<std::size_t>(mp.ncomp));
        for (std::int32_t py = bounds.y0; py < bounds.y1; ++py) {
            for (std::int32_t px = bounds.x0; px < bounds.x1; ++px) {
                const std::size_t i = cv.Index(px, py);
                const auto pu = static_cast<std::uint32_t>(px), qu = static_cast<std::uint32_t>(py);
                if (!cv.covered[i] || !in_bbox(transform::Apply(*inv, {px + 0.5, py + 0.5}))) {
                    if (background) put(pu, qu, *background);
                    continue;
                }
                if (func) {
                    put(pu, qu, ramp_at(cv.comps[i]));
                } else {
                    for (int k = 0; k < mp.ncomp; ++k) comps[static_cast<std::size_t>(k)] = cv.comps[i * static_cast<std::size_t>(mp.ncomp) + static_cast<std::size_t>(k)];
                    put(pu, qu, cs->ToRgb(comps));
                }
            }
        }
        return true;
    }
    return false;
}

}  // namespace foundation::shading

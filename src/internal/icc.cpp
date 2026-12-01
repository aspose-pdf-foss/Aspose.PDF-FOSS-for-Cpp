#include "icc.hpp"

#include <algorithm>
#include <cmath>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <vector>

namespace foundation::icc {

namespace {

using Mat3 = std::array<double, 9>;

Xyz Mul(const Mat3& m, const Xyz& v) {
    return {m[0] * v[0] + m[1] * v[1] + m[2] * v[2], m[3] * v[0] + m[4] * v[1] + m[5] * v[2],
            m[6] * v[0] + m[7] * v[1] + m[8] * v[2]};
}

Mat3 Mul(const Mat3& a, const Mat3& b) {
    Mat3 r{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 3; ++k) r[i * 3 + j] += a[i * 3 + k] * b[k * 3 + j];
    return r;
}

Mat3 Inverse(const Mat3& m) {
    const double a = m[0], b = m[1], c = m[2], d = m[3], e = m[4], f = m[5], g = m[6], h = m[7], i = m[8];
    const double A = e * i - f * h, B = -(d * i - f * g), C = d * h - e * g;
    const double det = a * A + b * B + c * C;
    if (std::fabs(det) < 1e-12) return {1, 0, 0, 0, 1, 0, 0, 0, 1};
    const double inv = 1.0 / det;
    return {A * inv, -(b * i - c * h) * inv, (b * f - c * e) * inv,
            B * inv, (a * i - c * g) * inv,  -(a * f - c * d) * inv,
            C * inv, -(a * h - b * g) * inv, (a * e - b * d) * inv};
}

constexpr Mat3 kBradford{0.8951, 0.2664, -0.1614, -0.7502, 1.7135, 0.0367, 0.0389, -0.0685, 1.0296};

Mat3 AdaptationMatrix(const Xyz& from, const Xyz& to) {
    const Xyz s = Mul(kBradford, from), d = Mul(kBradford, to);
    const Mat3 scale{d[0] / s[0], 0, 0, 0, d[1] / s[1], 0, 0, 0, d[2] / s[2]};
    return Mul(Inverse(kBradford), Mul(scale, kBradford));
}

// XYZ (D50) -> linear sRGB, built the way an ICC sRGB profile is: Rec. 709
// primaries, a 6504 K white, Bradford-adapted to the D50 PCS.
Mat3 BuildXyzToSrgb() {
    const double xy[3][2] = {{0.64, 0.33}, {0.30, 0.60}, {0.15, 0.06}};
    const double wx = 0.312713, wy = 0.329016;
    const Xyz white{wx / wy, 1.0, (1.0 - wx - wy) / wy};
    Mat3 prim{};
    for (int k = 0; k < 3; ++k) {
        prim[0 * 3 + k] = xy[k][0] / xy[k][1];
        prim[1 * 3 + k] = 1.0;
        prim[2 * 3 + k] = (1.0 - xy[k][0] - xy[k][1]) / xy[k][1];
    }
    const Xyz s = Mul(Inverse(prim), white);
    Mat3 rgb2xyz{};
    for (int r = 0; r < 3; ++r)
        for (int k = 0; k < 3; ++k) rgb2xyz[r * 3 + k] = prim[r * 3 + k] * s[k];
    return Inverse(Mul(AdaptationMatrix(white, kD50), rgb2xyz));
}

const Mat3& XyzToSrgb() {
    static const Mat3 m = BuildXyzToSrgb();
    return m;
}

double Clamp01(double v) { return std::isnan(v) ? 0.0 : std::clamp(v, 0.0, 1.0); }

double SrgbEncode(double v) {
    v = Clamp01(v);
    return v <= 0.0031308 ? 12.92 * v : 1.055 * std::pow(v, 1.0 / 2.4) - 0.055;
}

// --- byte access ---

class Bytes {
public:
    explicit Bytes(std::span<const std::byte> d) : d_(d) {}
    std::size_t size() const { return d_.size(); }
    bool Has(std::size_t off, std::size_t n) const { return off <= d_.size() && n <= d_.size() - off; }
    std::uint8_t U8(std::size_t o) const { return std::to_integer<std::uint8_t>(d_[o]); }
    std::uint16_t U16(std::size_t o) const { return static_cast<std::uint16_t>((U8(o) << 8) | U8(o + 1)); }
    std::uint32_t U32(std::size_t o) const {
        return (static_cast<std::uint32_t>(U8(o)) << 24) | (static_cast<std::uint32_t>(U8(o + 1)) << 16) |
               (static_cast<std::uint32_t>(U8(o + 2)) << 8) | U8(o + 3);
    }
    double S15(std::size_t o) const { return static_cast<std::int32_t>(U32(o)) / 65536.0; }

private:
    std::span<const std::byte> d_;
};

constexpr std::uint32_t Sig(const char (&s)[5]) {
    return (static_cast<std::uint32_t>(static_cast<unsigned char>(s[0])) << 24) |
           (static_cast<std::uint32_t>(static_cast<unsigned char>(s[1])) << 16) |
           (static_cast<std::uint32_t>(static_cast<unsigned char>(s[2])) << 8) |
           static_cast<std::uint32_t>(static_cast<unsigned char>(s[3]));
}

int ChannelsOf(std::uint32_t cs) {
    switch (cs) {
        case Sig("GRAY"): return 1;
        case Sig("2CLR"): return 2;
        case Sig("RGB "): case Sig("XYZ "): case Sig("Lab "): case Sig("Luv "): case Sig("YCbr"):
        case Sig("Yxy "): case Sig("HSV "): case Sig("HLS "): case Sig("CMY "): case Sig("3CLR"): return 3;
        case Sig("CMYK"): case Sig("4CLR"): return 4;
        case Sig("5CLR"): return 5;
        case Sig("6CLR"): return 6;
        case Sig("7CLR"): return 7;
        case Sig("8CLR"): return 8;
        default: return 0;
    }
}

// --- curves (curv, para; ICC.1 §10.5, §10.15) ---

struct Curve {
    enum class Kind { Identity, Gamma, Table, Para } kind = Kind::Identity;
    double gamma = 1.0;
    int para_type = 0;
    std::array<double, 7> p{};  // g a b c d e f
    std::vector<double> table;  // normalised samples

    double Eval(double x) const {
        x = Clamp01(x);
        switch (kind) {
            case Kind::Identity: return x;
            case Kind::Gamma: return std::pow(x, gamma);
            case Kind::Table: {
                const double pos = x * static_cast<double>(table.size() - 1);
                const auto i = static_cast<std::size_t>(std::floor(pos));
                if (i + 1 >= table.size()) return table.back();
                const double f = pos - static_cast<double>(i);
                return table[i] + f * (table[i + 1] - table[i]);
            }
            case Kind::Para: {
                const double g = p[0], a = p[1], b = p[2], c = p[3], d = p[4], e = p[5], f = p[6];
                auto pw = [g](double base) { return base > 0.0 ? std::pow(base, g) : 0.0; };
                double y = 0.0;
                switch (para_type) {
                    case 0: y = pw(x); break;
                    case 1: y = (a != 0.0 && x >= -b / a) ? pw(a * x + b) : 0.0; break;
                    case 2: y = (a != 0.0 && x >= -b / a) ? pw(a * x + b) + c : c; break;
                    case 3: y = x >= d ? pw(a * x + b) : c * x; break;
                    case 4: y = x >= d ? pw(a * x + b) + e : c * x + f; break;
                    default: y = x;
                }
                return Clamp01(y);
            }
        }
        return x;
    }
};

// Parse a curv or para element at `off`; `size_out` gets its byte length.
std::optional<Curve> ParseCurve(const Bytes& b, std::size_t off, std::size_t* size_out = nullptr) {
    if (!b.Has(off, 12)) return std::nullopt;
    const std::uint32_t type = b.U32(off);
    Curve c;
    if (type == Sig("curv")) {
        const std::uint32_t n = b.U32(off + 8);
        if (!b.Has(off + 12, static_cast<std::size_t>(n) * 2)) return std::nullopt;
        if (size_out) *size_out = 12 + static_cast<std::size_t>(n) * 2;
        if (n == 0) {
            c.kind = Curve::Kind::Identity;
        } else if (n == 1) {
            c.kind = Curve::Kind::Gamma;
            c.gamma = b.U16(off + 12) / 256.0;
        } else {
            c.kind = Curve::Kind::Table;
            c.table.resize(n);
            for (std::uint32_t i = 0; i < n; ++i) c.table[i] = b.U16(off + 12 + i * 2) / 65535.0;
        }
        return c;
    }
    if (type == Sig("para")) {
        static constexpr int kParams[5] = {1, 3, 4, 5, 7};
        const int ft = b.U16(off + 8);
        if (ft < 0 || ft > 4) return std::nullopt;
        const int np = kParams[ft];
        if (!b.Has(off + 12, static_cast<std::size_t>(np) * 4)) return std::nullopt;
        if (size_out) *size_out = 12 + static_cast<std::size_t>(np) * 4;
        c.kind = Curve::Kind::Para;
        c.para_type = ft;
        for (int i = 0; i < np; ++i) c.p[static_cast<std::size_t>(i)] = b.S15(off + 12 + static_cast<std::size_t>(i) * 4);
        return c;
    }
    return std::nullopt;
}

// `n` consecutive curves, each starting on a 4-byte boundary (lutAtoB).
std::optional<std::vector<Curve>> ParseCurveSet(const Bytes& b, std::size_t off, int n) {
    std::vector<Curve> out;
    for (int i = 0; i < n; ++i) {
        std::size_t sz = 0;
        auto c = ParseCurve(b, off, &sz);
        if (!c) return std::nullopt;
        out.push_back(std::move(*c));
        off += (sz + 3) & ~std::size_t{3};
    }
    return out;
}

// --- colour lookup table ---

struct Clut {
    int in = 0, out = 0;
    std::vector<int> grid;            // points per input
    std::vector<std::size_t> stride;  // in samples (out channels per node)
    std::vector<double> data;         // normalised

    void Init(int nin, int nout, std::vector<int> g) {
        in = nin;
        out = nout;
        grid = std::move(g);
        stride.assign(static_cast<std::size_t>(in), 0);
        std::size_t s = static_cast<std::size_t>(out);
        for (int i = in - 1; i >= 0; --i) {
            stride[static_cast<std::size_t>(i)] = s;
            s *= static_cast<std::size_t>(grid[static_cast<std::size_t>(i)]);
        }
    }
    std::size_t Nodes() const {
        std::size_t n = 1;
        for (int g : grid) n *= static_cast<std::size_t>(g);
        return n;
    }

    // Interpolate like Little CMS does: linear for 1 input, bilinear for 2,
    // tetrahedral for 3, and for more inputs a linear blend of two
    // (n-1)-input evaluations along the first remaining input.
    void Eval(const double* x, double* res) const { EvalFrom(0, 0, x, res); }

private:
    struct Axis {
        std::size_t lo, hi;
        double f;
    };
    Axis AxisOf(int dim, double v) const {
        const int g = grid[static_cast<std::size_t>(dim)];
        const double pos = Clamp01(v) * (g - 1);
        const int i = std::min(static_cast<int>(std::floor(pos)), g - 1);
        const double f = pos - i;
        const int j = i < g - 1 ? i + 1 : i;
        const std::size_t s = stride[static_cast<std::size_t>(dim)];
        return {static_cast<std::size_t>(i) * s, static_cast<std::size_t>(j) * s, f};
    }

    void EvalFrom(int dim, std::size_t base, const double* x, double* res) const {
        const int rem = in - dim;
        const auto n = static_cast<std::size_t>(out);
        const double* d = data.data();
        if (rem == 1) {
            const Axis a = AxisOf(dim, x[dim]);
            for (std::size_t k = 0; k < n; ++k) {
                const double v0 = d[base + a.lo + k], v1 = d[base + a.hi + k];
                res[k] = v0 + a.f * (v1 - v0);
            }
            return;
        }
        if (rem == 2) {
            const Axis a = AxisOf(dim, x[dim]), b = AxisOf(dim + 1, x[dim + 1]);
            for (std::size_t k = 0; k < n; ++k) {
                const double v00 = d[base + a.lo + b.lo + k], v01 = d[base + a.lo + b.hi + k];
                const double v10 = d[base + a.hi + b.lo + k], v11 = d[base + a.hi + b.hi + k];
                const double l = v00 + b.f * (v01 - v00), h = v10 + b.f * (v11 - v10);
                res[k] = l + a.f * (h - l);
            }
            return;
        }
        if (rem == 3) {
            const Axis X = AxisOf(dim, x[dim]), Y = AxisOf(dim + 1, x[dim + 1]), Z = AxisOf(dim + 2, x[dim + 2]);
            const double rx = X.f, ry = Y.f, rz = Z.f;
            auto C = [&](std::size_t xo, std::size_t yo, std::size_t zo, std::size_t k) { return d[base + xo + yo + zo + k]; };
            const std::size_t X0 = X.lo, X1 = X.hi, Y0 = Y.lo, Y1 = Y.hi, Z0 = Z.lo, Z1 = Z.hi;
            for (std::size_t k = 0; k < n; ++k) {
                const double c0 = C(X0, Y0, Z0, k);
                double c1, c2, c3;
                if (rx >= ry && ry >= rz) {
                    c1 = C(X1, Y0, Z0, k) - c0;
                    c2 = C(X1, Y1, Z0, k) - C(X1, Y0, Z0, k);
                    c3 = C(X1, Y1, Z1, k) - C(X1, Y1, Z0, k);
                } else if (rx >= rz && rz >= ry) {
                    c1 = C(X1, Y0, Z0, k) - c0;
                    c2 = C(X1, Y1, Z1, k) - C(X1, Y0, Z1, k);
                    c3 = C(X1, Y0, Z1, k) - C(X1, Y0, Z0, k);
                } else if (rz >= rx && rx >= ry) {
                    c1 = C(X1, Y0, Z1, k) - C(X0, Y0, Z1, k);
                    c2 = C(X1, Y1, Z1, k) - C(X1, Y0, Z1, k);
                    c3 = C(X0, Y0, Z1, k) - c0;
                } else if (ry >= rx && rx >= rz) {
                    c1 = C(X1, Y1, Z0, k) - C(X0, Y1, Z0, k);
                    c2 = C(X0, Y1, Z0, k) - c0;
                    c3 = C(X1, Y1, Z1, k) - C(X1, Y1, Z0, k);
                } else if (ry >= rz && rz >= rx) {
                    c1 = C(X1, Y1, Z1, k) - C(X0, Y1, Z1, k);
                    c2 = C(X0, Y1, Z0, k) - c0;
                    c3 = C(X0, Y1, Z1, k) - C(X0, Y1, Z0, k);
                } else {  // rz >= ry >= rx
                    c1 = C(X1, Y1, Z1, k) - C(X0, Y1, Z1, k);
                    c2 = C(X0, Y1, Z1, k) - C(X0, Y0, Z1, k);
                    c3 = C(X0, Y0, Z1, k) - c0;
                }
                res[k] = c0 + c1 * rx + c2 * ry + c3 * rz;
            }
            return;
        }
        const Axis a = AxisOf(dim, x[dim]);
        std::vector<double> lo(n), hi(n);
        EvalFrom(dim + 1, base + a.lo, x, lo.data());
        EvalFrom(dim + 1, base + a.hi, x, hi.data());
        for (std::size_t k = 0; k < n; ++k) res[k] = lo[k] + a.f * (hi[k] - lo[k]);
    }
};

constexpr std::size_t kMaxClutSamples = std::size_t{1} << 24;

// --- profile shapes ---

enum class PcsEncoding { Xyz, LabV2Legacy, LabV4, Lab8 };

Xyz DecodePcs(PcsEncoding enc, const double* v) {
    switch (enc) {
        case PcsEncoding::Xyz: {
            constexpr double k = 65535.0 / 32768.0;
            return {v[0] * k, v[1] * k, v[2] * k};
        }
        case PcsEncoding::LabV2Legacy: {
            constexpr double k = 65535.0 / 65280.0;
            return LabToXyz(v[0] * k * 100.0, v[1] * k * 255.0 - 128.0, v[2] * k * 255.0 - 128.0, kD50);
        }
        case PcsEncoding::LabV4:
        case PcsEncoding::Lab8:
            return LabToXyz(v[0] * 100.0, v[1] * 255.0 - 128.0, v[2] * 255.0 - 128.0, kD50);
    }
    return {0, 0, 0};
}

class MatrixTrcProfile : public Profile {
public:
    Mat3 colorants{};  // columns rXYZ gXYZ bXYZ
    std::array<Curve, 3> trc;
    int Components() const override { return 3; }
    Xyz ToXyz(std::span<const double> in) const override {
        Xyz lin{};
        for (std::size_t i = 0; i < 3; ++i) lin[i] = trc[i].Eval(i < in.size() ? in[i] : 0.0);
        return Mul(colorants, lin);
    }
};

class GrayTrcProfile : public Profile {
public:
    Curve trc;
    int Components() const override { return 1; }
    Xyz ToXyz(std::span<const double> in) const override {
        const double y = trc.Eval(in.empty() ? 0.0 : in[0]);
        return {kD50[0] * y, kD50[1] * y, kD50[2] * y};
    }
};

// A lut8 / lut16 / lutAtoB pipeline: [matrix] A-curves, CLUT, M-curves,
// [matrix + offset], B-curves (empty stages are skipped).
class LutProfile : public Profile {
public:
    int in = 0, out = 0;
    double input_scale = 1.0;  // Lab input for a legacy-encoded lut16
    std::optional<Mat3> pre_matrix;
    std::vector<Curve> a_curves;
    std::optional<Clut> clut;
    std::vector<Curve> m_curves;
    std::optional<std::array<double, 12>> matrix;
    std::vector<Curve> b_curves;
    PcsEncoding pcs = PcsEncoding::Xyz;

    int Components() const override { return in; }
    Xyz ToXyz(std::span<const double> src) const override {
        std::array<double, 16> v{}, t{};
        for (int i = 0; i < in; ++i) {
            const auto iu = static_cast<std::size_t>(i);
            v[iu] = Clamp01((iu < src.size() ? src[iu] : 0.0) * input_scale);
        }
        if (pre_matrix && in == 3) {
            const Xyz r = Mul(*pre_matrix, Xyz{v[0], v[1], v[2]});
            for (std::size_t i = 0; i < 3; ++i) v[i] = Clamp01(r[i]);
        }
        for (std::size_t i = 0; i < a_curves.size(); ++i) v[i] = a_curves[i].Eval(v[i]);
        if (clut) {
            clut->Eval(v.data(), t.data());
            v = t;
        }
        for (std::size_t i = 0; i < m_curves.size(); ++i) v[i] = m_curves[i].Eval(v[i]);
        if (matrix && out == 3) {
            const auto& m = *matrix;
            const double a = v[0], b = v[1], c = v[2];
            v[0] = Clamp01(m[0] * a + m[1] * b + m[2] * c + m[9]);
            v[1] = Clamp01(m[3] * a + m[4] * b + m[5] * c + m[10]);
            v[2] = Clamp01(m[6] * a + m[7] * b + m[8] * c + m[11]);
        }
        for (std::size_t i = 0; i < b_curves.size(); ++i) v[i] = b_curves[i].Eval(v[i]);
        return DecodePcs(pcs, v.data());
    }
};

// lut8Type ('mft1') and lut16Type ('mft2'), ICC.1 §10.8, §10.9.
std::shared_ptr<const Profile> ParseLutN(const Bytes& b, std::size_t off, std::size_t len, std::uint32_t data_cs,
                                         bool pcs_lab, int expect_in) {
    if (len < 52 || !b.Has(off, len)) return nullptr;
    const bool is16 = b.U32(off) == Sig("mft2");
    const int in = b.U8(off + 8), out = b.U8(off + 9), g = b.U8(off + 10);
    if (in != expect_in || out != 3 || g < 2 || in > 8) return nullptr;
    auto p = std::make_shared<LutProfile>();
    p->in = in;
    p->out = out;
    Mat3 m{};
    for (std::size_t i = 0; i < 9; ++i) m[i] = b.S15(off + 12 + i * 4);
    if (data_cs == Sig("XYZ ")) p->pre_matrix = m;
    std::size_t pos = off + 48;
    std::size_t nin = 256, nout = 256, esz = 1;
    if (is16) {
        nin = b.U16(off + 48);
        nout = b.U16(off + 50);
        pos = off + 52;
        esz = 2;
        if (nin < 2 || nout < 2) return nullptr;
    }
    const double maxv = is16 ? 65535.0 : 255.0;
    auto rd = [&](std::size_t at) { return (is16 ? b.U16(at) : b.U8(at)) / maxv; };
    std::size_t nodes = 1;
    for (int i = 0; i < in; ++i) {
        nodes *= static_cast<std::size_t>(g);
        if (nodes * static_cast<std::size_t>(out) > kMaxClutSamples) return nullptr;
    }
    const std::size_t need =
        (static_cast<std::size_t>(in) * nin + nodes * static_cast<std::size_t>(out) + static_cast<std::size_t>(out) * nout) * esz;
    if (pos + need > off + len) return nullptr;
    auto table = [&](std::size_t n) {
        Curve c;
        c.kind = Curve::Kind::Table;
        c.table.resize(n);
        for (std::size_t i = 0; i < n; ++i, pos += esz) c.table[i] = rd(pos);
        return c;
    };
    for (int i = 0; i < in; ++i) p->a_curves.push_back(table(nin));
    Clut clut;
    clut.Init(in, out, std::vector<int>(static_cast<std::size_t>(in), g));
    clut.data.resize(nodes * static_cast<std::size_t>(out));
    for (auto& v : clut.data) {
        v = rd(pos);
        pos += esz;
    }
    p->clut = std::move(clut);
    for (int i = 0; i < out; ++i) p->b_curves.push_back(table(nout));
    if (pcs_lab) {
        p->pcs = is16 ? PcsEncoding::LabV2Legacy : PcsEncoding::Lab8;
        if (is16 && data_cs == Sig("Lab ")) p->input_scale = 65280.0 / 65535.0;
    } else {
        p->pcs = PcsEncoding::Xyz;
    }
    return p;
}

// lutAtoBType ('mAB '), ICC.1:2010 §10.10.
std::shared_ptr<const Profile> ParseLutAtoB(const Bytes& b, std::size_t off, std::size_t len, bool pcs_lab,
                                            int expect_in) {
    if (len < 32 || !b.Has(off, len)) return nullptr;
    const int in = b.U8(off + 8), out = b.U8(off + 9);
    if (in != expect_in || out != 3 || in > 8) return nullptr;
    const std::uint32_t ob = b.U32(off + 12), om = b.U32(off + 16), omc = b.U32(off + 20), oc = b.U32(off + 24),
                        oa = b.U32(off + 28);
    auto inside = [&](std::uint32_t o) { return o != 0 && o < len; };
    auto p = std::make_shared<LutProfile>();
    p->in = in;
    p->out = out;
    p->pcs = pcs_lab ? PcsEncoding::LabV4 : PcsEncoding::Xyz;
    if (!inside(ob)) return nullptr;  // B curves are required
    auto bc = ParseCurveSet(b, off + ob, out);
    if (!bc) return nullptr;
    p->b_curves = std::move(*bc);
    if (inside(om)) {
        if (!b.Has(off + om, 48)) return nullptr;
        std::array<double, 12> m{};
        for (std::size_t i = 0; i < 12; ++i) m[i] = b.S15(off + om + i * 4);
        p->matrix = m;
    }
    if (inside(omc)) {
        auto mc = ParseCurveSet(b, off + omc, out);
        if (!mc) return nullptr;
        p->m_curves = std::move(*mc);
    }
    if (inside(oc)) {
        const std::size_t c = off + oc;
        if (!b.Has(c, 20)) return nullptr;
        std::vector<int> grid;
        std::size_t nodes = 1;
        for (int i = 0; i < in; ++i) {
            const int g = b.U8(c + static_cast<std::size_t>(i));
            if (g < 2) return nullptr;
            grid.push_back(g);
            nodes *= static_cast<std::size_t>(g);
            if (nodes * static_cast<std::size_t>(out) > kMaxClutSamples) return nullptr;
        }
        const int prec = b.U8(c + 16);
        if (prec != 1 && prec != 2) return nullptr;
        const std::size_t count = nodes * static_cast<std::size_t>(out);
        if (!b.Has(c + 20, count * static_cast<std::size_t>(prec)) || c + 20 + count * static_cast<std::size_t>(prec) > off + len)
            return nullptr;
        Clut clut;
        clut.Init(in, out, std::move(grid));
        clut.data.resize(count);
        for (std::size_t i = 0; i < count; ++i) {
            clut.data[i] = prec == 1 ? b.U8(c + 20 + i) / 255.0 : b.U16(c + 20 + i * 2) / 65535.0;
        }
        p->clut = std::move(clut);
    } else if (in != out) {
        return nullptr;
    }
    if (inside(oa)) {
        auto ac = ParseCurveSet(b, off + oa, in);
        if (!ac) return nullptr;
        p->a_curves = std::move(*ac);
    }
    return p;
}

}  // namespace

Xyz AdaptToD50(const Xyz& xyz, const Xyz& from) {
    if (std::fabs(from[0] - kD50[0]) < 1e-6 && std::fabs(from[1] - kD50[1]) < 1e-6 &&
        std::fabs(from[2] - kD50[2]) < 1e-6)
        return xyz;
    if (from[0] <= 0.0 || from[1] <= 0.0 || from[2] <= 0.0) return xyz;
    return Mul(AdaptationMatrix(from, kD50), xyz);
}

colorspace::ColorRgb D50XyzToSrgb(const Xyz& xyz) {
    const Xyz lin = Mul(XyzToSrgb(), xyz);
    return {SrgbEncode(lin[0]), SrgbEncode(lin[1]), SrgbEncode(lin[2])};
}

Xyz LabToXyz(double L, double a, double b, const Xyz& white) {
    auto g = [](double x) { return x >= 6.0 / 29.0 ? x * x * x : 108.0 / 841.0 * (x - 4.0 / 29.0); };
    const double M = (L + 16.0) / 116.0;
    return {white[0] * g(M + a / 500.0), white[1] * g(M), white[2] * g(M - b / 200.0)};
}

colorspace::ColorRgb CalGray::ToSrgb(double a) const {
    const double y = std::pow(Clamp01(a), gamma);
    return D50XyzToSrgb(AdaptToD50({white[0] * y, white[1] * y, white[2] * y}, white));
}

colorspace::ColorRgb CalRgb::ToSrgb(std::span<const double> abc) const {
    std::array<double, 3> v{};
    for (std::size_t i = 0; i < 3; ++i) v[i] = std::pow(Clamp01(i < abc.size() ? abc[i] : 0.0), gamma[i]);
    const auto& m = matrix;
    const Xyz xyz{m[0] * v[0] + m[3] * v[1] + m[6] * v[2], m[1] * v[0] + m[4] * v[1] + m[7] * v[2],
                  m[2] * v[0] + m[5] * v[1] + m[8] * v[2]};
    return D50XyzToSrgb(AdaptToD50(xyz, white));
}

std::shared_ptr<const Profile> Profile::Parse(std::span<const std::byte> data, Intent intent) {
    const Bytes b(data);
    if (b.size() < 132) return nullptr;
    if (b.U32(36) != Sig("acsp")) return nullptr;
    const std::uint32_t data_cs = b.U32(16), pcs = b.U32(20);
    if (pcs != Sig("XYZ ") && pcs != Sig("Lab ")) return nullptr;
    const bool pcs_lab = pcs == Sig("Lab ");
    const int channels = ChannelsOf(data_cs);
    if (channels == 0) return nullptr;

    struct Tag {
        std::size_t off, len;
    };
    const std::uint32_t count = b.U32(128);
    if (count > 1024 || !b.Has(132, static_cast<std::size_t>(count) * 12)) return nullptr;
    auto find = [&](std::uint32_t sig) -> std::optional<Tag> {
        for (std::uint32_t i = 0; i < count; ++i) {
            const std::size_t e = 132 + static_cast<std::size_t>(i) * 12;
            if (b.U32(e) != sig) continue;
            const std::size_t off = b.U32(e + 4), len = b.U32(e + 8);
            if (!b.Has(off, len) || len < 8) return std::nullopt;
            return Tag{off, len};
        }
        return std::nullopt;
    };

    // The LUT for the intent, falling back to A2B0 (ICC.1 Table 25).
    static const std::uint32_t kA2B[4] = {Sig("A2B0"), Sig("A2B1"), Sig("A2B2"), Sig("A2B0")};
    std::optional<Tag> lut = find(kA2B[static_cast<int>(intent) & 3]);
    if (!lut) lut = find(Sig("A2B0"));
    if (lut) {
        const std::uint32_t type = b.U32(lut->off);
        std::shared_ptr<const Profile> p;
        if (type == Sig("mft1") || type == Sig("mft2")) {
            p = ParseLutN(b, lut->off, lut->len, data_cs, pcs_lab, channels);
        } else if (type == Sig("mAB ")) {
            p = ParseLutAtoB(b, lut->off, lut->len, pcs_lab, channels);
        }
        if (p) return p;
    }

    auto curve = [&](std::uint32_t sig) -> std::optional<Curve> {
        const auto t = find(sig);
        return t ? ParseCurve(b, t->off) : std::nullopt;
    };
    if (data_cs == Sig("RGB ")) {
        const auto r = find(Sig("rXYZ")), g = find(Sig("gXYZ")), bl = find(Sig("bXYZ"));
        auto rt = curve(Sig("rTRC")), gt = curve(Sig("gTRC")), bt = curve(Sig("bTRC"));
        if (!r || !g || !bl || !rt || !gt || !bt) return nullptr;
        auto p = std::make_shared<MatrixTrcProfile>();
        const Tag cols[3] = {*r, *g, *bl};
        for (std::size_t k = 0; k < 3; ++k) {
            if (cols[k].len < 20 || b.U32(cols[k].off) != Sig("XYZ ")) return nullptr;
            for (std::size_t row = 0; row < 3; ++row) p->colorants[row * 3 + k] = b.S15(cols[k].off + 8 + row * 4);
        }
        p->trc = {std::move(*rt), std::move(*gt), std::move(*bt)};
        return p;
    }
    if (data_cs == Sig("GRAY")) {
        auto k = curve(Sig("kTRC"));
        if (!k) return nullptr;
        auto p = std::make_shared<GrayTrcProfile>();
        p->trc = std::move(*k);
        return p;
    }
    return nullptr;
}

std::shared_ptr<const Profile> Profile::ParseCached(std::span<const std::byte> data) {
    static std::mutex mu;
    static std::map<std::string, std::shared_ptr<const Profile>> cache;
    std::string key(reinterpret_cast<const char*>(data.data()), data.size());
    {
        const std::lock_guard<std::mutex> lock(mu);
        if (auto it = cache.find(key); it != cache.end()) return it->second;
    }
    auto p = Parse(data);
    const std::lock_guard<std::mutex> lock(mu);
    if (cache.size() >= 16) cache.clear();
    cache.emplace(std::move(key), p);
    return p;
}

}  // namespace foundation::icc

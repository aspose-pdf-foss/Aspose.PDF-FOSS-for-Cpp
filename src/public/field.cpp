#include <aspose/pdf/forms/field.hpp>
#include <aspose/pdf/forms/form.hpp>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace Aspose::Pdf::Forms {

Field::Field(Aspose::Pdf::Document& doc)
    : Aspose::Pdf::Annotations::WidgetAnnotation(doc) {}

namespace {

// ---- calculation scripts ------------------------------------------------------

void SkipWs(const std::string& s, std::size_t& i) {
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
}

// A quoted JS string at s[i] ('...' or "..."); advances past it.
std::optional<std::string> ReadQuoted(const std::string& s, std::size_t& i) {
    SkipWs(s, i);
    if (i >= s.size() || (s[i] != '"' && s[i] != '\'')) return std::nullopt;
    const char q = s[i++];
    std::string out;
    while (i < s.size() && s[i] != q) {
        if (s[i] == '\\' && i + 1 < s.size()) ++i;
        out += s[i++];
    }
    if (i >= s.size()) return std::nullopt;
    ++i;
    return out;
}

std::string Trim(std::string s) {
    while (!s.empty() && std::isspace(static_cast<unsigned char>(s.back()))) s.pop_back();
    std::size_t a = 0;
    while (a < s.size() && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    return s.substr(a);
}

using Lookup = std::function<double(const std::string&)>;

// AFSimple_Calculate("OP", new Array("a", "b")) / ["a", "b"] / "a, b".
std::optional<double> SimpleCalculate(const std::string& s, const Lookup& value_of) {
    const auto at = s.find("AFSimple_Calculate");
    if (at == std::string::npos) return std::nullopt;
    std::size_t i = s.find('(', at);
    if (i == std::string::npos) return std::nullopt;
    ++i;
    const auto op = ReadQuoted(s, i);
    if (!op) return std::nullopt;
    SkipWs(s, i);
    if (i >= s.size() || s[i] != ',') return std::nullopt;
    ++i;
    SkipWs(s, i);
    std::vector<std::string> names;
    if (s.compare(i, 3, "new") == 0) {
        i = s.find('(', i);
        if (i == std::string::npos) return std::nullopt;
        ++i;
    } else if (i < s.size() && s[i] == '[') {
        ++i;
    } else {
        const auto list = ReadQuoted(s, i);
        if (!list) return std::nullopt;
        std::size_t p = 0;
        while (p <= list->size()) {
            const auto comma = list->find(',', p);
            const std::string n = Trim(list->substr(p, comma == std::string::npos ? std::string::npos : comma - p));
            if (!n.empty()) names.push_back(n);
            if (comma == std::string::npos) break;
            p = comma + 1;
        }
    }
    if (names.empty()) {
        while (true) {
            const auto n = ReadQuoted(s, i);
            if (!n) break;
            names.push_back(*n);
            SkipWs(s, i);
            if (i < s.size() && s[i] == ',') ++i;
        }
    }
    if (names.empty()) return std::nullopt;
    std::vector<double> v;
    for (const auto& n : names) v.push_back(value_of(n));
    if (*op == "SUM") { double t = 0; for (double x : v) t += x; return t; }
    if (*op == "AVG") { double t = 0; for (double x : v) t += x; return t / static_cast<double>(v.size()); }
    if (*op == "PRD") { double t = 1; for (double x : v) t *= x; return t; }
    if (*op == "MIN") return *std::min_element(v.begin(), v.end());
    if (*op == "MAX") return *std::max_element(v.begin(), v.end());
    return std::nullopt;
}

// Simplified field notation: expr := term (('+'|'-') term)*,
// term := factor (('*'|'/') factor)*, factor := number | name | '(' expr ')'
// | '-' factor. A name may contain '\ ' for a space.
class Sfn {
public:
    Sfn(std::string text, const Lookup& value_of) : s_(std::move(text)), value_of_(value_of) {}

    std::optional<double> Run() {
        auto v = Expr();
        SkipWs(s_, i_);
        if (!v || i_ != s_.size()) return std::nullopt;
        return v;
    }

private:
    std::optional<double> Expr() {
        auto v = Term();
        while (v) {
            SkipWs(s_, i_);
            if (i_ >= s_.size() || (s_[i_] != '+' && s_[i_] != '-')) break;
            const char op = s_[i_++];
            const auto r = Term();
            if (!r) return std::nullopt;
            v = op == '+' ? *v + *r : *v - *r;
        }
        return v;
    }
    std::optional<double> Term() {
        auto v = Factor();
        while (v) {
            SkipWs(s_, i_);
            if (i_ >= s_.size() || (s_[i_] != '*' && s_[i_] != '/')) break;
            const char op = s_[i_++];
            const auto r = Factor();
            if (!r) return std::nullopt;
            if (op == '/' && *r == 0.0) return std::nullopt;
            v = op == '*' ? *v * *r : *v / *r;
        }
        return v;
    }
    std::optional<double> Factor() {
        SkipWs(s_, i_);
        if (i_ >= s_.size()) return std::nullopt;
        const char c = s_[i_];
        if (c == '(') {
            ++i_;
            const auto v = Expr();
            SkipWs(s_, i_);
            if (!v || i_ >= s_.size() || s_[i_] != ')') return std::nullopt;
            ++i_;
            return v;
        }
        if (c == '-') {
            ++i_;
            const auto v = Factor();
            if (!v) return std::nullopt;
            return -*v;
        }
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            std::size_t used = 0;
            try {
                const double v = std::stod(s_.substr(i_), &used);
                i_ += used;
                return v;
            } catch (const std::exception&) {
                return std::nullopt;
            }
        }
        std::string name;
        while (i_ < s_.size()) {
            const char d = s_[i_];
            if (d == '\\' && i_ + 1 < s_.size()) { name += s_[i_ + 1]; i_ += 2; continue; }
            if (std::isspace(static_cast<unsigned char>(d)) || d == '+' || d == '-' || d == '*' || d == '/' ||
                d == '(' || d == ')')
                break;
            name += d;
            ++i_;
        }
        if (name.empty()) return std::nullopt;
        return value_of_(name);
    }

    std::string s_;
    const Lookup& value_of_;
    std::size_t i_ = 0;
};

std::optional<double> EvaluateCalculation(const std::string& script, const Lookup& value_of) {
    const auto b = script.find("BVCALC");
    const auto e = script.find("EVCALC");
    if (b != std::string::npos && e != std::string::npos && e > b)
        return Sfn(script.substr(b + 6, e - b - 6), value_of).Run();
    return SimpleCalculate(script, value_of);
}

// A field value as a number: empty or not numeric = 0; thousands
// separators and surrounding spaces ignored.
double NumberOf(const std::string& text) {
    std::string t;
    for (char c : text)
        if (c != ',' && !std::isspace(static_cast<unsigned char>(c))) t += c;
    if (t.empty()) return 0.0;
    try {
        std::size_t used = 0;
        const double v = std::stod(t, &used);
        return used == t.size() ? v : 0.0;
    } catch (const std::exception&) {
        return 0.0;
    }
}

std::string FormatNumber(double v) {
    if (std::fabs(v - std::round(v)) < 1e-9 && std::fabs(v) < 1e15) {
        char buf[32];
        std::snprintf(buf, sizeof buf, "%.0f", std::round(v));
        return buf;
    }
    char buf[40];
    std::snprintf(buf, sizeof buf, "%.10f", v);
    std::string s(buf);
    while (!s.empty() && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s;
}

}  // namespace

bool Field::Recalculate() {
    if (calculation_script_.empty() || owner_form_ == nullptr) return false;
    const Lookup value_of = [&](const std::string& name) {
        for (Field* f : owner_form_->fields_)
            if (f != nullptr && f != this && f->PartialName() == name) return NumberOf(f->Value());
        return 0.0;
    };
    const auto v = EvaluateCalculation(calculation_script_, value_of);
    if (!v) return false;
    Value(FormatNumber(*v));
    return true;
}

const std::string& Field::CalculationScript() const noexcept { return calculation_script_; }
void Field::CalculationScript(std::string value) { calculation_script_ = std::move(value); }

bool Field::IsLoadedField() const noexcept {
    return owner_form_ != nullptr && owner_form_->loaded_ids_.count(this) != 0;
}

void Field::AddLoadedPlace(int page, Aspose::Pdf::Rectangle rect, std::string state) {
    owner_form_->added_renditions_[this].push_back(Form::Rendition{page, std::move(rect), std::move(state)});
}

void Field::Flatten() {
    if (owner_form_ != nullptr) owner_form_->FlattenField(*this);
}

void Field::SetPosition(Aspose::Pdf::Point point) {
    const auto& current = Rect();
    const double w = current.Width();
    const double h = current.Height();
    Aspose::Pdf::Rectangle moved{
        point.X(), point.Y(),
        point.X() + w, point.Y() + h,
        false};
    Rect(std::move(moved));
}

const std::string& Field::PartialName() const noexcept {
    return partial_name_;
}
void Field::PartialName(std::string v) { partial_name_ = std::move(v); }

const std::string& Field::AlternateName() const noexcept {
    return alternate_name_;
}
void Field::AlternateName(std::string v) { alternate_name_ = std::move(v); }

const std::string& Field::MappingName() const noexcept {
    return mapping_name_;
}
void Field::MappingName(std::string v) { mapping_name_ = std::move(v); }

const std::string& Field::Value() const noexcept { return value_; }
void Field::Value(std::string v) { value_ = std::move(v); }

int Field::Count() const noexcept {
    // 1 (this Field IS the default rendition) + any owned kids.
    return 1 + static_cast<int>(kids_.size());
}

bool Field::IsGroup() const noexcept {
    return Count() > 1;
}

Aspose::Pdf::Annotations::WidgetAnnotation&
Field::operator[](const std::string& name) {
    // The Field itself is the default rendition — its PartialName
    // matches `name` for unshared fields. v1 doesn't carry a name
    // on widget renditions other than the field itself; falls
    // back to throwing when no kid matches.
    if (name == partial_name_) return *this;
    for (auto* kid : kids_) {
        if (kid != nullptr) {
            // Widget renditions don't carry partial names by
            // themselves in canonical .NET; the comparison hook
            // is here for symmetry with the indexer overload.
            (void)kid;
        }
    }
    throw std::out_of_range(
        "Aspose::Pdf::Forms::Field::operator[](name): "
        "no widget rendition named '" + name + "'");
}

Aspose::Pdf::Annotations::WidgetAnnotation&
Field::operator[](int index) {
    if (index == 0) return *this;
    const int kid_index = index - 1;
    if (kid_index < 0 ||
        static_cast<std::size_t>(kid_index) >= kids_.size()) {
        throw std::out_of_range(
            "Aspose::Pdf::Forms::Field::operator[](int): "
            "index " + std::to_string(index) +
            " out of range [0.." + std::to_string(Count()) + ")");
    }
    auto* kid = kids_[static_cast<std::size_t>(kid_index)];
    if (kid == nullptr) {
        throw std::out_of_range(
            "Aspose::Pdf::Forms::Field::operator[](int): "
            "null kid at index " + std::to_string(index));
    }
    return *kid;
}

int Field::AnnotationIndex() const noexcept { return annotation_index_; }
void Field::AnnotationIndex(int v) noexcept { annotation_index_ = v; }

int Field::PageIndex() const noexcept { return page_index_; }

bool Field::IsSharedField() const noexcept { return is_shared_field_; }
void Field::IsSharedField(bool v) noexcept { is_shared_field_ = v; }

bool Field::FitIntoRectangle() const noexcept {
    return fit_into_rectangle_;
}
void Field::FitIntoRectangle(bool v) noexcept {
    fit_into_rectangle_ = v;
}

double Field::MaxFontSize() const noexcept { return max_font_size_; }
void Field::MaxFontSize(double v) noexcept { max_font_size_ = v; }

double Field::MinFontSize() const noexcept { return min_font_size_; }
void Field::MinFontSize(double v) noexcept { min_font_size_ = v; }

int Field::TabOrder() const noexcept { return tab_order_; }
void Field::TabOrder(int v) noexcept { tab_order_ = v; }

}  // namespace Aspose::Pdf::Forms

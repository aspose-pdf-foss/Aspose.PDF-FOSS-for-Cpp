#include <aspose/pdf/xmp_value.hpp>

#include <cstdlib>
#include <cstring>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace Aspose::Pdf {

XmpValue::XmpValue(const std::string& value)
    : kind_(Kind::String), str_(value) {}

XmpValue::XmpValue(int value)
    : kind_(Kind::Integer), int_(value) {}

XmpValue::XmpValue(double value)
    : kind_(Kind::Double), double_(value) {}

XmpValue::XmpValue(std::vector<XmpValue> array)
    : kind_(Kind::Array), array_(std::move(array)) {}

XmpValue::XmpValue(std::vector<std::pair<std::string, XmpValue>> structure)
    : kind_(Kind::Structure), fields_(std::move(structure)) {}

XmpValue::XmpValue(const std::string& name, const XmpValue& value)
    : kind_(Kind::NamedValue), str_(name), array_{value} {}

XmpValue XmpValue::NamedValues(std::vector<std::pair<std::string, XmpValue>> values) {
    XmpValue v;
    v.kind_ = Kind::NamedValues;
    v.fields_ = std::move(values);
    return v;
}

std::vector<std::pair<std::string, XmpValue>> XmpValue::ToStructure() const {
    if (kind_ != Kind::Structure) throw std::runtime_error("XmpValue: not a structure");
    return fields_;
}

std::pair<std::string, XmpValue> XmpValue::ToNamedValue() const {
    if (kind_ != Kind::NamedValue) throw std::runtime_error("XmpValue: not a named value");
    return {str_, array_.front()};
}

std::vector<std::pair<std::string, XmpValue>> XmpValue::ToNamedValues() const {
    if (kind_ != Kind::NamedValues) throw std::runtime_error("XmpValue: not named values");
    return fields_;
}

const XmpValue* XmpValue::Field(const std::string& name) const {
    if (kind_ == Kind::NamedValue) return str_ == name ? &array_.front() : nullptr;
    for (const auto& [k, v] : fields_)
        if (k == name) return &v;
    return nullptr;
}

std::string XmpValue::ToStringValue() const {
    switch (kind_) {
    case Kind::String:
        return str_;
    case Kind::Integer:
        return std::to_string(int_);
    case Kind::Double: {
        std::ostringstream oss;
        oss.imbue(std::locale::classic());
        oss.precision(17);
        oss << double_;
        return oss.str();
    }
    case Kind::Array: {
        std::string out;
        for (std::size_t i = 0; i < array_.size(); ++i) {
            if (i > 0) out.push_back('\t');
            out += array_[i].ToStringValue();
        }
        return out;
    }
    case Kind::NamedValue:
        return str_ + "=" + array_.front().ToStringValue();
    case Kind::Structure:
    case Kind::NamedValues: {
        // "name=value" per field, TAB-separated.
        std::string out;
        for (std::size_t i = 0; i < fields_.size(); ++i) {
            if (i > 0) out.push_back('\t');
            out += fields_[i].first + "=" + fields_[i].second.ToStringValue();
        }
        return out;
    }
    }
    throw std::runtime_error("XmpValue: corrupt kind");
}

int XmpValue::ToInteger() const {
    switch (kind_) {
    case Kind::Integer: return int_;
    case Kind::Double:  return static_cast<int>(double_);
    case Kind::String: {
        try { return std::stoi(str_); }
        catch (const std::exception&) {
            throw std::runtime_error(
                "XmpValue: not convertible to integer");
        }
    }
    default:
        throw std::runtime_error(
            "XmpValue: not convertible to integer");
    }
}

double XmpValue::ToDouble() const {
    switch (kind_) {
    case Kind::Double:  return double_;
    case Kind::Integer: return static_cast<double>(int_);
    case Kind::String: {
        try { return std::stod(str_); }
        catch (const std::exception&) {
            throw std::runtime_error(
                "XmpValue: not convertible to double");
        }
    }
    default:
        throw std::runtime_error(
            "XmpValue: not convertible to double");
    }
}

std::vector<XmpValue> XmpValue::ToArray() const {
    if (kind_ != Kind::Array)
        throw std::runtime_error("XmpValue: not an array");
    return array_;
}

std::string XmpValue::ToString() const { return ToStringValue(); }

bool XmpValue::IsString() const noexcept  { return kind_ == Kind::String; }
bool XmpValue::IsInteger() const noexcept { return kind_ == Kind::Integer; }
bool XmpValue::IsDouble() const noexcept  { return kind_ == Kind::Double; }
bool XmpValue::IsArray() const noexcept   { return kind_ == Kind::Array; }
bool XmpValue::IsStructure() const noexcept   { return kind_ == Kind::Structure; }
bool XmpValue::IsNamedValue() const noexcept  { return kind_ == Kind::NamedValue; }
bool XmpValue::IsNamedValues() const noexcept { return kind_ == Kind::NamedValues; }

}

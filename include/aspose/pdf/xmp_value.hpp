#pragma once

// =============================================================================
// Aspose::Pdf::XmpValue — discriminated value carried in Metadata.
//
// Shapes: string, integer, double, arrays of XmpValue (an XMP rdf:Seq,
// rdf:Bag or rdf:Alt), structures (ordered named fields, an XMP struct),
// a named value (one name + value) and named values (a set of them).
// Values read from a packet keep their shape: a Seq/Bag property is an
// array, a struct property (e.g. xmpMM:DerivedFrom) a structure, and an
// array of structs (e.g. xmpMM:History) an array of structures. Language
// alternatives (rdf:Alt) read as the x-default string. DateTime, XmpField
// and raw XmlNode shapes are not modelled: their Is* return false.
//
// The DateTime ctor + ToDateTime accessor are dropped from the cpp
// surface entirely; the corresponding canonical members aren't in
// the catalog yaml. See capabilities/xmp_value.yaml for the
// language-neutral contract and the per-target BCL substitutions.
// =============================================================================

#include <string>
#include <utility>
#include <vector>

namespace Aspose::Pdf {

class Metadata;

class XmpValue {
public:
    explicit XmpValue(const std::string& value);
    explicit XmpValue(int value);
    explicit XmpValue(double value);
    explicit XmpValue(std::vector<XmpValue> array);
    // A structure: named fields ("prefix:name") in order.
    explicit XmpValue(std::vector<std::pair<std::string, XmpValue>> structure);
    // One named value.
    XmpValue(const std::string& name, const XmpValue& value);
    // A set of named values.
    static XmpValue NamedValues(std::vector<std::pair<std::string, XmpValue>> values);

    XmpValue(const XmpValue&) = default;
    XmpValue& operator=(const XmpValue&) = default;
    XmpValue(XmpValue&&) noexcept = default;
    XmpValue& operator=(XmpValue&&) noexcept = default;
    ~XmpValue() = default;

    std::string ToStringValue() const;
    int ToInteger() const;
    double ToDouble() const;
    std::vector<XmpValue> ToArray() const;
    // Fields of a structure (throws for any other shape).
    std::vector<std::pair<std::string, XmpValue>> ToStructure() const;
    // A named value's name and value (throws for any other shape).
    std::pair<std::string, XmpValue> ToNamedValue() const;
    // Named values' entries (throws for any other shape).
    std::vector<std::pair<std::string, XmpValue>> ToNamedValues() const;
    // The structure field or named value called `name`; nullptr if none.
    const XmpValue* Field(const std::string& name) const;
    std::string ToString() const;

    bool IsString() const noexcept;
    bool IsInteger() const noexcept;
    bool IsDouble() const noexcept;
    bool IsArray() const noexcept;

    bool IsStructure() const noexcept;
    bool IsNamedValue() const noexcept;
    bool IsNamedValues() const noexcept;

    bool IsDateTime() const noexcept    { return false; }
    bool IsField() const noexcept       { return false; }
    bool IsRaw() const noexcept         { return false; }

private:
    enum class Kind { String, Integer, Double, Array, Structure, NamedValue, NamedValues };
    // How an array or string is written to XMP (Metadata::ToXmpPacket).
    enum class Container { Default, Seq, Bag, Alt };

    XmpValue() = default;

    Kind kind_ = Kind::String;
    Container container_ = Container::Default;
    std::string str_;  // String; the name of a NamedValue
    int int_ = 0;
    double double_ = 0.0;
    std::vector<XmpValue> array_;  // Array; a NamedValue's value (one item)
    std::vector<std::pair<std::string, XmpValue>> fields_;  // Structure / NamedValues

    friend class Metadata;
};

}

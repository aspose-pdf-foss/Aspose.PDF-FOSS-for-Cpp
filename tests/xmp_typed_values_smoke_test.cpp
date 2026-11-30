// XMP values keep their shape (ISO 16684-1): rdf:Seq / rdf:Bag arrays,
// language alternatives, structures written as rdf:parseType="Resource",
// a nested rdf:Description or the attribute shorthand, and arrays of
// structures — read from a /Metadata packet, and written back by Save.

#include <filesystem>
#include <string>
#include <vector>

#include <aspose/pdf/document.hpp>
#include <aspose/pdf/metadata.hpp>
#include <aspose/pdf/xmp_value.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;

namespace {

const char* kPacket = R"(<?xpacket begin="" id="W5M0MpCehiHzreSzNTczkc9d"?>
<x:xmpmeta xmlns:x="adobe:ns:meta/">
 <rdf:RDF xmlns:rdf="http://www.w3.org/1999/02/22-rdf-syntax-ns#">
  <rdf:Description rdf:about=""
    xmlns:dc="http://purl.org/dc/elements/1.1/"
    xmlns:xmpMM="http://ns.adobe.com/xap/1.0/mm/"
    xmlns:stEvt="http://ns.adobe.com/xap/1.0/sType/ResourceEvent#"
    xmlns:stRef="http://ns.adobe.com/xap/1.0/sType/ResourceRef#"
    xmlns:pdf="http://ns.adobe.com/pdf/1.3/"
    pdf:Producer="Hand">
   <dc:title><rdf:Alt><rdf:li xml:lang="de">Titel</rdf:li><rdf:li xml:lang="x-default">Title</rdf:li></rdf:Alt></dc:title>
   <dc:creator><rdf:Seq><rdf:li>Ann</rdf:li><rdf:li>Bob</rdf:li></rdf:Seq></dc:creator>
   <dc:subject><rdf:Bag><rdf:li>zeta</rdf:li><rdf:li>alpha</rdf:li></rdf:Bag></dc:subject>
   <xmpMM:DerivedFrom stRef:documentID="doc-1" stRef:instanceID="inst-1"/>
   <xmpMM:Ingredients>
    <rdf:Bag>
     <rdf:li><rdf:Description stRef:documentID="ing-1"/></rdf:li>
    </rdf:Bag>
   </xmpMM:Ingredients>
   <xmpMM:History>
    <rdf:Seq>
     <rdf:li rdf:parseType="Resource">
      <stEvt:action>created</stEvt:action>
      <stEvt:when>2026-11-30T10:00:00Z</stEvt:when>
     </rdf:li>
     <rdf:li rdf:parseType="Resource">
      <stEvt:action>saved</stEvt:action>
      <stEvt:changed>/metadata</stEvt:changed>
     </rdf:li>
    </rdf:Seq>
   </xmpMM:History>
  </rdf:Description>
 </rdf:RDF>
</x:xmpmeta>
<?xpacket end="w"?>)";

std::string WriteXmpPdf() {
    const std::string path = flatten_test::TmpPath("xmp_typed");
    const std::string packet = kPacket;
    flatten_test::WritePdf(
        path,
        {"<< /Type /Catalog /Pages 2 0 R /Metadata 4 0 R >>",
         "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
         "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 200] >>",
         "<< /Type /Metadata /Subtype /XML /Length " + std::to_string(packet.size()) + " >>"},
        {{4, packet}});
    return path;
}

void ExpectShapes(Metadata& m) {
    ASSERT_TRUE(m.ContainsKey("dc:title"));
    EXPECT_TRUE(m.at("dc:title").IsString());
    EXPECT_EQ(m.at("dc:title").ToStringValue(), "Title");

    const auto& creator = m.at("dc:creator");
    ASSERT_TRUE(creator.IsArray());
    const auto names = creator.ToArray();
    ASSERT_EQ(names.size(), 2u);
    EXPECT_EQ(names[0].ToStringValue(), "Ann");
    EXPECT_EQ(names[1].ToStringValue(), "Bob");
    EXPECT_EQ(creator.ToStringValue(), "Ann\tBob");

    ASSERT_TRUE(m.at("dc:subject").IsArray());
    EXPECT_EQ(m.at("dc:subject").ToArray().size(), 2u);

    EXPECT_TRUE(m.at("pdf:Producer").IsString());

    const auto& derived = m.at("xmpMM:DerivedFrom");
    ASSERT_TRUE(derived.IsStructure());
    ASSERT_NE(derived.Field("stRef:documentID"), nullptr);
    EXPECT_EQ(derived.Field("stRef:documentID")->ToStringValue(), "doc-1");
    EXPECT_EQ(derived.Field("stRef:instanceID")->ToStringValue(), "inst-1");

    const auto& ingredients = m.at("xmpMM:Ingredients");
    ASSERT_TRUE(ingredients.IsArray());
    ASSERT_EQ(ingredients.ToArray().size(), 1u);
    ASSERT_TRUE(ingredients.ToArray()[0].IsStructure());
    EXPECT_EQ(ingredients.ToArray()[0].Field("stRef:documentID")->ToStringValue(), "ing-1");

    const auto& history = m.at("xmpMM:History");
    ASSERT_TRUE(history.IsArray());
    const auto events = history.ToArray();
    ASSERT_EQ(events.size(), 2u);
    ASSERT_TRUE(events[0].IsStructure());
    EXPECT_EQ(events[0].Field("stEvt:action")->ToStringValue(), "created");
    EXPECT_EQ(events[0].Field("stEvt:when")->ToStringValue(), "2026-11-30T10:00:00Z");
    EXPECT_EQ(events[1].Field("stEvt:changed")->ToStringValue(), "/metadata");
    EXPECT_EQ(events[1].ToStructure().size(), 2u);
}

}  // namespace

TEST(XmpTypedValues, ReadKeepsShapes) {
    const std::string path = WriteXmpPdf();
    Document doc{path};
    ExpectShapes(doc.Metadata());
    EXPECT_EQ(doc.Metadata().at("pdf:Producer").ToStringValue(), "Hand");
    std::filesystem::remove(path);
}

TEST(XmpTypedValues, SaveWritesShapesBack) {
    // Changing one value re-serialises the whole packet; every shape must
    // survive the round trip, and new structured values are written too.
    const std::string path = WriteXmpPdf();
    const std::string out = flatten_test::TmpPath("xmp_typed_out");
    {
        Document doc{path};
        auto& m = doc.Metadata();
        m["pdf:Producer"] = XmpValue(std::string("Edited"));
        m.Add("xmpMM:ManagedFrom",
              XmpValue(std::vector<std::pair<std::string, XmpValue>>{
                  {"stRef:documentID", XmpValue(std::string("managed-1"))},
                  {"stRef:versionID", XmpValue(3)}}));
        m.Add("dc:rights", XmpValue(std::string("CC0")));
        doc.Save(out);
    }
    const std::string bytes = flatten_test::ReadFile(out);
    EXPECT_NE(bytes.find("<rdf:Bag>"), std::string::npos);
    EXPECT_NE(bytes.find("rdf:parseType=\"Resource\""), std::string::npos);
    Document doc{out};
    auto& m = doc.Metadata();
    ExpectShapes(m);
    EXPECT_EQ(m.at("pdf:Producer").ToStringValue(), "Edited");
    const auto& managed = m.at("xmpMM:ManagedFrom");
    ASSERT_TRUE(managed.IsStructure());
    EXPECT_EQ(managed.Field("stRef:documentID")->ToStringValue(), "managed-1");
    EXPECT_EQ(managed.Field("stRef:versionID")->ToStringValue(), "3");
    // dc:rights is a language alternative: written as rdf:Alt x-default.
    EXPECT_NE(bytes.find("<dc:rights><rdf:Alt><rdf:li xml:lang=\"x-default\">CC0"), std::string::npos);
    EXPECT_EQ(m.at("dc:rights").ToStringValue(), "CC0");
    std::filesystem::remove(path);
    std::filesystem::remove(out);
}

TEST(XmpTypedValues, NamedValues) {
    const XmpValue one("stRef:documentID", XmpValue(std::string("x")));
    EXPECT_TRUE(one.IsNamedValue());
    EXPECT_EQ(one.ToNamedValue().first, "stRef:documentID");
    EXPECT_EQ(one.ToNamedValue().second.ToStringValue(), "x");
    const XmpValue many = XmpValue::NamedValues({{"a:b", XmpValue(1)}, {"a:c", XmpValue(2.5)}});
    EXPECT_TRUE(many.IsNamedValues());
    EXPECT_FALSE(many.IsStructure());
    EXPECT_EQ(many.ToNamedValues().size(), 2u);
    EXPECT_EQ(many.Field("a:c")->ToDouble(), 2.5);
    EXPECT_THROW(many.ToStructure(), std::runtime_error);
}

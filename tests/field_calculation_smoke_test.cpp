// Field calculation scripts (/AA /C) and the calculation order (/CO):
// AFSimple_Calculate and simplified field notation, Field::Recalculate,
// Form::Recalculate and AutoRecalculate at Save.

#include <filesystem>
#include <string>

#include <aspose/pdf/document.hpp>
#include <aspose/pdf/forms/field.hpp>
#include <aspose/pdf/forms/form.hpp>
#include <aspose/pdf/forms/text_box_field.hpp>
#include <aspose/pdf/page_collection.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;

namespace {

std::string TextField(const std::string& name, const std::string& value, double y,
                      const std::string& extra = "") {
    return "<< /Type /Annot /Subtype /Widget /FT /Tx /T (" + name + ") /V (" + value + ") /Rect [10 " +
           std::to_string(y) + " 100 " + std::to_string(y + 20) + "] /P 3 0 R" + extra + " >>";
}

// Fields a, b, c; total = SUM (inline script), scaled = simplified field
// notation (a script stream), biggest = MAX over a comma list. /CO lists
// total and scaled only.
std::string WriteCalcForm() {
    const std::string path = flatten_test::TmpPath("calc_form");
    const std::string script = "/** BVCALC (a + b) * 2 / c EVCALC **/ event.value = 14;";
    flatten_test::WritePdf(
        path,
        {"<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [4 0 R 5 0 R 6 0 R 7 0 R 8 0 R 9 0 R] "
         "/CO [7 0 R 8 0 R] /DA (/Helv 0 Tf 0 g) >> >>",
         "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
         "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 300] /Annots [4 0 R 5 0 R 6 0 R 7 0 R 8 0 R 9 0 R] >>",
         TextField("a", "1", 10), TextField("b", "2.5", 40), TextField("c", "0.5", 70),
         TextField("total", "", 100,
                   " /AA << /C << /S /JavaScript /JS (AFSimple_Calculate\\(\"SUM\", new Array \\(\"a\", \"b\", "
                   "\"c\"\\)\\);) >> >>"),
         TextField("scaled", "", 130, " /AA << /C 10 0 R >>"),
         TextField("biggest", "", 160,
                   " /AA << /C << /S /JavaScript /JS (AFSimple_Calculate\\(\"MAX\", \"a, b, c\"\\);) >> >>"),
         "<< /S /JavaScript /JS 11 0 R >>",
         "<< /Length " + std::to_string(script.size()) + " >>"},
        {{11, script}});
    return path;
}

Forms::Field* Named(Document& doc, const std::string& name) {
    for (auto* f : doc.Form().Fields())
        if (f->PartialName() == name) return f;
    return nullptr;
}

}  // namespace

TEST(FieldCalculation, ScriptsEvaluate) {
    const std::string path = WriteCalcForm();
    Document doc{path};
    auto* total = Named(doc, "total");
    auto* scaled = Named(doc, "scaled");
    auto* biggest = Named(doc, "biggest");
    ASSERT_NE(total, nullptr);
    ASSERT_NE(scaled, nullptr);
    EXPECT_NE(total->CalculationScript().find("AFSimple_Calculate"), std::string::npos);
    EXPECT_NE(scaled->CalculationScript().find("BVCALC"), std::string::npos);

    EXPECT_TRUE(total->Recalculate());
    EXPECT_EQ(total->Value(), "4");
    EXPECT_TRUE(scaled->Recalculate());
    EXPECT_EQ(scaled->Value(), "14");
    EXPECT_TRUE(biggest->Recalculate());
    EXPECT_EQ(biggest->Value(), "2.5");

    // A field without a script, and a division by zero, leave the value.
    EXPECT_FALSE(Named(doc, "a")->Recalculate());
    Named(doc, "c")->Value("0");
    EXPECT_FALSE(scaled->Recalculate());
    EXPECT_EQ(scaled->Value(), "14");
    std::filesystem::remove(path);
}

TEST(FieldCalculation, AutoRecalculateOnSave) {
    const std::string path = WriteCalcForm();
    const std::string out = flatten_test::TmpPath("calc_form_out");
    {
        Document doc{path};
        doc.Form().AutoRecalculate(true);
        Named(doc, "a")->Value("10");
        doc.Save(out);
    }
    Document doc{out};
    EXPECT_EQ(Named(doc, "total")->Value(), "13");
    EXPECT_EQ(Named(doc, "scaled")->Value(), "50");
    // biggest is not in /CO: the explicit order is followed.
    EXPECT_EQ(Named(doc, "biggest")->Value(), "");
    std::filesystem::remove(path);
    std::filesystem::remove(out);
}

TEST(FieldCalculation, NewFieldScriptRoundTrips) {
    const std::string out = flatten_test::TmpPath("calc_new");
    {
        Document doc;
        doc.Pages().Add();
        Forms::TextBoxField x(doc, Rectangle(10, 10, 100, 30, false)), y(doc, Rectangle(10, 40, 100, 60, false)),
            sum(doc, Rectangle(10, 70, 100, 90, false));
        x.PartialName("x");
        x.Value("2");
        y.PartialName("y");
        y.Value("3");
        sum.PartialName("sum");
        sum.CalculationScript("AFSimple_Calculate(\"PRD\", [\"x\", \"y\"]);");
        doc.Form().Add(x, 1);
        doc.Form().Add(y, 1);
        doc.Form().Add(sum, 1);
        doc.Form().Recalculate();
        EXPECT_EQ(sum.Value(), "6");
        doc.Save(out);
    }
    Document doc{out};
    auto* sum = Named(doc, "sum");
    ASSERT_NE(sum, nullptr);
    EXPECT_EQ(sum->CalculationScript(), "AFSimple_Calculate(\"PRD\", [\"x\", \"y\"]);");
    EXPECT_EQ(sum->Value(), "6");
    std::filesystem::remove(out);
}

// Widget chrome (§12.5.6.19 /MK, §12.5.4 /BS): a field's background and
// border colours, border width and style reach the saved widget and its
// generated appearance; a loaded widget's /MK and /BS are read back and
// drawn when its appearance is regenerated; FormEditor::DecorateField
// applies FormFieldFacade colours and border.

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <sstream>
#include <string>

#include <aspose/pdf/annotations/border.hpp>
#include <aspose/pdf/annotations/border_style.hpp>
#include <aspose/pdf/annotations/characteristics.hpp>
#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/color.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/form_editor.hpp>
#include <aspose/pdf/facades/form_field_facade.hpp>
#include <aspose/pdf/forms/form.hpp>
#include <aspose/pdf/forms/text_box_field.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;

namespace {

// RGB of page pixel (x, y), y from the top, at 72 dpi.
std::array<int, 3> Pixel(Document& doc, int x, int y) {
    Devices::BmpDevice bmp(Devices::Resolution(72));
    std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
    bmp.Process(doc.Pages()[1], sink);
    const std::string out = sink.str();
    std::uint32_t off = 0;
    std::int32_t w = 0, raw_h = 0;
    std::memcpy(&off, out.data() + 10, 4);
    std::memcpy(&w, out.data() + 18, 4);
    std::memcpy(&raw_h, out.data() + 22, 4);
    const int h = raw_h < 0 ? -raw_h : raw_h;
    const int row = raw_h < 0 ? y : h - 1 - y;
    const std::size_t stride = (static_cast<std::size_t>(w) * 3 + 3) & ~std::size_t{3};
    const std::size_t at = off + static_cast<std::size_t>(row) * stride + static_cast<std::size_t>(x) * 3;
    return {static_cast<unsigned char>(out[at + 2]), static_cast<unsigned char>(out[at + 1]),
            static_cast<unsigned char>(out[at])};
}

std::string WriteLoadedField() {
    // A text field whose widget asks for a red background, a blue 3pt
    // beveled border, and has no appearance yet.
    const std::string path = flatten_test::TmpPath("chrome_loaded");
    flatten_test::WritePdf(
        path, {"<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [4 0 R] /DA (/Helv 0 Tf 0 g) >> >>",
               "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
               "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 100] /Annots [4 0 R] >>",
               "<< /Type /Annot /Subtype /Widget /FT /Tx /T (name) /Rect [20 20 180 80] /P 3 0 R "
               "/DA (/Helv 12 Tf 0 g) /MK << /BG [1 0 0] /BC [0 0 1] >> /BS << /W 3 /S /B >> >>"});
    return path;
}

}  // namespace

TEST(WidgetChrome, NewFieldColoursAndBorder) {
    const std::string out = flatten_test::TmpPath("chrome_new");
    {
        Document doc;
        doc.Pages().Add();
        Forms::TextBoxField tb(doc, Rectangle(100, 600, 300, 640, false));
        tb.PartialName("styled");
        tb.Characteristics().Background(Color::FromRgb(1.0, 1.0, 0.8));
        tb.Characteristics().Border(Color::FromRgb(0.0, 0.0, 1.0));
        tb.Border().Width(2);
        tb.Border().Style(Annotations::BorderStyle::Dashed);
        doc.Form().Add(tb, 1);
        doc.Save(out);
    }
    const std::string bytes = flatten_test::ReadFile(out);
    EXPECT_NE(bytes.find("/BG [ 1.0 1.0 0.8 ]"), std::string::npos);
    EXPECT_NE(bytes.find("/BC [ 0.0 0.0 1.0 ]"), std::string::npos);
    EXPECT_NE(bytes.find("/S /D"), std::string::npos);
    Document doc{out};
    const auto px = Pixel(doc, 200, 792 - 620);
    EXPECT_GT(px[0], 240);
    EXPECT_GT(px[1], 240);
    EXPECT_LT(px[2], 225) << "light yellow background";
    std::filesystem::remove(out);
}

TEST(WidgetChrome, LoadedWidgetChromeIsReadAndDrawn) {
    const std::string path = WriteLoadedField();
    const std::string out = flatten_test::TmpPath("chrome_loaded_out");
    {
        Document doc{path};
        auto* f = doc.Form().Fields().front();
        const auto& ch = f->Characteristics();
        EXPECT_GT(ch.Background().A(), 0.0);
        EXPECT_EQ(f->Border().Width(), 3);
        EXPECT_EQ(f->Border().Style(), Annotations::BorderStyle::Beveled);
        f->Value("Hello");  // regenerates the appearance
        doc.Save(out);
    }
    Document doc{out};
    const auto inside = Pixel(doc, 100, 100 - 35);
    EXPECT_GT(inside[0], 200);
    EXPECT_LT(inside[1], 60);
    EXPECT_LT(inside[2], 60) << "red background from /MK /BG";
    const auto edge = Pixel(doc, 21, 100 - 50);
    EXPECT_LT(edge[0], 60);
    EXPECT_GT(edge[2], 150) << "blue border from /MK /BC";
    std::filesystem::remove(path);
    std::filesystem::remove(out);
}

TEST(WidgetChrome, DecorateFieldAppliesColours) {
    const std::string path = WriteLoadedField();
    const std::string out = flatten_test::TmpPath("chrome_decorated");
    {
        Document doc{path};
        Facades::FormEditor editor(doc);
        Facades::FormFieldFacade facade;
        facade.BackgroundColor(Color::FromRgb(0.0, 1.0, 0.0));
        facade.BorderColor(Color::FromRgb(0.0, 0.0, 0.0));
        facade.BorderWidth(Facades::FormFieldFacade::BorderWidthThin);
        facade.BorderStyle(Facades::FormFieldFacade::BorderStyleSolid);
        editor.Facade(facade);
        editor.DecorateField("name");
        doc.Save(out);
    }
    const std::string bytes = flatten_test::ReadFile(out);
    EXPECT_NE(bytes.find("/BG [ 0.0 1.0 0.0 ]"), std::string::npos);
    EXPECT_NE(bytes.find("/S /S"), std::string::npos);
    Document doc{out};
    const auto inside = Pixel(doc, 100, 100 - 35);
    EXPECT_LT(inside[0], 60);
    EXPECT_GT(inside[1], 200) << "green background after DecorateField";
    std::filesystem::remove(path);
    std::filesystem::remove(out);
}

// Page boxes read from a file keep their origin: /MediaBox with a non-zero
// lower-left corner, /CropBox inherited from /Pages (§7.7.3.4) and clipped
// to the media box (§14.11.2), and PdfFileInfo's page offsets.

#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_file_info.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;

namespace {

std::string WriteBoxes() {
    const std::string path = flatten_test::TmpPath("page_box_origin");
    const std::string content = "BT /F1 12 Tf 100 100 Td (x) Tj ET";
    flatten_test::WritePdf(
        path,
        {"<< /Type /Catalog /Pages 2 0 R >>",
         "<< /Type /Pages /Kids [3 0 R 4 0 R 5 0 R] /Count 3 /MediaBox [10 20 622 812] "
         "/CropBox [50 60 500 700] >>",
         // Inherits both boxes.
         "<< /Type /Page /Parent 2 0 R /Contents 6 0 R >>",
         // Own CropBox, reaching past the media box, corners swapped.
         "<< /Type /Page /Parent 2 0 R /Contents 6 0 R /CropBox [700 900 0 0] >>",
         // Own MediaBox given upper-left first; inherited CropBox clipped to it.
         "<< /Type /Page /Parent 2 0 R /Contents 6 0 R /MediaBox [100 400 300 200] >>",
         "<< /Length " + std::to_string(content.size()) + " >>"},
        {{6, content}});
    return path;
}

void ExpectBox(const Rectangle& r, double llx, double lly, double urx, double ury, const char* what) {
    EXPECT_DOUBLE_EQ(r.LLX(), llx) << what;
    EXPECT_DOUBLE_EQ(r.LLY(), lly) << what;
    EXPECT_DOUBLE_EQ(r.URX(), urx) << what;
    EXPECT_DOUBLE_EQ(r.URY(), ury) << what;
}

}  // namespace

TEST(PageBoxOrigin, MediaAndCropBoxesFromFile) {
    const std::string path = WriteBoxes();
    Document doc{path};
    ExpectBox(doc.Pages()[1].MediaBox(), 10, 20, 622, 812, "page 1 media");
    ExpectBox(doc.Pages()[1].Rect(), 10, 20, 622, 812, "page 1 rect");
    ExpectBox(doc.Pages()[1].CropBox(), 50, 60, 500, 700, "page 1 crop (inherited)");
    ExpectBox(doc.Pages()[2].CropBox(), 10, 20, 622, 812, "page 2 crop (clipped)");
    ExpectBox(doc.Pages()[3].MediaBox(), 100, 200, 300, 400, "page 3 media (normalised)");
    ExpectBox(doc.Pages()[3].CropBox(), 100, 200, 300, 400, "page 3 crop (clipped)");
    // Trim/Bleed/Art default to the crop box.
    ExpectBox(doc.Pages()[1].TrimBox(), 50, 60, 500, 700, "page 1 trim");
    std::filesystem::remove(path);
}

TEST(PageBoxOrigin, PdfFileInfoOffsets) {
    const std::string path = WriteBoxes();
    Facades::PdfFileInfo info{path};
    EXPECT_FLOAT_EQ(info.GetPageXOffset(1), 10.0f);
    EXPECT_FLOAT_EQ(info.GetPageYOffset(1), 20.0f);
    EXPECT_FLOAT_EQ(info.GetPageWidth(1), 612.0f);
    EXPECT_FLOAT_EQ(info.GetPageHeight(1), 792.0f);
    EXPECT_FLOAT_EQ(info.GetPageXOffset(3), 100.0f);
    EXPECT_FLOAT_EQ(info.GetPageYOffset(3), 200.0f);
    std::filesystem::remove(path);
}

TEST(PageBoxOrigin, SetMediaBoxOverridesCrop) {
    // A MediaBox set through the API replaces the file's geometry; the
    // file's crop box no longer applies until saved.
    const std::string path = WriteBoxes();
    Document doc{path};
    doc.Pages()[1].MediaBox(Rectangle(0, 0, 200, 300, false));
    ExpectBox(doc.Pages()[1].CropBox(), 0, 0, 200, 300, "crop follows the new media box");
    std::filesystem::remove(path);
}

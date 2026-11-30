// Text in OpenType font programs (/FontFile3 /Subtype /OpenType): CFF
// outlines ('OTTO') render like the same CFF embedded as /Type1C, and
// TrueType-flavoured OpenType renders like TrueType. Fixture:
// tests/fixtures/opentype/generate_fixtures.py (fontTools); poppler draws
// 4300 dark pixels on each of its three pages at 72 dpi.

#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <sstream>
#include <string>

namespace {

// Dark pixels of page `n` rendered at 72 dpi.
int DarkPixels(Aspose::Pdf::Document& doc, int n) {
    Aspose::Pdf::Devices::BmpDevice bmp(Aspose::Pdf::Devices::Resolution(72));
    std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
    bmp.Process(doc.Pages()[n], sink);
    const std::string out = sink.str();
    std::uint32_t off = 0;
    std::int32_t w = 0, h = 0;
    std::memcpy(&off, out.data() + 10, 4);
    std::memcpy(&w, out.data() + 18, 4);
    std::memcpy(&h, out.data() + 22, 4);
    if (h < 0) h = -h;
    const std::size_t stride = (static_cast<std::size_t>(w) * 3 + 3) & ~std::size_t{3};
    int dark = 0;
    for (std::int32_t y = 0; y < h; ++y) {
        for (std::int32_t x = 0; x < w; ++x) {
            const std::size_t at = off + static_cast<std::size_t>(y) * stride + static_cast<std::size_t>(x) * 3;
            const int g = (static_cast<unsigned char>(out[at]) + static_cast<unsigned char>(out[at + 1]) +
                           static_cast<unsigned char>(out[at + 2])) / 3;
            dark += g < 128;
        }
    }
    return dark;
}

TEST(OpenTypeFontRender, CffAndTrueTypeFlavoursRenderTheGlyphs) {
    const auto pdf = std::filesystem::path(__FILE__).parent_path() / "fixtures" / "opentype" / "opentype_fonts.pdf";
    Aspose::Pdf::Document doc(pdf.string());
    const int otf_cff = DarkPixels(doc, 1);
    const int bare_cff = DarkPixels(doc, 2);
    const int otf_tt = DarkPixels(doc, 3);
    EXPECT_EQ(otf_cff, bare_cff);
    // The square and triangle cover ~4300 pixels (poppler: 4300).
    EXPECT_NEAR(otf_cff, 4300, 150);
    EXPECT_NEAR(otf_tt, 4300, 150);
}

}  // namespace

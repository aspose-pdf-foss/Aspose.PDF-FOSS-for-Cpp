// Non-embedded Symbol and ZapfDingbats (§9.6.2.2) render through the
// bundled DejaVu Sans subsets with the fonts' built-in encodings and AFM
// widths. tests/fixtures/symbol_fonts/generate_fixtures.py writes
// symbol_fonts.pdf and poppler's renders; poppler draws URW outlines (same
// metrics, different shapes), so the checks compare where ink lands.

#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include <gtest/gtest.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path Dir() { return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "symbol_fonts"; }

struct Image {
    int w = 0, h = 0;
    std::vector<std::uint8_t> rgb;  // top-down
    bool Ink(int x, int y) const {
        const std::size_t i = (static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 3;
        return rgb[i] + rgb[i + 1] + rgb[i + 2] < 600;  // any visible grey
    }
};

Image Render(Aspose::Pdf::Document& doc, int n) {
    Aspose::Pdf::Devices::BmpDevice bmp(Aspose::Pdf::Devices::Resolution(72));
    std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
    bmp.Process(doc.Pages()[n], sink);
    const std::string out = sink.str();
    Image img;
    std::uint32_t off = 0;
    std::int32_t raw_h = 0;
    std::memcpy(&off, out.data() + 10, 4);
    std::memcpy(&img.w, out.data() + 18, 4);
    std::memcpy(&raw_h, out.data() + 22, 4);
    img.h = raw_h < 0 ? -raw_h : raw_h;
    const std::size_t stride = (static_cast<std::size_t>(img.w) * 3 + 3) & ~std::size_t{3};
    img.rgb.resize(static_cast<std::size_t>(img.w) * static_cast<std::size_t>(img.h) * 3);
    for (int y = 0; y < img.h; ++y) {
        const int row = raw_h < 0 ? y : img.h - 1 - y;
        for (int x = 0; x < img.w; ++x) {
            for (int k = 0; k < 3; ++k) {
                img.rgb[(static_cast<std::size_t>(y) * static_cast<std::size_t>(img.w) + static_cast<std::size_t>(x)) * 3 +
                        static_cast<std::size_t>(k)] = static_cast<std::uint8_t>(
                    out[off + static_cast<std::size_t>(row) * stride + static_cast<std::size_t>(x) * 3 + 2 -
                        static_cast<std::size_t>(k)]);
            }
        }
    }
    return img;
}

Image ReadPpm(const std::filesystem::path& p) {
    std::ifstream in(p, std::ios::binary);
    std::string magic;
    int maxv = 0;
    Image img;
    in >> magic >> img.w >> img.h >> maxv;
    in.get();
    img.rgb.resize(static_cast<std::size_t>(img.w) * static_cast<std::size_t>(img.h) * 3);
    in.read(reinterpret_cast<char*>(img.rgb.data()), static_cast<std::streamsize>(img.rgb.size()));
    return img;
}

struct Ink {
    int count = 0;
    double cx = 0, cy = 0;
    int min_x = 1 << 30, max_x = -1;
};

Ink Measure(const Image& img, int x0, int y0, int x1, int y1) {
    Ink r;
    for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
            if (!img.Ink(x, y)) continue;
            ++r.count;
            r.cx += x;
            r.cy += y;
            r.min_x = std::min(r.min_x, x);
            r.max_x = std::max(r.max_x, x);
        }
    }
    if (r.count) {
        r.cx /= r.count;
        r.cy /= r.count;
    }
    return r;
}

// Pages 1 and 2: each 30 x 30 cell holds one glyph; its ink must be there
// and sit where poppler's does (the outlines differ, hence 6 px).
void CheckGrid(int page, const char* font) {
    Aspose::Pdf::Document doc((Dir() / "symbol_fonts.pdf").string());
    const Image got = Render(doc, page);
    const Image exp = ReadPpm(Dir() / ("page" + std::to_string(page) + ".ppm"));
    ASSERT_EQ(got.w, exp.w);
    ASSERT_EQ(got.h, exp.h);
    if (const char* dir = std::getenv("SYMBOL_FONT_DUMP")) {
        std::ofstream o(std::string(dir) + "/ours" + std::to_string(page) + ".ppm", std::ios::binary);
        o << "P6\n" << got.w << " " << got.h << "\n255\n";
        o.write(reinterpret_cast<const char*>(got.rgb.data()), static_cast<std::streamsize>(got.rgb.size()));
    }
    for (int i = 0; i < 24; ++i) {
        const int x0 = 5 + (i % 6) * 30, y0 = 160 - (155 - (i / 6) * 30);
        const Ink g = Measure(got, x0, y0, x0 + 30, y0 + 30);
        const Ink e = Measure(exp, x0, y0, x0 + 30, y0 + 30);
        ASSERT_GT(e.count, 5) << font << " cell " << i;
        EXPECT_GT(g.count, e.count / 4) << font << " cell " << i << " is blank";
        EXPECT_NEAR(g.cx, e.cx, 6) << font << " cell " << i;
        EXPECT_NEAR(g.cy, e.cy, 6) << font << " cell " << i;
    }
}

TEST(SymbolFontRender, SymbolGlyphs) { CheckGrid(1, "Symbol"); }

TEST(SymbolFontRender, DingbatsGlyphs) { CheckGrid(2, "ZapfDingbats"); }

// Page 3: a run's right edge follows the AFM widths, and /Differences
// names resolve through the Symbol glyph list.
TEST(SymbolFontRender, AdvancesAndDifferences) {
    Aspose::Pdf::Document doc((Dir() / "symbol_fonts.pdf").string());
    const Image got = Render(doc, 3);
    const Image exp = ReadPpm(Dir() / "page3.ppm");
    for (const auto& [y0, what] : {std::pair{20, "Symbol run"}, std::pair{60, "ZapfDingbats run"}}) {
        const Ink g = Measure(got, 0, y0, got.w, y0 + 30);
        const Ink e = Measure(exp, 0, y0, exp.w, y0 + 30);
        ASSERT_GT(e.count, 50) << what;
        EXPECT_NEAR(g.min_x, e.min_x, 3) << what;
        EXPECT_NEAR(g.max_x, e.max_x, 4) << what;
    }
    // /D (AB) = pi Omega: two glyphs whose ink matches poppler's halves.
    const Ink g = Measure(got, 0, 100, got.w, 160);
    const Ink e = Measure(exp, 0, 100, exp.w, 160);
    ASSERT_GT(e.count, 50);
    EXPECT_GT(g.count, e.count / 3);
    EXPECT_NEAR(g.min_x, e.min_x, 3);
    EXPECT_NEAR(g.max_x, e.max_x, 4);
    EXPECT_NEAR(g.cx, e.cx, 3);
}

}  // namespace

// Blend modes (§11.3.5) from an ExtGState /BM, and a Highlight annotation
// whose appearance multiplies over the text. tests/fixtures/blend/
// generate_fixtures.py writes blend_modes.pdf and poppler's renders.

#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path Dir() { return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "blend"; }

struct Image {
    int w = 0, h = 0;
    std::vector<std::uint8_t> rgb;  // top-down
    int At(int x, int y, int k) const {
        return rgb[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 3 +
                   static_cast<std::size_t>(k)];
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

TEST(BlendModeRender, EveryModeMatchesPoppler) {
    static const char* const kModes[] = {"Normal", "Multiply", "Screen", "Overlay", "Darken", "Lighten",
                                         "ColorDodge", "ColorBurn", "HardLight", "SoftLight", "Difference",
                                         "Exclusion", "Hue", "Saturation", "Color", "Luminosity"};
    Aspose::Pdf::Document doc((Dir() / "blend_modes.pdf").string());
    const Image got = Render(doc, 1);
    const Image exp = ReadPpm(Dir() / "page1.ppm");
    ASSERT_EQ(got.w, exp.w);
    ASSERT_EQ(got.h, exp.h);
    for (int i = 0; i < 16; ++i) {
        const int cx = (i % 4) * 50, cy = 150 - (i / 4) * 50;
        const int y = 200 - (cy + 25);
        // Inside the square, over each half of the backdrop.
        for (int x : {cx + 17, cx + 33}) {
            for (int k = 0; k < 3; ++k) {
                EXPECT_NEAR(got.At(x, y, k), exp.At(x, y, k), 3) << kModes[i] << " at x=" << x << " channel " << k;
            }
        }
    }
}

TEST(BlendModeRender, MultiplyHighlightKeepsTextVisible) {
    Aspose::Pdf::Document doc((Dir() / "blend_modes.pdf").string());
    const Image got = Render(doc, 2);
    const Image exp = ReadPpm(Dir() / "page2.ppm");
    auto dark = [](const Image& img) {
        int n = 0;
        for (int y = 0; y < img.h; ++y)
            for (int x = 0; x < img.w; ++x) n += (img.At(x, y, 0) + img.At(x, y, 1) + img.At(x, y, 2)) < 150;
        return n;
    };
    const int got_dark = dark(got), exp_dark = dark(exp);
    EXPECT_GT(exp_dark, 100);
    EXPECT_NEAR(got_dark, exp_dark, exp_dark / 5) << "text under the highlight should stay dark";
    // The highlight itself stays yellow where there is no text (x=8, y=60-14).
    EXPECT_GT(got.At(8, 46, 0), 200);
    EXPECT_GT(got.At(8, 46, 1), 200);
    EXPECT_LT(got.At(8, 46, 2), 60);
}

}  // namespace

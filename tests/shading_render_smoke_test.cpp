// Smooth shadings of every type (§8.7.4.5) — function-based with sampled
// and PostScript-calculator functions, axial with a stitching function as
// a pattern fill with /Background, radial, free-form / lattice triangle
// meshes, Coons and tensor-product patches — plus sc/scn through DeviceN,
// Separation, Indexed and Lab colour spaces, and `sh` inside a non-
// rectangular clip.
//
// tests/fixtures/shading/generate_fixtures.py writes shadings.pdf and
// poppler's renders of it (page<N>.ppm, 72 dpi, no anti-aliasing); each
// page must match within a PSNR floor (edges and mesh subdivision differ
// slightly between renderers).

#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include <gtest/gtest.h>

#include <cmath>
#include <cstdlib>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path Dir() { return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "shading"; }

// Top-down RGB triples.
std::vector<std::uint8_t> Render(Aspose::Pdf::Document& doc, int n, int& w, int& h) {
    Aspose::Pdf::Devices::BmpDevice bmp(Aspose::Pdf::Devices::Resolution(72));
    std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
    bmp.Process(doc.Pages()[n], sink);
    const std::string out = sink.str();
    std::uint32_t off = 0;
    std::int32_t raw_h = 0;
    std::memcpy(&off, out.data() + 10, 4);
    std::memcpy(&w, out.data() + 18, 4);
    std::memcpy(&raw_h, out.data() + 22, 4);
    h = raw_h < 0 ? -raw_h : raw_h;
    const std::size_t stride = (static_cast<std::size_t>(w) * 3 + 3) & ~std::size_t{3};
    std::vector<std::uint8_t> rgb(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 3);
    for (int y = 0; y < h; ++y) {
        const int row = raw_h < 0 ? y : h - 1 - y;
        for (int x = 0; x < w; ++x) {
            const std::size_t at = off + static_cast<std::size_t>(row) * stride + static_cast<std::size_t>(x) * 3;
            for (int k = 0; k < 3; ++k) {
                rgb[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 3 +
                    static_cast<std::size_t>(k)] = static_cast<std::uint8_t>(out[at + 2 - static_cast<std::size_t>(k)]);
            }
        }
    }
    return rgb;
}

std::vector<std::uint8_t> ReadPpm(const std::filesystem::path& p, int& w, int& h) {
    std::ifstream in(p, std::ios::binary);
    std::string magic;
    int maxv = 0;
    in >> magic >> w >> h >> maxv;
    in.get();
    std::vector<std::uint8_t> rgb(static_cast<std::size_t>(w) * static_cast<std::size_t>(h) * 3);
    in.read(reinterpret_cast<char*>(rgb.data()), static_cast<std::streamsize>(rgb.size()));
    return rgb;
}

// PSNR over the pixels where the reference is smooth (every 3x3 neighbour
// within 40 levels per channel): shape edges, where renderers legitimately
// disagree by a pixel, are left out.
double InteriorPsnr(const std::vector<std::uint8_t>& got, const std::vector<std::uint8_t>& exp, int w, int h,
                    std::size_t* counted) {
    double mse = 0;
    std::size_t n = 0;
    auto at = [&](int x, int y, int k) {
        return exp[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 3 +
                   static_cast<std::size_t>(k)];
    };
    for (int y = 1; y + 1 < h; ++y) {
        for (int x = 1; x + 1 < w; ++x) {
            bool smooth = true;
            for (int dy = -1; dy <= 1 && smooth; ++dy) {
                for (int dx = -1; dx <= 1 && smooth; ++dx) {
                    for (int k = 0; k < 3; ++k) {
                        if (std::abs(at(x + dx, y + dy, k) - at(x, y, k)) > 40) smooth = false;
                    }
                }
            }
            if (!smooth) continue;
            for (int k = 0; k < 3; ++k) {
                const std::size_t i =
                    (static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x)) * 3 +
                    static_cast<std::size_t>(k);
                const double d = static_cast<double>(got[i]) - exp[i];
                mse += d * d;
            }
            ++n;
        }
    }
    *counted = n;
    if (n == 0) return 0;
    mse /= static_cast<double>(n * 3);
    return mse == 0 ? std::numeric_limits<double>::infinity() : 10 * std::log10(255.0 * 255.0 / mse);
}

void Dump(const std::vector<std::uint8_t>& rgb, int w, int h, int page) {
    if (const char* dir = std::getenv("SHADING_DUMP")) {
        std::ofstream o(std::string(dir) + "/ours" + std::to_string(page) + ".ppm", std::ios::binary);
        o << "P6\n" << w << " " << h << "\n255\n";
        o.write(reinterpret_cast<const char*>(rgb.data()), static_cast<std::streamsize>(rgb.size()));
    }
}

struct Case {
    int page;
    const char* what;
    double min_psnr;
};

class ShadingRender : public ::testing::TestWithParam<Case> {};

TEST_P(ShadingRender, MatchesPoppler) {
    const Case& c = GetParam();
    Aspose::Pdf::Document doc((Dir() / "shadings.pdf").string());
    int w = 0, h = 0, ew = 0, eh = 0;
    const auto got = Render(doc, c.page, w, h);
    const auto exp = ReadPpm(Dir() / ("page" + std::to_string(c.page) + ".ppm"), ew, eh);
    ASSERT_EQ(w, ew);
    ASSERT_EQ(h, eh);
    Dump(got, w, h, c.page);
    std::size_t counted = 0;
    const double psnr = InteriorPsnr(got, exp, w, h, &counted);
    EXPECT_GT(counted, static_cast<std::size_t>(w * h / 2)) << c.what;
    EXPECT_GE(psnr, c.min_psnr) << c.what;
}

INSTANTIATE_TEST_SUITE_P(
    Pages, ShadingRender,
    // Measured: 49, 47, 35.5, 37.6, 47.5, 48.8, 47.6, 46.5 dB.
    ::testing::Values(Case{1, "function-based (sampled), circle clip", 44}, Case{2, "function-based (calculator)", 44},
                      Case{3, "axial pattern with Background", 33}, Case{4, "radial", 35},
                      Case{5, "free-form mesh", 44}, Case{6, "lattice mesh", 44}, Case{7, "Coons patches", 44},
                      Case{8, "tensor patch", 44}),
    [](const ::testing::TestParamInfo<Case>& info) { return "page" + std::to_string(info.param.page); });

// Page 9: sc/scn through Separation, Indexed and Lab against poppler, and
// DeviceN against the same CMYK drawn with `k` (page 10).
TEST(ShadingRender, ColourSpacesForScn) {
    Aspose::Pdf::Document doc((Dir() / "shadings.pdf").string());
    int w = 0, h = 0, ew = 0, eh = 0;
    const auto got = Render(doc, 9, w, h);
    const auto exp = ReadPpm(Dir() / "page9.ppm", ew, eh);
    ASSERT_EQ(w, ew);
    auto px = [&](const std::vector<std::uint8_t>& img, int x, int y, int k) {
        return static_cast<int>(img[(static_cast<std::size_t>(y) * static_cast<std::size_t>(w) +
                                     static_cast<std::size_t>(x)) * 3 + static_cast<std::size_t>(k)]);
    };
    // Square centres in image rows (top-down): DeviceN (25,25), Separation
    // (75,25), Indexed (25,75), Lab (75,75).
    for (const auto& [x, y, what] : {std::tuple{75, 25, "Separation"}, std::tuple{25, 75, "Indexed"},
                                     std::tuple{75, 75, "Lab"}}) {
        for (int k = 0; k < 3; ++k) EXPECT_NEAR(px(got, x, y, k), px(exp, x, y, k), 6) << what << " channel " << k;
    }
    int w10 = 0, h10 = 0;
    const auto cmyk = Render(doc, 10, w10, h10);
    for (int k = 0; k < 3; ++k) EXPECT_NEAR(px(got, 25, 25, k), px(cmyk, 25, 25, k), 1) << "DeviceN channel " << k;
    EXPECT_LT(px(got, 25, 25, 0), 128) << "DeviceN cyan should suppress red";
}

}  // namespace

// DCTDecode: extended sequential (SOF1, 8- and 12-bit), lossless (SOF3)
// with every predictor, a point transform and restart intervals, a
// progressive JPEG whose size is not a multiple of the MCU, and RGB JPEGs
// without colour transform.
//
// Fixtures come from tests/fixtures/dctdecode/generate_fixtures_ext.py.
// The lossless files must reproduce their source exactly; the rest are
// gated by PSNR against the source (12-bit) or libjpeg's decode.

#include "dctdecode.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

namespace {

std::vector<std::byte> ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<char> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::byte> out(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) out[i] = static_cast<std::byte>(raw[i]);
    return out;
}

double RgbPsnr(const std::vector<std::byte>& got, const std::vector<std::byte>& exp) {
    double mse = 0.0;
    std::size_t n = 0;
    for (std::size_t i = 0; i < got.size() && i < exp.size(); ++i) {
        if (i % 4 == 3) continue;
        const double d = std::to_integer<int>(got[i]) - std::to_integer<int>(exp[i]);
        mse += d * d;
        ++n;
    }
    if (n == 0 || mse == 0.0) return std::numeric_limits<double>::infinity();
    return 10.0 * std::log10(255.0 * 255.0 / (mse / static_cast<double>(n)));
}

struct Case {
    const char* name;
    double min_psnr;  // infinity = exact
};

class DctExt : public ::testing::TestWithParam<Case> {};

TEST_P(DctExt, Decodes) {
    const Case& c = GetParam();
    const auto dir = std::filesystem::path(__FILE__).parent_path() / "fixtures" / "dctdecode";
    const auto img = foundation::dctdecode::Decode(ReadFile(dir / (std::string(c.name) + ".jpg")));
    const auto expected = ReadFile(dir / (std::string(c.name) + ".pixels"));
    EXPECT_EQ(img.width, 37u);
    EXPECT_EQ(img.height, 29u);
    ASSERT_EQ(img.pixels.size(), expected.size());
    if (std::isinf(c.min_psnr)) {
        EXPECT_TRUE(img.pixels == expected);
    } else {
        EXPECT_GE(RgbPsnr(img.pixels, expected), c.min_psnr);
    }
}

constexpr double kExact = std::numeric_limits<double>::infinity();

INSTANTIATE_TEST_SUITE_P(
    Fixtures, DctExt,
    ::testing::Values(Case{"ext_sof1_12bit_gray", 40.0}, Case{"ext_sof1_12bit_ycc420", 35.0},
                      Case{"ext_sof1_8bit", 40.0}, Case{"ext_sof3_psv1", kExact}, Case{"ext_sof3_psv2", kExact},
                      Case{"ext_sof3_psv3", kExact}, Case{"ext_sof3_psv4", kExact}, Case{"ext_sof3_psv5", kExact},
                      Case{"ext_sof3_psv6", kExact}, Case{"ext_sof3_psv7", kExact},
                      Case{"ext_sof3_16bit_pt3", kExact}, Case{"ext_sof3_rgb_restart", kExact},
                      Case{"ext_progressive_odd", 40.0}, Case{"ext_rgb_adobe", 40.0}),
    [](const ::testing::TestParamInfo<Case>& info) { return std::string(info.param.name); });

}  // namespace

// JPX decoder: the extended ISO/IEC 15444-1 feature set — progression
// orders and progression order changes, precincts, sub-sampling, image and
// tile offsets, code-block style switches, SOP/EPH, packed packet headers,
// tile-parts, tile-part and per-component overrides, region of interest,
// palettes, channel definitions and truncated codestreams.
//
// Fixtures and sidecars come from tests/fixtures/jpx/generate_fixtures_ext.py
// (OpenJPEG 2.5 as encoder and oracle). Lossless fixtures must match the
// oracle byte for byte; lossy (9/7) ones are gated by PSNR.

#include "jpx.hpp"

#include <gtest/gtest.h>

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

namespace {

std::filesystem::path FixtureDir() {
    return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "jpx";
}

std::vector<std::byte> ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("cannot open fixture: " + path.string());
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
        const double d = static_cast<double>(std::to_integer<int>(got[i])) - std::to_integer<int>(exp[i]);
        mse += d * d;
        ++n;
    }
    if (n == 0 || mse == 0.0) return std::numeric_limits<double>::infinity();
    return 10.0 * std::log10(255.0 * 255.0 / (mse / static_cast<double>(n)));
}

struct Case {
    const char* name;
    const char* ext;
    double min_psnr;  // infinity = byte-exact
};

class JpxExt : public ::testing::TestWithParam<Case> {};

TEST_P(JpxExt, MatchesOpenJpegOracle) {
    const Case& c = GetParam();
    const auto img = foundation::jpx::Decode(ReadFile(FixtureDir() / (std::string(c.name) + "." + c.ext)));
    const auto expected = ReadFile(FixtureDir() / (std::string(c.name) + ".pixels"));
    EXPECT_EQ(img.width, 61u);
    EXPECT_EQ(img.height, 47u);
    ASSERT_EQ(img.pixels.size(), expected.size());
    if (std::isinf(c.min_psnr)) {
        std::size_t mismatches = 0;
        for (std::size_t i = 0; i < expected.size(); ++i) mismatches += img.pixels[i] != expected[i];
        EXPECT_EQ(mismatches, 0u);
    } else {
        EXPECT_GE(RgbPsnr(img.pixels, expected), c.min_psnr);
    }
}

constexpr double kExact = std::numeric_limits<double>::infinity();

INSTANTIATE_TEST_SUITE_P(
    Fixtures, JpxExt,
    ::testing::Values(
        Case{"ext_prog_rpcl", "j2k", kExact},        // RPCL, precincts, 3 layers
        Case{"ext_prog_pcrl", "j2k", kExact},        // PCRL
        Case{"ext_prog_cprl", "j2k", kExact},        // CPRL
        Case{"ext_poc", "j2k", kExact},              // POC: RLCP then CPRL volumes
        Case{"ext_sycc420", "jp2", kExact},          // 4:2:0 chroma, sYCC
        Case{"ext_sub422_cprl", "j2k", kExact},      // 4:2:2 with CPRL and precincts
        Case{"ext_offsets_53", "j2k", kExact},       // image and tile-grid offsets
        Case{"ext_offsets_97", "j2k", 60.0},
        Case{"ext_cblk_bypass_53", "j2k", kExact},   // code-block style switches
        Case{"ext_cblk_reset_53", "j2k", kExact},
        Case{"ext_cblk_termall_53", "j2k", kExact},
        Case{"ext_cblk_vsc_53", "j2k", kExact},
        Case{"ext_cblk_pterm_53", "j2k", kExact},
        Case{"ext_cblk_segsym_53", "j2k", kExact},
        Case{"ext_cblk_all_53", "j2k", kExact},
        Case{"ext_cblk_all_97", "j2k", 60.0},
        Case{"ext_sop_eph", "j2k", kExact},          // SOP/EPH markers, tiles
        Case{"ext_ppt", "j2k", kExact},              // packed headers in tile-parts
        Case{"ext_ppm", "j2k", kExact},              // packed headers in the main header
        Case{"ext_tileparts", "j2k", kExact},        // tile-parts by resolution
        Case{"ext_tile_overrides", "j2k", kExact},   // COD/QCD in tile-part headers
        Case{"ext_comp_overrides", "j2k", 60.0},     // COC/QCC per component
        Case{"ext_roi_97", "j2k", 60.0},             // region of interest (Maxshift)
        Case{"ext_roi_53", "j2k", kExact},
        Case{"ext_gray12", "j2k", kExact},           // 12-bit samples
        Case{"ext_palette", "jp2", kExact},          // pclr + cmap
        Case{"ext_rgba_cdef", "jp2", kExact}),       // cdef: opacity, reversed colour order
    [](const ::testing::TestParamInfo<Case>& info) { return std::string(info.param.name); });

TEST(JpxExtAlpha, OpacityChannelFromCdef) {
    const auto img = foundation::jpx::Decode(ReadFile(FixtureDir() / "ext_rgba_cdef.jp2"));
    const auto expected = ReadFile(FixtureDir() / "ext_rgba_cdef.alpha");
    ASSERT_EQ(img.alpha.size(), expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i) {
        ASSERT_EQ(img.alpha[i], std::to_integer<std::uint8_t>(expected[i])) << "pixel " << i;
    }
    // Colour pixels stay opaque; the opacity is reported separately.
    for (std::size_t i = 3; i < img.pixels.size(); i += 4) ASSERT_EQ(img.pixels[i], std::byte{0xFF});
}

TEST(JpxExtAlpha, NoOpacityChannelWithoutCdef) {
    const auto img = foundation::jpx::Decode(ReadFile(FixtureDir() / "ext_sycc420.jp2"));
    EXPECT_TRUE(img.alpha.empty());
}

TEST(JpxExtTruncated, DecodesWhatIsThere) {
    // Cut inside the last of three quality layers: the image still decodes,
    // close to the full-quality oracle.
    const auto img = foundation::jpx::Decode(ReadFile(FixtureDir() / "ext_truncated.j2k"));
    const auto expected = ReadFile(FixtureDir() / "ext_truncated.pixels");
    ASSERT_EQ(img.pixels.size(), expected.size());
    EXPECT_GE(RgbPsnr(img.pixels, expected), 22.0);  // measured ~26 dB
}

}  // namespace

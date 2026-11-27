// JBIG2 decoder: the extended ITU-T T.88 feature set — every generic
// template with TPGDON and AT pixels, combination operators, MMR, striped
// pages of unknown height, multi-page streams, intermediate and
// standalone refinement regions, arithmetic and Huffman symbol
// dictionaries and text regions (refinement, aggregation, custom tables,
// globals), pattern dictionaries and halftone regions.
//
// Fixtures come from tests/fixtures/jbig2/generate_fixtures_ext.py; the
// expected pages are jbig2dec's output (PBM), and must match bit for bit.
// Two fixtures use the encoder's intended rendering as the expected page,
// because jbig2dec 0.20 cannot serve as the oracle there: ext_refinement
// (it has no intermediate generic regions and takes a different page
// reference for refinement regions than T.88 §7.4.7.4) and
// ext_huffman_refine (it renders Huffman-coded per-instance refinement
// differently, while its arithmetic text-region refinement matches).

#include "jbig2.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path FixtureDir() {
    return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "jbig2";
}

std::vector<std::byte> ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    std::vector<char> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::byte> out(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) out[i] = static_cast<std::byte>(raw[i]);
    return out;
}

struct Pbm {
    std::uint32_t width = 0, height = 0;
    std::vector<std::byte> bits;
};

// Binary PBM (P4): 1 = black, rows padded to whole bytes.
Pbm ReadPbm(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::string magic;
    in >> magic;
    Pbm p;
    in >> p.width >> p.height;
    in.get();  // the single whitespace after the header
    const std::size_t n = static_cast<std::size_t>((p.width + 7) / 8) * p.height;
    p.bits.resize(n);
    in.read(reinterpret_cast<char*>(p.bits.data()), static_cast<std::streamsize>(n));
    EXPECT_EQ(magic, "P4");
    return p;
}

class Jbig2Ext : public ::testing::TestWithParam<const char*> {};

TEST_P(Jbig2Ext, MatchesExpectedPage) {
    const std::string name = GetParam();
    const auto page = ReadFile(FixtureDir() / (name + ".jb2"));
    const auto globals = ReadFile(FixtureDir() / (name + ".glob"));
    ASSERT_FALSE(page.empty());
    const Pbm expected = ReadPbm(FixtureDir() / (name + ".pbm"));

    const auto img = foundation::jbig2::Decode(page, globals);
    ASSERT_EQ(img.width, expected.width);
    ASSERT_EQ(img.height, expected.height);
    ASSERT_EQ(img.pixels.size(), expected.bits.size());
    // Compare pixels only (the padding bits of each row are unspecified).
    std::size_t mismatches = 0;
    const std::size_t stride = (img.width + 7) / 8;
    for (std::uint32_t y = 0; y < img.height; ++y) {
        for (std::uint32_t x = 0; x < img.width; ++x) {
            const std::size_t i = y * stride + x / 8;
            const int mask = 0x80 >> (x % 8);
            mismatches += ((std::to_integer<int>(img.pixels[i]) & mask) != 0) !=
                          ((std::to_integer<int>(expected.bits[i]) & mask) != 0);
        }
    }
    EXPECT_EQ(mismatches, 0u);
}

INSTANTIATE_TEST_SUITE_P(Fixtures, Jbig2Ext,
                         ::testing::Values("ext_generic_t0", "ext_generic_t1", "ext_generic_t2", "ext_generic_t3",
                                           "ext_generic_combops", "ext_generic_mmr",
                                           "ext_striped_unknown_height", "ext_two_pages", "ext_refinement",
                                           "ext_text_arith", "ext_symdict_refagg", "ext_huffman", "ext_huffman_refine",
                                           "ext_halftone", "ext_halftone_mmr"),
                         [](const ::testing::TestParamInfo<const char*>& info) { return std::string(info.param); });

}  // namespace

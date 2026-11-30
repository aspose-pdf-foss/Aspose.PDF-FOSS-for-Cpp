// CCITTFaxDecode: Group 3 two-dimensional coding (K > 0) and uncompressed
// mode in two-dimensional (Group 4) and one-dimensional (Group 3) rows.
//
// Fixtures come from tests/fixtures/ccitt/generate_fixtures_ext.py:
// ext_g3_2d is libtiff's output (also checked against Ghostscript); the
// uncompressed-mode streams are assembled from the T.4/T.6 code tables,
// since no available decoder implements that mode.

#include "ccitt.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path Dir() { return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "ccitt"; }

std::vector<std::byte> ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<char> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::byte> out(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) out[i] = static_cast<std::byte>(raw[i]);
    return out;
}

// P4 PBM body (1 = black), as the decoder's BlackIs1=false output.
std::vector<std::byte> ReadPbmBits(const std::filesystem::path& path, std::uint32_t& w, std::uint32_t& h) {
    std::ifstream in(path, std::ios::binary);
    std::string magic;
    in >> magic >> w >> h;
    in.get();
    std::vector<std::byte> bits(static_cast<std::size_t>((w + 7) / 8) * h);
    in.read(reinterpret_cast<char*>(bits.data()), static_cast<std::streamsize>(bits.size()));
    return bits;
}

void ExpectFixture(const char* name, std::int8_t k, bool end_of_line, std::uint32_t rows) {
    std::uint32_t w = 0, h = 0;
    const auto expected = ReadPbmBits(Dir() / (std::string(name) + ".pbm"), w, h);
    foundation::ccitt::Params p;
    p.K = k;
    p.Columns = w;
    p.Rows = rows;
    p.EndOfLine = end_of_line;
    const auto img = foundation::ccitt::Decode(ReadFile(Dir() / (std::string(name) + ".fax")), p);
    ASSERT_EQ(img.width, w);
    ASSERT_EQ(img.height, h);
    EXPECT_TRUE(img.bits == expected) << name;
}

TEST(CcittExt, Group3TwoDimensional) { ExpectFixture("ext_g3_2d", 4, true, 21); }

TEST(CcittExt, Group3TwoDimensionalStopsAtRtc) {
    // Rows unknown: decoding ends at the return-to-control EOLs.
    ExpectFixture("ext_g3_2d", 4, true, 0);
}

TEST(CcittExt, Group3TwoDimensionalWithoutEndOfLineFlag) {
    // EOLs are present although /EndOfLine is false; they are accepted.
    ExpectFixture("ext_g3_2d", 4, false, 21);
}

TEST(CcittExt, Group4UncompressedMode) { ExpectFixture("ext_g4_uncompressed", -1, false, 21); }

TEST(CcittExt, Group3OneDimensionalUncompressedMode) { ExpectFixture("ext_g3_1d_uncompressed", 0, false, 21); }

}  // namespace

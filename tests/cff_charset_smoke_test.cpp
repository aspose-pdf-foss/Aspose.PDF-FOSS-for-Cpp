// CFF: fonts whose Top DICT selects a predefined charset — ISOAdobe (0),
// Expert (1) and ExpertSubset (2), Adobe TN 5176 Appendix C. Fixtures come
// from tests/fixtures/cff/generate_predefined_charsets.py (fontTools).

#include "cff.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

std::vector<std::byte> ReadFile(const std::string& name) {
    const auto path = std::filesystem::path(__FILE__).parent_path() / "fixtures" / "cff" / name;
    std::ifstream in(path, std::ios::binary);
    std::vector<char> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::byte> out(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) out[i] = static_cast<std::byte>(raw[i]);
    return out;
}

std::vector<std::string> GlyphNames(const std::string& file) {
    const auto font = foundation::cff::Parse(ReadFile(file));
    std::vector<std::string> names;
    for (const auto& g : font.glyphs) names.push_back(g.name);
    return names;
}

TEST(CffPredefinedCharset, IsoAdobe) {
    EXPECT_EQ(GlyphNames("predefined_isoadobe.cff"),
              (std::vector<std::string>{".notdef", "space", "exclam", "quotedbl", "numbersign"}));
}

TEST(CffPredefinedCharset, Expert) {
    EXPECT_EQ(GlyphNames("predefined_expert.cff"),
              (std::vector<std::string>{".notdef", "space", "exclamsmall", "Hungarumlautsmall", "dollaroldstyle"}));
}

TEST(CffPredefinedCharset, ExpertSubset) {
    EXPECT_EQ(GlyphNames("predefined_expertsubset.cff"),
              (std::vector<std::string>{".notdef", "space", "dollaroldstyle", "dollarsuperior",
                                        "parenleftsuperior"}));
}

TEST(CffPredefinedCharset, GlyphOutlinesDecode) {
    const auto font = foundation::cff::Parse(ReadFile("predefined_expert.cff"));
    ASSERT_EQ(font.glyphs.size(), 5u);
    EXPECT_FALSE(font.glyphs[3].path.empty());
}

}  // namespace

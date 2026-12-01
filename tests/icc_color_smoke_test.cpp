// CIE-based colour (§8.6.5): ICC profiles (matrix/TRC, curv/para, lut8,
// lut16, lutAtoB with an XYZ or Lab PCS), CalRGB and CalGray, checked
// against Little CMS 2. tests/fixtures/icc/generate_fixtures.py writes the
// profiles, cases.txt (lcms sRGB output per input) and a rendered page
// (icc_render.pdf + render_expected.txt).

#include "icc.hpp"
#include "page_renderer.hpp"

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path Dir() { return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "icc"; }

std::vector<std::byte> ReadFile(const std::filesystem::path& p) {
    std::ifstream f(p, std::ios::binary);
    std::vector<char> raw((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    std::vector<std::byte> out(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) out[i] = static_cast<std::byte>(raw[i]);
    return out;
}

double Clamp01(double v) { return std::clamp(v, 0.0, 1.0); }

struct Case {
    std::string kind, name;
    std::vector<double> params;
    std::vector<double> in;  // 8-bit
    double rgb[3];
};

std::vector<Case> LoadCases() {
    std::ifstream f(Dir() / "cases.txt");
    std::vector<Case> out;
    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        const auto arrow = line.find("->");
        std::istringstream head(line.substr(0, arrow)), tail(line.substr(arrow + 2));
        Case c;
        head >> c.kind;
        std::string tok;
        bool after_bar = false;
        if (c.kind == "icc") {
            head >> c.name;
            after_bar = true;
        }
        while (head >> tok) {
            if (tok == "|") {
                after_bar = true;
                continue;
            }
            (after_bar ? c.in : c.params).push_back(std::stod(tok));
        }
        tail >> c.rgb[0] >> c.rgb[1] >> c.rgb[2];
        out.push_back(std::move(c));
    }
    return out;
}

// Largest per-channel difference over the cases, in 8-bit steps.
constexpr double kTolerance = 1.0 / 255.0;

TEST(IccColor, ProfilesMatchLittleCms) {
    const auto cases = LoadCases();
    ASSERT_GT(cases.size(), 300u);
    std::map<std::string, std::shared_ptr<const foundation::icc::Profile>> profiles;
    std::map<std::string, int> seen;
    for (const auto& c : cases) {
        if (c.kind != "icc") continue;
        auto& p = profiles[c.name];
        if (!p) {
            const auto bytes = ReadFile(Dir() / (c.name + ".icc"));
            p = foundation::icc::Profile::Parse(bytes);
            ASSERT_NE(p, nullptr) << c.name;
            ASSERT_EQ(static_cast<std::size_t>(p->Components()), c.in.size()) << c.name;
        }
        std::vector<double> in;
        for (double v : c.in) in.push_back(v / 255.0);
        const auto rgb = p->ToSrgb(in);
        const double got[3] = {rgb.r, rgb.g, rgb.b};
        for (int k = 0; k < 3; ++k) {
            EXPECT_NEAR(got[k], Clamp01(c.rgb[k]), kTolerance)
                << c.name << " input " << c.in[0] << (c.in.size() > 1 ? "," + std::to_string(c.in[1]) : "")
                << " channel " << k;
        }
        ++seen[c.name];
    }
    EXPECT_EQ(seen.size(), 7u);
}

TEST(IccColor, CalRgbAndCalGrayMatchLittleCms) {
    int n_rgb = 0, n_gray = 0;
    for (const auto& c : LoadCases()) {
        double got[3];
        if (c.kind == "calrgb") {
            ASSERT_EQ(c.params.size(), 15u);
            foundation::icc::CalRgb cal;
            cal.white = {c.params[0], c.params[1], c.params[2]};
            cal.gamma = {c.params[3], c.params[4], c.params[5]};
            for (std::size_t i = 0; i < 9; ++i) cal.matrix[i] = c.params[6 + i];
            const double in[3] = {c.in[0] / 255.0, c.in[1] / 255.0, c.in[2] / 255.0};
            const auto rgb = cal.ToSrgb(in);
            got[0] = rgb.r, got[1] = rgb.g, got[2] = rgb.b;
            ++n_rgb;
        } else if (c.kind == "calgray") {
            ASSERT_EQ(c.params.size(), 4u);
            foundation::icc::CalGray cal;
            cal.white = {c.params[0], c.params[1], c.params[2]};
            cal.gamma = c.params[3];
            const auto rgb = cal.ToSrgb(c.in[0] / 255.0);
            got[0] = rgb.r, got[1] = rgb.g, got[2] = rgb.b;
            ++n_gray;
        } else {
            continue;
        }
        for (int k = 0; k < 3; ++k) {
            EXPECT_NEAR(got[k], Clamp01(c.rgb[k]), kTolerance) << c.kind << " channel " << k;
        }
    }
    EXPECT_GT(n_rgb, 100);
    EXPECT_GT(n_gray, 50);
}

TEST(IccColor, RejectsMalformedProfiles) {
    auto bytes = ReadFile(Dir() / "cmyk_lut16_v2.icc");
    ASSERT_FALSE(bytes.empty());
    // Truncated inside the CLUT.
    std::vector<std::byte> cut(bytes.begin(), bytes.begin() + static_cast<std::ptrdiff_t>(bytes.size() / 2));
    EXPECT_EQ(foundation::icc::Profile::Parse(cut), nullptr);
    // No 'acsp' signature.
    auto bad = bytes;
    bad[36] = std::byte{'x'};
    EXPECT_EQ(foundation::icc::Profile::Parse(bad), nullptr);
    // Too short for a header.
    EXPECT_EQ(foundation::icc::Profile::Parse(std::span<const std::byte>(bytes.data(), 100)), nullptr);
}

TEST(IccColor, RenderedFillsAndImagesUseTheProfiles) {
    const auto pdf = ReadFile(Dir() / "icc_render.pdf");
    ASSERT_FALSE(pdf.empty());
    const auto page = foundation::page_renderer::Render(pdf, 0, 72.0);
    ASSERT_EQ(page.width, 210u);
    ASSERT_EQ(page.height, 150u);
    std::ifstream f(Dir() / "render_expected.txt");
    std::string line;
    int checked = 0;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream in(line);
        int x = 0, y = 0, exp[3] = {};
        in >> x >> y >> exp[0] >> exp[1] >> exp[2];
        const std::string what = line.substr(line.find('#'));
        const std::size_t o = (static_cast<std::size_t>(y) * page.width + static_cast<std::size_t>(x)) * 4;
        for (int k = 0; k < 3; ++k) {
            EXPECT_NEAR(static_cast<int>(page.pixels[o + static_cast<std::size_t>(k)]), exp[k], 2)
                << what << " channel " << k;
        }
        ++checked;
    }
    EXPECT_EQ(checked, 12);
}

}  // namespace

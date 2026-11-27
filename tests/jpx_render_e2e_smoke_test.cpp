// =============================================================================
// jpx_render_e2e_smoke_test вЂ” proves the page_renderer /JPXDecode dispatch path
// end-to-end: assemble a one-page PDF whose sole image XObject is the
// rgb_5x3_32.j2k JPEG 2000 fixture, render the page to an (uncompressed) BMP,
// and assert the four quadrants decode to their distinct fixture colours. This
// exercises foundation::jpx::Decode through the real image-XObject pipeline,
// not just the unit decoder.
// =============================================================================

#include <aspose/pdf/bmp_device.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/resolution.hpp>

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::filesystem::path JpxFixtureRoot() {
    if (const char* env = std::getenv("SMOKE_FIXTURE_DIR"); env != nullptr) {
        return std::filesystem::path(env);
    }
    return std::filesystem::path(__FILE__).parent_path() / "fixtures" / "jpx";
}

std::string ReadBinary(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error("cannot open fixture: " + path.string());
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

// Minimal hand-assembled PDF wrapping `j2k` as a 32x32 DeviceRGB /JPXDecode
// image XObject drawn across the whole MediaBox. Object byte offsets are
// recorded as the body is built so the xref table is exact (the parser reads
// the image stream by its /Length, so the binary codestream is embedded
// verbatim).
std::string BuildJpxImagePdf(const std::string& j2k) {
    std::string pdf = "%PDF-1.5\n";
    std::vector<std::size_t> off(6, 0);

    auto add_obj = [&](int n, const std::string& body) {
        off[static_cast<std::size_t>(n)] = pdf.size();
        pdf += std::to_string(n) + " 0 obj\n" + body + "\nendobj\n";
    };

    add_obj(1, "<< /Type /Catalog /Pages 2 0 R >>");
    add_obj(2, "<< /Type /Pages /Kids [3 0 R] /Count 1 >>");
    add_obj(3,
            "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 32 32] "
            "/Resources << /XObject << /Im0 4 0 R >> >> /Contents 5 0 R >>");

    off[4] = pdf.size();
    pdf += "4 0 obj\n<< /Type /XObject /Subtype /Image /Width 32 /Height 32 "
           "/ColorSpace /DeviceRGB /BitsPerComponent 8 /Filter /JPXDecode "
           "/Length " + std::to_string(j2k.size()) + " >>\nstream\n";
    pdf += j2k;
    pdf += "\nendstream\nendobj\n";

    const std::string content = "q 32 0 0 32 0 0 cm /Im0 Do Q\n";
    off[5] = pdf.size();
    pdf += "5 0 obj\n<< /Length " + std::to_string(content.size()) +
           " >>\nstream\n" + content + "endstream\nendobj\n";

    const std::size_t xref_off = pdf.size();
    pdf += "xref\n0 6\n0000000000 65535 f \n";
    for (int i = 1; i <= 5; ++i) {
        char buf[24];
        std::snprintf(buf, sizeof buf, "%010zu 00000 n \n", off[static_cast<std::size_t>(i)]);
        pdf += buf;
    }
    pdf += "trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n" +
           std::to_string(xref_off) + "\n%%EOF\n";
    return pdf;
}

std::uint32_t LE32(const std::string& s, std::size_t at) {
    std::uint32_t v = 0;
    std::memcpy(&v, s.data() + at, 4);
    return v;
}

enum class Quad { Red, Green, Blue, Yellow, Other };

Quad Classify(int r, int g, int b) {
    if (r > 120 && g < 120 && b < 120) return Quad::Red;
    if (g > 120 && r < 120 && b < 120) return Quad::Green;
    if (b > 120 && r < 120 && g < 120) return Quad::Blue;
    if (r > 120 && g > 120 && b < 120) return Quad::Yellow;
    return Quad::Other;
}

}  // namespace

TEST(JpxRenderE2E, Rgb53ImageRendersQuadrantColours) {
    const std::string j2k = ReadBinary(JpxFixtureRoot() / "rgb_5x3_32.j2k");

    const auto tmp = std::filesystem::temp_directory_path() / "jpx_render_e2e.pdf";
    {
        std::ofstream out(tmp, std::ios::binary);
        const std::string pdf = BuildJpxImagePdf(j2k);
        out.write(pdf.data(), static_cast<std::streamsize>(pdf.size()));
    }

    Aspose::Pdf::Document doc(tmp.string());
    auto page = doc.Pages()[1];

    Aspose::Pdf::Devices::BmpDevice bmp(Aspose::Pdf::Devices::Resolution(72));
    std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
    bmp.Process(page, sink);
    const std::string out = sink.str();

    std::filesystem::remove(tmp);

    ASSERT_GE(out.size(), 54u);
    ASSERT_EQ(out[0], 'B');
    ASSERT_EQ(out[1], 'M');
    const std::uint32_t pixel_off = LE32(out, 10);
    const std::int32_t width = static_cast<std::int32_t>(LE32(out, 18));
    const std::int32_t raw_h = static_cast<std::int32_t>(LE32(out, 22));
    std::uint16_t bpp = 0;
    std::memcpy(&bpp, out.data() + 28, 2);
    ASSERT_EQ(bpp, 24) << "expected a 24-bit BMP from BmpDevice";
    ASSERT_GT(width, 0);

    const bool top_down = raw_h < 0;
    const std::int32_t height = top_down ? -raw_h : raw_h;
    const std::size_t stride = (static_cast<std::size_t>(width) * 3 + 3) & ~std::size_t{3};

    // Sample a representative pixel near each quadrant centre, in image
    // (top-down) coordinates, mapping to the BMP row order.
    auto sample = [&](std::int32_t img_x, std::int32_t img_y) -> Quad {
        const std::int32_t file_row = top_down ? img_y : (height - 1 - img_y);
        const std::size_t at = pixel_off + static_cast<std::size_t>(file_row) * stride +
                               static_cast<std::size_t>(img_x) * 3;
        if (at + 3 > out.size()) return Quad::Other;
        const int b = static_cast<unsigned char>(out[at + 0]);
        const int g = static_cast<unsigned char>(out[at + 1]);
        const int r = static_cast<unsigned char>(out[at + 2]);
        return Classify(r, g, b);
    };

    const std::int32_t qx0 = width / 4, qx1 = 3 * width / 4;
    const std::int32_t qy0 = height / 4, qy1 = 3 * height / 4;
    const std::set<Quad> seen = {
        sample(qx0, qy0), sample(qx1, qy0), sample(qx0, qy1), sample(qx1, qy1)};

    // The four fixture quadrants are red / green / blue / yellow; all four
    // distinct colours must appear (orientation-agnostic), proving the JPX
    // codestream decoded and rendered through the /JPXDecode dispatch path
    // rather than producing a blank or single-colour page.
    EXPECT_EQ(seen.count(Quad::Other), 0u) << "a quadrant sampled an unexpected colour";
    EXPECT_EQ(seen.size(), 4u) << "expected four distinct quadrant colours";
    EXPECT_EQ(seen.count(Quad::Red), 1u);
    EXPECT_EQ(seen.count(Quad::Green), 1u);
    EXPECT_EQ(seen.count(Quad::Blue), 1u);
    EXPECT_EQ(seen.count(Quad::Yellow), 1u);
}

namespace {

// A one-image page whose MediaBox matches the image size, so at 72 dpi each
// image pixel is one device pixel. `extra` is appended to the image dict.
std::string BuildSizedJpxPdf(const std::string& jpx, int w, int h, const std::string& extra) {
    std::string pdf = "%PDF-1.5\n";
    std::vector<std::size_t> off(6, 0);
    auto add_obj = [&](int n, const std::string& body) {
        off[static_cast<std::size_t>(n)] = pdf.size();
        pdf += std::to_string(n) + " 0 obj\n" + body + "\nendobj\n";
    };
    const std::string ws = std::to_string(w), hs = std::to_string(h);
    add_obj(1, "<< /Type /Catalog /Pages 2 0 R >>");
    add_obj(2, "<< /Type /Pages /Kids [3 0 R] /Count 1 >>");
    add_obj(3, "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 " + ws + " " + hs +
                   "] /Resources << /XObject << /Im0 4 0 R >> >> /Contents 5 0 R >>");
    off[4] = pdf.size();
    pdf += "4 0 obj\n<< /Type /XObject /Subtype /Image /Width " + ws + " /Height " + hs +
           " /Filter /JPXDecode " + extra + " /Length " + std::to_string(jpx.size()) +
           " >>\nstream\n" + jpx + "\nendstream\nendobj\n";
    const std::string content = "q " + ws + " 0 0 " + hs + " 0 0 cm /Im0 Do Q\n";
    off[5] = pdf.size();
    pdf += "5 0 obj\n<< /Length " + std::to_string(content.size()) + " >>\nstream\n" + content +
           "endstream\nendobj\n";
    const std::size_t xref_off = pdf.size();
    pdf += "xref\n0 6\n0000000000 65535 f \n";
    for (int i = 1; i <= 5; ++i) {
        char buf[24];
        std::snprintf(buf, sizeof buf, "%010zu 00000 n \n", off[static_cast<std::size_t>(i)]);
        pdf += buf;
    }
    pdf += "trailer\n<< /Size 6 /Root 1 0 R >>\nstartxref\n" + std::to_string(xref_off) + "\n%%EOF\n";
    return pdf;
}

// Render page 1 of `pdf` at 72 dpi; returns the top-down RGB pixel at (x, y).
struct Rendered {
    std::string bmp;
    std::uint32_t pixel_off = 0;
    std::int32_t width = 0, height = 0;
    bool top_down = false;
    std::size_t stride = 0;
    std::array<int, 3> Rgb(int x, int y) const {
        const std::int32_t row = top_down ? y : (height - 1 - y);
        const std::size_t at = pixel_off + static_cast<std::size_t>(row) * stride + static_cast<std::size_t>(x) * 3;
        return {static_cast<unsigned char>(bmp[at + 2]), static_cast<unsigned char>(bmp[at + 1]),
                static_cast<unsigned char>(bmp[at + 0])};
    }
};

Rendered RenderPdf(const std::string& pdf, const char* name) {
    const auto tmp = std::filesystem::temp_directory_path() / name;
    {
        std::ofstream out(tmp, std::ios::binary);
        out.write(pdf.data(), static_cast<std::streamsize>(pdf.size()));
    }
    Rendered r;
    {
        Aspose::Pdf::Document doc(tmp.string());
        Aspose::Pdf::Devices::BmpDevice bmp(Aspose::Pdf::Devices::Resolution(72));
        std::stringstream sink(std::ios::binary | std::ios::out | std::ios::in);
        bmp.Process(doc.Pages()[1], sink);
        r.bmp = sink.str();
    }
    std::filesystem::remove(tmp);
    r.pixel_off = LE32(r.bmp, 10);
    r.width = static_cast<std::int32_t>(LE32(r.bmp, 18));
    const std::int32_t raw_h = static_cast<std::int32_t>(LE32(r.bmp, 22));
    r.top_down = raw_h < 0;
    r.height = r.top_down ? -raw_h : raw_h;
    r.stride = (static_cast<std::size_t>(r.width) * 3 + 3) & ~std::size_t{3};
    return r;
}

}  // namespace

TEST(JpxRenderE2E, SMaskInDataUsesTheJpxOpacityChannel) {
    // ext_rgba_cdef.jp2 carries an opacity channel (cdef). With /SMaskInData 1
    // it is the soft mask, so nearly transparent pixels show the white page;
    // without it the image is opaque (PDF 32000-1 В§8.9.5.3, Table 89).
    const std::string jp2 = ReadBinary(JpxFixtureRoot() / "ext_rgba_cdef.jp2");
    const std::string alpha = ReadBinary(JpxFixtureRoot() / "ext_rgba_cdef.alpha");
    const std::string pixels = ReadBinary(JpxFixtureRoot() / "ext_rgba_cdef.pixels");
    constexpr int W = 61, H = 47;

    const Rendered masked = RenderPdf(BuildSizedJpxPdf(jp2, W, H, "/SMaskInData 1"), "jpx_smask_in.pdf");
    const Rendered opaque = RenderPdf(BuildSizedJpxPdf(jp2, W, H, ""), "jpx_smask_none.pdf");
    ASSERT_EQ(masked.width, W);
    ASSERT_EQ(masked.height, H);

    // Compare where the blend over white differs clearly from the colour.
    int checked = 0;
    for (int y = 2; y < H - 2; ++y) {
        for (int x = 2; x < W - 2; ++x) {
            const std::size_t i = static_cast<std::size_t>(y) * W + static_cast<std::size_t>(x);
            const int a = static_cast<unsigned char>(alpha[i]);
            int c[3], blend[3];
            int diff = 0;
            for (int k = 0; k < 3; ++k) {
                c[k] = static_cast<unsigned char>(pixels[i * 4 + static_cast<std::size_t>(k)]);
                blend[k] = (a * c[k] + (255 - a) * 255 + 127) / 255;
                diff = std::max(diff, std::abs(blend[k] - c[k]));
            }
            if (diff < 60) continue;
            ++checked;
            const auto m = masked.Rgb(x, y);
            const auto o = opaque.Rgb(x, y);
            for (int k = 0; k < 3; ++k) {
                EXPECT_NEAR(m[static_cast<std::size_t>(k)], blend[k], 2) << "masked " << x << "," << y;
                EXPECT_NEAR(o[static_cast<std::size_t>(k)], c[k], 2) << "opaque " << x << "," << y;
            }
        }
    }
    EXPECT_GT(checked, 0) << "fixture has no pixel where the opacity shows";
}

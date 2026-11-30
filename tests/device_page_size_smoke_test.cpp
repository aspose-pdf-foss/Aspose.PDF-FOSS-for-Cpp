// Devices and PdfConverter honour an output size: (width, height) or a
// PageSize, in pixels, stretches the page to exactly that raster.

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <sstream>
#include <string>

#include <aspose/pdf/bitmap_info.hpp>
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_converter.hpp>
#include <aspose/pdf/page.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/page_size.hpp>
#include <aspose/pdf/png_device.hpp>
#include <aspose/pdf/resolution.hpp>
#include <aspose/pdf/tiff_device.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;

namespace {

// A 200 x 100 pt page: left half red, right half blue.
std::string WritePage() {
    const std::string path = flatten_test::TmpPath("device_page_size");
    const std::string content = "1 0 0 rg 0 0 100 100 re f 0 0 1 rg 100 0 100 100 re f";
    flatten_test::WritePdf(path,
                           {"<< /Type /Catalog /Pages 2 0 R >>", "<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
                            "<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 100] /Contents 4 0 R >>",
                            "<< /Length " + std::to_string(content.size()) + " >>"},
                           {{4, content}});
    return path;
}

std::pair<std::uint32_t, std::uint32_t> PngSize(const std::string& png) {
    auto be32 = [&](std::size_t at) {
        return (static_cast<std::uint32_t>(static_cast<unsigned char>(png[at])) << 24) |
               (static_cast<std::uint32_t>(static_cast<unsigned char>(png[at + 1])) << 16) |
               (static_cast<std::uint32_t>(static_cast<unsigned char>(png[at + 2])) << 8) |
               static_cast<std::uint32_t>(static_cast<unsigned char>(png[at + 3]));
    };
    return {be32(16), be32(20)};
}

// ImageWidth / ImageLength of the first IFD of a TIFF.
std::pair<std::uint32_t, std::uint32_t> TiffSize(const std::string& t) {
    const bool le = t[0] == 'I';
    auto u16 = [&](std::size_t at) {
        const auto a = static_cast<std::uint32_t>(static_cast<unsigned char>(t[at]));
        const auto b = static_cast<std::uint32_t>(static_cast<unsigned char>(t[at + 1]));
        return le ? a | (b << 8) : (a << 8) | b;
    };
    auto u32 = [&](std::size_t at) { return le ? u16(at) | (u16(at + 2) << 16) : (u16(at) << 16) | u16(at + 2); };
    std::uint32_t w = 0, h = 0;
    const std::size_t ifd = u32(4);
    const std::uint32_t n = u16(ifd);
    for (std::uint32_t i = 0; i < n; ++i) {
        const std::size_t e = ifd + 2 + i * 12;
        const std::uint32_t tag = u16(e), type = u16(e + 2);
        const std::uint32_t value = type == 3 ? u16(e + 8) : u32(e + 8);
        if (tag == 256) w = value;
        if (tag == 257) h = value;
    }
    return {w, h};
}

}  // namespace

TEST(DevicePageSize, PixelSizeStretchesPage) {
    const std::string path = WritePage();
    Document doc{path};
    Devices::PngDevice dev(300, 60);
    EXPECT_EQ(dev.Width(), 300);
    const BitmapInfo bmp = dev.GetBitmap(doc.Pages()[1]);
    ASSERT_EQ(bmp.Width(), 300);
    ASSERT_EQ(bmp.Height(), 60);
    // Left and right thirds keep their colours: the page is stretched, not
    // cropped.
    const auto& px = bmp.PixelBytes();
    auto at = [&](int x, int y, int k) { return px[(static_cast<std::size_t>(y) * 300 + x) * 4 + k]; };
    EXPECT_GT(at(20, 30, 0), 200);
    EXPECT_LT(at(20, 30, 2), 50);
    EXPECT_LT(at(280, 30, 0), 50);
    EXPECT_GT(at(280, 30, 2), 200);
    std::filesystem::remove(path);
}

TEST(DevicePageSize, PageSizeGivesOutputPixels) {
    const std::string path = WritePage();
    Document doc{path};
    Devices::PngDevice dev(PageSize(100, 50), Devices::Resolution(144));
    EXPECT_EQ(dev.Width(), 100);
    EXPECT_EQ(dev.Height(), 50);
    std::stringstream out(std::ios::in | std::ios::out | std::ios::binary);
    dev.Process(doc.Pages()[1], out);
    EXPECT_EQ(PngSize(out.str()), (std::pair<std::uint32_t, std::uint32_t>{100, 50}));

    // A multi-page TIFF at a fixed size: the IFD's ImageWidth.
    Devices::TiffDevice tiff(PageSize(50, 25));
    std::stringstream tout(std::ios::in | std::ios::out | std::ios::binary);
    tiff.Process(doc.Pages()[1], tout);
    EXPECT_EQ(TiffSize(tout.str()), (std::pair<std::uint32_t, std::uint32_t>{50, 25}));
    std::filesystem::remove(path);
}

TEST(DevicePageSize, ConverterUsesPageSize) {
    const std::string path = WritePage();
    const std::string png = flatten_test::TmpPath("converter_page_size") + ".png";
    Document doc{path};
    Facades::PdfConverter conv(doc);
    conv.Resolution(Devices::Resolution(72));
    conv.DoConvert();
    ASSERT_TRUE(conv.HasNextImage());
    conv.GetNextImage(png, PageSize::A4());
    std::ifstream in(png, std::ios::binary);
    const std::string bytes((std::istreambuf_iterator<char>(in)), {});
    in.close();
    const auto [w, h] = PngSize(bytes);
    EXPECT_EQ(w, static_cast<std::uint32_t>(std::lround(PageSize::A4().Width())));
    EXPECT_EQ(h, static_cast<std::uint32_t>(std::lround(PageSize::A4().Height())));
    std::filesystem::remove(png);
    std::filesystem::remove(path);
}

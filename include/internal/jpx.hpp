#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace foundation::jpx {

// Decoded-image result. pixels is row-major RGBA8 with no stride
// padding: exactly width*height*4 bytes, alpha always 0xFF. Grayscale is
// widened R=G=B; YCC and CMYK are converted to RGB; palettised JP2 files
// are expanded through their palette; sub-sampled components are
// replicated up to the full image grid.
struct DecodedImage {
    std::uint32_t width;       // pixels, from the SIZ marker
    std::uint32_t height;      // pixels, from the SIZ marker
    std::uint32_t components;  // always 4 (RGBA)
    std::vector<std::byte> pixels;  // width * height * 4 bytes
    // The JP2 opacity channel (cdef type 1 or 2), scaled to 8 bits, one byte
    // per pixel; empty when the image has none. PDF uses it only when the
    // image dictionary's /SMaskInData is non-zero.
    std::vector<std::uint8_t> alpha;
};

// One-shot decode of a JPEG 2000 codestream (raw, SOC 0xFF4F) or a
// JP2 file (signature box). input is the unwrapped contents of a
// /JPXDecode-filtered PDF stream. Returns RGBA8.
//
// Supports ISO/IEC 15444-1 (Part 1) codestreams: any number of tiles and
// tile-parts, per-tile and per-component coding/quantization overrides,
// sub-sampled components, all five progression orders and progression order
// changes, precincts, SOP/EPH markers, packed packet headers (PPM/PPT), every
// code-block style switch, region of interest (Maxshift), and quality
// layers. A truncated codestream decodes as far as its data goes.
//
// Throws std::runtime_error on zero-length input, malformed required
// markers, and Part 2/Part 15 extensions (arbitrary wavelets, HTJ2K).
// Thread-safe: no shared mutable state.
DecodedImage Decode(std::span<const std::byte> input);

}

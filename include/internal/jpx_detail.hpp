#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>
namespace foundation::jpx::detail {

// A single adaptive arithmetic-coding context: probability-state index
// (row in the Qe table, ISO/IEC 15444-1 Table C.2) plus the current
// most-probable-symbol sense.
struct MqContext { std::uint8_t index = 0; std::uint8_t mps = 0; };

// MQ arithmetic decoder — ISO/IEC 15444-1 Annex C. Operates over a fixed
// byte buffer; reads past the end synthesise 0xFF bytes (Annex C.3.4
// BYTEIN, Figure C.18, when no more compressed data is available).
class MqDecoder {
public:
    MqDecoder(const std::uint8_t* data, std::size_t len);

    // Decode one binary decision using adaptive context cx (updated in place).
    int Decode(MqContext& cx);

private:
    std::uint8_t ByteAt(std::size_t i) const { return i < len_ ? data_[i] : 0xFF; }
    void ByteIn();
    void Renorm();

    const std::uint8_t* data_;
    std::size_t len_, bp_;
    std::uint32_t c_, a_;
    int ct_;
};

// Reversible 5/3 wavelet, one decomposition level, in place — ISO/IEC
// 15444-1 Annex F.3.8 (forward, Table F.4) and F.3.7 (inverse, Table F.4).
// Symmetric boundary extension per F.3.3 (s[-1] = s[1], s[N] = s[N-2]).
// The signal starts at an even index: even positions hold low-pass samples.
void Fdwt53_1d(std::vector<std::int32_t>& s);
void Idwt53_1d(std::vector<std::int32_t>& s);

// Irreversible 9/7 wavelet, one decomposition level, in place — ISO/IEC
// 15444-1 Annex F.3.8 (forward) and F.3.7 (inverse), lifting coefficients
// and scaling factor from Table F.4. Symmetric boundary extension per F.3.3.
void Fdwt97_1d(std::vector<double>& s);
void Idwt97_1d(std::vector<double>& s);

// One-dimensional synthesis 1D_SR (Annex F.3.6) of an interleaved signal
// whose first sample sits at index i0 on the reference grid: positions with
// an even absolute index (i0 + j) hold low-pass samples, odd ones high-pass.
// `i0_odd` gives the parity of i0.
void Idwt53_1d(std::vector<std::int32_t>& s, bool i0_odd);
void Idwt97_1d(std::vector<double>& s, bool i0_odd);

// Two-dimensional inverse transform over a row-major w*h plane already in
// the checkerboard (even/odd index) interleaving, `levels` resolution levels,
// origin (0,0) — ISO/IEC 15444-1 Annex F.3.1/F.4.
void Idwt2d_53(std::vector<std::int32_t>& plane, std::uint32_t w, std::uint32_t h, int levels);
void Idwt2d_97(std::vector<double>& plane, std::uint32_t w, std::uint32_t h, int levels);

// Per-component bit depth, signedness and sub-sampling — ISO/IEC 15444-1
// Annex A.5.1 (SIZ marker: Ssiz low 7 bits = bit depth - 1, high bit =
// signed; XRsiz/YRsiz = horizontal/vertical separation on the reference grid).
struct Component {
    int bit_depth;
    bool is_signed;
    int dx = 1;
    int dy = 1;
};

// Quantization step size for one subband — ISO/IEC 15444-1 Annex A.6.4 (QCD/
// QCC marker, SPqcd/SPqcc entries: exponent in the high bits, mantissa in the
// low 11 bits for the derived/expounded styles).
struct SubbandQuant {
    int exponent;
    int mantissa;
};

// Wavelet transform selection — ISO/IEC 15444-1 Annex A.6.1 (COD marker,
// SPcod transformation field: 1 = reversible 5/3, 0 = irreversible 9/7).
enum class Wavelet { Reversible53, Irreversible97 };

// Code-block style switches — ISO/IEC 15444-1 Table A.19.
enum CodeBlockStyle : int {
    kCbBypass = 0x01,     // selective arithmetic-coding bypass
    kCbReset = 0x02,      // reset context probabilities on pass boundaries
    kCbTermAll = 0x04,    // terminate every coding pass
    kCbVsc = 0x08,        // vertically causal context formation
    kCbPterm = 0x10,      // predictable termination (no decoder effect)
    kCbSegSym = 0x20,     // segmentation symbol after each cleanup pass
};

// Per-component coding style — SPcod/SPcoc (Annex A.6.1/A.6.2).
struct CodingStyle {
    int levels = 0;           // number of decomposition levels NL
    int cb_w_exp = 6;         // code-block width exponent (xcb + 2)
    int cb_h_exp = 6;         // code-block height exponent (ycb + 2)
    int cbstyle = 0;          // CodeBlockStyle bits
    Wavelet wavelet = Wavelet::Reversible53;
    // Precinct size exponents per resolution (PPx, PPy), 0..NL; 15 when the
    // coding style defines no precinct partition (maximal precincts).
    std::vector<std::uint8_t> ppx, ppy;
};

// Per-component quantization — Sqcd/SPqcd (Annex A.6.4/A.6.5).
struct QuantStyle {
    int style = 0;            // 0 none, 1 scalar derived, 2 scalar expounded
    int guard_bits = 0;
    std::vector<SubbandQuant> steps;
};

// One progression-order-change entry — POC (Annex A.6.6). Ranges are
// half-open: resolutions [res_start, res_end), components [comp_start,
// comp_end), layers [0, layer_end).
struct ProgressionChange {
    int res_start, comp_start, layer_end, res_end, comp_end, order;
};

// The coding parameters in force for one tile, after applying the marker
// precedence of Annex A.6 (tile-part COC > tile-part COD > main COC > main
// COD, and the same for QCC/QCD and RGN).
struct TileParams {
    int progression = 0;      // 0 LRCP, 1 RLCP, 2 RPCL, 3 PCRL, 4 CPRL
    int layers = 1;
    bool mct = false;
    bool sop = false;         // SOP marker segments may precede packets
    bool eph = false;         // EPH markers follow packet headers
    std::vector<CodingStyle> coding;   // one per component
    std::vector<QuantStyle> quant;     // one per component
    std::vector<int> roi_shift;        // RGN Maxshift value per component
    std::vector<ProgressionChange> pocs;
};

// One tile of the image — ISO/IEC 15444-1 Annex B.3. `data` is the tile's
// complete entropy-coded bitstream: the post-SOD body of every tile-part with
// this tile index, concatenated in tile-part order. `headers` holds the
// packed packet headers (PPM or PPT, Annex A.7.4/A.7.5) when present. The
// bounds are absolute reference-grid coordinates, clipped to the image area.
struct Tile {
    std::uint32_t x0, y0, x1, y1;
    std::vector<std::byte> data;
    bool packed_headers = false;
    std::vector<std::byte> headers;
    TileParams params;
};

// Parsed main header + tiles, sufficient to drive the tier-1/tier-2 decode
// pipeline — ISO/IEC 15444-1 Annex A (codestream syntax).
struct Image {
    std::uint32_t width;   // SIZ: Xsiz - XOsiz (Annex A.5.1)
    std::uint32_t height;  // SIZ: Ysiz - YOsiz (Annex A.5.1)
    std::uint32_t x0;      // SIZ: XOsiz, image origin (Annex A.5.1)
    std::uint32_t y0;      // SIZ: YOsiz, image origin (Annex A.5.1)

    std::vector<Component> components;  // SIZ: one entry per Csiz (Annex A.5.1)

    // Main-header coding defaults of component 0 (informational; each tile's
    // `params` carries what is actually used).
    Wavelet wavelet;
    int levels;
    bool mct;
    int layers;
    int progression;

    std::uint32_t tiles_x;  // number of tiles across (Annex B.3)
    std::uint32_t tiles_y;  // number of tiles down

    // One entry per tile, in tile-index (Isot) order: row-major over the tile
    // grid.
    std::vector<Tile> tiles;
};

// Parse a JPEG 2000 codestream: main header and every tile-part — ISO/IEC
// 15444-1 Annex A. `cs` must begin with the SOC marker (0xFF4F). Throws
// std::runtime_error on malformed required markers.
Image ParseCodestream(std::span<const std::byte> cs);

// What the JP2 header boxes say about turning components into colour —
// ISO/IEC 15444-1 Annex I.5.3.
struct Jp2Info {
    std::span<const std::byte> codestream;
    int enum_cs = -1;            // colr METH 1 EnumCS (Table I.10), -1 if absent
    int icc_space = -1;          // colr METH 2/3: 1 gray, 3 RGB, 4 CMYK, -1 other
    // pclr: palette columns, each with its bit depth/signedness and one
    // value per entry.
    struct PaletteColumn { int bit_depth; bool is_signed; std::vector<std::int32_t> values; };
    std::vector<PaletteColumn> palette;
    // cmap: per output channel, the component it reads and how.
    struct ChannelMap { int component; bool use_palette; int palette_column; };
    std::vector<ChannelMap> channel_map;
    // cdef: per channel, its type (0 colour, 1 opacity, 2 premultiplied
    // opacity) and association (colour index 1..n, 0 whole image).
    struct ChannelDef { int channel; int type; int assoc; };
    std::vector<ChannelDef> channel_defs;
};

// Walk a JP2 file's boxes — ISO/IEC 15444-1 Annex I. `jp2` must begin with
// the 12-byte JP2 signature box. Throws when the signature box is invalid or
// no `jp2c` box is found.
Jp2Info Jp2Parse(std::span<const std::byte> jp2);

// Locate the contiguous-codestream box (`jp2c`) inside a JP2 file. If
// `out_enum_cs` is non-null and an enumerated colour space (`colr` METH=1)
// is present, its EnumCS value is written there.
std::span<const std::byte> Jp2FindCodestream(std::span<const std::byte> jp2,
                                             int* out_enum_cs = nullptr);

// Test-only: fully decode a `w`x`h`-leaf hierarchical tag tree (ISO/IEC
// 15444-1 Annex B.10.2) from a packed, MSB-first, bit-stuffed bitstream;
// returns each leaf's resolved value in row-major order. Exposed so the unit
// tests can exercise the tag tree directly.
std::vector<int> TagTreeDecodeAll(std::span<const std::uint8_t> bits, int w, int h);

}

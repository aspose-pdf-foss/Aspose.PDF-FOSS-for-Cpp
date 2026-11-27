#include "jpx.hpp"
#include "jpx_detail.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace foundation::jpx {

namespace detail {

// Probability-estimation state table — ISO/IEC 15444-1 Table C.2 (identical
// to ITU-T T.88 Table E.1). Each row: Qe value, NMPS (next index after a
// renormalisation on the more-probable symbol), NLPS (next index after a
// renormalisation on the less-probable symbol), SWITCH (toggle the
// more-probable-symbol sense when set).
namespace {
struct QeEntry { std::uint16_t qe; std::uint8_t nmps; std::uint8_t nlps; std::uint8_t sw; };
const QeEntry kQe[47] = {
    {0x5601, 1, 1, 1}, {0x3401, 2, 6, 0}, {0x1801, 3, 9, 0}, {0x0AC1, 4,12, 0},
    {0x0521, 5,29, 0}, {0x0221,38,33, 0}, {0x5601, 7, 6, 1}, {0x5401, 8,14, 0},
    {0x4801, 9,14, 0}, {0x3801,10,14, 0}, {0x3001,11,17, 0}, {0x2401,12,18, 0},
    {0x1C01,13,20, 0}, {0x1601,29,21, 0}, {0x5601,15,14, 1}, {0x5401,16,14, 0},
    {0x5101,17,15, 0}, {0x4801,18,16, 0}, {0x3801,19,17, 0}, {0x3401,20,18, 0},
    {0x3001,21,19, 0}, {0x2801,22,19, 0}, {0x2401,23,20, 0}, {0x2201,24,21, 0},
    {0x1C01,25,22, 0}, {0x1801,26,23, 0}, {0x1601,27,24, 0}, {0x1401,28,25, 0},
    {0x1201,29,26, 0}, {0x1101,30,27, 0}, {0x0AC1,31,28, 0}, {0x09C1,32,29, 0},
    {0x08A1,33,30, 0}, {0x0521,34,31, 0}, {0x0441,35,32, 0}, {0x02A1,36,33, 0},
    {0x0221,37,34, 0}, {0x0141,38,35, 0}, {0x0111,39,36, 0}, {0x0085,40,37, 0},
    {0x0049,41,38, 0}, {0x0025,42,39, 0}, {0x0015,43,40, 0}, {0x0009,44,41, 0},
    {0x0005,45,42, 0}, {0x0001,45,43, 0}, {0x5601,46,46, 0},
};
}  // namespace

// INITDEC — ISO/IEC 15444-1 Figure C.17.
MqDecoder::MqDecoder(const std::uint8_t* data, std::size_t len)
    : data_(data), len_(len), bp_(0) {
    c_ = static_cast<std::uint32_t>(ByteAt(bp_)) << 16;
    ByteIn();
    c_ <<= 7;
    ct_ -= 7;
    a_ = 0x8000;
}

// BYTEIN — ISO/IEC 15444-1 Figure C.18.
void MqDecoder::ByteIn() {
    if (ByteAt(bp_) == 0xFF) {
        if (ByteAt(bp_ + 1) > 0x8F) {
            c_ += 0xFF00;
            ct_ = 8;
        } else {
            ++bp_;
            c_ += static_cast<std::uint32_t>(ByteAt(bp_)) << 9;
            ct_ = 7;
        }
    } else {
        ++bp_;
        c_ += static_cast<std::uint32_t>(ByteAt(bp_)) << 8;
        ct_ = 8;
    }
}

// RENORMD — ISO/IEC 15444-1 Figure C.16.
void MqDecoder::Renorm() {
    do {
        if (ct_ == 0) ByteIn();
        a_ <<= 1;
        c_ <<= 1;
        --ct_;
    } while ((a_ & 0x8000) == 0);
}

// DECODE — ISO/IEC 15444-1 Figure C.15, with the MPS_EXCHANGE and
// LPS_EXCHANGE procedures (Figures C.34, C.35).
int MqDecoder::Decode(MqContext& cx) {
    const QeEntry& q = kQe[cx.index];
    const std::uint32_t qe = q.qe;
    a_ -= qe;

    int d;
    if ((c_ >> 16) < qe) {
        // LPS exchange.
        if (a_ < qe) {
            d = cx.mps;
            cx.index = q.nmps;
        } else {
            d = 1 - cx.mps;
            if (q.sw) cx.mps = static_cast<std::uint8_t>(1 - cx.mps);
            cx.index = q.nlps;
        }
        a_ = qe;
        Renorm();
    } else {
        c_ -= qe << 16;
        if ((a_ & 0x8000) == 0) {
            // MPS exchange.
            if (a_ < qe) {
                d = 1 - cx.mps;
                if (q.sw) cx.mps = static_cast<std::uint8_t>(1 - cx.mps);
                cx.index = q.nlps;
            } else {
                d = cx.mps;
                cx.index = q.nmps;
            }
            Renorm();
        } else {
            d = cx.mps;
        }
    }
    return d;
}

// Floor division for the lifting steps' (a + b [+ r]) / 2^k terms — ISO/IEC
// 15444-1 Annex F requires true mathematical floor, not C++ truncation
// toward zero, for the negative operands that arise at signal boundaries.
// Also used by the inverse RCT (Annex G.2, Eq G-7) and the subband
// dimension formula (Eq B-15) below.
std::int32_t FloorDiv(std::int32_t num, std::int32_t den) {
    std::int32_t q = num / den;
    std::int32_t r = num % den;
    if (r != 0 && ((r < 0) != (den < 0))) --q;
    return q;
}

namespace {

// Symmetric boundary extension index map — ISO/IEC 15444-1 Annex F.3.3:
// s[-1] = s[1], s[N] = s[N-2], reflecting repeatedly for indices further
// out of range (sufficient for the single-tap lookups the lifting steps
// need, even on length-2 signals).
std::size_t Reflect(std::int64_t i, std::size_t n) {
    if (n == 1) return 0;
    const std::int64_t period = 2 * static_cast<std::int64_t>(n) - 2;
    std::int64_t m = i % period;
    if (m < 0) m += period;
    if (m >= static_cast<std::int64_t>(n)) m = period - m;
    return static_cast<std::size_t>(m);
}

}  // namespace

// Forward 5/3 DWT, one level, in place (interleaved even/odd) — ISO/IEC
// 15444-1 Annex F.3.8, step 1 (predict, odd samples) then step 2 (update,
// even samples), Table F.4.
void Fdwt53_1d(std::vector<std::int32_t>& s) {
    const std::size_t n = s.size();
    if (n < 2) return;

    // Step 1 (predict): odd samples become high-pass coefficients.
    std::vector<std::int32_t> d(n);
    for (std::size_t i = 1; i < n; i += 2) {
        const std::int32_t a = s[Reflect(static_cast<std::int64_t>(i) - 1, n)];
        const std::int32_t b = s[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        d[i] = s[i] - FloorDiv(a + b, 2);
    }
    // Step 2 (update): even samples become low-pass coefficients, using
    // the already-updated (high-pass) odd neighbours.
    for (std::size_t i = 0; i < n; i += 2) {
        const std::int32_t a = (i == 0) ? d[Reflect(-1, n)] : d[i - 1];
        const std::int32_t b = (i + 1 < n) ? d[i + 1] : d[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        d[i] = s[i] + FloorDiv(a + b + 2, 4);
    }
    s = d;
}

namespace {

// 9/7 lifting coefficients and low/high-pass scaling factor — ISO/IEC
// 15444-1 Table F.4.
constexpr double kAlpha = -1.586134342059924;
constexpr double kBeta = -0.052980118572961;
constexpr double kGamma = 0.882911075530934;
constexpr double kDelta = 0.443506852043971;
constexpr double kKappa = 1.230174104914001;

}  // namespace

// Forward 9/7 DWT, one level, in place (interleaved even/odd) — ISO/IEC
// 15444-1 Annex F.3.8 lifting steps (alpha, beta, gamma, delta) followed by
// the Table F.4 scaling, the inverse of the steps in Idwt97_1d.
void Fdwt97_1d(std::vector<double>& s) {
    const std::size_t n = s.size();
    if (n < 2) return;

    // Step alpha: odd[n] += alpha * (even[n] + even[n+1]).
    for (std::size_t i = 1; i < n; i += 2) {
        const double a = s[Reflect(static_cast<std::int64_t>(i) - 1, n)];
        const double b = s[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        s[i] += kAlpha * (a + b);
    }
    // Step beta: even[n] += beta * (odd[n-1] + odd[n]).
    for (std::size_t i = 0; i < n; i += 2) {
        const double a = (i == 0) ? s[Reflect(-1, n)] : s[i - 1];
        const double b = (i + 1 < n) ? s[i + 1] : s[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        s[i] += kBeta * (a + b);
    }
    // Step gamma: odd[n] += gamma * (even[n] + even[n+1]).
    for (std::size_t i = 1; i < n; i += 2) {
        const double a = s[Reflect(static_cast<std::int64_t>(i) - 1, n)];
        const double b = s[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        s[i] += kGamma * (a + b);
    }
    // Step delta: even[n] += delta * (odd[n-1] + odd[n]).
    for (std::size_t i = 0; i < n; i += 2) {
        const double a = (i == 0) ? s[Reflect(-1, n)] : s[i - 1];
        const double b = (i + 1 < n) ? s[i + 1] : s[Reflect(static_cast<std::int64_t>(i) + 1, n)];
        s[i] += kDelta * (a + b);
    }
    // Scale: even *= 1/K, odd *= K.
    for (std::size_t i = 0; i < n; ++i) {
        s[i] *= (i % 2 == 0) ? (1.0 / kKappa) : kKappa;
    }
}

// One-dimensional synthesis 1D_SR — ISO/IEC 15444-1 Annex F.3.6/F.3.7. The
// signal's first sample has absolute index i0 (parity `i0_odd`); samples at
// even absolute indices are low-pass, odd ones high-pass. Symmetric extension
// (Annex F.3.7) reflects about the first and last sample, which preserves
// absolute-index parity, so `Reflect` on local indices suffices.
void Idwt53_1d(std::vector<std::int32_t>& s, bool i0_odd) {
    const std::size_t n = s.size();
    if (n == 0) return;
    if (n == 1) {
        // A lone high-pass sample: X(i0) = Y(i0) / 2 (Annex F.3.7).
        if (i0_odd) s[0] /= 2;
        return;
    }
    auto low = [i0_odd](std::size_t j) { return ((j & 1u) != 0) == i0_odd; };
    auto at = [n](std::size_t j, int d) { return Reflect(static_cast<std::int64_t>(j) + d, n); };

    std::vector<std::int32_t> x = s;
    // Step 1 (undo update): restore the low-pass samples.
    for (std::size_t j = 0; j < n; ++j) {
        if (!low(j)) continue;
        x[j] = s[j] - FloorDiv(s[at(j, -1)] + s[at(j, 1)] + 2, 4);
    }
    // Step 2 (undo predict): restore the high-pass samples.
    for (std::size_t j = 0; j < n; ++j) {
        if (low(j)) continue;
        x[j] = s[j] + FloorDiv(x[at(j, -1)] + x[at(j, 1)], 2);
    }
    s = std::move(x);
}

void Idwt97_1d(std::vector<double>& s, bool i0_odd) {
    const std::size_t n = s.size();
    if (n == 0) return;
    if (n == 1) {
        if (i0_odd) s[0] /= 2.0;
        return;
    }
    auto low = [i0_odd](std::size_t j) { return ((j & 1u) != 0) == i0_odd; };
    auto at = [n](std::size_t j, int d) { return Reflect(static_cast<std::int64_t>(j) + d, n); };

    for (std::size_t j = 0; j < n; ++j) s[j] *= low(j) ? kKappa : (1.0 / kKappa);
    for (std::size_t j = 0; j < n; ++j) if (low(j)) s[j] -= kDelta * (s[at(j, -1)] + s[at(j, 1)]);
    for (std::size_t j = 0; j < n; ++j) if (!low(j)) s[j] -= kGamma * (s[at(j, -1)] + s[at(j, 1)]);
    for (std::size_t j = 0; j < n; ++j) if (low(j)) s[j] -= kBeta * (s[at(j, -1)] + s[at(j, 1)]);
    for (std::size_t j = 0; j < n; ++j) if (!low(j)) s[j] -= kAlpha * (s[at(j, -1)] + s[at(j, 1)]);
}

void Idwt53_1d(std::vector<std::int32_t>& s) { Idwt53_1d(s, false); }
void Idwt97_1d(std::vector<double>& s) { Idwt97_1d(s, false); }

namespace {

// Extract a strided sub-sequence (a row, or a column of a row-major plane),
// run a 1-D in-place transform on it, and write the result back to the same
// strided positions — ISO/IEC 15444-1 Annex F.3.1 (the 2-D transform is
// separable: 1-D transforms applied independently along each dimension).
template <typename T, typename Fn>
void TransformStrided(std::vector<T>& plane, std::size_t start, std::size_t count, std::size_t stride, Fn fn) {
    std::vector<T> line(count);
    for (std::size_t i = 0; i < count; ++i) line[i] = plane[start + i * stride];
    fn(line);
    for (std::size_t i = 0; i < count; ++i) plane[start + i * stride] = line[i];
}

// Two-dimensional inverse transform over a plane already in checkerboard
// interleaving, origin (0,0): synthesised from the coarsest level outward,
// columns before rows at each level (Annex F.3.1/F.4).
template <typename T, typename Fn>
void Idwt2dImpl(std::vector<T>& plane, std::uint32_t w, std::uint32_t h, int levels, Fn idwt1d) {
    if (levels < 1) return;
    std::vector<std::uint32_t> widths(levels + 1), heights(levels + 1);
    widths[0] = w;
    heights[0] = h;
    for (int l = 1; l <= levels; ++l) {
        widths[l] = (widths[l - 1] + 1) / 2;
        heights[l] = (heights[l - 1] + 1) / 2;
    }
    for (int l = levels; l >= 1; --l) {
        const std::uint32_t cw = widths[l - 1];
        const std::uint32_t ch = heights[l - 1];
        if (ch >= 2) {
            for (std::uint32_t x = 0; x < cw; ++x) TransformStrided(plane, x, ch, w, idwt1d);
        }
        if (cw >= 2) {
            for (std::uint32_t y = 0; y < ch; ++y) {
                TransformStrided(plane, static_cast<std::size_t>(y) * w, cw, 1, idwt1d);
            }
        }
    }
}

}  // namespace

void Idwt2d_53(std::vector<std::int32_t>& plane, std::uint32_t w, std::uint32_t h, int levels) {
    Idwt2dImpl(plane, w, h, levels, [](std::vector<std::int32_t>& line) { Idwt53_1d(line); });
}

void Idwt2d_97(std::vector<double>& plane, std::uint32_t w, std::uint32_t h, int levels) {
    Idwt2dImpl(plane, w, h, levels, [](std::vector<double>& line) { Idwt97_1d(line); });
}

namespace {

// Marker codes — ISO/IEC 15444-1 Table A.2 (delimiting and fixed-information
// markers) and Table A.3 (functional / pointer markers).
constexpr std::uint16_t kSOC = 0xFF4F;  // Start of codestream (Annex A.4.1)
constexpr std::uint16_t kSIZ = 0xFF51;  // Image and tile size (Annex A.5.1)
constexpr std::uint16_t kCOD = 0xFF52;  // Coding style default (Annex A.6.1)
constexpr std::uint16_t kCOC = 0xFF53;  // Coding style component (Annex A.6.2)
constexpr std::uint16_t kQCD = 0xFF5C;  // Quantization default (Annex A.6.4)
constexpr std::uint16_t kQCC = 0xFF5D;  // Quantization component (Annex A.6.5)
constexpr std::uint16_t kRGN = 0xFF5E;  // Region of interest (Annex A.6.3)
constexpr std::uint16_t kPOC = 0xFF5F;  // Progression order change (Annex A.6.6)
constexpr std::uint16_t kPPM = 0xFF60;  // Packed packet headers, main header (Annex A.7.4)
constexpr std::uint16_t kPPT = 0xFF61;  // Packed packet headers, tile-part header (Annex A.7.5)
constexpr std::uint16_t kSOT = 0xFF90;  // Start of tile-part (Annex A.4.2)
constexpr std::uint16_t kSOD = 0xFF93;  // Start of data (Annex A.4.3)
constexpr std::uint16_t kEOC = 0xFFD9;  // End of codestream (Annex A.4.4)

// Big-endian fixed-width reads with bounds checking — every multi-byte field
// in Annex A is big-endian (Annex A.2).
class Reader {
public:
    Reader(const std::byte* data, std::size_t size) : data_(data), size_(size) {}

    std::size_t pos() const { return pos_; }
    std::size_t size() const { return size_; }
    bool AtEnd() const { return pos_ >= size_; }
    std::size_t Remaining() const { return size_ - pos_; }

    std::uint8_t U8() {
        Require(1);
        return static_cast<std::uint8_t>(data_[pos_++]);
    }
    std::uint16_t U16() {
        Require(2);
        const auto hi = static_cast<std::uint16_t>(static_cast<std::uint8_t>(data_[pos_]));
        const auto lo = static_cast<std::uint16_t>(static_cast<std::uint8_t>(data_[pos_ + 1]));
        pos_ += 2;
        return static_cast<std::uint16_t>((hi << 8) | lo);
    }
    std::uint32_t U32() {
        Require(4);
        std::uint32_t v = 0;
        for (int i = 0; i < 4; ++i) {
            v = (v << 8) | static_cast<std::uint8_t>(data_[pos_ + static_cast<std::size_t>(i)]);
        }
        pos_ += 4;
        return v;
    }
    void Skip(std::size_t n) {
        Require(n);
        pos_ += n;
    }
    void SeekTo(std::size_t p) {
        if (p > size_) throw std::runtime_error("jpx: seek past end of codestream");
        pos_ = p;
    }
    std::span<const std::byte> SpanFrom(std::size_t start, std::size_t end) const {
        if (end > size_ || start > end) throw std::runtime_error("jpx: invalid span");
        return std::span<const std::byte>(data_ + start, end - start);
    }

private:
    void Require(std::size_t n) const {
        if (pos_ + n > size_) throw std::runtime_error("jpx: truncated codestream");
    }
    const std::byte* data_;
    std::size_t size_;
    std::size_t pos_ = 0;
};

// Read a marker code (2 bytes, must be 0xFFxx — Annex A.2).
std::uint16_t ReadMarker(Reader& r) {
    const std::uint16_t m = r.U16();
    if ((m & 0xFF00) != 0xFF00) {
        throw std::runtime_error("jpx: expected marker, found non-marker bytes");
    }
    return m;
}

// SIZ marker — ISO/IEC 15444-1 Annex A.5.1.
struct SizInfo {
    std::uint32_t xsiz, ysiz, xosiz, yosiz;
    std::uint32_t xtsiz, ytsiz, xtosiz, ytosiz;
    std::vector<Component> components;
};

SizInfo ParseSiz(Reader seg) {
    SizInfo siz{};
    seg.U16();  // Rsiz — capabilities; Part 1 decoding does not depend on it.
    siz.xsiz = seg.U32();
    siz.ysiz = seg.U32();
    siz.xosiz = seg.U32();
    siz.yosiz = seg.U32();
    siz.xtsiz = seg.U32();
    siz.ytsiz = seg.U32();
    siz.xtosiz = seg.U32();
    siz.ytosiz = seg.U32();
    const std::uint16_t csiz = seg.U16();
    if (csiz == 0) throw std::runtime_error("jpx: SIZ declares no components");
    if (siz.xsiz <= siz.xosiz || siz.ysiz <= siz.yosiz) throw std::runtime_error("jpx: empty image area");
    if (siz.xtsiz == 0 || siz.ytsiz == 0) throw std::runtime_error("jpx: zero tile size");
    if (siz.xtosiz > siz.xosiz || siz.ytosiz > siz.yosiz ||
        static_cast<std::uint64_t>(siz.xtosiz) + siz.xtsiz <= siz.xosiz ||
        static_cast<std::uint64_t>(siz.ytosiz) + siz.ytsiz <= siz.yosiz) {
        throw std::runtime_error("jpx: invalid tile grid origin");
    }
    siz.components.reserve(csiz);
    for (std::uint16_t c = 0; c < csiz; ++c) {
        const std::uint8_t ssiz = seg.U8();
        const std::uint8_t xrsiz = seg.U8();
        const std::uint8_t yrsiz = seg.U8();
        if (xrsiz == 0 || yrsiz == 0) throw std::runtime_error("jpx: zero component sub-sampling");
        const int bit_depth = (ssiz & 0x7F) + 1;
        // >16 bits risks int32 overflow in the level shift and step sizes.
        if (bit_depth > 16) throw std::runtime_error("jpx: unsupported bit depth (SIZ Ssiz must be 1..16)");
        siz.components.push_back(Component{bit_depth, (ssiz & 0x80) != 0, xrsiz, yrsiz});
    }
    return siz;
}

// SPcod / SPcoc — Annex A.6.1/A.6.2, Table A.15/A.20.
CodingStyle ParseSpcod(Reader& seg, bool precincts) {
    CodingStyle cs;
    cs.levels = seg.U8();
    if (cs.levels > 32) throw std::runtime_error("jpx: too many decomposition levels");
    cs.cb_w_exp = seg.U8() + 2;
    cs.cb_h_exp = seg.U8() + 2;
    if (cs.cb_w_exp > 10 || cs.cb_h_exp > 10 || cs.cb_w_exp + cs.cb_h_exp > 12) {
        throw std::runtime_error("jpx: invalid code-block size");
    }
    cs.cbstyle = seg.U8();
    if (cs.cbstyle & 0xC0) throw std::runtime_error("jpx: HTJ2K (Part 15) code-blocks are unsupported");
    const std::uint8_t transform = seg.U8();
    if (transform > 1) throw std::runtime_error("jpx: Part 2 arbitrary wavelet transforms are unsupported");
    cs.wavelet = (transform == 1) ? Wavelet::Reversible53 : Wavelet::Irreversible97;
    cs.ppx.assign(static_cast<std::size_t>(cs.levels) + 1, 15);
    cs.ppy.assign(static_cast<std::size_t>(cs.levels) + 1, 15);
    if (precincts) {
        for (int r = 0; r <= cs.levels; ++r) {
            const std::uint8_t b = seg.U8();
            std::uint8_t px = b & 0x0F;
            std::uint8_t py = b >> 4;
            // Precinct exponents below 1 are only legal at resolution 0.
            if (r > 0) {
                px = std::max<std::uint8_t>(px, 1);
                py = std::max<std::uint8_t>(py, 1);
            }
            cs.ppx[static_cast<std::size_t>(r)] = px;
            cs.ppy[static_cast<std::size_t>(r)] = py;
        }
    }
    return cs;
}

// Sqcd/SPqcd (and the same fields of QCC) — Annex A.6.4/A.6.5. Style 0 (no
// quantization): one byte per subband, exponent = byte >> 3. Styles 1/2
// (derived/expounded): 2 bytes per entry, exponent = value >> 11, mantissa =
// value & 0x7FF.
QuantStyle ParseQuant(Reader& seg) {
    QuantStyle q;
    const std::uint8_t s = seg.U8();
    q.style = s & 0x1F;
    q.guard_bits = s >> 5;
    if (q.style > 2) throw std::runtime_error("jpx: unknown quantization style");
    if (q.style == 0) {
        while (!seg.AtEnd()) q.steps.push_back(SubbandQuant{seg.U8() >> 3, 0});
    } else {
        while (seg.Remaining() >= 2) {
            const std::uint16_t v = seg.U16();
            q.steps.push_back(SubbandQuant{v >> 11, v & 0x7FF});
        }
    }
    if (q.steps.empty()) throw std::runtime_error("jpx: quantization marker without step sizes");
    return q;
}

struct CodSegment {
    int scod = 0;
    int progression = 0;
    int layers = 1;
    bool mct = false;
    CodingStyle style;
};

// The coding-parameter markers seen in one header (the main header or one
// tile's tile-part headers) — Annex A.6.
struct HeaderMarkers {
    std::optional<CodSegment> cod;
    std::vector<std::optional<CodingStyle>> coc;
    std::optional<QuantStyle> qcd;
    std::vector<std::optional<QuantStyle>> qcc;
    std::vector<std::optional<int>> rgn;
    std::vector<ProgressionChange> poc;

    explicit HeaderMarkers(std::size_t ncomp) : coc(ncomp), qcc(ncomp), rgn(ncomp) {}
};

std::size_t ReadComponentIndex(Reader& seg, std::size_t ncomp) {
    const std::size_t c = (ncomp < 257) ? seg.U8() : seg.U16();
    if (c >= ncomp) throw std::runtime_error("jpx: marker component index out of range");
    return c;
}

// Parse one coding-parameter marker body into `h`. Returns false when the
// marker is not one of COD/COC/QCD/QCC/RGN/POC.
bool ParseParamMarker(std::uint16_t marker, Reader seg, std::size_t ncomp, HeaderMarkers& h) {
    switch (marker) {
        case kCOD: {
            CodSegment cod;
            cod.scod = seg.U8();
            cod.progression = seg.U8();
            if (cod.progression > 4) throw std::runtime_error("jpx: unknown progression order");
            cod.layers = seg.U16();
            if (cod.layers == 0) throw std::runtime_error("jpx: zero quality layers");
            cod.mct = (seg.U8() & 0x01) != 0;
            cod.style = ParseSpcod(seg, (cod.scod & 0x01) != 0);
            h.cod = std::move(cod);
            return true;
        }
        case kCOC: {
            const std::size_t c = ReadComponentIndex(seg, ncomp);
            const std::uint8_t scoc = seg.U8();
            h.coc[c] = ParseSpcod(seg, (scoc & 0x01) != 0);
            return true;
        }
        case kQCD:
            h.qcd = ParseQuant(seg);
            return true;
        case kQCC: {
            const std::size_t c = ReadComponentIndex(seg, ncomp);
            h.qcc[c] = ParseQuant(seg);
            return true;
        }
        case kRGN: {
            const std::size_t c = ReadComponentIndex(seg, ncomp);
            const std::uint8_t srgn = seg.U8();
            if (srgn != 0) throw std::runtime_error("jpx: unknown ROI style");
            h.rgn[c] = seg.U8();
            return true;
        }
        case kPOC: {
            const std::size_t entry = (ncomp < 257) ? 7 : 9;
            while (seg.Remaining() >= entry) {
                ProgressionChange p{};
                p.res_start = seg.U8();
                p.comp_start = (ncomp < 257) ? seg.U8() : seg.U16();
                p.layer_end = seg.U16();
                p.res_end = seg.U8();
                p.comp_end = (ncomp < 257) ? seg.U8() : seg.U16();
                if (p.comp_end == 0) p.comp_end = (ncomp < 257) ? 256 : 16384;
                p.order = seg.U8();
                if (p.order > 4) throw std::runtime_error("jpx: unknown progression order in POC");
                h.poc.push_back(p);
            }
            return true;
        }
        default:
            return false;
    }
}

// Resolve the parameters in force for one tile — Annex A.6 precedence:
// tile-part COC > tile-part COD > main COC > main COD (and the same for
// QCC/QCD and RGN); tile-part POC replaces the main POC.
TileParams ResolveParams(const HeaderMarkers& main, const HeaderMarkers& tile, std::size_t ncomp) {
    const std::optional<CodSegment>& cod = tile.cod ? tile.cod : main.cod;
    if (!cod) throw std::runtime_error("jpx: missing COD marker");
    TileParams p;
    p.progression = cod->progression;
    p.layers = cod->layers;
    p.mct = cod->mct;
    p.sop = (cod->scod & 0x02) != 0;
    p.eph = (cod->scod & 0x04) != 0;
    p.coding.resize(ncomp);
    p.quant.resize(ncomp);
    p.roi_shift.assign(ncomp, 0);
    for (std::size_t c = 0; c < ncomp; ++c) {
        if (tile.coc[c]) p.coding[c] = *tile.coc[c];
        else if (tile.cod) p.coding[c] = tile.cod->style;
        else if (main.coc[c]) p.coding[c] = *main.coc[c];
        else p.coding[c] = main.cod->style;

        if (tile.qcc[c]) p.quant[c] = *tile.qcc[c];
        else if (tile.qcd) p.quant[c] = *tile.qcd;
        else if (main.qcc[c]) p.quant[c] = *main.qcc[c];
        else if (main.qcd) p.quant[c] = *main.qcd;
        else throw std::runtime_error("jpx: missing QCD marker");

        if (tile.rgn[c]) p.roi_shift[c] = *tile.rgn[c];
        else if (main.rgn[c]) p.roi_shift[c] = *main.rgn[c];
    }
    p.pocs = tile.poc.empty() ? main.poc : tile.poc;
    return p;
}

// Concatenate Zppm/Zppt-indexed marker bodies in index order (Annex A.7.4/
// A.7.5: the index orders the segments, which need not arrive in order).
std::vector<std::byte> JoinIndexed(std::vector<std::pair<int, std::vector<std::byte>>>& parts) {
    std::stable_sort(parts.begin(), parts.end(),
                     [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<std::byte> out;
    for (const auto& [z, body] : parts) out.insert(out.end(), body.begin(), body.end());
    return out;
}

}  // namespace

// Parse a JPEG 2000 codestream: main header plus every tile-part — ISO/IEC
// 15444-1 Annex A. Tile-parts may interleave tiles; each tile's bodies are
// concatenated in tile-part order. A codestream truncated inside a tile-part
// keeps what is there.
Image ParseCodestream(std::span<const std::byte> cs) {
    Reader r(cs.data(), cs.size());

    if (ReadMarker(r) != kSOC) {
        throw std::runtime_error("jpx: codestream does not start with SOC");
    }

    std::optional<SizInfo> siz;
    std::optional<HeaderMarkers> mainh;
    std::vector<std::pair<int, std::vector<std::byte>>> ppm_parts;

    for (;;) {
        if (r.Remaining() < 2) throw std::runtime_error("jpx: truncated main header (missing SOT)");
        const std::uint16_t marker = ReadMarker(r);
        if (marker == kSOT) break;
        if (marker == kEOC) throw std::runtime_error("jpx: codestream has no tile-parts");

        // Every main-header marker after SOC carries a 2-byte length (Lmarker)
        // that includes itself but not the marker code (Annex A.2).
        const std::uint16_t lmarker = r.U16();
        if (lmarker < 2) throw std::runtime_error("jpx: invalid marker segment length");
        const std::size_t body_start = r.pos();
        const std::size_t body_end = body_start + (static_cast<std::size_t>(lmarker) - 2);
        if (body_end > r.size()) throw std::runtime_error("jpx: marker segment runs past end of codestream");
        Reader seg(cs.data() + body_start, body_end - body_start);

        if (marker == kSIZ) {
            if (siz) throw std::runtime_error("jpx: duplicate SIZ marker");
            siz = ParseSiz(seg);
            mainh.emplace(siz->components.size());
        } else if (!siz) {
            throw std::runtime_error("jpx: SIZ must be the first main-header marker");
        } else if (marker == kPPM) {
            const int z = seg.U8();
            const auto body = seg.SpanFrom(seg.pos(), seg.size());
            ppm_parts.emplace_back(z, std::vector<std::byte>(body.begin(), body.end()));
        } else {
            // COD/COC/QCD/QCC/RGN/POC set the defaults. TLM, PLM, PLT, CRG,
            // COM and unknown marker segments carry a length and are
            // skipped (Annex A.2, A.7, A.9).
            ParseParamMarker(marker, seg, siz->components.size(), *mainh);
        }
        r.SeekTo(body_end);
    }

    if (!siz) throw std::runtime_error("jpx: missing SIZ marker");
    if (!mainh->cod) throw std::runtime_error("jpx: missing COD marker");
    const SizInfo& sz = *siz;
    const std::size_t ncomp = sz.components.size();

    // Tile grid — ISO/IEC 15444-1 Annex B.3.
    const std::uint32_t tiles_x = static_cast<std::uint32_t>(
        (static_cast<std::uint64_t>(sz.xsiz) - sz.xtosiz + sz.xtsiz - 1) / sz.xtsiz);
    const std::uint32_t tiles_y = static_cast<std::uint32_t>(
        (static_cast<std::uint64_t>(sz.ysiz) - sz.ytosiz + sz.ytsiz - 1) / sz.ytsiz);
    const std::uint64_t num_tiles = static_cast<std::uint64_t>(tiles_x) * tiles_y;
    if (num_tiles == 0 || num_tiles > 65535) throw std::runtime_error("jpx: invalid tile count");

    Image image{};
    image.width = sz.xsiz - sz.xosiz;
    image.height = sz.ysiz - sz.yosiz;
    image.x0 = sz.xosiz;
    image.y0 = sz.yosiz;
    image.components = sz.components;
    image.wavelet = mainh->cod->style.wavelet;
    image.levels = mainh->cod->style.levels;
    image.mct = mainh->cod->mct;
    image.layers = mainh->cod->layers;
    image.progression = mainh->cod->progression;
    image.tiles_x = tiles_x;
    image.tiles_y = tiles_y;
    image.tiles.resize(static_cast<std::size_t>(num_tiles));
    for (std::uint32_t t = 0; t < num_tiles; ++t) {
        const std::uint64_t col = t % tiles_x;
        const std::uint64_t row = t / tiles_x;
        Tile& tile = image.tiles[t];
        tile.x0 = static_cast<std::uint32_t>(std::max<std::uint64_t>(sz.xtosiz + col * sz.xtsiz, sz.xosiz));
        tile.y0 = static_cast<std::uint32_t>(std::max<std::uint64_t>(sz.ytosiz + row * sz.ytsiz, sz.yosiz));
        tile.x1 = static_cast<std::uint32_t>(std::min<std::uint64_t>(sz.xtosiz + (col + 1) * sz.xtsiz, sz.xsiz));
        tile.y1 = static_cast<std::uint32_t>(std::min<std::uint64_t>(sz.ytosiz + (row + 1) * sz.ytsiz, sz.ysiz));
    }

    std::vector<HeaderMarkers> tile_markers(static_cast<std::size_t>(num_tiles), HeaderMarkers(ncomp));
    std::vector<std::vector<std::pair<int, std::vector<std::byte>>>> ppt_parts(static_cast<std::size_t>(num_tiles));
    std::vector<std::uint16_t> tile_part_order;  // Isot of each tile-part, in codestream order

    // Tile-part loop — Annex A.4.2/A.4.3. The loop above stopped having just
    // consumed the first SOT marker code.
    for (;;) {
        const std::size_t sot_start = r.pos() - 2;
        if (r.Remaining() < 10) break;  // truncated SOT
        const std::uint16_t lsot = r.U16();
        if (lsot != 10) throw std::runtime_error("jpx: unexpected SOT segment length");
        const std::uint16_t isot = r.U16();
        const std::uint32_t psot = r.U32();
        r.U8();  // TPsot — tile-part index (order is implicit in concatenation)
        r.U8();  // TNsot — number of tile-parts
        if (isot >= num_tiles) throw std::runtime_error("jpx: SOT tile index out of range");
        tile_part_order.push_back(isot);

        bool truncated = false;
        for (;;) {
            if (r.Remaining() < 2) { truncated = true; break; }
            const std::uint16_t m = ReadMarker(r);
            if (m == kSOD) break;
            if (r.Remaining() < 2) { truncated = true; break; }
            const std::uint16_t lm = r.U16();
            if (lm < 2) throw std::runtime_error("jpx: invalid tile-part marker length");
            const std::size_t mend = r.pos() + (static_cast<std::size_t>(lm) - 2);
            if (mend > r.size()) { truncated = true; break; }
            Reader seg(cs.data() + r.pos(), mend - r.pos());
            if (m == kPPT) {
                const int z = seg.U8();
                const auto body = seg.SpanFrom(seg.pos(), seg.size());
                ppt_parts[isot].emplace_back(z, std::vector<std::byte>(body.begin(), body.end()));
            } else {
                // COD/COC/QCD/QCC/RGN/POC override the main header for this
                // tile; PLT and COM are informational.
                ParseParamMarker(m, seg, ncomp, tile_markers[isot]);
            }
            r.SeekTo(mend);
        }
        if (truncated) break;

        const std::size_t data_start = r.pos();
        std::size_t tp_end;
        if (psot != 0) {
            tp_end = std::min<std::size_t>(sot_start + psot, r.size());
        } else {
            // Psot == 0: the last tile-part, whose data runs to EOC.
            tp_end = r.size();
            if (tp_end >= data_start + 2 && static_cast<std::uint8_t>(cs[tp_end - 2]) == 0xFF &&
                static_cast<std::uint8_t>(cs[tp_end - 1]) == 0xD9) {
                tp_end -= 2;
            }
        }
        if (tp_end < data_start) tp_end = data_start;

        std::vector<std::byte>& dst = image.tiles[isot].data;
        dst.insert(dst.end(), cs.begin() + static_cast<std::ptrdiff_t>(data_start),
                   cs.begin() + static_cast<std::ptrdiff_t>(tp_end));

        r.SeekTo(tp_end);
        if (r.Remaining() < 2) break;
        const std::uint16_t nm = r.U16();
        if (nm == kSOT) continue;
        break;  // EOC, or trailing garbage after the last tile-part
    }

    // Packed packet headers. PPM (Annex A.7.4) holds, for every tile-part in
    // codestream order, a 4-byte length Nppm followed by that many header
    // bytes; PPT (Annex A.7.5) holds one tile's headers directly.
    if (!ppm_parts.empty()) {
        const std::vector<std::byte> ppm = JoinIndexed(ppm_parts);
        std::size_t pos = 0;
        for (const std::uint16_t isot : tile_part_order) {
            if (pos + 4 > ppm.size()) break;
            std::uint32_t n = 0;
            for (int i = 0; i < 4; ++i) n = (n << 8) | static_cast<std::uint8_t>(ppm[pos + static_cast<std::size_t>(i)]);
            pos += 4;
            const std::size_t end = std::min<std::size_t>(pos + n, ppm.size());
            Tile& tile = image.tiles[isot];
            tile.packed_headers = true;
            tile.headers.insert(tile.headers.end(), ppm.begin() + static_cast<std::ptrdiff_t>(pos),
                                ppm.begin() + static_cast<std::ptrdiff_t>(end));
            pos = end;
        }
    }
    for (std::size_t t = 0; t < image.tiles.size(); ++t) {
        if (!ppt_parts[t].empty()) {
            image.tiles[t].packed_headers = true;
            image.tiles[t].headers = JoinIndexed(ppt_parts[t]);
        }
        image.tiles[t].params = ResolveParams(*mainh, tile_markers[t], ncomp);
    }
    return image;
}

namespace {

// Box header — ISO/IEC 15444-1 Annex I.4 (Table I.1): LBox(4) TBox(4), with
// an 8-byte XLBox extension when LBox == 1, or "extends to end of file" when
// LBox == 0.
struct BoxHeader {
    std::uint32_t type;
    std::size_t content_len;
};

BoxHeader ReadBoxHeader(Reader& r) {
    const std::uint32_t lbox = r.U32();
    const std::uint32_t tbox = r.U32();
    if (lbox == 1) {
        const std::uint64_t xlbox = (static_cast<std::uint64_t>(r.U32()) << 32) | r.U32();
        if (xlbox < 16) throw std::runtime_error("jpx: invalid JP2 box XLBox length");
        return BoxHeader{tbox, static_cast<std::size_t>(xlbox - 16)};
    }
    if (lbox == 0) return BoxHeader{tbox, r.Remaining()};
    if (lbox < 8) throw std::runtime_error("jpx: invalid JP2 box LBox length");
    return BoxHeader{tbox, static_cast<std::size_t>(lbox - 8)};
}

constexpr std::uint32_t FourCc(char a, char b, char c, char d) {
    return (static_cast<std::uint32_t>(static_cast<std::uint8_t>(a)) << 24) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(b)) << 16) |
           (static_cast<std::uint32_t>(static_cast<std::uint8_t>(c)) << 8) |
           static_cast<std::uint32_t>(static_cast<std::uint8_t>(d));
}

constexpr std::uint32_t kBoxSignature = FourCc('j', 'P', ' ', ' ');
constexpr std::uint32_t kBoxJp2Header = FourCc('j', 'p', '2', 'h');
constexpr std::uint32_t kBoxColr = FourCc('c', 'o', 'l', 'r');
constexpr std::uint32_t kBoxPclr = FourCc('p', 'c', 'l', 'r');
constexpr std::uint32_t kBoxCmap = FourCc('c', 'm', 'a', 'p');
constexpr std::uint32_t kBoxCdef = FourCc('c', 'd', 'e', 'f');
constexpr std::uint32_t kBoxCodestream = FourCc('j', 'p', '2', 'c');

// Colour space of an embedded ICC profile, from its header's data-colour-
// space signature (ICC.1, bytes 16..19): 1 gray, 3 RGB, 4 CMYK, -1 other.
int IccSpace(Reader colr) {
    if (colr.Remaining() < 20) return -1;
    colr.Skip(16);
    const std::uint32_t sig = colr.U32();
    if (sig == FourCc('G', 'R', 'A', 'Y')) return 1;
    if (sig == FourCc('R', 'G', 'B', ' ')) return 3;
    if (sig == FourCc('C', 'M', 'Y', 'K')) return 4;
    return -1;
}

// The `jp2h` superbox's colour sub-boxes — Annex I.5.3: `colr` (I.5.3.3),
// `pclr` (I.5.3.4), `cmap` (I.5.3.5), `cdef` (I.5.3.6). Only the first `colr`
// is used (later ones are alternatives, Annex I.5.3.3).
void ParseJp2Header(std::span<const std::byte> content, Jp2Info& info) {
    Reader r(content.data(), content.size());
    bool have_colr = false;
    while (r.Remaining() >= 8) {
        const BoxHeader sub = ReadBoxHeader(r);
        const std::size_t start = r.pos();
        const std::size_t end = start + sub.content_len;
        if (end > r.size()) throw std::runtime_error("jpx: JP2 sub-box runs past jp2h end");
        Reader b(content.data() + start, sub.content_len);

        if (sub.type == kBoxColr && !have_colr && b.Remaining() >= 3) {
            have_colr = true;
            const std::uint8_t meth = b.U8();
            b.U8();  // PREC
            b.U8();  // APPROX
            if (meth == 1 && b.Remaining() >= 4) {
                info.enum_cs = static_cast<int>(b.U32());
            } else if (meth == 2 || meth == 3) {
                info.icc_space = IccSpace(b);
            }
        } else if (sub.type == kBoxPclr && b.Remaining() >= 3) {
            const std::uint16_t ne = b.U16();
            const std::uint8_t npc = b.U8();
            info.palette.resize(npc);
            for (auto& col : info.palette) {
                const std::uint8_t bi = b.U8();
                col.bit_depth = (bi & 0x7F) + 1;
                col.is_signed = (bi & 0x80) != 0;
                col.values.reserve(ne);
            }
            for (std::uint16_t e = 0; e < ne; ++e) {
                for (auto& col : info.palette) {
                    const int bytes = (col.bit_depth + 7) / 8;
                    std::int32_t v = 0;
                    for (int k = 0; k < bytes; ++k) v = (v << 8) | b.U8();
                    col.values.push_back(v);
                }
            }
        } else if (sub.type == kBoxCmap) {
            while (b.Remaining() >= 4) {
                Jp2Info::ChannelMap m{};
                m.component = b.U16();
                m.use_palette = b.U8() == 1;
                m.palette_column = b.U8();
                info.channel_map.push_back(m);
            }
        } else if (sub.type == kBoxCdef && b.Remaining() >= 2) {
            const std::uint16_t n = b.U16();
            for (std::uint16_t i = 0; i < n && b.Remaining() >= 6; ++i) {
                Jp2Info::ChannelDef d{};
                d.channel = b.U16();
                d.type = b.U16();
                d.assoc = b.U16();
                info.channel_defs.push_back(d);
            }
        }
        r.SeekTo(end);
    }
}

}  // namespace

// Walk a JP2 file's top-level boxes — ISO/IEC 15444-1 Annex I.
Jp2Info Jp2Parse(std::span<const std::byte> jp2) {
    Reader r(jp2.data(), jp2.size());

    // Signature box (Annex I.5.1, Table I.2): LBox=0x0000000C, TBox='jP  ',
    // content = 0x0D0A870A.
    if (r.Remaining() < 12) throw std::runtime_error("jpx: truncated JP2 signature box");
    const BoxHeader sig = ReadBoxHeader(r);
    if (sig.type != kBoxSignature || sig.content_len != 4) {
        throw std::runtime_error("jpx: missing or malformed JP2 signature box");
    }
    if (r.U32() != 0x0D0A870A) throw std::runtime_error("jpx: invalid JP2 signature box content");

    Jp2Info info;
    bool found = false;
    while (r.Remaining() >= 8) {
        const BoxHeader box = ReadBoxHeader(r);
        const std::size_t start = r.pos();
        // A codestream box cut short (a truncated file) still decodes as far
        // as its data goes.
        const std::size_t end = std::min(start + box.content_len, r.size());
        if (box.type == kBoxJp2Header) {
            ParseJp2Header(r.SpanFrom(start, end), info);
        } else if (box.type == kBoxCodestream && !found) {
            info.codestream = r.SpanFrom(start, end);
            found = true;
        }
        r.SeekTo(end);
    }
    if (!found) throw std::runtime_error("jpx: no jp2c (codestream) box found");
    return info;
}

std::span<const std::byte> Jp2FindCodestream(std::span<const std::byte> jp2, int* out_enum_cs) {
    const Jp2Info info = Jp2Parse(jp2);
    if (out_enum_cs && info.enum_cs >= 0) *out_enum_cs = info.enum_cs;
    return info.codestream;
}

namespace {

// Thrown when packet data runs out; the tile decodes what it has so far.
struct PacketDataExhausted {};

// Packet-header bit reader with bit-stuffing — ISO/IEC 15444-1 Annex B.10.1.
// Bits are read MSB-first. After a 0xFF byte the following byte contributes
// only its low 7 bits (its MSB is a stuff bit, so no 0xFFxx sequence in a
// packet header looks like a marker).
class PacketBitReader {
public:
    PacketBitReader(const std::uint8_t* p, std::size_t len) : p_(p), len_(len) {}

    int ReadBit() {
        if (bits_left_ == 0) Load();
        --bits_left_;
        return (cur_ >> bits_left_) & 1;
    }

    std::uint32_t ReadBits(int n) {
        std::uint32_t v = 0;
        for (int i = 0; i < n; ++i) v = (v << 1) | static_cast<std::uint32_t>(ReadBit());
        return v;
    }

    // Finish the header at a byte boundary. A header never ends on 0xFF: the
    // byte carrying the stuff bit that follows it belongs to the header too
    // (Annex B.10.1).
    void Align() {
        if (last_ == 0xFF) Load();
        bits_left_ = 0;
    }

    // Bytes consumed so far; after Align() the offset of what follows.
    std::size_t BytePos() const { return pos_; }

private:
    void Load() {
        // Reading well past the end means the packet is cut off.
        if (pos_ > len_ + 8) throw PacketDataExhausted{};
        const std::uint8_t b = (pos_ < len_) ? p_[pos_] : 0xFF;
        ++pos_;
        if (last_ == 0xFF) {
            cur_ = b & 0x7F;
            bits_left_ = 7;
        } else {
            cur_ = b;
            bits_left_ = 8;
        }
        last_ = b;
    }

    const std::uint8_t* p_;
    std::size_t len_;
    std::size_t pos_ = 0;
    std::uint8_t cur_ = 0;
    int bits_left_ = 0;
    std::uint8_t last_ = 0x00;
};

// Hierarchical tag tree over a w*h grid of leaves — ISO/IEC 15444-1 Annex
// B.10.2. A pyramid of nodes is built (each level ceil(w/2)*ceil(h/2) of the
// one below, down to a 1*1 root); a leaf's value is decoded by walking
// root->leaf, each node carrying a running lower bound. Node state is retained
// between calls so successive queries (rising thresholds for the same leaf, or
// later quality layers) resume rather than restart.
class TagTree {
public:
    TagTree(int w, int h) {
        int lw = w, lh = h;
        std::size_t total = 0;
        for (;;) {
            offsets_.push_back(total);
            level_w_.push_back(lw);
            total += static_cast<std::size_t>(lw) * static_cast<std::size_t>(lh);
            if (lw <= 1 && lh <= 1) break;
            lw = (lw + 1) / 2;
            lh = (lh + 1) / 2;
        }
        nodes_.assign(total, Node{});
        levels_ = static_cast<int>(offsets_.size());
    }

    // Decode whether leaf (lx,ly)'s value is below `threshold` (Annex B.10.2).
    bool Decode(PacketBitReader& r, int lx, int ly, int threshold) {
        int low = 0;
        for (int level = levels_ - 1; level >= 0; --level) {
            Node& node = nodes_[offsets_[static_cast<std::size_t>(level)] +
                                 static_cast<std::size_t>((ly >> level)) * level_w_[static_cast<std::size_t>(level)] +
                                 (lx >> level)];
            if (low > node.low) node.low = low; else low = node.low;
            while (low < threshold && low < node.value) {
                if (r.ReadBit()) node.value = low; else ++low;
            }
            node.low = low;
        }
        return nodes_[static_cast<std::size_t>(ly) * level_w_[0] + lx].value < threshold;
    }

    // Fully resolve a leaf's value (used for the zero-bit-plane count): raise
    // the threshold until the value is pinned down.
    int DecodeValue(PacketBitReader& r, int lx, int ly) {
        int t = 0;
        while (!Decode(r, lx, ly, t + 1)) {
            if (++t > 74) throw PacketDataExhausted{};  // no real image has that many bit-planes
        }
        return t;
    }

private:
    struct Node { int value = (1 << 30); int low = 0; };
    std::vector<Node> nodes_;
    std::vector<std::size_t> offsets_;
    std::vector<int> level_w_;
    int levels_ = 0;
};

// Decode the number of coding passes for a newly-included code-block —
// ISO/IEC 15444-1 Annex B.10.6, Table B.4.
int DecodeNumPasses(PacketBitReader& r) {
    if (r.ReadBit() == 0) return 1;
    if (r.ReadBit() == 0) return 2;
    const std::uint32_t v = r.ReadBits(2);
    if (v < 3) return 3 + static_cast<int>(v);
    const std::uint32_t w = r.ReadBits(5);
    if (w < 31) return 6 + static_cast<int>(w);
    return 37 + static_cast<int>(r.ReadBits(7));
}

// floor(log2(n)) for n >= 1 — the code-block segment-length field width
// (Annex B.10.7).
int FloorLog2(int n) {
    int b = 0;
    while (n > 1) {
        n >>= 1;
        ++b;
    }
    return b;
}

}  // namespace

// Test-only helper: fully decode a `w`x`h`-leaf hierarchical tag tree (Annex
// B.10.2) from a packed, MSB-first, bit-stuffed bitstream, returning each
// leaf's resolved value in row-major order.
std::vector<int> TagTreeDecodeAll(std::span<const std::uint8_t> bits, int w, int h) {
    PacketBitReader r(bits.data(), bits.size());
    TagTree tree(w, h);
    std::vector<int> out;
    out.reserve(static_cast<std::size_t>(w) * static_cast<std::size_t>(h));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) out.push_back(tree.DecodeValue(r, x, y));
    }
    return out;
}

namespace {

// Ceiling / floor division for the geometry formulas of Annex B (operands
// may be negative in the subband formula, Eq B-15).
std::int64_t CeilDiv64(std::int64_t num, std::int64_t den) {
    std::int64_t q = num / den;
    if ((num % den != 0) && ((num < 0) == (den < 0))) ++q;
    return q;
}
std::int64_t FloorDiv64(std::int64_t num, std::int64_t den) {
    std::int64_t q = num / den;
    if ((num % den != 0) && ((num < 0) != (den < 0))) --q;
    return q;
}

// One codeword segment of a code-block — Annex D.4.1 and B.10.7.2: the run
// of coding passes between two terminations of the arithmetic coder (or of
// the raw bit packing in bypass mode).
struct Segment {
    std::vector<std::uint8_t> data;
    int passes = 0;
    int max_passes = 0;
};

struct CodeBlock {
    std::int64_t x0, y0, x1, y1;   // subband coordinates
    bool included = false;
    int zero_bitplanes = 0;
    int lblock = 3;
    std::vector<Segment> segs;
};

// The code-blocks of one subband that fall in one precinct, with that
// precinct's inclusion and zero-bit-plane tag trees (Annex B.6, B.10.2).
struct PrecinctBand {
    int nbx = 0, nby = 0;
    std::vector<CodeBlock> blocks;   // row-major nbx * nby
    std::optional<TagTree> incl, zbp;
};

struct Band {
    int orient = 0;                  // 0 LL, 1 HL, 2 LH, 3 HH
    std::int64_t x0, y0, x1, y1;     // Eq B-15
};

struct Resolution {
    std::int64_t x0, y0, x1, y1;     // Eq B-14
    int ppx = 15, ppy = 15;
    int pw = 0, ph = 0;              // precincts across / down
    int cbw = 6, cbh = 6;            // effective code-block exponents (B.7)
    std::vector<Band> bands;
    std::vector<std::vector<PrecinctBand>> precincts;  // [precinct][band]
};

struct TileComponent {
    std::int64_t x0, y0, x1, y1;     // Eq B-12
    std::vector<Resolution> res;
};

// Set up the resolution / subband / precinct / code-block structure of one
// tile-component — ISO/IEC 15444-1 Annex B.5-B.7.
TileComponent BuildTileComponent(const Tile& tile, const Component& comp, const CodingStyle& cs) {
    TileComponent tc;
    tc.x0 = CeilDiv64(tile.x0, comp.dx);
    tc.y0 = CeilDiv64(tile.y0, comp.dy);
    tc.x1 = CeilDiv64(tile.x1, comp.dx);
    tc.y1 = CeilDiv64(tile.y1, comp.dy);
    const int nl = cs.levels;
    tc.res.resize(static_cast<std::size_t>(nl) + 1);
    for (int r = 0; r <= nl; ++r) {
        Resolution& R = tc.res[static_cast<std::size_t>(r)];
        const int n = nl - r;
        R.x0 = CeilDiv64(tc.x0, std::int64_t{1} << n);
        R.y0 = CeilDiv64(tc.y0, std::int64_t{1} << n);
        R.x1 = CeilDiv64(tc.x1, std::int64_t{1} << n);
        R.y1 = CeilDiv64(tc.y1, std::int64_t{1} << n);
        R.ppx = cs.ppx[static_cast<std::size_t>(r)];
        R.ppy = cs.ppy[static_cast<std::size_t>(r)];
        R.pw = (R.x1 > R.x0) ? static_cast<int>(CeilDiv64(R.x1, std::int64_t{1} << R.ppx) -
                                                FloorDiv64(R.x0, std::int64_t{1} << R.ppx)) : 0;
        R.ph = (R.y1 > R.y0) ? static_cast<int>(CeilDiv64(R.y1, std::int64_t{1} << R.ppy) -
                                                FloorDiv64(R.y0, std::int64_t{1} << R.ppy)) : 0;
        // Code-blocks never straddle a precinct boundary (Annex B.7).
        R.cbw = std::min(cs.cb_w_exp, r == 0 ? R.ppx : R.ppx - 1);
        R.cbh = std::min(cs.cb_h_exp, r == 0 ? R.ppy : R.ppy - 1);

        auto make_band = [&](int orient, int xob, int yob) {
            const int nb = (r == 0) ? nl : nl - r + 1;
            Band b;
            b.orient = orient;
            if (nb == 0) {
                b.x0 = tc.x0; b.y0 = tc.y0; b.x1 = tc.x1; b.y1 = tc.y1;
            } else {
                const std::int64_t half = std::int64_t{1} << (nb - 1);
                const std::int64_t full = std::int64_t{1} << nb;
                b.x0 = CeilDiv64(tc.x0 - half * xob, full);
                b.y0 = CeilDiv64(tc.y0 - half * yob, full);
                b.x1 = CeilDiv64(tc.x1 - half * xob, full);
                b.y1 = CeilDiv64(tc.y1 - half * yob, full);
            }
            R.bands.push_back(b);
        };
        if (r == 0) {
            make_band(0, 0, 0);
        } else {
            make_band(1, 1, 0);
            make_band(2, 0, 1);
            make_band(3, 1, 1);
        }

        const std::size_t nprec = static_cast<std::size_t>(R.pw) * static_cast<std::size_t>(R.ph);
        if (nprec > (std::size_t{1} << 24)) throw std::runtime_error("jpx: too many precincts");
        R.precincts.resize(nprec);
        const std::int64_t prc_x_base = FloorDiv64(R.x0, std::int64_t{1} << R.ppx);
        const std::int64_t prc_y_base = FloorDiv64(R.y0, std::int64_t{1} << R.ppy);
        for (std::size_t k = 0; k < nprec; ++k) {
            const std::int64_t i = static_cast<std::int64_t>(k % static_cast<std::size_t>(R.pw));
            const std::int64_t j = static_cast<std::int64_t>(k / static_cast<std::size_t>(R.pw));
            // Precinct in resolution coordinates, then in subband coordinates
            // (halved for the detail subbands of r > 0).
            std::int64_t px0 = (prc_x_base + i) << R.ppx;
            std::int64_t py0 = (prc_y_base + j) << R.ppy;
            std::int64_t px1 = px0 + (std::int64_t{1} << R.ppx);
            std::int64_t py1 = py0 + (std::int64_t{1} << R.ppy);
            if (r > 0) { px0 >>= 1; py0 >>= 1; px1 >>= 1; py1 >>= 1; }
            for (const Band& b : R.bands) {
                PrecinctBand pb;
                const std::int64_t bx0 = std::max(px0, b.x0), by0 = std::max(py0, b.y0);
                const std::int64_t bx1 = std::min(px1, b.x1), by1 = std::min(py1, b.y1);
                if (bx0 < bx1 && by0 < by1) {
                    const std::int64_t cbx0 = FloorDiv64(bx0, std::int64_t{1} << R.cbw);
                    const std::int64_t cby0 = FloorDiv64(by0, std::int64_t{1} << R.cbh);
                    const std::int64_t cbx1 = CeilDiv64(bx1, std::int64_t{1} << R.cbw);
                    const std::int64_t cby1 = CeilDiv64(by1, std::int64_t{1} << R.cbh);
                    pb.nbx = static_cast<int>(cbx1 - cbx0);
                    pb.nby = static_cast<int>(cby1 - cby0);
                    pb.blocks.resize(static_cast<std::size_t>(pb.nbx) * static_cast<std::size_t>(pb.nby));
                    for (int v = 0; v < pb.nby; ++v) {
                        for (int u = 0; u < pb.nbx; ++u) {
                            CodeBlock& cb = pb.blocks[static_cast<std::size_t>(v) * static_cast<std::size_t>(pb.nbx) +
                                                      static_cast<std::size_t>(u)];
                            cb.x0 = std::max((cbx0 + u) << R.cbw, bx0);
                            cb.y0 = std::max((cby0 + v) << R.cbh, by0);
                            cb.x1 = std::min((cbx0 + u + 1) << R.cbw, bx1);
                            cb.y1 = std::min((cby0 + v + 1) << R.cbh, by1);
                        }
                    }
                    pb.incl.emplace(pb.nbx, pb.nby);
                    pb.zbp.emplace(pb.nbx, pb.nby);
                }
                R.precincts[k].push_back(std::move(pb));
            }
        }
    }
    return tc;
}

// Capacity of codeword segment `index` in coding passes — Annex D.4.1 and
// Table D.9: one pass per segment when every pass is terminated; in bypass
// mode the first ten passes form one arithmetic-coded segment, after which
// raw (SPP+MRP) and arithmetic (CUP) segments alternate; otherwise a single
// segment holds every pass.
int SegmentCapacity(int cbstyle, std::size_t index) {
    if (cbstyle & kCbTermAll) return 1;
    if (cbstyle & kCbBypass) {
        if (index == 0) return 10;
        return (index % 2 == 1) ? 2 : 1;
    }
    return 1 << 20;
}

struct PacketRef {
    int layer, res, comp, precinct;
    std::int64_t x, y;   // reference-grid position (position-driven orders)
};

// Order of the packets of one tile — ISO/IEC 15444-1 Annex B.12. Each
// progression order is a lexicographic order on (layer, resolution,
// component, precinct position); the position-driven orders (RPCL, PCRL,
// CPRL) place a precinct at its upper-left corner on the reference grid,
// with a precinct that starts before the tile placed at the tile's corner
// (Annex B.12.1.3-B.12.1.5). Progression order changes (POC, Annex A.6.6)
// split the packets into volumes, each with its own order; a packet already
// emitted by an earlier volume is not repeated.
std::vector<PacketRef> PacketOrder(const Tile& tile, const std::vector<Component>& comps,
                                   const std::vector<TileComponent>& tcs) {
    const TileParams& p = tile.params;
    const std::size_t ncomp = tcs.size();

    // Every (component, resolution, precinct) with its position.
    struct Prec { int comp, res, precinct; std::int64_t x, y; };
    std::vector<std::vector<std::vector<Prec>>> precs(ncomp);
    for (std::size_t c = 0; c < ncomp; ++c) {
        const TileComponent& tc = tcs[c];
        const int nl = static_cast<int>(tc.res.size()) - 1;
        precs[c].resize(tc.res.size());
        for (int r = 0; r <= nl; ++r) {
            const Resolution& R = tc.res[static_cast<std::size_t>(r)];
            const int n = nl - r;
            const std::int64_t base_x = FloorDiv64(R.x0, std::int64_t{1} << R.ppx);
            const std::int64_t base_y = FloorDiv64(R.y0, std::int64_t{1} << R.ppy);
            const bool misaligned_x = (R.x0 % (std::int64_t{1} << R.ppx)) != 0;
            const bool misaligned_y = (R.y0 % (std::int64_t{1} << R.ppy)) != 0;
            for (int k = 0; k < R.pw * R.ph; ++k) {
                const int i = k % R.pw;
                const int j = k / R.pw;
                const std::int64_t sx = ((base_x + i) << R.ppx) * comps[c].dx << n;
                const std::int64_t sy = ((base_y + j) << R.ppy) * comps[c].dy << n;
                Prec pr{static_cast<int>(c), r, k,
                        (i == 0 && misaligned_x) ? static_cast<std::int64_t>(tile.x0) : sx,
                        (j == 0 && misaligned_y) ? static_cast<std::int64_t>(tile.y0) : sy};
                precs[c][static_cast<std::size_t>(r)].push_back(pr);
            }
        }
    }

    std::vector<std::vector<std::vector<int>>> next_layer(ncomp);  // packets emitted per precinct
    for (std::size_t c = 0; c < ncomp; ++c) {
        next_layer[c].resize(precs[c].size());
        for (std::size_t r = 0; r < precs[c].size(); ++r) next_layer[c][r].assign(precs[c][r].size(), 0);
    }

    std::vector<PacketRef> order;
    auto volume = [&](int prog, int rs, int re, int cs, int ce, int le) {
        std::vector<PacketRef> v;
        for (std::size_t c = static_cast<std::size_t>(std::max(cs, 0)); c < ncomp && static_cast<int>(c) < ce; ++c) {
            for (std::size_t r = static_cast<std::size_t>(std::max(rs, 0));
                 r < precs[c].size() && static_cast<int>(r) < re; ++r) {
                for (const Prec& pr : precs[c][r]) {
                    int& next = next_layer[c][r][static_cast<std::size_t>(pr.precinct)];
                    for (int l = next; l < std::min(le, p.layers); ++l) {
                        v.push_back(PacketRef{l, pr.res, pr.comp, pr.precinct, pr.x, pr.y});
                    }
                    next = std::max(next, std::min(le, p.layers));
                }
            }
        }
        auto key = [prog](const PacketRef& a) -> std::array<std::int64_t, 5> {
            switch (prog) {
                case 0: return {a.layer, a.res, a.comp, a.precinct, 0};    // LRCP
                case 1: return {a.res, a.layer, a.comp, a.precinct, 0};    // RLCP
                case 2: return {a.res, a.y, a.x, a.comp, a.layer};         // RPCL
                case 3: return {a.y, a.x, a.comp, a.res, a.layer};         // PCRL
                default: return {a.comp, a.y, a.x, a.res, a.layer};        // CPRL
            }
        };
        std::stable_sort(v.begin(), v.end(), [&](const PacketRef& a, const PacketRef& b) { return key(a) < key(b); });
        order.insert(order.end(), v.begin(), v.end());
    };

    for (const ProgressionChange& poc : p.pocs) {
        volume(poc.order, poc.res_start, poc.res_end, poc.comp_start, poc.comp_end, poc.layer_end);
    }
    // Whatever the POC volumes left out follows in the default order.
    volume(p.progression, 0, 1 << 30, 0, 1 << 30, p.layers);
    return order;
}

// Tier-2: read every packet of a tile and attach the code-block data to the
// code-blocks — ISO/IEC 15444-1 Annex B.9/B.10. Headers come from the tile
// bitstream, or from the packed headers (PPM/PPT) when present.
void ReadPackets(const Tile& tile, const std::vector<Component>& comps, std::vector<TileComponent>& tcs) {
    const TileParams& p = tile.params;
    const auto* body = reinterpret_cast<const std::uint8_t*>(tile.data.data());
    const std::size_t body_len = tile.data.size();
    const auto* hdr = tile.packed_headers ? reinterpret_cast<const std::uint8_t*>(tile.headers.data()) : body;
    const std::size_t hdr_len = tile.packed_headers ? tile.headers.size() : body_len;
    std::size_t body_pos = 0;
    std::size_t packed_pos = 0;
    std::size_t& hdr_pos = tile.packed_headers ? packed_pos : body_pos;

    struct Pending { CodeBlock* blk; std::size_t seg; std::size_t len; };
    std::vector<Pending> pending;

    for (const PacketRef& pk : PacketOrder(tile, comps, tcs)) {
        if (body_pos >= body_len && (!tile.packed_headers || hdr_pos >= hdr_len)) break;
        const int cbstyle = p.coding[static_cast<std::size_t>(pk.comp)].cbstyle;
        Resolution& R = tcs[static_cast<std::size_t>(pk.comp)].res[static_cast<std::size_t>(pk.res)];
        std::vector<PrecinctBand>& prec = R.precincts[static_cast<std::size_t>(pk.precinct)];

        // SOP marker segment (Annex A.8.1): 0xFF91, Lsop = 4, Nsop.
        if (p.sop && body_pos + 6 <= body_len && body[body_pos] == 0xFF && body[body_pos + 1] == 0x91) {
            body_pos += 6;
        }

        pending.clear();
        PacketBitReader br(hdr + std::min(hdr_pos, hdr_len), hdr_len - std::min(hdr_pos, hdr_len));
        if (br.ReadBit() == 1) {
            for (PrecinctBand& pb : prec) {
                for (int by = 0; by < pb.nby; ++by) {
                    for (int bx = 0; bx < pb.nbx; ++bx) {
                        CodeBlock& blk = pb.blocks[static_cast<std::size_t>(by) * static_cast<std::size_t>(pb.nbx) +
                                                   static_cast<std::size_t>(bx)];
                        bool contributes;
                        if (!blk.included) {
                            // First inclusion via the tag tree at threshold
                            // layer+1 (Annex B.10.4).
                            contributes = pb.incl->Decode(br, bx, by, pk.layer + 1);
                            if (contributes) {
                                blk.included = true;
                                blk.zero_bitplanes = pb.zbp->DecodeValue(br, bx, by);
                            }
                        } else {
                            contributes = br.ReadBit() == 1;
                        }
                        if (!contributes) continue;
                        int newpasses = DecodeNumPasses(br);
                        while (br.ReadBit() == 1) {
                            if (++blk.lblock > 32) throw PacketDataExhausted{};
                        }
                        // One length per codeword segment the new passes touch
                        // (Annex B.10.7.2).
                        if (blk.segs.empty() || blk.segs.back().passes >= blk.segs.back().max_passes) {
                            blk.segs.push_back(Segment{{}, 0, SegmentCapacity(cbstyle, blk.segs.size())});
                        }
                        while (newpasses > 0) {
                            Segment& seg = blk.segs.back();
                            const int take = std::min(seg.max_passes - seg.passes, newpasses);
                            const int nbits = blk.lblock + FloorLog2(take);
                            if (nbits > 32) throw PacketDataExhausted{};
                            const std::size_t len = br.ReadBits(nbits);
                            seg.passes += take;
                            pending.push_back(Pending{&blk, blk.segs.size() - 1, len});
                            newpasses -= take;
                            if (newpasses > 0) {
                                blk.segs.push_back(Segment{{}, 0, SegmentCapacity(cbstyle, blk.segs.size())});
                            }
                        }
                    }
                }
            }
        }
        br.Align();
        hdr_pos = std::min(hdr_pos + br.BytePos(), hdr_len);

        // EPH marker (Annex A.8.2) closes the header.
        if (p.eph && hdr_pos + 2 <= hdr_len && hdr[hdr_pos] == 0xFF && hdr[hdr_pos + 1] == 0x92) hdr_pos += 2;

        for (const Pending& pd : pending) {
            const std::size_t avail = body_len - std::min(body_pos, body_len);
            const std::size_t n = std::min(pd.len, avail);
            auto& dst = pd.blk->segs[pd.seg].data;
            dst.insert(dst.end(), body + body_pos, body + body_pos + n);
            body_pos += pd.len;
        }
        if (body_pos > body_len) break;  // the rest of the tile is cut off
    }
}

// Raw (bypass) bit reader for the lazy coding passes — Annex D.6: bits MSB
// first, and after a 0xFF byte only 7 bits of the next byte are data.
class RawDecoder {
public:
    RawDecoder(const std::uint8_t* d, std::size_t n) : d_(d), n_(n) {}
    int Decode() {
        if (ct_ == 0) {
            if (c_ == 0xFF) {
                const std::uint8_t b = At(pos_);
                if (b > 0x8F) {
                    c_ = 0xFF;
                    ct_ = 8;
                } else {
                    c_ = b;
                    ++pos_;
                    ct_ = 7;
                }
            } else {
                c_ = At(pos_);
                ++pos_;
                ct_ = 8;
            }
        }
        --ct_;
        return (c_ >> ct_) & 1;
    }

private:
    std::uint8_t At(std::size_t i) const { return i < n_ ? d_[i] : 0xFF; }
    const std::uint8_t* d_;
    std::size_t n_;
    std::size_t pos_ = 0;
    std::uint32_t c_ = 0;
    int ct_ = 0;
};

// ZC (zero-coding) context label — ISO/IEC 15444-1 Annex D, Tables D.1-D.3.
// `h`/`v`/`d` are the counts of significant horizontal, vertical, and
// diagonal neighbours (0-2, 0-2, 0-4 respectively).
int ZcContext(int orient, int h, int v, int d) {
    switch (orient) {
        case 0:  // LL — Table D.1
        case 2:  // LH — Table D.1
            if (h == 2) return 8;
            if (h == 1) {
                if (v >= 1) return 7;
                if (d >= 1) return 6;
                return 5;
            }
            if (v == 2) return 4;
            if (v == 1) return 3;
            if (d >= 2) return 2;
            if (d == 1) return 1;
            return 0;
        case 1:  // HL — Table D.2 (H and V swapped relative to D.1)
            if (v == 2) return 8;
            if (v == 1) {
                if (h >= 1) return 7;
                if (d >= 1) return 6;
                return 5;
            }
            if (h == 2) return 4;
            if (h == 1) return 3;
            if (d >= 2) return 2;
            if (d == 1) return 1;
            return 0;
        default: {  // HH — Table D.3
            const int hv = h + v;
            if (d >= 3) return 8;
            if (d == 2) return (hv >= 1) ? 7 : 6;
            if (d == 1) {
                if (hv >= 2) return 5;
                if (hv == 1) return 4;
                return 3;
            }
            if (hv >= 2) return 2;
            if (hv == 1) return 1;
            return 0;
        }
    }
}

// EBCOT bit-plane coder state for one code-block sample — Annex D.
struct SampleState {
    bool sig = false;
    bool sign = false;
    std::int32_t mag = 0;
    bool visited = false;
    bool refined_once = false;
    int last_plane = 0;   // bit-plane of the last bit this sample received
};

// Decode one code-block — ISO/IEC 15444-1 Annex D. Returns w*h coefficients
// in "doubled" units, row-major: 2*|q| + 2^p for a significant sample (p =
// the lowest bit-plane decoded, so the extra term is the mid-point of the
// remaining uncertainty interval, Annex E.1), signed; 0 for an insignificant
// one. With region of interest (Annex H, Maxshift) the magnitudes are
// already scaled back.
//
// `mb` is the subband's number of magnitude bit-planes Mb = epsilon_b + G - 1
// (Eq E-2). The first coded pass is a cleanup pass on bit-plane
// Mb + roi_shift - 1 - zero_bitplanes (Annex B.10.5, D.3).
std::vector<std::int32_t> DecodeCodeBlock(const CodeBlock& blk, int orient, int mb, int roi_shift, int cbstyle) {
    const int w = static_cast<int>(blk.x1 - blk.x0);
    const int h = static_cast<int>(blk.y1 - blk.y0);
    std::vector<std::int32_t> out(static_cast<std::size_t>(w) * static_cast<std::size_t>(h), 0);
    int num_passes = 0;
    for (const Segment& s : blk.segs) num_passes += s.passes;
    if (!blk.included || num_passes == 0 || w <= 0 || h <= 0) return out;

    std::array<MqContext, 19> ctx{};
    auto reset_contexts = [&ctx] {
        // Initial context states — ISO/IEC 15444-1 Table D.7: the all-zero-
        // neighbour ZC context, the run-length context and UNIFORM start
        // elsewhere than index 0.
        ctx.fill(MqContext{});
        ctx[0].index = 4;
        ctx[17].index = 3;
        ctx[18].index = 46;
    };
    reset_contexts();

    const bool vsc = (cbstyle & kCbVsc) != 0;
    std::vector<SampleState> state(static_cast<std::size_t>(w) * static_cast<std::size_t>(h));
    auto idx = [w](int x, int y) { return static_cast<std::size_t>(y) * static_cast<std::size_t>(w) + static_cast<std::size_t>(x); };
    // Neighbourhood maps with a one-sample border, so the context lookups
    // need no bounds checks: `sigp` is 1 for a significant sample, `sgnp`
    // its sign contribution (+1 positive, -1 negative, 0 insignificant).
    const std::size_t stride = static_cast<std::size_t>(w) + 2;
    std::vector<std::uint8_t> sigp(stride * (static_cast<std::size_t>(h) + 2), 0);
    std::vector<std::int8_t> sgnp(sigp.size(), 0);
    auto pidx = [stride](int x, int y) { return static_cast<std::size_t>(y + 1) * stride + static_cast<std::size_t>(x + 1); };
    auto mark = [&](int x, int y, bool negative) {
        sigp[pidx(x, y)] = 1;
        sgnp[pidx(x, y)] = negative ? -1 : 1;
    };
    // In vertically causal mode the stripe below a stripe's last row counts
    // as insignificant (Annex D.7).
    auto below_visible = [vsc](int y) { return !(vsc && (y % 4) == 3); };

    int seg_index = -1;
    int seg_left = 0;
    bool seg_raw = false;
    std::optional<MqDecoder> mq;
    std::optional<RawDecoder> raw;
    auto mq_bit = [&](int c) { return mq->Decode(ctx[static_cast<std::size_t>(c)]); };

    auto sign_bit = [&](int x, int y) -> bool {
        const std::size_t c = pidx(x, y);
        const int hc = std::clamp(sgnp[c - 1] + sgnp[c + 1], -1, 1);
        const int vc = std::clamp(sgnp[c - stride] + (below_visible(y) ? sgnp[c + stride] : 0), -1, 1);
        // Table D.4: context label and XOR bit from the neighbour signs.
        int sc_ctx, xorbit;
        if (hc == 1) {
            xorbit = 0;
            sc_ctx = (vc == 1) ? 13 : (vc == 0) ? 12 : 11;
        } else if (hc == 0) {
            xorbit = (vc == -1) ? 1 : 0;
            sc_ctx = (vc == 0) ? 9 : 10;
        } else {
            xorbit = 1;
            sc_ctx = (vc == 1) ? 11 : (vc == 0) ? 12 : 13;
        }
        return (mq_bit(sc_ctx) ^ xorbit) != 0;
    };

    auto counts = [&](int x, int y, int& hh, int& vv, int& dd) {
        const std::uint8_t* up = &sigp[pidx(x, y) - stride];
        const std::uint8_t* mid = up + stride;
        hh = mid[-1] + mid[1];
        vv = up[0];
        dd = up[-1] + up[1];
        if (below_visible(y)) {
            const std::uint8_t* down = mid + stride;
            vv += down[0];
            dd += down[-1] + down[1];
        }
    };

    auto mr_context = [&](int x, int y) {
        if (state[idx(x, y)].refined_once) return 16;
        int hh, vv, dd;
        counts(x, y, hh, vv, dd);
        return (hh + vv + dd == 0) ? 14 : 15;
    };

    int plane = mb + roi_shift - 1 - blk.zero_bitplanes;
    for (int pass = 0; pass < num_passes && plane >= 0; ++pass) {
        // 0 = cleanup, 1 = significance propagation, 2 = magnitude refinement.
        const int type = (pass == 0) ? 0 : ((pass - 1) % 3 == 0 ? 1 : ((pass - 1) % 3 == 1 ? 2 : 0));
        const bool raw_pass = (cbstyle & kCbBypass) && pass >= 10 && type != 0;

        if (seg_left == 0) {
            // Next codeword segment: restart the arithmetic decoder (contexts
            // carry over) or the raw reader (Annex D.4.1).
            do {
                ++seg_index;
            } while (static_cast<std::size_t>(seg_index) < blk.segs.size() &&
                     blk.segs[static_cast<std::size_t>(seg_index)].passes == 0);
            if (static_cast<std::size_t>(seg_index) >= blk.segs.size()) break;
            const Segment& s = blk.segs[static_cast<std::size_t>(seg_index)];
            seg_left = s.passes;
            seg_raw = raw_pass;
            if (raw_pass) raw.emplace(s.data.data(), s.data.size());
            else mq.emplace(s.data.data(), s.data.size());
        }
        if (raw_pass != seg_raw) break;  // segment boundaries disagree with the pass types

        // The "visited" flag is reset once per bit-plane, before its
        // significance pass (and before the lone first cleanup pass).
        if (pass == 0 || type == 1) {
            for (auto& s : state) s.visited = false;
        }

        if (type == 1) {  // significance propagation (Annex D.3.1)
            for (int y0 = 0; y0 < h; y0 += 4) {
                for (int x = 0; x < w; ++x) {
                    for (int y = y0; y < std::min(y0 + 4, h); ++y) {
                        SampleState& s = state[idx(x, y)];
                        if (s.sig) continue;
                        int hh, vv, dd;
                        counts(x, y, hh, vv, dd);
                        if (hh + vv + dd == 0) continue;
                        s.visited = true;
                        const int bit = raw_pass ? raw->Decode() : mq_bit(ZcContext(orient, hh, vv, dd));
                        if (bit) {
                            s.sig = true;
                            s.mag |= (1 << plane);
                            s.last_plane = plane;
                            s.sign = raw_pass ? (raw->Decode() != 0) : sign_bit(x, y);
                            mark(x, y, s.sign);
                        }
                    }
                }
            }
        } else if (type == 2) {  // magnitude refinement (Annex D.3.3)
            for (int y0 = 0; y0 < h; y0 += 4) {
                for (int x = 0; x < w; ++x) {
                    for (int y = y0; y < std::min(y0 + 4, h); ++y) {
                        SampleState& s = state[idx(x, y)];
                        if (!s.sig || s.visited) continue;
                        const int bit = raw_pass ? raw->Decode() : mq_bit(mr_context(x, y));
                        s.mag |= (bit << plane);
                        s.last_plane = plane;
                        s.refined_once = true;
                        s.visited = true;
                    }
                }
            }
        } else {  // cleanup (Annex D.3.4)
            for (int y0 = 0; y0 < h; y0 += 4) {
                const int sh = std::min(4, h - y0);
                for (int x = 0; x < w; ++x) {
                    int start = 0;
                    bool run = (sh == 4);
                    if (run) {
                        for (int dy = 0; dy < 4 && run; ++dy) {
                            const SampleState& s = state[idx(x, y0 + dy)];
                            int hh, vv, dd;
                            counts(x, y0 + dy, hh, vv, dd);
                            if (s.sig || s.visited || hh + vv + dd != 0) run = false;
                        }
                    }
                    if (run) {
                        // Run-length coding (Annex D.3.4): one bit for "all
                        // four stay insignificant", else the position of the
                        // first significant sample.
                        if (mq_bit(17) == 0) continue;
                        const int k = (mq_bit(18) << 1) | mq_bit(18);
                        SampleState& s = state[idx(x, y0 + k)];
                        s.sig = true;
                        s.mag |= (1 << plane);
                        s.last_plane = plane;
                        s.sign = sign_bit(x, y0 + k);
                        mark(x, y0 + k, s.sign);
                        start = k + 1;
                    }
                    for (int dy = start; dy < sh; ++dy) {
                        const int y = y0 + dy;
                        SampleState& s = state[idx(x, y)];
                        if (s.sig || s.visited) continue;
                        int hh, vv, dd;
                        counts(x, y, hh, vv, dd);
                        if (mq_bit(ZcContext(orient, hh, vv, dd))) {
                            s.sig = true;
                            s.mag |= (1 << plane);
                            s.last_plane = plane;
                            s.sign = sign_bit(x, y);
                            mark(x, y, s.sign);
                        }
                    }
                }
            }
            // Segmentation symbol 1010 after each cleanup pass (Annex D.5).
            if (cbstyle & kCbSegSym) {
                for (int i = 0; i < 4; ++i) mq_bit(18);
            }
        }

        if (cbstyle & kCbReset) reset_contexts();
        if (type == 0) --plane;
        --seg_left;
    }

    // Reconstruction (Annex E.1) in doubled units: the mid-point of what the
    // sample's own last bit-plane left uncertain. Maxshift ROI (Annex H.1):
    // a magnitude of at least 2^s belongs to the region and is scaled down.
    for (std::size_t i = 0; i < state.size(); ++i) {
        const SampleState& s = state[i];
        if (!s.sig) continue;
        std::int64_t m = s.mag;
        int p = s.last_plane;
        if (roi_shift > 0 && m >= (std::int64_t{1} << roi_shift)) {
            m >>= roi_shift;
            p -= roi_shift;
        }
        const std::int64_t v = 2 * m + (std::int64_t{1} << std::max(p, 0));
        out[i] = static_cast<std::int32_t>(s.sign ? -v : v);
    }
    return out;
}

// Exponent and mantissa of one subband's quantization step — Annex A.6.4 /
// E.1. Styles 0 (none) and 2 (expounded) carry one entry per subband in
// resolution-major order; style 1 (derived) carries only the LL entry and
// derives the rest by Eq E-5.
SubbandQuant SubbandStep(const QuantStyle& q, int r, int orient) {
    if (q.style == 1) {
        return SubbandQuant{(r == 0) ? q.steps[0].exponent : q.steps[0].exponent - r + 1, q.steps[0].mantissa};
    }
    const std::size_t qi = (r == 0) ? 0 : static_cast<std::size_t>(3 * (r - 1) + orient);
    return q.steps[std::min(qi, q.steps.size() - 1)];
}

// Synthesise a tile-component from its subband arrays — ISO/IEC 15444-1
// Annex F.3.2 (2D_SR): at each resolution, interleave the lower resolution
// and the three detail subbands on the resolution's own coordinates
// (2D_INTERLEAVE: a sample at even absolute x and y is low-pass in both
// directions), then filter the rows and the columns with the parity of the
// resolution's origin.
template <typename T, typename Fn>
std::vector<T> Synthesize(const TileComponent& tc, std::vector<std::vector<std::vector<T>>>& bands, Fn idwt1d) {
    std::vector<T> cur = std::move(bands[0][0]);
    for (std::size_t r = 1; r < tc.res.size(); ++r) {
        const Resolution& R = tc.res[r];
        const Resolution& L = tc.res[r - 1];
        const std::int64_t w = R.x1 - R.x0, h = R.y1 - R.y0;
        const std::int64_t lw = L.x1 - L.x0;
        std::vector<T> out(static_cast<std::size_t>(std::max<std::int64_t>(w, 0) * std::max<std::int64_t>(h, 0)), T{});
        if (w <= 0 || h <= 0) {
            cur = std::move(out);
            continue;
        }
        const Band* bd[4] = {nullptr, &R.bands[0], &R.bands[1], &R.bands[2]};
        auto fetch = [&](int orient, std::int64_t bx, std::int64_t by) -> T {
            if (orient == 0) {
                const std::int64_t lx = bx - L.x0, ly = by - L.y0;
                if (lx < 0 || ly < 0 || lx >= lw || ly >= L.y1 - L.y0) return T{};
                return cur[static_cast<std::size_t>(ly * lw + lx)];
            }
            const Band& b = *bd[orient];
            const std::int64_t bw = b.x1 - b.x0;
            const std::int64_t lx = bx - b.x0, ly = by - b.y0;
            if (lx < 0 || ly < 0 || lx >= bw || ly >= b.y1 - b.y0) return T{};
            return bands[r][static_cast<std::size_t>(orient - 1)][static_cast<std::size_t>(ly * bw + lx)];
        };
        for (std::int64_t y = 0; y < h; ++y) {
            const std::int64_t ay = R.y0 + y;
            const bool ylow = (ay & 1) == 0;
            for (std::int64_t x = 0; x < w; ++x) {
                const std::int64_t ax = R.x0 + x;
                const bool xlow = (ax & 1) == 0;
                const int orient = xlow ? (ylow ? 0 : 2) : (ylow ? 1 : 3);
                out[static_cast<std::size_t>(y * w + x)] = fetch(orient, FloorDiv64(ax, 2), FloorDiv64(ay, 2));
            }
        }
        // Rows, then columns (HOR_SR then VER_SR, Annex F.3.2).
        std::vector<T> line;
        for (std::int64_t y = 0; y < h; ++y) {
            line.assign(out.begin() + y * w, out.begin() + (y + 1) * w);
            idwt1d(line, (R.x0 & 1) != 0);
            std::copy(line.begin(), line.end(), out.begin() + y * w);
        }
        line.resize(static_cast<std::size_t>(h));
        for (std::int64_t x = 0; x < w; ++x) {
            for (std::int64_t y = 0; y < h; ++y) line[static_cast<std::size_t>(y)] = out[static_cast<std::size_t>(y * w + x)];
            idwt1d(line, (R.y0 & 1) != 0);
            for (std::int64_t y = 0; y < h; ++y) out[static_cast<std::size_t>(y * w + x)] = line[static_cast<std::size_t>(y)];
        }
        cur = std::move(out);
    }
    return cur;
}

// One decoded component of the whole image, samples as unsigned values in
// [0, 2^bit_depth - 1] (signed components are offset by 2^(bit_depth-1)).
struct Plane {
    std::int64_t x0 = 0, y0 = 0;   // first sample on the component grid
    int w = 0, h = 0;
    int dx = 1, dy = 1;
    int bit_depth = 8;
    std::vector<std::int32_t> v;
};

// Decode one tile into the component planes — tier-2, tier-1,
// dequantization (Annex E), inverse DWT (Annex F), inverse multiple-component
// transform and DC level shift (Annex G).
void DecodeTile(const Image& image, const Tile& tile, std::vector<Plane>& planes) {
    const TileParams& p = tile.params;
    const std::size_t ncomp = image.components.size();
    std::vector<TileComponent> tcs;
    tcs.reserve(ncomp);
    for (std::size_t c = 0; c < ncomp; ++c) {
        tcs.push_back(BuildTileComponent(tile, image.components[c], p.coding[c]));
    }
    try {
        ReadPackets(tile, image.components, tcs);
    } catch (const PacketDataExhausted&) {
        // Truncated tile: decode the code-block data read so far.
    }

    std::vector<std::vector<std::int32_t>> ints(ncomp);
    std::vector<std::vector<double>> reals(ncomp);
    for (std::size_t c = 0; c < ncomp; ++c) {
        const TileComponent& tc = tcs[c];
        const CodingStyle& cs = p.coding[c];
        const QuantStyle& q = p.quant[c];
        const Component& comp = image.components[c];
        const bool reversible = cs.wavelet == Wavelet::Reversible53;
        std::vector<std::vector<std::vector<std::int32_t>>> ibands(tc.res.size());
        std::vector<std::vector<std::vector<double>>> rbands(tc.res.size());
        for (std::size_t r = 0; r < tc.res.size(); ++r) {
            const Resolution& R = tc.res[r];
            ibands[r].resize(R.bands.size());
            rbands[r].resize(R.bands.size());
            for (std::size_t b = 0; b < R.bands.size(); ++b) {
                const Band& band = R.bands[b];
                const std::int64_t bw = band.x1 - band.x0, bh = band.y1 - band.y0;
                const std::size_t area = (bw > 0 && bh > 0) ? static_cast<std::size_t>(bw * bh) : 0;
                const SubbandQuant step = SubbandStep(q, static_cast<int>(r), band.orient);
                const int mb = step.exponent + q.guard_bits - 1;
                // Step size Delta_b = (1 + mu/2^11) * 2^(R_b - eps_b), R_b =
                // bit depth + log2 gain (Eq E-3/E-4; gains LL 0, HL/LH 1, HH 2).
                const int gain = (band.orient == 0) ? 0 : (band.orient == 3) ? 2 : 1;
                const double delta = (1.0 + step.mantissa / 2048.0) *
                                     std::ldexp(1.0, comp.bit_depth + gain - step.exponent);
                if (reversible) ibands[r][b].assign(area, 0);
                else rbands[r][b].assign(area, 0.0);
                for (const auto& prec : R.precincts) {
                    const PrecinctBand& pb = prec[b];
                    for (const CodeBlock& blk : pb.blocks) {
                        if (!blk.included) continue;
                        const std::vector<std::int32_t> coeffs =
                            DecodeCodeBlock(blk, band.orient, mb, p.roi_shift[c], cs.cbstyle);
                        const std::int64_t cw = blk.x1 - blk.x0;
                        for (std::int64_t y = blk.y0; y < blk.y1; ++y) {
                            for (std::int64_t x = blk.x0; x < blk.x1; ++x) {
                                const std::int32_t v2 = coeffs[static_cast<std::size_t>((y - blk.y0) * cw + (x - blk.x0))];
                                const std::size_t k = static_cast<std::size_t>((y - band.y0) * bw + (x - band.x0));
                                if (reversible) {
                                    // Doubled units back to the integer index.
                                    ibands[r][b][k] = (v2 < 0) ? -((-v2) / 2) : v2 / 2;
                                } else {
                                    rbands[r][b][k] = static_cast<double>(v2) * 0.5 * delta;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (reversible) {
            ints[c] = Synthesize(tc, ibands, [](std::vector<std::int32_t>& s, bool odd) { Idwt53_1d(s, odd); });
        } else {
            reals[c] = Synthesize(tc, rbands, [](std::vector<double>& s, bool odd) { Idwt97_1d(s, odd); });
        }
    }

    // Inverse multiple-component transform on components 0..2 (Annex G):
    // RCT for reversible components, ICT for irreversible ones.
    if (p.mct && ncomp >= 3 && tcs[0].x1 - tcs[0].x0 == tcs[1].x1 - tcs[1].x0 &&
        tcs[0].x1 - tcs[0].x0 == tcs[2].x1 - tcs[2].x0 && tcs[0].y1 - tcs[0].y0 == tcs[1].y1 - tcs[1].y0 &&
        tcs[0].y1 - tcs[0].y0 == tcs[2].y1 - tcs[2].y0) {
        const bool rev = p.coding[0].wavelet == Wavelet::Reversible53 &&
                         p.coding[1].wavelet == Wavelet::Reversible53 &&
                         p.coding[2].wavelet == Wavelet::Reversible53;
        const bool irr = p.coding[0].wavelet == Wavelet::Irreversible97 &&
                         p.coding[1].wavelet == Wavelet::Irreversible97 &&
                         p.coding[2].wavelet == Wavelet::Irreversible97;
        if (rev) {
            for (std::size_t i = 0; i < ints[0].size(); ++i) {
                // Eq G-7..G-9: planes are (Y, Ub, Vr).
                const std::int32_t y = ints[0][i], u = ints[1][i], v = ints[2][i];
                const std::int32_t g = y - FloorDiv(u + v, 4);
                ints[0][i] = v + g;
                ints[1][i] = g;
                ints[2][i] = u + g;
            }
        } else if (irr) {
            for (std::size_t i = 0; i < reals[0].size(); ++i) {
                // Eq G-6.
                const double y = reals[0][i], cb = reals[1][i], cr = reals[2][i];
                reals[0][i] = y + 1.402 * cr;
                reals[1][i] = y - 0.344136 * cb - 0.714136 * cr;
                reals[2][i] = y + 1.772 * cb;
            }
        }
    }

    // DC level shift and clamp (Annex G.1.2), then place the tile-component
    // into its image plane.
    for (std::size_t c = 0; c < ncomp; ++c) {
        const TileComponent& tc = tcs[c];
        const Component& comp = image.components[c];
        Plane& pl = planes[c];
        const std::int64_t w = tc.x1 - tc.x0, h = tc.y1 - tc.y0;
        if (w <= 0 || h <= 0) continue;
        const std::int32_t half = 1 << (comp.bit_depth - 1);
        const std::int32_t maxv = (1 << comp.bit_depth) - 1;
        const bool reversible = p.coding[c].wavelet == Wavelet::Reversible53;
        for (std::int64_t y = 0; y < h; ++y) {
            const std::int64_t py = tc.y0 + y - pl.y0;
            if (py < 0 || py >= pl.h) continue;
            for (std::int64_t x = 0; x < w; ++x) {
                const std::int64_t px = tc.x0 + x - pl.x0;
                if (px < 0 || px >= pl.w) continue;
                const std::size_t i = static_cast<std::size_t>(y * w + x);
                const std::int64_t v = reversible ? ints[c][i] : std::llround(reals[c][i]);
                // Unsigned samples are level-shifted by +2^(B-1); signed ones
                // are kept centred and offset the same way for output.
                pl.v[static_cast<std::size_t>(py * pl.w + px)] =
                    static_cast<std::int32_t>(std::clamp<std::int64_t>(v + half, 0, maxv));
            }
        }
    }
}

enum class ColourModel { Gray, Rgb, Ycc, Cmyk };

}  // namespace

}  // namespace detail

DecodedImage Decode(std::span<const std::byte> input) {
    if (input.empty()) {
        throw std::runtime_error("jpx::Decode: empty input");
    }

    // Framing detect — ISO/IEC 15444-1 Annex A.4.1 (raw codestream, starts
    // with SOC 0xFF4F) or Annex I.5.1 (JP2 file, starts with the 12-byte
    // signature box).
    detail::Jp2Info jp2;
    bool boxed = false;
    if (input.size() >= 2 && static_cast<std::uint8_t>(input[0]) == 0xFF &&
        static_cast<std::uint8_t>(input[1]) == 0x4F) {
        jp2.codestream = input;
    } else if (input.size() >= 12) {
        jp2 = detail::Jp2Parse(input);
        boxed = true;
    } else {
        throw std::runtime_error("jpx::Decode: not a JPEG 2000 codestream or JP2 file");
    }

    const detail::Image image = detail::ParseCodestream(jp2.codestream);
    const std::size_t ncomp = image.components.size();

    // Component planes on their own (possibly sub-sampled) grids (Annex B.2).
    std::vector<detail::Plane> planes(ncomp);
    const std::int64_t xsiz = static_cast<std::int64_t>(image.x0) + image.width;
    const std::int64_t ysiz = static_cast<std::int64_t>(image.y0) + image.height;
    for (std::size_t c = 0; c < ncomp; ++c) {
        const detail::Component& comp = image.components[c];
        detail::Plane& pl = planes[c];
        pl.dx = comp.dx;
        pl.dy = comp.dy;
        pl.bit_depth = comp.bit_depth;
        pl.x0 = detail::CeilDiv64(image.x0, comp.dx);
        pl.y0 = detail::CeilDiv64(image.y0, comp.dy);
        pl.w = static_cast<int>(detail::CeilDiv64(xsiz, comp.dx) - pl.x0);
        pl.h = static_cast<int>(detail::CeilDiv64(ysiz, comp.dy) - pl.y0);
        // Areas no tile covers (missing tile data) stay at the zero level.
        pl.v.assign(static_cast<std::size_t>(pl.w) * static_cast<std::size_t>(pl.h),
                    comp.is_signed ? (1 << (comp.bit_depth - 1)) : 0);
    }
    for (const detail::Tile& tile : image.tiles) {
        if (tile.data.empty()) continue;
        detail::DecodeTile(image, tile, planes);
    }

    // Channels: components, or palette columns selected by the cmap box
    // (Annex I.5.3.4/I.5.3.5).
    std::vector<detail::Plane> channels;
    if (boxed && !jp2.palette.empty() && !jp2.channel_map.empty()) {
        for (const auto& m : jp2.channel_map) {
            if (static_cast<std::size_t>(m.component) >= ncomp) {
                throw std::runtime_error("jpx: cmap refers to a missing component");
            }
            const detail::Plane& src = planes[static_cast<std::size_t>(m.component)];
            if (!m.use_palette) {
                channels.push_back(src);
                continue;
            }
            if (static_cast<std::size_t>(m.palette_column) >= jp2.palette.size()) {
                throw std::runtime_error("jpx: cmap refers to a missing palette column");
            }
            const auto& col = jp2.palette[static_cast<std::size_t>(m.palette_column)];
            detail::Plane out = src;
            out.bit_depth = col.bit_depth;
            const std::int32_t last = static_cast<std::int32_t>(col.values.size()) - 1;
            for (auto& v : out.v) {
                const std::int32_t e = std::clamp(v, 0, std::max(last, 0));
                std::int32_t pv = col.values.empty() ? 0 : col.values[static_cast<std::size_t>(e)];
                if (col.is_signed) pv += 1 << (col.bit_depth - 1);
                v = pv;
            }
            channels.push_back(std::move(out));
        }
    } else {
        channels = std::move(planes);
    }

    // Colour model — from the colr box when present (Table I.10 enumerated
    // spaces, or the ICC profile's colour space), else from the channel count.
    detail::ColourModel model;
    const int ec = jp2.enum_cs;
    if (ec == 12) model = detail::ColourModel::Cmyk;
    else if (ec == 0 || ec == 15 || ec == 17) model = detail::ColourModel::Gray;
    else if (ec == 1 || ec == 3 || ec == 4 || ec == 18 || ec == 24) model = detail::ColourModel::Ycc;
    else if (ec >= 0) model = detail::ColourModel::Rgb;
    else if (jp2.icc_space == 1) model = detail::ColourModel::Gray;
    else if (jp2.icc_space == 3) model = detail::ColourModel::Rgb;
    else if (jp2.icc_space == 4) model = detail::ColourModel::Cmyk;
    else model = (channels.size() >= 4) ? detail::ColourModel::Cmyk
               : (channels.size() == 3) ? detail::ColourModel::Rgb
               : detail::ColourModel::Gray;
    std::size_t ncolour = (model == detail::ColourModel::Gray) ? 1 : (model == detail::ColourModel::Cmyk) ? 4 : 3;

    // Channel roles — cdef (Annex I.5.3.6) when present: colour channels by
    // association, opacity channels as alpha; else the first channels in
    // order.
    std::vector<int> colour(ncolour, -1);
    int alpha = -1;
    if (boxed && !jp2.channel_defs.empty()) {
        for (const auto& d : jp2.channel_defs) {
            if (d.channel < 0 || static_cast<std::size_t>(d.channel) >= channels.size()) continue;
            if (d.type == 0 && d.assoc >= 1 && static_cast<std::size_t>(d.assoc) <= ncolour) {
                colour[static_cast<std::size_t>(d.assoc - 1)] = d.channel;
            } else if ((d.type == 1 || d.type == 2) && alpha < 0) {
                alpha = d.channel;
            }
        }
    }
    for (std::size_t i = 0, next = 0; i < ncolour; ++i) {
        if (colour[i] >= 0) continue;
        while (next < channels.size() && (static_cast<int>(next) == alpha ||
                                          std::find(colour.begin(), colour.end(), static_cast<int>(next)) != colour.end())) {
            ++next;
        }
        colour[i] = (next < channels.size()) ? static_cast<int>(next++) : -1;
    }
    if (colour[0] < 0) throw std::runtime_error("jpx::Decode: no colour channel");
    for (int& ch : colour) {
        if (ch < 0) {
            // Too few channels for the declared space: fall back to grey.
            model = detail::ColourModel::Gray;
            ncolour = 1;
            break;
        }
    }

    DecodedImage out;
    out.width = image.width;
    out.height = image.height;
    out.components = 4;
    const std::size_t npix = static_cast<std::size_t>(image.width) * static_cast<std::size_t>(image.height);
    out.pixels.assign(npix * 4, std::byte{0xFF});
    if (alpha >= 0) out.alpha.assign(npix, 0xFF);

    // Sample of channel `ch` at image pixel (x, y): the component sample
    // whose grid cell covers the reference-grid point (Annex B.2). The
    // column and row of each pixel are precomputed per channel.
    std::vector<std::vector<std::size_t>> col_of(channels.size()), row_of(channels.size());
    for (std::size_t ch = 0; ch < channels.size(); ++ch) {
        const detail::Plane& pl = channels[ch];
        col_of[ch].resize(image.width);
        row_of[ch].resize(image.height);
        for (std::int64_t x = 0; x < image.width; ++x) {
            col_of[ch][static_cast<std::size_t>(x)] = static_cast<std::size_t>(
                std::clamp<std::int64_t>(detail::FloorDiv64(image.x0 + x, pl.dx) - pl.x0, 0, pl.w - 1));
        }
        for (std::int64_t y = 0; y < image.height; ++y) {
            row_of[ch][static_cast<std::size_t>(y)] = static_cast<std::size_t>(
                std::clamp<std::int64_t>(detail::FloorDiv64(image.y0 + y, pl.dy) - pl.y0, 0, pl.h - 1) * pl.w);
        }
    }
    auto sample = [&](int ch, std::int64_t x, std::int64_t y) -> std::int32_t {
        const auto c = static_cast<std::size_t>(ch);
        return channels[c].v[row_of[c][static_cast<std::size_t>(y)] + col_of[c][static_cast<std::size_t>(x)]];
    };
    auto max_of = [&](int ch) { return (1 << channels[static_cast<std::size_t>(ch)].bit_depth) - 1; };
    // Scale a [0, max] sample to 8 bits, rounding.
    auto to8 = [](std::int64_t v, std::int64_t maxv) -> std::uint8_t {
        if (maxv == 255) return static_cast<std::uint8_t>(v);
        return static_cast<std::uint8_t>((v * 255 + maxv / 2) / maxv);
    };

    for (std::int64_t y = 0; y < image.height; ++y) {
        for (std::int64_t x = 0; x < image.width; ++x) {
            const std::size_t o = static_cast<std::size_t>(y * image.width + x);
            std::uint8_t rgb[3];
            switch (model) {
                case detail::ColourModel::Gray: {
                    const std::uint8_t g = to8(sample(colour[0], x, y), max_of(colour[0]));
                    rgb[0] = rgb[1] = rgb[2] = g;
                    break;
                }
                case detail::ColourModel::Rgb:
                    for (int k = 0; k < 3; ++k) rgb[k] = to8(sample(colour[k], x, y), max_of(colour[k]));
                    break;
                case detail::ColourModel::Ycc: {
                    // YCbCr to RGB (sYCC, IEC 61966-2-1 Amd 1): chroma is
                    // centred on 2^(B-1).
                    const std::int64_t maxv = max_of(colour[0]);
                    const double yy = sample(colour[0], x, y);
                    const double cb = sample(colour[1], x, y) - (max_of(colour[1]) + 1) / 2.0;
                    const double cr = sample(colour[2], x, y) - (max_of(colour[2]) + 1) / 2.0;
                    const double v[3] = {yy + 1.402 * cr, yy - 0.344136 * cb - 0.714136 * cr, yy + 1.772 * cb};
                    for (int k = 0; k < 3; ++k) {
                        rgb[k] = to8(std::clamp<std::int64_t>(std::llround(v[k]), 0, maxv), maxv);
                    }
                    break;
                }
                case detail::ColourModel::Cmyk: {
                    // CMYK to RGB as OpenJPEG's color_cmyk_to_rgb: R = 255 *
                    // (1 - C) * (1 - K), truncated.
                    double f[4];
                    for (int k = 0; k < 4; ++k) {
                        f[k] = 1.0 - static_cast<double>(sample(colour[static_cast<std::size_t>(k)], x, y)) /
                                         max_of(colour[static_cast<std::size_t>(k)]);
                    }
                    for (int k = 0; k < 3; ++k) rgb[k] = static_cast<std::uint8_t>(255.0 * f[k] * f[3]);
                    break;
                }
            }
            out.pixels[o * 4 + 0] = static_cast<std::byte>(rgb[0]);
            out.pixels[o * 4 + 1] = static_cast<std::byte>(rgb[1]);
            out.pixels[o * 4 + 2] = static_cast<std::byte>(rgb[2]);
            if (alpha >= 0) out.alpha[o] = to8(sample(alpha, x, y), max_of(alpha));
        }
    }
    return out;
}

}  // namespace foundation::jpx

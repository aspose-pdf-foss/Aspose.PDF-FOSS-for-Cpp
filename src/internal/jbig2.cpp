// foundation/jbig2 — JBIG2 decoder per ITU-T T.88 (PDF /JBIG2Decode).
//
// Decodes the embedded-stream form PDF uses (no file header; the
// /JBIG2Globals segments first, then the page's segments):
//   - generic regions, arithmetic (GBTEMPLATE 0-3, AT pixels, TPGDON)
//     and MMR (T.6), including the unknown-length form of an immediate
//     generic region (§7.2.7);
//   - generic refinement regions (§6.3), standalone and inside symbol
//     dictionaries and text regions;
//   - symbol dictionaries (§6.5) and text regions (§6.4), arithmetic and
//     Huffman coded, with refinement/aggregate coding;
//   - pattern dictionaries (§6.7) and halftone regions (§6.6);
//   - standard Huffman tables B.1-B.15 and custom tables (§7.4.13);
//   - intermediate regions (kept for later refinement), all region
//     combination operators, page striping with an unknown page height
//     and end-of-stripe segments (§7.4.8/§7.4.10).
// A stream that carries several pages decodes its first page.
//
// Algorithm sources:
//   - MQ decoder: T.88 Annex E (identical to T.82 §E.1).
//   - Context templates: T.88 §6.2.5.3 (generic), §6.3.5.3 (refinement).
//   - Arithmetic integer decoding: T.88 Annex A.
//   - Huffman tables and code assignment: T.88 Annex B.

#include "jbig2.hpp"

#include "ccitt.hpp"

#include <algorithm>
#include <cstring>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace foundation::jbig2 {

namespace {

struct QeEntry {
    std::uint16_t qe;
    std::uint8_t  nmps;
    std::uint8_t  nlps;
    std::uint8_t  swtch;  // not 'switch' — reserved keyword
};

#include "jbig2_data.inc"

}

namespace {

[[noreturn]] void Fail(const std::string& what) {
    throw std::invalid_argument("jbig2: " + what);
}

std::uint32_t ReadU32BE(const std::byte* p) {
    return (static_cast<std::uint32_t>(std::to_integer<std::uint8_t>(p[0])) << 24) |
           (static_cast<std::uint32_t>(std::to_integer<std::uint8_t>(p[1])) << 16) |
           (static_cast<std::uint32_t>(std::to_integer<std::uint8_t>(p[2])) <<  8) |
           (static_cast<std::uint32_t>(std::to_integer<std::uint8_t>(p[3])) <<  0);
}

std::uint16_t ReadU16BE(const std::byte* p) {
    return static_cast<std::uint16_t>(
        (std::to_integer<std::uint8_t>(p[0]) << 8) | std::to_integer<std::uint8_t>(p[1]));
}

std::uint8_t U8(std::span<const std::byte> s, std::size_t i) {
    if (i >= s.size()) Fail("truncated segment data");
    return std::to_integer<std::uint8_t>(s[i]);
}

std::uint32_t U32(std::span<const std::byte> s, std::size_t i) {
    if (i + 4 > s.size()) Fail("truncated segment data");
    return ReadU32BE(s.data() + i);
}

std::uint16_t U16(std::span<const std::byte> s, std::size_t i) {
    if (i + 2 > s.size()) Fail("truncated segment data");
    return ReadU16BE(s.data() + i);
}

// --- MQ decoder (T.88 Annex E) ---

struct MQState {
    std::uint8_t mps = 0;    // the more probable symbol
    std::uint8_t index = 0;  // Qe table state, 0..46
};

class MQDecoder {
public:
    MQDecoder() = default;
    explicit MQDecoder(std::span<const std::byte> input) { Init(input); }

    // INITDEC (Figure E.20).
    void Init(std::span<const std::byte> input) {
        p_ = input.data();
        end_ = p_ + input.size();
        b_ = (p_ < end_) ? std::to_integer<std::uint8_t>(*p_++) : 0xFFu;
        c_ = static_cast<std::uint32_t>(b_) << 16;
        ByteIn();
        c_ <<= 7;
        ct_ -= 7;
        a_ = 0x8000;
    }

    // DECODE (Figure E.19) with MPS_EXCHANGE / LPS_EXCHANGE.
    int Decode(MQState& s) {
        const QeEntry& qe = kQeTable[s.index];
        a_ -= qe.qe;
        int d;
        if ((c_ >> 16) < qe.qe) {
            if (a_ < qe.qe) {
                d = s.mps;
                s.index = qe.nmps;
            } else {
                d = 1 - s.mps;
                if (qe.swtch) s.mps = static_cast<std::uint8_t>(1 - s.mps);
                s.index = qe.nlps;
            }
            a_ = qe.qe;
            Renormalise();
        } else {
            c_ -= static_cast<std::uint32_t>(qe.qe) << 16;
            if ((a_ & 0x8000) == 0) {
                if (a_ < qe.qe) {
                    d = 1 - s.mps;
                    if (qe.swtch) s.mps = static_cast<std::uint8_t>(1 - s.mps);
                    s.index = qe.nlps;
                } else {
                    d = s.mps;
                    s.index = qe.nmps;
                }
                Renormalise();
            } else {
                d = s.mps;
            }
        }
        return d;
    }

private:
    // BYTEIN (Figure E.22), with 0xFF stuffing.
    void ByteIn() {
        if (b_ == 0xFFu) {
            const std::uint8_t b1 = (p_ < end_) ? std::to_integer<std::uint8_t>(*p_) : 0xFFu;
            if (b1 > 0x8Fu) {
                c_ += 0xFF00u;
                ct_ = 8;
            } else {
                b_ = b1;
                ++p_;
                c_ += static_cast<std::uint32_t>(b_) << 9;
                ct_ = 7;
            }
        } else {
            b_ = (p_ < end_) ? std::to_integer<std::uint8_t>(*p_++) : 0xFFu;
            c_ += static_cast<std::uint32_t>(b_) << 8;
            ct_ = 8;
        }
    }

    // RENORMD (Figure E.21).
    void Renormalise() {
        do {
            if (ct_ == 0) ByteIn();
            a_ <<= 1;
            c_ <<= 1;
            --ct_;
        } while ((a_ & 0x8000) == 0);
    }

    std::uint32_t c_ = 0, a_ = 0;
    int ct_ = 0;
    std::uint8_t b_ = 0;
    const std::byte* p_ = nullptr;
    const std::byte* end_ = nullptr;
};

// --- Bitmaps (1 = black, MSB-first rows) ---

struct Bitmap {
    int width = 0;
    int height = 0;
    std::vector<std::byte> bits;
    int stride() const { return (width + 7) / 8; }
};

Bitmap MakeBitmap(int w, int h, int fill) {
    if (w < 0 || h < 0 || static_cast<std::int64_t>(w) * h > (std::int64_t{1} << 31)) {
        Fail("bitmap too large");
    }
    Bitmap b;
    b.width = w;
    b.height = h;
    b.bits.assign(static_cast<std::size_t>((w + 7) / 8) * static_cast<std::size_t>(h),
                  fill ? std::byte{0xFFu} : std::byte{0x00u});
    return b;
}

inline int BmGet(const Bitmap& b, int x, int y) {
    if (x < 0 || x >= b.width || y < 0 || y >= b.height) return 0;
    const auto byte = std::to_integer<std::uint8_t>(
        b.bits[static_cast<std::size_t>(y) * static_cast<std::size_t>(b.stride()) + static_cast<std::size_t>(x / 8)]);
    return (byte >> (7 - (x % 8))) & 1;
}

inline void BmSet(Bitmap& b, int x, int y, int v) {
    const std::size_t idx = static_cast<std::size_t>(y) * static_cast<std::size_t>(b.stride()) + static_cast<std::size_t>(x / 8);
    const auto byte = std::to_integer<std::uint8_t>(b.bits[idx]);
    const std::uint8_t mask = static_cast<std::uint8_t>(0x80u >> (x % 8));
    b.bits[idx] = std::byte{static_cast<std::uint8_t>(v ? (byte | mask) : (byte & ~mask))};
}

// Combine `src` into `dst` at (dx, dy) — §6.4.5 / §7.4.8.5 combination
// operators: 0 OR, 1 AND, 2 XOR, 3 XNOR, 4 REPLACE.
void Combine(Bitmap& dst, const Bitmap& src, int dx, int dy, int op) {
    for (int y = 0; y < src.height; ++y) {
        const int ty = dy + y;
        if (ty < 0 || ty >= dst.height) continue;
        for (int x = 0; x < src.width; ++x) {
            const int tx = dx + x;
            if (tx < 0 || tx >= dst.width) continue;
            const int s = BmGet(src, x, y);
            const int d = BmGet(dst, tx, ty);
            int r;
            switch (op) {
                case 0: r = d | s; break;
                case 1: r = d & s; break;
                case 2: r = d ^ s; break;
                case 3: r = (d ^ s) ? 0 : 1; break;
                default: r = s; break;
            }
            BmSet(dst, tx, ty, r);
        }
    }
}

// --- Generic region decoding (§6.2) ---

struct GenericParams {
    bool mmr = false;
    int gbtemplate = 0;
    bool tpgdon = false;
    std::int8_t gbat[8] = {0};
};

std::uint32_t GenericContext(const Bitmap& bm, int x, int y, int gbtemplate, const std::int8_t* gbat) {
    const GbtTemplate& tmpl = kTemplates[gbtemplate];
    std::uint32_t cx = 0;
    for (int b = 0; b < tmpl.bit_count; ++b) {
        const GbtSlot& slot = tmpl.bits[b];
        const int px = slot.adaptive >= 0 ? x + gbat[slot.adaptive * 2] : x + slot.dx;
        const int py = slot.adaptive >= 0 ? y + gbat[slot.adaptive * 2 + 1] : y + slot.dy;
        cx |= static_cast<std::uint32_t>(BmGet(bm, px, py)) << b;
    }
    return cx;
}

std::size_t GenericContextSize(int gbtemplate) { return std::size_t{1} << kTemplates[gbtemplate].bit_count; }

// Arithmetic generic decoding (§6.2.5) on a caller-owned decoder and
// statistics, so symbol dictionaries and gray-scale planes can share them.
Bitmap DecodeGenericArith(MQDecoder& mq, std::vector<MQState>& stats, const GenericParams& p, int w, int h) {
    Bitmap bm = MakeBitmap(w, h, 0);
    int ltp = 0;
    const std::uint32_t sltp = kTemplates[p.gbtemplate].sltp_ctx;
    for (int y = 0; y < h; ++y) {
        if (p.tpgdon) {
            ltp ^= mq.Decode(stats[sltp]);
            if (ltp) {
                // Typical prediction: the row repeats the one above.
                if (y > 0) {
                    std::memcpy(bm.bits.data() + static_cast<std::size_t>(y) * bm.stride(),
                                bm.bits.data() + static_cast<std::size_t>(y - 1) * bm.stride(),
                                static_cast<std::size_t>(bm.stride()));
                }
                continue;
            }
        }
        for (int x = 0; x < w; ++x) {
            if (mq.Decode(stats[GenericContext(bm, x, y, p.gbtemplate, p.gbat)])) BmSet(bm, x, y, 1);
        }
    }
    return bm;
}

Bitmap DecodeMmrBitmap(std::span<const std::byte> data, int w, int h, std::size_t* consumed) {
    Bitmap bm;
    bm.width = w;
    bm.height = h;
    if (w <= 0 || h <= 0) {
        if (consumed) *consumed = 0;
        bm.bits.clear();
        return bm;
    }
    if (data.empty()) {
        if (consumed) *consumed = 0;
        return MakeBitmap(w, h, 0);
    }
    bm.bits = foundation::ccitt::DecodeMmr(data, static_cast<std::uint32_t>(w), static_cast<std::uint32_t>(h), consumed);
    return bm;
}

Bitmap DecodeGenericRegion(std::span<const std::byte> data, const GenericParams& p, int w, int h) {
    if (p.mmr) return DecodeMmrBitmap(data, w, h, nullptr);
    MQDecoder mq(data);
    std::vector<MQState> stats(GenericContextSize(p.gbtemplate));
    return DecodeGenericArith(mq, stats, p, w, h);
}

// --- Generic refinement region decoding (§6.3) ---

constexpr std::size_t kRefinementContextSize = std::size_t{1} << 13;

std::uint32_t RefinementContext(const Bitmap& img, const Bitmap& ref, int dx, int dy, int grtemplate,
                                const std::int8_t* grat, int x, int y) {
    const int rx = x - dx, ry = y - dy;
    std::uint32_t c = 0;
    if (grtemplate == 0) {
        c |= static_cast<std::uint32_t>(BmGet(img, x - 1, y)) << 0;
        c |= static_cast<std::uint32_t>(BmGet(img, x + 1, y - 1)) << 1;
        c |= static_cast<std::uint32_t>(BmGet(img, x, y - 1)) << 2;
        c |= static_cast<std::uint32_t>(BmGet(img, x + grat[0], y + grat[1])) << 3;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + 1, ry + 1)) << 4;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry + 1)) << 5;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx - 1, ry + 1)) << 6;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + 1, ry)) << 7;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry)) << 8;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx - 1, ry)) << 9;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + 1, ry - 1)) << 10;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry - 1)) << 11;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + grat[2], ry + grat[3])) << 12;
    } else {
        c |= static_cast<std::uint32_t>(BmGet(img, x - 1, y)) << 0;
        c |= static_cast<std::uint32_t>(BmGet(img, x + 1, y - 1)) << 1;
        c |= static_cast<std::uint32_t>(BmGet(img, x, y - 1)) << 2;
        c |= static_cast<std::uint32_t>(BmGet(img, x - 1, y - 1)) << 3;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + 1, ry + 1)) << 4;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry + 1)) << 5;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx + 1, ry)) << 6;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry)) << 7;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx - 1, ry)) << 8;
        c |= static_cast<std::uint32_t>(BmGet(ref, rx, ry - 1)) << 9;
    }
    return c;
}

// TPGRON (§6.3.5.6): a pixel whose 3x3 reference neighbourhood is uniform
// takes that value without coding.
int RefinementImplicit(const Bitmap& ref, int dx, int dy, int x, int y) {
    const int i = x - dx, j = y - dy;
    const int m = BmGet(ref, i, j);
    for (int v = -1; v <= 1; ++v) {
        for (int u = -1; u <= 1; ++u) {
            if (BmGet(ref, i + u, j + v) != m) return -1;
        }
    }
    return m;
}

Bitmap DecodeRefinement(MQDecoder& mq, std::vector<MQState>& gr, int grtemplate, bool tpgron,
                        const std::int8_t* grat, const Bitmap& ref, int dx, int dy, int w, int h) {
    Bitmap img = MakeBitmap(w, h, 0);
    // SLTP context (§6.3.5.6) in this context bit layout.
    const std::uint32_t sltp = (grtemplate == 0) ? 0x0100u : 0x0040u;
    int ltp = 0;
    for (int y = 0; y < h; ++y) {
        if (tpgron) ltp ^= mq.Decode(gr[sltp]);
        for (int x = 0; x < w; ++x) {
            if (ltp) {
                const int iv = RefinementImplicit(ref, dx, dy, x, y);
                if (iv >= 0) {
                    if (iv) BmSet(img, x, y, 1);
                    continue;
                }
            }
            if (mq.Decode(gr[RefinementContext(img, ref, dx, dy, grtemplate, grat, x, y)])) BmSet(img, x, y, 1);
        }
    }
    return img;
}

// --- Arithmetic integer decoding (Annex A) ---

class ArithInt {
public:
    // Returns false for the out-of-band value.
    bool Decode(MQDecoder& mq, std::int32_t& out) {
        std::uint32_t prev = 1;
        auto bit = [&]() -> int {
            const int d = mq.Decode(cx_[prev]);
            prev = (prev < 256) ? ((prev << 1) | static_cast<std::uint32_t>(d))
                                : ((((prev << 1) | static_cast<std::uint32_t>(d)) & 511u) | 256u);
            return d;
        };
        const int sign = bit();
        int n;
        std::int64_t offset;
        if (bit() == 0)      { n = 2;  offset = 0; }
        else if (bit() == 0) { n = 4;  offset = 4; }
        else if (bit() == 0) { n = 6;  offset = 20; }
        else if (bit() == 0) { n = 8;  offset = 84; }
        else if (bit() == 0) { n = 12; offset = 340; }
        else                 { n = 32; offset = 4436; }
        std::uint64_t value = 0;
        for (int i = 0; i < n; ++i) value = (value << 1) | static_cast<std::uint64_t>(bit());
        const std::int64_t v = static_cast<std::int64_t>(value) + offset;
        if (sign == 0) { out = static_cast<std::int32_t>(v); return true; }
        if (v > 0) { out = static_cast<std::int32_t>(-v); return true; }
        return false;
    }

private:
    MQState cx_[512]{};
};

class ArithIaid {
public:
    explicit ArithIaid(int len) : len_(len), cx_(std::size_t{1} << (len + 1)) {}
    std::uint32_t Decode(MQDecoder& mq) {
        std::uint32_t prev = 1;
        for (int i = 0; i < len_; ++i) prev = (prev << 1) | static_cast<std::uint32_t>(mq.Decode(cx_[prev]));
        return prev - (std::uint32_t{1} << len_);
    }

private:
    int len_;
    std::vector<MQState> cx_;
};

int CeilLog2(std::uint32_t n) {
    int b = 0;
    while ((std::uint64_t{1} << b) < n) ++b;
    return b;
}

// --- Huffman decoding (Annex B) ---

class BitReader {
public:
    explicit BitReader(std::span<const std::byte> d) : d_(d) {}
    int Bit() {
        if (pos_ >= d_.size() * 8) {
            if (++overrun_ > 64) Fail("Huffman data exhausted");
            return 0;
        }
        const int b = (std::to_integer<std::uint8_t>(d_[pos_ / 8]) >> (7 - pos_ % 8)) & 1;
        ++pos_;
        return b;
    }
    std::uint32_t Bits(int n) {
        std::uint32_t v = 0;
        for (int i = 0; i < n; ++i) v = (v << 1) | static_cast<std::uint32_t>(Bit());
        return v;
    }
    void Align() { pos_ = (pos_ + 7) / 8 * 8; }
    std::size_t BytePos() const { return (pos_ + 7) / 8; }
    void SkipBytes(std::size_t n) { Align(); pos_ += n * 8; }
    std::span<const std::byte> Rest() const {
        const std::size_t b = std::min(BytePos(), d_.size());
        return d_.subspan(b);
    }

private:
    std::span<const std::byte> d_;
    std::size_t pos_ = 0;
    int overrun_ = 0;
};

struct HuffLine {
    int preflen;
    int rangelen;
    std::int32_t rangelow;
    int kind;  // 0 normal, 1 lower range, 2 upper range, 3 out-of-band
};

class HuffTable {
public:
    HuffTable() = default;
    explicit HuffTable(std::vector<HuffLine> lines) : lines_(std::move(lines)) {
        // Prefix code assignment (Annex B.3): codes of each length in line
        // order, lengths in increasing order.
        int maxlen = 0;
        for (const auto& l : lines_) maxlen = std::max(maxlen, l.preflen);
        std::vector<int> lencount(static_cast<std::size_t>(maxlen) + 1, 0);
        for (const auto& l : lines_) ++lencount[static_cast<std::size_t>(l.preflen)];
        lencount[0] = 0;
        std::uint32_t firstcode = 0;
        for (int len = 1; len <= maxlen; ++len) {
            firstcode = (firstcode + static_cast<std::uint32_t>(lencount[static_cast<std::size_t>(len - 1)])) << 1;
            std::uint32_t cur = firstcode;
            for (std::size_t i = 0; i < lines_.size(); ++i) {
                if (lines_[i].preflen == len) lookup_[Key(len, cur++)] = i;
            }
        }
        maxlen_ = maxlen;
    }

    // Decode one value; returns false for the out-of-band value.
    bool Decode(BitReader& r, std::int32_t& out) const {
        if (lines_.empty()) Fail("Huffman table not available");
        std::uint32_t code = 0;
        for (int len = 1; len <= maxlen_; ++len) {
            code = (code << 1) | static_cast<std::uint32_t>(r.Bit());
            const auto it = lookup_.find(Key(len, code));
            if (it != lookup_.end()) {
                const HuffLine& l = lines_[it->second];
                if (l.kind == 3) return false;
                const std::uint32_t off = (l.rangelen > 0) ? r.Bits(l.rangelen) : 0;
                if (l.kind == 1) out = static_cast<std::int32_t>(static_cast<std::int64_t>(l.rangelow) - off);
                else out = static_cast<std::int32_t>(static_cast<std::int64_t>(l.rangelow) + off);
                return true;
            }
        }
        Fail("invalid Huffman code");
    }

private:
    static std::uint64_t Key(int len, std::uint32_t code) {
        return (static_cast<std::uint64_t>(len) << 32) | code;
    }
    std::vector<HuffLine> lines_;
    std::unordered_map<std::uint64_t, std::size_t> lookup_;
    int maxlen_ = 0;
};

// Standard tables B.1-B.15 (Annex B.5). Each line: PREFLEN, RANGELEN,
// RANGELOW, kind. A PREFLEN of 0 marks a line the table does not use.
const HuffTable& StandardTable(int n) {
    static const std::vector<std::vector<HuffLine>> kLines = {
        {},
        {{1, 4, 0, 0}, {2, 8, 16, 0}, {3, 16, 272, 0}, {3, 32, 65808, 2}},
        {{1, 0, 0, 0}, {2, 0, 1, 0}, {3, 0, 2, 0}, {4, 3, 3, 0}, {5, 6, 11, 0}, {6, 32, 75, 2}, {6, 0, 0, 3}},
        {{8, 8, -256, 0}, {1, 0, 0, 0}, {2, 0, 1, 0}, {3, 0, 2, 0}, {4, 3, 3, 0}, {5, 6, 11, 0},
         {8, 32, -257, 1}, {7, 32, 75, 2}, {6, 0, 0, 3}},
        {{1, 0, 1, 0}, {2, 0, 2, 0}, {3, 0, 3, 0}, {4, 3, 4, 0}, {5, 6, 12, 0}, {5, 32, 76, 2}},
        {{7, 8, -255, 0}, {1, 0, 1, 0}, {2, 0, 2, 0}, {3, 0, 3, 0}, {4, 3, 4, 0}, {5, 6, 12, 0},
         {7, 32, -256, 1}, {6, 32, 76, 2}},
        {{5, 10, -2048, 0}, {4, 9, -1024, 0}, {4, 8, -512, 0}, {4, 7, -256, 0}, {5, 6, -128, 0}, {5, 5, -64, 0},
         {4, 5, -32, 0}, {2, 7, 0, 0}, {3, 7, 128, 0}, {3, 8, 256, 0}, {4, 9, 512, 0}, {4, 10, 1024, 0},
         {6, 32, -2049, 1}, {6, 32, 2048, 2}},
        {{4, 9, -1024, 0}, {3, 8, -512, 0}, {4, 7, -256, 0}, {5, 6, -128, 0}, {5, 5, -64, 0}, {4, 5, -32, 0},
         {4, 5, 0, 0}, {5, 5, 32, 0}, {5, 6, 64, 0}, {4, 7, 128, 0}, {3, 8, 256, 0}, {3, 9, 512, 0},
         {3, 10, 1024, 0}, {5, 32, -1025, 1}, {5, 32, 2048, 2}},
        {{8, 3, -15, 0}, {9, 1, -7, 0}, {8, 1, -5, 0}, {9, 0, -3, 0}, {7, 0, -2, 0}, {4, 0, -1, 0}, {2, 1, 0, 0},
         {5, 0, 2, 0}, {6, 0, 3, 0}, {3, 4, 4, 0}, {6, 1, 20, 0}, {4, 4, 22, 0}, {4, 5, 38, 0}, {5, 6, 70, 0},
         {5, 7, 134, 0}, {6, 7, 262, 0}, {7, 8, 390, 0}, {6, 10, 646, 0}, {9, 32, -16, 1}, {9, 32, 1670, 2},
         {2, 0, 0, 3}},
        {{8, 4, -31, 0}, {9, 2, -15, 0}, {8, 2, -11, 0}, {9, 1, -7, 0}, {7, 1, -5, 0}, {4, 1, -3, 0},
         {3, 1, -1, 0}, {3, 1, 1, 0}, {5, 1, 3, 0}, {6, 1, 5, 0}, {3, 5, 7, 0}, {6, 2, 39, 0}, {4, 5, 43, 0},
         {4, 6, 75, 0}, {5, 7, 139, 0}, {5, 8, 267, 0}, {6, 8, 523, 0}, {7, 9, 779, 0}, {6, 11, 1291, 0},
         {9, 32, -32, 1}, {9, 32, 3339, 2}, {2, 0, 0, 3}},
        {{7, 4, -21, 0}, {8, 0, -5, 0}, {7, 0, -4, 0}, {5, 0, -3, 0}, {2, 2, -2, 0}, {5, 0, 2, 0}, {6, 0, 3, 0},
         {7, 0, 4, 0}, {8, 0, 5, 0}, {2, 6, 6, 0}, {5, 5, 70, 0}, {6, 5, 102, 0}, {6, 6, 134, 0}, {6, 7, 198, 0},
         {6, 8, 326, 0}, {6, 9, 582, 0}, {6, 10, 1094, 0}, {7, 11, 2118, 0}, {8, 32, -22, 1}, {8, 32, 4166, 2},
         {2, 0, 0, 3}},
        {{1, 0, 1, 0}, {2, 1, 2, 0}, {4, 0, 4, 0}, {4, 1, 5, 0}, {5, 1, 7, 0}, {5, 2, 9, 0}, {6, 2, 13, 0},
         {7, 2, 17, 0}, {7, 3, 21, 0}, {7, 4, 29, 0}, {7, 5, 45, 0}, {7, 6, 77, 0}, {7, 32, 141, 2}},
        {{1, 0, 1, 0}, {2, 0, 2, 0}, {3, 1, 3, 0}, {5, 0, 5, 0}, {5, 1, 6, 0}, {6, 1, 8, 0}, {7, 0, 10, 0},
         {7, 1, 11, 0}, {7, 2, 13, 0}, {7, 3, 17, 0}, {7, 4, 25, 0}, {8, 5, 41, 0}, {8, 32, 73, 2}},
        {{1, 0, 1, 0}, {3, 0, 2, 0}, {4, 0, 3, 0}, {5, 0, 4, 0}, {4, 1, 5, 0}, {3, 3, 7, 0}, {6, 1, 15, 0},
         {6, 2, 17, 0}, {6, 3, 21, 0}, {6, 4, 29, 0}, {6, 5, 45, 0}, {7, 6, 77, 0}, {7, 32, 141, 2}},
        {{3, 0, -2, 0}, {3, 0, -1, 0}, {1, 0, 0, 0}, {3, 0, 1, 0}, {3, 0, 2, 0}},
        {{7, 4, -24, 0}, {6, 2, -8, 0}, {5, 1, -4, 0}, {4, 0, -2, 0}, {3, 0, -1, 0}, {1, 0, 0, 0}, {3, 0, 1, 0},
         {4, 0, 2, 0}, {5, 1, 3, 0}, {6, 2, 5, 0}, {7, 4, 9, 0}, {7, 32, -25, 1}, {7, 32, 25, 2}},
    };
    static const std::vector<HuffTable> kTables = [] {
        std::vector<HuffTable> t(16);
        for (int i = 1; i <= 15; ++i) t[static_cast<std::size_t>(i)] = HuffTable(kLines[static_cast<std::size_t>(i)]);
        return t;
    }();
    return kTables[static_cast<std::size_t>(n)];
}

// Code table segment (§7.4.13, Annex B.2).
HuffTable ParseCodeTable(std::span<const std::byte> body) {
    const std::uint8_t flags = U8(body, 0);
    const bool htoob = flags & 1;
    const int htps = ((flags >> 1) & 7) + 1;
    const int htrs = ((flags >> 4) & 7) + 1;
    const std::int32_t htlow = static_cast<std::int32_t>(U32(body, 1));
    const std::int32_t hthigh = static_cast<std::int32_t>(U32(body, 5));
    BitReader r(body.subspan(9));
    std::vector<HuffLine> lines;
    std::int64_t cur = htlow;
    while (cur < hthigh) {
        HuffLine l{};
        l.preflen = static_cast<int>(r.Bits(htps));
        l.rangelen = static_cast<int>(r.Bits(htrs));
        l.rangelow = static_cast<std::int32_t>(cur);
        l.kind = 0;
        lines.push_back(l);
        cur += std::int64_t{1} << std::min(l.rangelen, 32);
        if (lines.size() > 100000) Fail("code table too long");
    }
    lines.push_back(HuffLine{static_cast<int>(r.Bits(htps)), 32, htlow - 1, 1});
    lines.push_back(HuffLine{static_cast<int>(r.Bits(htps)), 32, hthigh, 2});
    if (htoob) lines.push_back(HuffLine{static_cast<int>(r.Bits(htps)), 0, 0, 3});
    return HuffTable(std::move(lines));
}

// Pick a standard table or the next custom table referred to (§7.4.2.1.6
// etc.: custom tables are used in the order the selectors need them).
struct TablePicker {
    const std::vector<const HuffTable*>& custom;
    std::size_t next = 0;
    const HuffTable& Pick(int selector, std::initializer_list<int> standard) {
        const int idx = selector;
        if (idx < static_cast<int>(standard.size()) && *(standard.begin() + idx) != 0) {
            return StandardTable(*(standard.begin() + idx));
        }
        if (next >= custom.size()) Fail("missing custom Huffman table");
        return *custom[next++];
    }
};

// --- Text region (§6.4) ---

struct TextParams {
    int width = 0, height = 0;
    bool huff = false;
    bool refine = false;
    int log_strips = 0;
    int ref_corner = 1;  // 0 BL, 1 TL, 2 BR, 3 TR
    bool transposed = false;
    int comb_op = 0;
    int def_pixel = 0;
    int ds_offset = 0;
    int r_template = 0;
    std::int8_t rat[4] = {0};
    std::uint32_t num_instances = 0;
    // Huffman tables (SBHUFF = 1).
    const HuffTable* fs = nullptr;
    const HuffTable* ds = nullptr;
    const HuffTable* dt = nullptr;
    const HuffTable* rdw = nullptr;
    const HuffTable* rdh = nullptr;
    const HuffTable* rdx = nullptr;
    const HuffTable* rdy = nullptr;
    const HuffTable* rsize = nullptr;
    const HuffTable* symcodes = nullptr;
};

// The integer decoders of a text region; the symbol-dictionary aggregate
// path keeps one set across all aggregated symbols (§6.5.8.2.2).
struct TextCtx {
    ArithInt IADT, IAFS, IADS, IAIT, IARI, IARDW, IARDH, IARDX, IARDY;
    ArithIaid IAID;
    explicit TextCtx(int symcodelen) : IAID(symcodelen) {}
};

// One coded input: arithmetic decoder or Huffman bit reader.
struct Coder {
    MQDecoder* mq = nullptr;
    BitReader* br = nullptr;
};

void PlaceInstance(Bitmap& region, const Bitmap* ib, std::int32_t t, std::int32_t& curs, const TextParams& p) {
    const int wi = ib ? ib->width : 0;
    const int hi = ib ? ib->height : 0;
    // §6.4.5 steps 3c.vi-3c.x: advance to the instance's reference corner,
    // place, then advance past the instance.
    if (!p.transposed && (p.ref_corner == 2 || p.ref_corner == 3)) curs += wi - 1;
    else if (p.transposed && (p.ref_corner == 0 || p.ref_corner == 2)) curs += hi - 1;
    const std::int32_t s = curs;
    int x, y;
    if (!p.transposed) {
        switch (p.ref_corner) {
            case 1: x = s; y = t; break;
            case 3: x = s - wi + 1; y = t; break;
            case 0: x = s; y = t - hi + 1; break;
            default: x = s - wi + 1; y = t - hi + 1; break;
        }
    } else {
        switch (p.ref_corner) {
            case 1: x = t; y = s; break;
            case 3: x = t - wi + 1; y = s; break;
            case 0: x = t; y = s - hi + 1; break;
            default: x = t - wi + 1; y = s - hi + 1; break;
        }
    }
    if (ib) Combine(region, *ib, x, y, p.comb_op);
    if (!p.transposed && (p.ref_corner == 0 || p.ref_corner == 1)) curs += wi - 1;
    else if (p.transposed && (p.ref_corner == 1 || p.ref_corner == 3)) curs += hi - 1;
}

Bitmap DecodeText(Coder cd, TextCtx* cx, std::vector<MQState>& gr, const TextParams& p,
                  const std::vector<const Bitmap*>& symbols) {
    Bitmap region = MakeBitmap(p.width, p.height, p.def_pixel);
    const int strips = 1 << p.log_strips;
    auto int_or_fail = [](bool ok, const char* what) {
        if (!ok) Fail(std::string("unexpected out-of-band value for ") + what);
    };

    std::int32_t v = 0;
    if (p.huff) int_or_fail(p.dt->Decode(*cd.br, v), "STRIPT");
    else int_or_fail(cx->IADT.Decode(*cd.mq, v), "STRIPT");
    std::int64_t stript = -static_cast<std::int64_t>(v) * strips;
    std::int64_t firsts = 0;
    std::uint32_t ninst = 0;
    while (ninst < p.num_instances) {
        if (p.huff) int_or_fail(p.dt->Decode(*cd.br, v), "DT");
        else int_or_fail(cx->IADT.Decode(*cd.mq, v), "DT");
        stript += static_cast<std::int64_t>(v) * strips;
        bool first = true;
        std::int32_t curs = 0;
        for (;;) {
            if (first) {
                if (p.huff) int_or_fail(p.fs->Decode(*cd.br, v), "FS");
                else int_or_fail(cx->IAFS.Decode(*cd.mq, v), "FS");
                firsts += v;
                curs = static_cast<std::int32_t>(firsts);
                first = false;
            } else {
                const bool ok = p.huff ? p.ds->Decode(*cd.br, v) : cx->IADS.Decode(*cd.mq, v);
                if (!ok) break;  // OOB: end of strip
                curs += v + p.ds_offset;
            }
            if (ninst >= p.num_instances) break;
            std::int32_t curt = 0;
            if (strips != 1) {
                if (p.huff) curt = static_cast<std::int32_t>(cd.br->Bits(p.log_strips));
                else int_or_fail(cx->IAIT.Decode(*cd.mq, curt), "IT");
            }
            const std::int32_t t = static_cast<std::int32_t>(stript) + curt;
            std::uint32_t id;
            if (p.huff) {
                std::int32_t hid = 0;
                int_or_fail(p.symcodes->Decode(*cd.br, hid), "symbol ID");
                id = static_cast<std::uint32_t>(hid);
            } else {
                id = cx->IAID.Decode(*cd.mq);
            }
            const Bitmap* ib = (id < symbols.size()) ? symbols[id] : nullptr;

            Bitmap refined;
            if (p.refine) {
                std::int32_t ri = 0;
                if (p.huff) ri = cd.br->Bit();
                else int_or_fail(cx->IARI.Decode(*cd.mq, ri), "RI");
                if (ri && ib) {
                    std::int32_t rdw = 0, rdh = 0, rdx = 0, rdy = 0;
                    if (p.huff) {
                        int_or_fail(p.rdw->Decode(*cd.br, rdw), "RDW");
                        int_or_fail(p.rdh->Decode(*cd.br, rdh), "RDH");
                        int_or_fail(p.rdx->Decode(*cd.br, rdx), "RDX");
                        int_or_fail(p.rdy->Decode(*cd.br, rdy), "RDY");
                    } else {
                        int_or_fail(cx->IARDW.Decode(*cd.mq, rdw), "RDW");
                        int_or_fail(cx->IARDH.Decode(*cd.mq, rdh), "RDH");
                        int_or_fail(cx->IARDX.Decode(*cd.mq, rdx), "RDX");
                        int_or_fail(cx->IARDY.Decode(*cd.mq, rdy), "RDY");
                    }
                    const int rw = ib->width + rdw, rh = ib->height + rdh;
                    const int gdx = (rdw >> 1) + rdx, gdy = (rdh >> 1) + rdy;
                    if (rw < 0 || rh < 0) Fail("negative refined symbol size");
                    if (p.huff) {
                        // §6.4.11.4: the refinement is arithmetic-coded in
                        // the next BMSIZE bytes.
                        std::int32_t bmsize = 0;
                        int_or_fail(p.rsize->Decode(*cd.br, bmsize), "BMSIZE");
                        cd.br->Align();
                        std::span<const std::byte> rest = cd.br->Rest();
                        MQDecoder rmq(rest.subspan(0, std::min<std::size_t>(rest.size(), static_cast<std::size_t>(bmsize))));
                        refined = DecodeRefinement(rmq, gr, p.r_template, false, p.rat, *ib, gdx, gdy, rw, rh);
                        cd.br->SkipBytes(static_cast<std::size_t>(bmsize));
                    } else {
                        refined = DecodeRefinement(*cd.mq, gr, p.r_template, false, p.rat, *ib, gdx, gdy, rw, rh);
                    }
                    ib = &refined;
                }
            }
            PlaceInstance(region, ib, t, curs, p);
            ++ninst;
        }
    }
    return region;
}

// Symbol ID Huffman table (§7.4.3.1.7): run-code lengths, then the symbol
// code lengths expressed in run codes.
HuffTable ReadSymbolIdTable(BitReader& br, std::uint32_t numsyms) {
    std::vector<HuffLine> runlines(35);
    for (int i = 0; i < 35; ++i) runlines[static_cast<std::size_t>(i)] = HuffLine{static_cast<int>(br.Bits(4)), 0, i, 0};
    const HuffTable runcodes(runlines);
    std::vector<HuffLine> lines;
    lines.reserve(numsyms);
    int prev = 0;
    while (lines.size() < numsyms) {
        std::int32_t code = 0;
        if (!runcodes.Decode(br, code)) Fail("bad symbol ID run code");
        int len = 0, repeat = 1;
        if (code < 32) {
            len = code;
        } else if (code == 32) {
            len = prev;
            repeat = 3 + static_cast<int>(br.Bits(2));
        } else if (code == 33) {
            repeat = 3 + static_cast<int>(br.Bits(3));
        } else {
            repeat = 11 + static_cast<int>(br.Bits(7));
        }
        for (int k = 0; k < repeat && lines.size() < numsyms; ++k) {
            lines.push_back(HuffLine{len, 0, static_cast<std::int32_t>(lines.size()), 0});
        }
        prev = len;
    }
    br.Align();
    return HuffTable(std::move(lines));
}

// --- Decoder state ---

struct SymbolDict {
    std::vector<std::shared_ptr<const Bitmap>> symbols;
};

struct State {
    std::map<std::uint32_t, SymbolDict> dicts;
    std::map<std::uint32_t, std::vector<std::shared_ptr<const Bitmap>>> patterns;
    std::map<std::uint32_t, HuffTable> tables;
    std::map<std::uint32_t, Bitmap> intermediate;
    bool have_page = false;
    bool page_done = false;
    std::uint32_t page_number = 0;
    std::uint32_t page_width = 0;
    std::uint32_t page_height = 0;          // 0xFFFFFFFF while unknown (striped)
    int page_default = 0;
    std::uint32_t striped_end = 0;          // rows known so far (end-of-stripe)
    Bitmap page;
};

std::vector<const Bitmap*> CollectSymbols(const State& st, const std::vector<std::uint32_t>& refs) {
    std::vector<const Bitmap*> out;
    for (std::uint32_t r : refs) {
        auto it = st.dicts.find(r);
        if (it == st.dicts.end()) continue;
        for (const auto& s : it->second.symbols) out.push_back(s.get());
    }
    return out;
}

std::vector<const HuffTable*> CollectTables(const State& st, const std::vector<std::uint32_t>& refs) {
    std::vector<const HuffTable*> out;
    for (std::uint32_t r : refs) {
        auto it = st.tables.find(r);
        if (it != st.tables.end()) out.push_back(&it->second);
    }
    return out;
}

// Grow a striped page with an unknown height so rows [0, rows) exist.
void EnsurePageRows(State& st, std::uint32_t rows) {
    if (st.page_height != 0xFFFFFFFFu) return;
    if (rows <= static_cast<std::uint32_t>(st.page.height)) return;
    if (rows > (1u << 24)) Fail("striped page too tall");
    const std::size_t old = st.page.bits.size();
    st.page.height = static_cast<int>(rows);
    st.page.bits.resize(static_cast<std::size_t>(st.page.stride()) * rows,
                        st.page_default ? std::byte{0xFF} : std::byte{0x00});
    (void)old;
}

// --- Segment parsing ---

struct SegmentHeader {
    std::uint32_t number = 0;
    std::uint8_t type = 0;
    std::vector<std::uint32_t> refs;
    std::uint32_t page = 0;
    std::uint32_t length = 0;
    std::size_t header_bytes = 0;
};

SegmentHeader ParseSegmentHeader(const std::byte* p, const std::byte* end) {
    const std::byte* const start = p;
    if (end - p < 11) Fail("truncated segment header");
    SegmentHeader h;
    h.number = ReadU32BE(p);
    p += 4;
    const std::uint8_t flags = std::to_integer<std::uint8_t>(*p++);
    h.type = flags & 0x3F;
    const bool page4 = (flags & 0x40) != 0;
    // Referred-to segment count and retention flags (§7.2.4).
    const std::uint8_t rb = std::to_integer<std::uint8_t>(*p);
    std::uint32_t count = (rb >> 5) & 7u;
    if (count == 7) {
        if (end - p < 4) Fail("truncated segment header");
        count = ReadU32BE(p) & 0x1FFFFFFFu;
        p += 4;
        const std::size_t retain = (count + 8) / 8;
        if (static_cast<std::size_t>(end - p) < retain) Fail("truncated segment header");
        p += retain;
    } else {
        ++p;
    }
    if (count > (1u << 20)) Fail("implausible referred-to count");
    const int rsize = (h.number <= 256) ? 1 : (h.number <= 65536) ? 2 : 4;
    if (static_cast<std::size_t>(end - p) < static_cast<std::size_t>(rsize) * count + (page4 ? 4 : 1) + 4) {
        Fail("truncated segment header");
    }
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uint32_t r = std::to_integer<std::uint8_t>(p[0]);
        if (rsize == 2) r = ReadU16BE(p);
        else if (rsize == 4) r = ReadU32BE(p);
        h.refs.push_back(r);
        p += rsize;
    }
    if (page4) {
        h.page = ReadU32BE(p);
        p += 4;
    } else {
        h.page = std::to_integer<std::uint8_t>(*p++);
    }
    h.length = ReadU32BE(p);
    p += 4;
    h.header_bytes = static_cast<std::size_t>(p - start);
    return h;
}

struct RegionInfo {
    std::uint32_t width, height;
    std::int32_t x, y;
    int combop;
};

RegionInfo ParseRegionInfo(std::span<const std::byte> body) {
    RegionInfo r{};
    r.width = U32(body, 0);
    r.height = U32(body, 4);
    r.x = static_cast<std::int32_t>(U32(body, 8));
    r.y = static_cast<std::int32_t>(U32(body, 12));
    r.combop = U8(body, 16) & 7;
    if (r.width > (1u << 24) || (r.height > (1u << 24) && r.height != 0xFFFFFFFFu)) Fail("region too large");
    return r;
}

// Length of an immediate generic region whose data length is unknown
// (§7.2.7): the data ends with 0xFF 0xAC (arithmetic) or 0x00 0x00 (MMR)
// followed by the 4-byte row count.
std::size_t UnknownGenericLength(const std::byte* p, const std::byte* end) {
    const std::size_t avail = static_cast<std::size_t>(end - p);
    if (avail < 18) Fail("truncated generic region");
    const std::uint8_t flags = std::to_integer<std::uint8_t>(p[17]);
    const bool mmr = flags & 1;
    const int tmpl = (flags >> 1) & 3;
    std::size_t i = 18 + (mmr ? 0 : (tmpl == 0 ? 8 : 2));
    const std::uint8_t m0 = mmr ? 0x00 : 0xFF;
    const std::uint8_t m1 = mmr ? 0x00 : 0xAC;
    for (; i + 6 <= avail; ++i) {
        if (std::to_integer<std::uint8_t>(p[i]) == m0 && std::to_integer<std::uint8_t>(p[i + 1]) == m1) {
            return i + 6;
        }
    }
    Fail("unknown-length generic region has no end marker");
}

void PlaceRegion(State& st, const Bitmap& bm, const RegionInfo& ri) {
    EnsurePageRows(st, static_cast<std::uint32_t>(std::max<std::int64_t>(0, static_cast<std::int64_t>(ri.y) + bm.height)));
    Combine(st.page, bm, ri.x, ri.y, ri.combop);
}

// §7.4.6: generic region segment.
Bitmap GenericRegionSegment(std::span<const std::byte> body, RegionInfo& ri, bool unknown_length) {
    const std::uint8_t flags = U8(body, 17);
    GenericParams gp;
    gp.mmr = flags & 1;
    gp.gbtemplate = (flags >> 1) & 3;
    gp.tpgdon = (flags >> 3) & 1;
    std::size_t off = 18;
    if (!gp.mmr) {
        const int n = gp.gbtemplate == 0 ? 8 : 2;
        for (int i = 0; i < n; ++i) gp.gbat[i] = static_cast<std::int8_t>(U8(body, off + static_cast<std::size_t>(i)));
        off += static_cast<std::size_t>(n);
    }
    std::span<const std::byte> data = body.subspan(std::min(off, body.size()));
    if (unknown_length) {
        // The trailing row count gives the real height (§7.4.6.4).
        ri.height = U32(body, body.size() - 4);
        data = data.subspan(0, data.size() >= 6 ? data.size() - 6 : 0);
    }
    if (ri.height > (1u << 24)) Fail("region too large");
    return DecodeGenericRegion(data, gp, static_cast<int>(ri.width), static_cast<int>(ri.height));
}

// §7.4.7: generic refinement region segment.
Bitmap RefinementRegionSegment(State& st, const SegmentHeader& sh, std::span<const std::byte> body,
                               const RegionInfo& ri) {
    const std::uint8_t flags = U8(body, 17);
    const int grtemplate = flags & 1;
    const bool tpgron = (flags >> 1) & 1;
    std::int8_t grat[4] = {0};
    std::size_t off = 18;
    if (grtemplate == 0) {
        for (int i = 0; i < 4; ++i) grat[i] = static_cast<std::int8_t>(U8(body, off + static_cast<std::size_t>(i)));
        off += 4;
    }
    // The reference is the intermediate region it refers to, or else the
    // page area under the region (§7.4.7.4).
    Bitmap ref;
    const Bitmap* refp = nullptr;
    for (std::uint32_t r : sh.refs) {
        auto it = st.intermediate.find(r);
        if (it != st.intermediate.end()) {
            refp = &it->second;
            break;
        }
    }
    if (!refp) {
        ref = MakeBitmap(static_cast<int>(ri.width), static_cast<int>(ri.height), 0);
        for (int y = 0; y < ref.height; ++y) {
            for (int x = 0; x < ref.width; ++x) {
                if (BmGet(st.page, ri.x + x, ri.y + y)) BmSet(ref, x, y, 1);
            }
        }
        refp = &ref;
    }
    MQDecoder mq(body.subspan(std::min(off, body.size())));
    std::vector<MQState> gr(kRefinementContextSize);
    return DecodeRefinement(mq, gr, grtemplate, tpgron, grat, *refp, 0, 0, static_cast<int>(ri.width),
                            static_cast<int>(ri.height));
}

// §7.4.3: symbol dictionary segment; §6.5 decoding.
SymbolDict SymbolDictSegment(State& st, const SegmentHeader& sh, std::span<const std::byte> body) {
    const std::uint16_t flags = U16(body, 0);
    const bool huff = flags & 1;
    const bool refagg = (flags >> 1) & 1;
    const int sel_dh = (flags >> 2) & 3;
    const int sel_dw = (flags >> 4) & 3;
    const int sel_bmsize = (flags >> 6) & 1;
    const int sel_agginst = (flags >> 7) & 1;
    const int sdtemplate = (flags >> 10) & 3;
    const int sdrtemplate = (flags >> 12) & 1;
    std::size_t off = 2;
    GenericParams gp;
    gp.gbtemplate = sdtemplate;
    if (!huff) {
        const int n = sdtemplate == 0 ? 8 : 2;
        for (int i = 0; i < n; ++i) gp.gbat[i] = static_cast<std::int8_t>(U8(body, off + static_cast<std::size_t>(i)));
        off += static_cast<std::size_t>(n);
    }
    std::int8_t rat[4] = {0};
    if (refagg && sdrtemplate == 0) {
        for (int i = 0; i < 4; ++i) rat[i] = static_cast<std::int8_t>(U8(body, off + static_cast<std::size_t>(i)));
        off += 4;
    }
    const std::uint32_t num_ex = U32(body, off);
    const std::uint32_t num_new = U32(body, off + 4);
    off += 8;
    if (num_new > (1u << 20)) Fail("too many new symbols");

    const std::vector<const Bitmap*> inputs = CollectSymbols(st, sh.refs);
    const std::vector<const HuffTable*> custom = CollectTables(st, sh.refs);
    TablePicker pick{custom};
    const HuffTable* t_dh = nullptr;
    const HuffTable* t_dw = nullptr;
    const HuffTable* t_bmsize = nullptr;
    const HuffTable* t_agginst = nullptr;
    if (huff) {
        t_dh = &pick.Pick(sel_dh, {4, 5, 0, 0});
        t_dw = &pick.Pick(sel_dw, {2, 3, 0, 0});
        t_bmsize = &pick.Pick(sel_bmsize, {1, 0});
        t_agginst = &pick.Pick(sel_agginst, {1, 0});
    }

    std::span<const std::byte> data = body.subspan(std::min(off, body.size()));
    MQDecoder mq;
    std::optional<BitReader> br;
    if (huff) br.emplace(data);
    else mq.Init(data);
    Coder cd{huff ? nullptr : &mq, huff ? &*br : nullptr};

    ArithInt IADH, IADW, IAEX, IAAI;
    std::vector<MQState> gb, gr;
    if (!huff && !refagg) gb.assign(GenericContextSize(sdtemplate), MQState{});
    if (refagg) gr.assign(kRefinementContextSize, MQState{});
    const int symcodelen = CeilLog2(static_cast<std::uint32_t>(inputs.size()) + num_new);
    TextCtx tcx(symcodelen);

    std::vector<std::shared_ptr<const Bitmap>> created;
    std::vector<const Bitmap*> all = inputs;
    auto add = [&](Bitmap b) {
        created.push_back(std::make_shared<const Bitmap>(std::move(b)));
        all.push_back(created.back().get());
    };
    auto read_int = [&](ArithInt& a, const HuffTable* t, std::int32_t& v) {
        return huff ? t->Decode(*br, v) : a.Decode(mq, v);
    };

    std::int64_t hcheight = 0;
    while (created.size() < num_new) {
        std::int32_t dh = 0;
        if (!read_int(IADH, t_dh, dh)) Fail("OOB height class delta");
        hcheight += dh;
        if (hcheight <= 0 || hcheight > (1 << 24)) Fail("invalid symbol height class");
        std::int64_t symwidth = 0, totwidth = 0;
        std::vector<int> class_widths;
        for (;;) {
            std::int32_t dw = 0;
            if (!read_int(IADW, t_dw, dw)) break;  // OOB: end of height class
            if (created.size() + class_widths.size() >= num_new) Fail("too many symbols in height class");
            symwidth += dw;
            if (symwidth < 0 || symwidth > (1 << 24)) Fail("invalid symbol width");
            totwidth += symwidth;
            const int w = static_cast<int>(symwidth), h = static_cast<int>(hcheight);
            if (huff && !refagg) {
                class_widths.push_back(w);  // decoded collectively below
                continue;
            }
            if (!refagg) {
                add(DecodeGenericArith(mq, gb, gp, w, h));
                continue;
            }
            // Refinement / aggregate coding (§6.5.8.2).
            std::int32_t ninst = 0;
            if (!read_int(IAAI, t_agginst, ninst)) Fail("OOB aggregate instance count");
            if (ninst == 1) {
                std::uint32_t id;
                std::int32_t rdx = 0, rdy = 0;
                if (huff) {
                    id = br->Bits(symcodelen);
                    if (!StandardTable(15).Decode(*br, rdx) || !StandardTable(15).Decode(*br, rdy)) Fail("bad RDX/RDY");
                    std::int32_t bmsize = 0;
                    if (!StandardTable(1).Decode(*br, bmsize)) Fail("bad BMSIZE");
                    br->Align();
                    if (id >= all.size()) Fail("refinement references unknown symbol");
                    std::span<const std::byte> rest = br->Rest();
                    MQDecoder rmq(rest.subspan(0, std::min<std::size_t>(rest.size(), static_cast<std::size_t>(bmsize))));
                    add(DecodeRefinement(rmq, gr, sdrtemplate, false, rat, *all[id], rdx, rdy, w, h));
                    br->SkipBytes(static_cast<std::size_t>(bmsize));
                } else {
                    id = tcx.IAID.Decode(mq);
                    if (!tcx.IARDX.Decode(mq, rdx) || !tcx.IARDY.Decode(mq, rdy)) Fail("bad RDX/RDY");
                    if (id >= all.size()) Fail("refinement references unknown symbol");
                    add(DecodeRefinement(mq, gr, sdrtemplate, false, rat, *all[id], rdx, rdy, w, h));
                }
            } else {
                TextParams tp;
                tp.width = w;
                tp.height = h;
                tp.huff = huff;
                tp.refine = true;
                tp.num_instances = static_cast<std::uint32_t>(ninst);
                tp.r_template = sdrtemplate;
                std::copy(rat, rat + 4, tp.rat);
                HuffTable symcodes;
                if (huff) {
                    // §6.5.8.2.2: fixed tables and fixed-length symbol codes.
                    tp.fs = &StandardTable(6);
                    tp.ds = &StandardTable(8);
                    tp.dt = &StandardTable(11);
                    tp.rdw = tp.rdh = tp.rdx = tp.rdy = &StandardTable(15);
                    tp.rsize = &StandardTable(1);
                    std::vector<HuffLine> lines;
                    for (std::size_t k = 0; k < inputs.size() + num_new; ++k) {
                        lines.push_back(HuffLine{symcodelen, 0, static_cast<std::int32_t>(k), 0});
                    }
                    symcodes = HuffTable(std::move(lines));
                    tp.symcodes = &symcodes;
                }
                add(DecodeText(cd, &tcx, gr, tp, all));
            }
        }
        if (huff && !refagg && !class_widths.empty()) {
            // Collective bitmap of the height class (§6.5.9).
            std::int32_t bmsize = 0;
            if (!t_bmsize->Decode(*br, bmsize)) Fail("OOB BMSIZE");
            br->Align();
            Bitmap coll;
            std::span<const std::byte> rest = br->Rest();
            if (bmsize == 0) {
                coll = MakeBitmap(static_cast<int>(totwidth), static_cast<int>(hcheight), 0);
                const std::size_t need = coll.bits.size();
                if (rest.size() < need) Fail("truncated uncompressed collective bitmap");
                std::memcpy(coll.bits.data(), rest.data(), need);
                br->SkipBytes(need);
            } else {
                coll = DecodeMmrBitmap(rest.subspan(0, std::min<std::size_t>(rest.size(), static_cast<std::size_t>(bmsize))),
                                       static_cast<int>(totwidth), static_cast<int>(hcheight), nullptr);
                br->SkipBytes(static_cast<std::size_t>(bmsize));
            }
            int x0 = 0;
            for (int w : class_widths) {
                Bitmap s = MakeBitmap(w, static_cast<int>(hcheight), 0);
                for (int y = 0; y < s.height; ++y) {
                    for (int x = 0; x < w; ++x) {
                        if (BmGet(coll, x0 + x, y)) BmSet(s, x, y, 1);
                    }
                }
                add(std::move(s));
                x0 += w;
            }
        }
    }

    // Export flags (§6.5.10).
    SymbolDict out;
    std::size_t i = 0;
    int exflag = 0;
    int empty_runs = 0;
    const std::size_t total = inputs.size() + created.size();
    std::vector<bool> exported(total, false);
    while (i < total) {
        std::int32_t run = 0;
        if (huff) {
            if (!StandardTable(1).Decode(*br, run)) Fail("OOB export run");
        } else if (!IAEX.Decode(mq, run)) {
            Fail("OOB export run");
        }
        if (run < 0) Fail("negative export run");
        if (run == 0 && ++empty_runs > 1000) Fail("too many empty export runs");
        const std::size_t n = std::min<std::size_t>(static_cast<std::size_t>(run), total - i);
        if (exflag) for (std::size_t k = 0; k < n; ++k) exported[i + k] = true;
        i += n;
        exflag ^= 1;
    }
    for (std::size_t k = 0; k < total; ++k) {
        if (!exported[k]) continue;
        if (k < inputs.size()) {
            // Re-export an input symbol: share its bitmap.
            out.symbols.push_back(std::make_shared<const Bitmap>(*inputs[k]));
        } else {
            out.symbols.push_back(created[k - inputs.size()]);
        }
    }
    (void)num_ex;
    return out;
}

// §7.4.4: text region segment.
Bitmap TextRegionSegment(State& st, const SegmentHeader& sh, std::span<const std::byte> body, const RegionInfo& ri) {
    const std::uint16_t flags = U16(body, 17);
    TextParams p;
    p.width = static_cast<int>(ri.width);
    p.height = static_cast<int>(ri.height);
    p.huff = flags & 1;
    p.refine = (flags >> 1) & 1;
    p.log_strips = (flags >> 2) & 3;
    p.ref_corner = (flags >> 4) & 3;
    p.transposed = (flags >> 6) & 1;
    p.comb_op = (flags >> 7) & 3;
    p.def_pixel = (flags >> 9) & 1;
    int dso = (flags >> 10) & 0x1F;
    if (dso > 15) dso -= 32;
    p.ds_offset = dso;
    p.r_template = (flags >> 15) & 1;
    std::size_t off = 19;
    std::uint16_t hflags = 0;
    if (p.huff) {
        hflags = U16(body, off);
        off += 2;
    }
    if (p.refine && p.r_template == 0) {
        for (int i = 0; i < 4; ++i) p.rat[i] = static_cast<std::int8_t>(U8(body, off + static_cast<std::size_t>(i)));
        off += 4;
    }
    p.num_instances = U32(body, off);
    off += 4;

    const std::vector<const Bitmap*> symbols = CollectSymbols(st, sh.refs);
    std::span<const std::byte> data = body.subspan(std::min(off, body.size()));
    std::vector<MQState> gr;
    if (p.refine) gr.assign(kRefinementContextSize, MQState{});
    if (!p.huff) {
        MQDecoder mq(data);
        TextCtx cx(CeilLog2(static_cast<std::uint32_t>(symbols.size())));
        return DecodeText(Coder{&mq, nullptr}, &cx, gr, p, symbols);
    }
    const std::vector<const HuffTable*> custom = CollectTables(st, sh.refs);
    TablePicker pick{custom};
    p.fs = &pick.Pick(hflags & 3, {6, 7, 0, 0});
    p.ds = &pick.Pick((hflags >> 2) & 3, {8, 9, 10, 0});
    p.dt = &pick.Pick((hflags >> 4) & 3, {11, 12, 13, 0});
    p.rdw = &pick.Pick((hflags >> 6) & 3, {14, 15, 0, 0});
    p.rdh = &pick.Pick((hflags >> 8) & 3, {14, 15, 0, 0});
    p.rdx = &pick.Pick((hflags >> 10) & 3, {14, 15, 0, 0});
    p.rdy = &pick.Pick((hflags >> 12) & 3, {14, 15, 0, 0});
    p.rsize = &pick.Pick((hflags >> 14) & 1, {1, 0});
    BitReader br(data);
    const HuffTable symcodes = ReadSymbolIdTable(br, static_cast<std::uint32_t>(symbols.size()));
    p.symcodes = &symcodes;
    return DecodeText(Coder{nullptr, &br}, nullptr, gr, p, symbols);
}

// §7.4.5 / §6.7: pattern dictionary segment.
std::vector<std::shared_ptr<const Bitmap>> PatternDictSegment(std::span<const std::byte> body) {
    const std::uint8_t flags = U8(body, 0);
    GenericParams gp;
    gp.mmr = flags & 1;
    gp.gbtemplate = (flags >> 1) & 3;
    const int pw = U8(body, 1), ph = U8(body, 2);
    const std::uint32_t graymax = U32(body, 3);
    if (pw == 0 || ph == 0 || graymax > (1u << 16)) Fail("invalid pattern dictionary");
    // §6.7.5: AT pixels of the collective bitmap.
    gp.gbat[0] = static_cast<std::int8_t>(-pw);
    gp.gbat[1] = 0;
    if (gp.gbtemplate == 0) {
        gp.gbat[2] = -3; gp.gbat[3] = -1;
        gp.gbat[4] = 2;  gp.gbat[5] = -2;
        gp.gbat[6] = -2; gp.gbat[7] = -2;
    }
    const int cw = static_cast<int>((graymax + 1) * static_cast<std::uint32_t>(pw));
    const Bitmap coll = DecodeGenericRegion(body.subspan(7), gp, cw, ph);
    std::vector<std::shared_ptr<const Bitmap>> out;
    for (std::uint32_t g = 0; g <= graymax; ++g) {
        Bitmap b = MakeBitmap(pw, ph, 0);
        for (int y = 0; y < ph; ++y) {
            for (int x = 0; x < pw; ++x) {
                if (BmGet(coll, static_cast<int>(g) * pw + x, y)) BmSet(b, x, y, 1);
            }
        }
        out.push_back(std::make_shared<const Bitmap>(std::move(b)));
    }
    return out;
}

// §7.4.5 / §6.6: halftone region segment.
Bitmap HalftoneRegionSegment(State& st, const SegmentHeader& sh, std::span<const std::byte> body,
                             const RegionInfo& ri) {
    const std::uint8_t flags = U8(body, 17);
    const bool mmr = flags & 1;
    const int htemplate = (flags >> 1) & 3;
    const bool enableskip = (flags >> 3) & 1;
    const int combop = (flags >> 4) & 7;
    const int defpixel = (flags >> 7) & 1;
    const std::uint32_t gw = U32(body, 18), gh = U32(body, 22);
    const std::int32_t gx = static_cast<std::int32_t>(U32(body, 26));
    const std::int32_t gy = static_cast<std::int32_t>(U32(body, 30));
    const int rx = U16(body, 34), ry = U16(body, 36);
    if (static_cast<std::uint64_t>(gw) * gh > (std::uint64_t{1} << 26)) Fail("halftone grid too large");

    const std::vector<std::shared_ptr<const Bitmap>>* pats = nullptr;
    for (std::uint32_t r : sh.refs) {
        auto it = st.patterns.find(r);
        if (it != st.patterns.end()) {
            pats = &it->second;
            break;
        }
    }
    if (!pats || pats->empty()) Fail("halftone region without a pattern dictionary");
    const int pw = (*pats)[0]->width, ph = (*pats)[0]->height;
    const int bpp = CeilLog2(static_cast<std::uint32_t>(pats->size()));  // 0 for a single pattern

    Bitmap region = MakeBitmap(static_cast<int>(ri.width), static_cast<int>(ri.height), defpixel);
    const int igw = static_cast<int>(gw), igh = static_cast<int>(gh);

    // Skip mask (§6.6.5.1): grid cells whose pattern lies wholly outside.
    Bitmap skip;
    if (enableskip) {
        skip = MakeBitmap(igw, igh, 0);
        for (int mg = 0; mg < igh; ++mg) {
            for (int ng = 0; ng < igw; ++ng) {
                const std::int64_t x = (static_cast<std::int64_t>(gx) + static_cast<std::int64_t>(mg) * ry +
                                        static_cast<std::int64_t>(ng) * rx) >> 8;
                const std::int64_t y = (static_cast<std::int64_t>(gy) + static_cast<std::int64_t>(mg) * rx -
                                        static_cast<std::int64_t>(ng) * ry) >> 8;
                if (x + pw <= 0 || x >= region.width || y + ph <= 0 || y >= region.height) BmSet(skip, ng, mg, 1);
            }
        }
    }

    // Gray-scale image (Annex C.5): bit-planes MSB first, Gray-coded.
    std::span<const std::byte> data = body.subspan(38);
    std::vector<Bitmap> planes(static_cast<std::size_t>(bpp));
    GenericParams gp;
    gp.mmr = mmr;
    gp.gbtemplate = htemplate;
    if (htemplate <= 1) { gp.gbat[0] = 3; gp.gbat[1] = -1; }
    else { gp.gbat[0] = 2; gp.gbat[1] = -1; }
    if (htemplate == 0) {
        gp.gbat[2] = -3; gp.gbat[3] = -1;
        gp.gbat[4] = 2;  gp.gbat[5] = -2;
        gp.gbat[6] = -2; gp.gbat[7] = -2;
    }
    MQDecoder mq;
    std::vector<MQState> stats;
    if (!mmr) {
        mq.Init(data);
        stats.assign(GenericContextSize(htemplate), MQState{});
    }
    std::size_t pos = 0;
    for (int j = bpp - 1; j >= 0; --j) {
        Bitmap& pl = planes[static_cast<std::size_t>(j)];
        if (mmr) {
            std::size_t used = 0;
            pl = DecodeMmrBitmap(data.subspan(std::min(pos, data.size())), igw, igh, &used);
            pos += used;
        } else {
            pl = MakeBitmap(igw, igh, 0);
            // Generic decoding with USESKIP (§6.2.5.7 / C.5 step 3).
            for (int y = 0; y < igh; ++y) {
                for (int x = 0; x < igw; ++x) {
                    if (enableskip && BmGet(skip, x, y)) continue;
                    if (mq.Decode(stats[GenericContext(pl, x, y, htemplate, gp.gbat)])) BmSet(pl, x, y, 1);
                }
            }
        }
        if (j + 1 < bpp) {
            const Bitmap& above = planes[static_cast<std::size_t>(j + 1)];
            for (std::size_t k = 0; k < pl.bits.size(); ++k) pl.bits[k] ^= above.bits[k];
        }
    }

    // Render the grid (§6.6.5.2).
    for (int mg = 0; mg < igh; ++mg) {
        for (int ng = 0; ng < igw; ++ng) {
            if (enableskip && BmGet(skip, ng, mg)) continue;
            std::uint32_t g = 0;
            for (int j = bpp - 1; j >= 0; --j) g = (g << 1) | static_cast<std::uint32_t>(BmGet(planes[static_cast<std::size_t>(j)], ng, mg));
            g = std::min<std::uint32_t>(g, static_cast<std::uint32_t>(pats->size() - 1));
            const std::int64_t x = (static_cast<std::int64_t>(gx) + static_cast<std::int64_t>(mg) * ry +
                                    static_cast<std::int64_t>(ng) * rx) >> 8;
            const std::int64_t y = (static_cast<std::int64_t>(gy) + static_cast<std::int64_t>(mg) * rx -
                                    static_cast<std::int64_t>(ng) * ry) >> 8;
            Combine(region, *(*pats)[g], static_cast<int>(x), static_cast<int>(y), combop);
        }
    }
    return region;
}

// Walk one segment stream (the globals or the page stream).
void ProcessSegments(std::span<const std::byte> stream, State& st, bool globals) {
    const std::byte* p = stream.data();
    const std::byte* end = p + stream.size();
    while (p < end && !st.page_done) {
        const SegmentHeader sh = ParseSegmentHeader(p, end);
        p += sh.header_bytes;
        const bool unknown_length = sh.length == 0xFFFFFFFFu;
        std::size_t len;
        if (unknown_length) {
            if (sh.type != 38 && sh.type != 39) Fail("unknown data length outside an immediate generic region");
            len = UnknownGenericLength(p, end);
        } else {
            len = sh.length;
        }
        if (static_cast<std::size_t>(end - p) < len) Fail("segment data truncated");
        const std::span<const std::byte> body{p, len};
        p += len;

        // Only the first page's segments (and global ones) count.
        if (sh.page != 0 && st.have_page && sh.page != st.page_number) continue;
        if (sh.page != 0 && !st.have_page && sh.type != 48 && !globals) {
            // A region before any page information is ill-formed; skip.
            if (sh.type != 0 && sh.type != 16 && sh.type != 53) continue;
        }

        switch (sh.type) {
            case 48: {  // page information (§7.4.8)
                if (st.have_page) {
                    if (sh.page != st.page_number) continue;
                    Fail("multiple page-information segments for one page");
                }
                if (body.size() < 19) Fail("page information segment too short");
                st.have_page = true;
                st.page_number = sh.page;
                st.page_width = U32(body, 0);
                st.page_height = U32(body, 4);
                const std::uint8_t pflags = U8(body, 16);
                st.page_default = (pflags >> 2) & 1;
                if (st.page_width == 0 || st.page_width > (1u << 24)) Fail("invalid page width");
                if (st.page_height == 0 || (st.page_height > (1u << 24) && st.page_height != 0xFFFFFFFFu)) {
                    Fail("invalid page height");
                }
                st.page = MakeBitmap(static_cast<int>(st.page_width),
                                     st.page_height == 0xFFFFFFFFu ? 0 : static_cast<int>(st.page_height),
                                     st.page_default);
                break;
            }
            case 0:  // symbol dictionary
                st.dicts[sh.number] = SymbolDictSegment(st, sh, body);
                break;
            case 16:  // pattern dictionary
                st.patterns[sh.number] = PatternDictSegment(body);
                break;
            case 53:  // code table
                st.tables[sh.number] = ParseCodeTable(body);
                break;
            case 4: case 6: case 7:          // text region
            case 20: case 22: case 23:       // halftone region
            case 36: case 38: case 39:       // generic region
            case 40: case 42: case 43: {     // generic refinement region
                if (!st.have_page) Fail("region segment before page information");
                RegionInfo ri = ParseRegionInfo(body);
                Bitmap bm;
                if (sh.type <= 7) bm = TextRegionSegment(st, sh, body, ri);
                else if (sh.type <= 23) bm = HalftoneRegionSegment(st, sh, body, ri);
                else if (sh.type <= 39) bm = GenericRegionSegment(body, ri, unknown_length);
                else bm = RefinementRegionSegment(st, sh, body, ri);
                const bool intermediate = (sh.type == 4 || sh.type == 20 || sh.type == 36 || sh.type == 40);
                if (intermediate) st.intermediate[sh.number] = std::move(bm);
                else PlaceRegion(st, bm, ri);
                break;
            }
            case 49:  // end of page
                if (sh.page == st.page_number) st.page_done = true;
                break;
            case 50:  // end of stripe (§7.4.10): rows up to this one exist
                if (body.size() >= 4) {
                    const std::uint32_t row = U32(body, 0);
                    st.striped_end = std::max(st.striped_end, row + 1);
                    EnsurePageRows(st, row + 1);
                }
                break;
            default:
                // End of file, profiles, extensions, colour palettes:
                // nothing to draw.
                break;
        }
    }
}

}  // namespace

DecodedImage Decode(std::span<const std::byte> page, std::span<const std::byte> globals) {
    if (page.empty()) Fail("empty input (no segments)");
    State st;
    if (!globals.empty()) ProcessSegments(globals, st, true);
    ProcessSegments(page, st, false);
    if (!st.have_page) Fail("stream contains no page-information segment");

    DecodedImage out{};
    out.width = st.page_width;
    out.height = static_cast<std::uint32_t>(st.page.height);
    out.components = 1;
    out.pixels = std::move(st.page.bits);
    return out;
}

}  // namespace foundation::jbig2

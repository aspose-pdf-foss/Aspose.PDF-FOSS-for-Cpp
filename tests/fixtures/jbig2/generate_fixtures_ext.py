#!/usr/bin/env python3
"""Generate the extended JBIG2 fixtures (`ext_*`) for the JBIG2 decoder.

There is no JBIG2 encoder on the build machines that covers the whole
of ITU-T T.88, so this script carries a small one: an MQ arithmetic
coder, generic and refinement region coding, arithmetic integer coding,
the standard Huffman tables, symbol dictionaries and text regions (both
arithmetic and Huffman coded, with refinement and aggregation), pattern
dictionaries and halftone regions, custom Huffman tables, striped pages
with an unknown height, and multi-page streams. MMR (T.6) data comes
from libtiff via Pillow's Group 4 TIFF writer.

The oracle is jbig2dec (`jbig2dec -e`), an implementation independent of
the decoder under test. Each fixture is an embedded page stream
`<name>.jb2` (plus `<name>.glob` when it has global segments) and the
jbig2dec output `<name>.pbm`.

Run under Linux (e.g. WSL Ubuntu 24.04) with jbig2dec and Pillow:
    python3 generate_fixtures_ext.py
"""

from __future__ import annotations

import io
import math
import os
import struct
import subprocess
import tempfile

from PIL import Image

OUT = os.path.dirname(os.path.abspath(__file__))
VARY = True

# ---------------------------------------------------------------------------
# Bitmaps: lists of rows, each a list of 0/1 (1 = black)
# ---------------------------------------------------------------------------


def blank(w, h, v=0):
    return [[v] * w for _ in range(h)]


def get(bm, x, y):
    if 0 <= y < len(bm) and 0 <= x < len(bm[0] if bm else []):
        return bm[y][x]
    return 0


def glyph(seed, w, h):
    """A deterministic blob-like glyph."""
    bm = blank(w, h)
    for y in range(h):
        for x in range(w):
            v = math.sin(x * 0.9 + seed) + math.cos(y * 0.7 + seed * 1.3) + ((x * 7 + y * 3 + seed) % 5) * 0.15
            bm[y][x] = 1 if v > 0.4 else 0
        bm[y][0] = 1 if y % 2 == 0 else bm[y][0]
    return bm


def picture(w, h, seed=0):
    bm = blank(w, h)
    for y in range(h):
        for x in range(w):
            d = math.hypot(x - w * 0.4, y - h * 0.5)
            v = (d < min(w, h) * 0.3) ^ (((x + seed) // 6 + y // 5) % 3 == 0) ^ ((x * y + seed) % 17 == 0)
            bm[y][x] = 1 if v else 0
    return bm


# ---------------------------------------------------------------------------
# MQ arithmetic encoder (T.88 Annex E)
# ---------------------------------------------------------------------------

QE = [
    (0x5601, 1, 1, 1), (0x3401, 2, 6, 0), (0x1801, 3, 9, 0), (0x0AC1, 4, 12, 0),
    (0x0521, 5, 29, 0), (0x0221, 38, 33, 0), (0x5601, 7, 6, 1), (0x5401, 8, 14, 0),
    (0x4801, 9, 14, 0), (0x3801, 10, 14, 0), (0x3001, 11, 17, 0), (0x2401, 12, 18, 0),
    (0x1C01, 13, 20, 0), (0x1601, 29, 21, 0), (0x5601, 15, 14, 1), (0x5401, 16, 14, 0),
    (0x5101, 17, 15, 0), (0x4801, 18, 16, 0), (0x3801, 19, 17, 0), (0x3401, 20, 18, 0),
    (0x3001, 21, 19, 0), (0x2801, 22, 19, 0), (0x2401, 23, 20, 0), (0x2201, 24, 21, 0),
    (0x1C01, 25, 22, 0), (0x1801, 26, 23, 0), (0x1601, 27, 24, 0), (0x1401, 28, 25, 0),
    (0x1201, 29, 26, 0), (0x1101, 30, 27, 0), (0x0AC1, 31, 28, 0), (0x09C1, 32, 29, 0),
    (0x08A1, 33, 30, 0), (0x0521, 34, 31, 0), (0x0441, 35, 32, 0), (0x02A1, 36, 33, 0),
    (0x0221, 37, 34, 0), (0x0141, 38, 35, 0), (0x0111, 39, 36, 0), (0x0085, 40, 37, 0),
    (0x0049, 41, 38, 0), (0x0025, 42, 39, 0), (0x0015, 43, 40, 0), (0x0009, 44, 41, 0),
    (0x0005, 45, 42, 0), (0x0001, 45, 43, 0), (0x5601, 46, 46, 0),
]


class Stats(dict):
    """Context -> [index, mps]."""

    def __missing__(self, key):
        v = [0, 0]
        self[key] = v
        return v


class MQEncoder:
    def __init__(self):
        self.a = 0x8000
        self.c = 0
        self.ct = 12
        self.buf = bytearray([0])  # buf[0] is the byte before the start
        self.bp = 0

    def _byteout(self):
        if self.buf[self.bp] == 0xFF:
            self._emit((self.c >> 20) & 0xFF)
            self.c &= 0xFFFFF
            self.ct = 7
        elif self.c < 0x8000000:
            self._emit((self.c >> 19) & 0xFF)
            self.c &= 0x7FFFF
            self.ct = 8
        else:
            self.buf[self.bp] += 1
            if self.buf[self.bp] == 0xFF:
                self.c &= 0x7FFFFFF
                self._emit((self.c >> 20) & 0xFF)
                self.c &= 0xFFFFF
                self.ct = 7
            else:
                self._emit((self.c >> 19) & 0xFF)
                self.c &= 0x7FFFF
                self.ct = 8

    def _emit(self, b):
        self.bp += 1
        self.buf.append(b)

    def _renorm(self):
        while True:
            self.a = (self.a << 1) & 0xFFFF
            self.c = (self.c << 1) & 0xFFFFFFFF
            self.ct -= 1
            if self.ct == 0:
                self._byteout()
            if self.a & 0x8000:
                break

    def encode(self, stats, cx, d):
        st = stats[cx]
        qe, nmps, nlps, sw = QE[st[0]]
        if d == st[1]:
            self.a -= qe
            if (self.a & 0x8000) == 0:
                if self.a < qe:
                    self.a = qe
                else:
                    self.c += qe
                st[0] = nmps
                self._renorm()
            else:
                self.c += qe
        else:
            self.a -= qe
            if self.a < qe:
                self.c += qe
            else:
                self.a = qe
            if sw:
                st[1] = 1 - st[1]
            st[0] = nlps
            self._renorm()

    def flush(self, marker=True):
        tempc = self.c + self.a
        self.c |= 0xFFFF
        if self.c >= tempc:
            self.c -= 0x8000
        self.c = (self.c << self.ct) & 0xFFFFFFFF
        self._byteout()
        self.c = (self.c << self.ct) & 0xFFFFFFFF
        self._byteout()
        end = self.bp + 1 if self.buf[self.bp] != 0xFF else self.bp
        data = bytes(self.buf[1:end])
        return data + (b"\xff\xac" if marker else b"")


# ---------------------------------------------------------------------------
# Generic region (§6.2) and refinement (§6.3) coding
# ---------------------------------------------------------------------------

# Context templates in the decoder's bit order: (dx, dy, AT index or -1).
GT = [
    [(-1, 0, -1), (-2, 0, -1), (-3, 0, -1), (-4, 0, -1), (0, 0, 0), (2, -1, -1), (1, -1, -1), (0, -1, -1),
     (-1, -1, -1), (-2, -1, -1), (0, 0, 1), (0, 0, 2), (1, -2, -1), (0, -2, -1), (-1, -2, -1), (0, 0, 3)],
    [(-1, 0, -1), (-2, 0, -1), (-3, 0, -1), (0, 0, 0), (2, -1, -1), (1, -1, -1), (0, -1, -1), (-1, -1, -1),
     (-2, -1, -1), (2, -2, -1), (1, -2, -1), (0, -2, -1), (-1, -2, -1)],
    [(-1, 0, -1), (-2, 0, -1), (0, 0, 0), (1, -1, -1), (0, -1, -1), (-1, -1, -1), (-2, -1, -1), (1, -2, -1),
     (0, -2, -1), (-1, -2, -1)],
    [(-1, 0, -1), (-2, 0, -1), (-3, 0, -1), (-4, 0, -1), (0, 0, 0), (1, -1, -1), (0, -1, -1), (-1, -1, -1),
     (-2, -1, -1), (-3, -1, -1)],
]
SLTP = [0x9B25, 0x0795, 0x00E5, 0x0195]
DEFAULT_AT = [[3, -1, -3, -1, 2, -2, -2, -2], [3, -1], [2, -1], [2, -1]]


def gctx(bm, x, y, tmpl, at):
    cx = 0
    for b, (dx, dy, a) in enumerate(GT[tmpl]):
        if a >= 0:
            dx, dy = at[2 * a], at[2 * a + 1]
        cx |= get(bm, x + dx, y + dy) << b
    return cx


def encode_generic(mq, stats, bm, tmpl, at, tpgdon=False, skip=None):
    h = len(bm)
    w = len(bm[0]) if h else 0
    out = blank(w, h)
    ltp = 0
    for y in range(h):
        if tpgdon:
            same = y > 0 and bm[y] == bm[y - 1]
            mq.encode(stats, SLTP[tmpl], int(same) ^ ltp)
            ltp = int(same)
            if ltp:
                out[y] = list(out[y - 1])
                continue
        for x in range(w):
            if skip is not None and skip[y][x]:
                continue
            mq.encode(stats, gctx(out, x, y, tmpl, at), bm[y][x])
            out[y][x] = bm[y][x]


def rctx(img, ref, dx, dy, tmpl, at, x, y):
    rx, ry = x - dx, y - dy
    if tmpl == 0:
        bits = [get(img, x - 1, y), get(img, x + 1, y - 1), get(img, x, y - 1), get(img, x + at[0], y + at[1]),
                get(ref, rx + 1, ry + 1), get(ref, rx, ry + 1), get(ref, rx - 1, ry + 1), get(ref, rx + 1, ry),
                get(ref, rx, ry), get(ref, rx - 1, ry), get(ref, rx + 1, ry - 1), get(ref, rx, ry - 1),
                get(ref, rx + at[2], ry + at[3])]
    else:
        bits = [get(img, x - 1, y), get(img, x + 1, y - 1), get(img, x, y - 1), get(img, x - 1, y - 1),
                get(ref, rx + 1, ry + 1), get(ref, rx, ry + 1), get(ref, rx + 1, ry), get(ref, rx, ry),
                get(ref, rx - 1, ry), get(ref, rx, ry - 1)]
    return sum(b << i for i, b in enumerate(bits))


def implicit(ref, dx, dy, x, y):
    i, j = x - dx, y - dy
    m = get(ref, i, j)
    for v in (-1, 0, 1):
        for u in (-1, 0, 1):
            if get(ref, i + u, j + v) != m:
                return -1
    return m


def encode_refinement(mq, stats, bm, ref, dx, dy, tmpl, at, tpgron=False):
    h = len(bm)
    w = len(bm[0]) if h else 0
    img = blank(w, h)
    sltp = 0x100 if tmpl == 0 else 0x40
    ltp = 0
    for y in range(h):
        if tpgron:
            ok = all(implicit(ref, dx, dy, x, y) in (-1, bm[y][x]) for x in range(w))
            mq.encode(stats, sltp, int(ok) ^ ltp)
            ltp = int(ok)
        for x in range(w):
            if ltp and implicit(ref, dx, dy, x, y) >= 0:
                img[y][x] = bm[y][x]
                continue
            mq.encode(stats, rctx(img, ref, dx, dy, tmpl, at, x, y), bm[y][x])
            img[y][x] = bm[y][x]


class ArithInt:
    """Arithmetic integer coder (Annex A); one instance per IAx context bank."""

    def __init__(self):
        self.stats = Stats()

    def encode(self, mq, v):
        prev = [1]

        def bit(d):
            mq.encode(self.stats, prev[0], d)
            p = prev[0]
            prev[0] = ((p << 1) | d) if p < 256 else ((((p << 1) | d) & 511) | 256)

        if v is None:  # OOB
            for d in (1, 0, 0, 0):
                bit(d)
            return
        s, m = (1, -v) if v < 0 else (0, v)
        for prefix, n, off in (([0], 2, 0), ([1, 0], 4, 4), ([1, 1, 0], 6, 20), ([1, 1, 1, 0], 8, 84),
                               ([1, 1, 1, 1, 0], 12, 340), ([1, 1, 1, 1, 1], 32, 4436)):
            if m - off < (1 << n):
                bit(s)
                for d in prefix:
                    bit(d)
                for i in range(n - 1, -1, -1):
                    bit(((m - off) >> i) & 1)
                return


class ArithIaid:
    def __init__(self, n):
        self.n = n
        self.stats = Stats()

    def encode(self, mq, v):
        prev = 1
        for i in range(self.n - 1, -1, -1):
            d = (v >> i) & 1
            mq.encode(self.stats, prev, d)
            prev = (prev << 1) | d


def ceil_log2(n):
    b = 0
    while (1 << b) < n:
        b += 1
    return b


# ---------------------------------------------------------------------------
# Huffman coding (Annex B)
# ---------------------------------------------------------------------------

STD = {
    1: [(1, 4, 0, 0), (2, 8, 16, 0), (3, 16, 272, 0), (3, 32, 65808, 2)],
    2: [(1, 0, 0, 0), (2, 0, 1, 0), (3, 0, 2, 0), (4, 3, 3, 0), (5, 6, 11, 0), (6, 32, 75, 2), (6, 0, 0, 3)],
    4: [(1, 0, 1, 0), (2, 0, 2, 0), (3, 0, 3, 0), (4, 3, 4, 0), (5, 6, 12, 0), (5, 32, 76, 2)],
    6: [(5, 10, -2048, 0), (4, 9, -1024, 0), (4, 8, -512, 0), (4, 7, -256, 0), (5, 6, -128, 0), (5, 5, -64, 0),
        (4, 5, -32, 0), (2, 7, 0, 0), (3, 7, 128, 0), (3, 8, 256, 0), (4, 9, 512, 0), (4, 10, 1024, 0),
        (6, 32, -2049, 1), (6, 32, 2048, 2)],
    8: [(8, 3, -15, 0), (9, 1, -7, 0), (8, 1, -5, 0), (9, 0, -3, 0), (7, 0, -2, 0), (4, 0, -1, 0), (2, 1, 0, 0),
        (5, 0, 2, 0), (6, 0, 3, 0), (3, 4, 4, 0), (6, 1, 20, 0), (4, 4, 22, 0), (4, 5, 38, 0), (5, 6, 70, 0),
        (5, 7, 134, 0), (6, 7, 262, 0), (7, 8, 390, 0), (6, 10, 646, 0), (9, 32, -16, 1), (9, 32, 1670, 2),
        (2, 0, 0, 3)],
    11: [(1, 0, 1, 0), (2, 1, 2, 0), (4, 0, 4, 0), (4, 1, 5, 0), (5, 1, 7, 0), (5, 2, 9, 0), (6, 2, 13, 0),
         (7, 2, 17, 0), (7, 3, 21, 0), (7, 4, 29, 0), (7, 5, 45, 0), (7, 6, 77, 0), (7, 32, 141, 2)],
    15: [(7, 4, -24, 0), (6, 2, -8, 0), (5, 1, -4, 0), (4, 0, -2, 0), (3, 0, -1, 0), (1, 0, 0, 0), (3, 0, 1, 0),
         (4, 0, 2, 0), (5, 1, 3, 0), (6, 2, 5, 0), (7, 4, 9, 0), (7, 32, -25, 1), (7, 32, 25, 2)],
}


def assign_codes(lines):
    """Prefix codes per Annex B.3; returns a list of (code, length) per line."""
    maxlen = max(l[0] for l in lines)
    count = [0] * (maxlen + 1)
    for l in lines:
        count[l[0]] += 1
    count[0] = 0
    codes = [None] * len(lines)
    first = 0
    for ln in range(1, maxlen + 1):
        first = (first + count[ln - 1]) << 1
        cur = first
        for i, l in enumerate(lines):
            if l[0] == ln:
                codes[i] = (cur, ln)
                cur += 1
    return codes


class BitWriter:
    def __init__(self):
        self.bits = []

    def put(self, v, n):
        for i in range(n - 1, -1, -1):
            self.bits.append((v >> i) & 1)

    def align(self):
        while len(self.bits) % 8:
            self.bits.append(0)

    def raw(self, data):
        self.align()
        for b in data:
            self.put(b, 8)

    def data(self):
        self.align()
        return bytes(int("".join(map(str, self.bits[i:i + 8])), 2) for i in range(0, len(self.bits), 8))


class HuffEncoder:
    def __init__(self, lines):
        self.lines = lines
        self.codes = assign_codes(lines)

    def encode(self, bw, v):
        for (pl, rl, low, kind), code in zip(self.lines, self.codes):
            if pl == 0:
                continue
            if v is None:
                if kind == 3:
                    bw.put(*code)
                    return
                continue
            if kind == 0 and low <= v < low + (1 << rl):
                bw.put(*code)
                bw.put(v - low, rl)
                return
            if kind == 1 and v <= low:
                bw.put(*code)
                bw.put(low - v, 32)
                return
            if kind == 2 and v >= low:
                bw.put(*code)
                bw.put(v - low, 32)
                return
        raise ValueError(f"value {v} not codable")


def huff(n):
    return HuffEncoder(STD[n])


# ---------------------------------------------------------------------------
# MMR (T.6) through libtiff
# ---------------------------------------------------------------------------

def mmr(bm):
    h = len(bm)
    w = len(bm[0])
    # libtiff's fax coder treats a set bit as black; Pillow hands it mode
    # "1" data as is, so black pixels are set bits.
    img = Image.new("1", (w, h), 0)
    px = img.load()
    for y in range(h):
        for x in range(w):
            if bm[y][x]:
                px[x, y] = 1
    buf = io.BytesIO()
    img.save(buf, "TIFF", compression="group4")
    t = Image.open(io.BytesIO(buf.getvalue()))
    off = t.tag_v2[273][0]
    cnt = t.tag_v2[279][0]
    return buf.getvalue()[off:off + cnt]


# ---------------------------------------------------------------------------
# Segments
# ---------------------------------------------------------------------------

class Stream:
    def __init__(self):
        self.segs = []
        self.next = 0

    def add(self, stype, data, page=1, refs=(), length=None, number=None):
        num = self.next if number is None else number
        self.next = max(self.next, num + 1)
        refs = list(refs)
        assert len(refs) <= 4
        h = struct.pack(">I", num)
        h += bytes([stype | (0x40 if page > 255 else 0)])
        h += bytes([(len(refs) << 5)])
        rsize = 1 if num <= 256 else 2 if num <= 65536 else 4
        for r in refs:
            h += r.to_bytes(rsize, "big")
        h += page.to_bytes(4, "big") if page > 255 else bytes([page])
        h += struct.pack(">I", len(data) if length is None else length)
        self.segs.append(h + data)
        return num

    def bytes(self):
        return b"".join(self.segs)


def page_info(w, h, default=0, striped=False, stripe=0):
    flags = (default << 2)
    striping = (0x8000 | stripe) if striped else 0
    return struct.pack(">IIIIBH", w, h, 0, 0, flags, striping)


def region_info(w, h, x, y, op=0):
    return struct.pack(">IIIIB", w, h, x, y, op)


def generic_segment(bm, x=0, y=0, op=0, tmpl=0, at=None, tpgdon=False, use_mmr=False):
    h, w = len(bm), len(bm[0])
    at = at if at is not None else DEFAULT_AT[tmpl]
    flags = (1 if use_mmr else 0) | (tmpl << 1) | (8 if tpgdon else 0)
    body = region_info(w, h, x, y, op) + bytes([flags])
    if use_mmr:
        return body + mmr(bm)
    body += struct.pack(f">{len(at)}b", *at)
    mq = MQEncoder()
    encode_generic(mq, Stats(), bm, tmpl, at, tpgdon)
    return body + mq.flush()


def symdict_arith(symbols, tmpl=0, refine=None, aggregate=None, input_syms=()):
    """Arithmetic symbol dictionary. `refine` maps new-symbol index ->
    (input id, rdx, rdy); `aggregate` maps index -> list of (id, s, t) placements.
    `input_syms` are the symbols of the referred-to dictionaries."""
    inputs = len(input_syms)
    refagg = bool(refine or aggregate)
    flags = (2 if refagg else 0) | (tmpl << 10)
    at = DEFAULT_AT[tmpl]
    body = struct.pack(">H", flags) + struct.pack(f">{len(at)}b", *at)
    if refagg:
        body += struct.pack(">4b", -1, -1, -1, -1)
    body += struct.pack(">II", len(symbols), len(symbols))
    mq = MQEncoder()
    iadh, iadw, iaex, iaai = ArithInt(), ArithInt(), ArithInt(), ArithInt()
    gb, gr = Stats(), Stats()
    codelen = ceil_log2(inputs + len(symbols))
    tctx = TextCoder(codelen)
    order = sorted(range(len(symbols)), key=lambda i: (len(symbols[i]), len(symbols[i][0])))
    assert order == list(range(len(symbols))), "symbols must be sorted by height, then width"
    i = 0
    hc = 0
    allsyms = list(input_syms) + list(symbols)
    while i < len(symbols):
        h = len(symbols[i])
        iadh.encode(mq, h - hc)
        hc = h
        sw = 0
        while i < len(symbols) and len(symbols[i]) == h:
            w = len(symbols[i][0])
            iadw.encode(mq, w - sw)
            sw = w
            if not refagg:
                encode_generic(mq, gb, symbols[i], tmpl, at)
            elif refine and i in refine:
                sid, rdx, rdy = refine[i]
                iaai.encode(mq, 1)
                tctx.iaid.encode(mq, sid)
                tctx.iardx.encode(mq, rdx)
                tctx.iardy.encode(mq, rdy)
                encode_refinement(mq, gr, symbols[i], allsyms[sid], rdx, rdy, 0, [-1, -1, -1, -1])
            else:
                insts = aggregate[i]
                iaai.encode(mq, len(insts))
                encode_text(mq, tctx, gr, insts, allsyms, w, h, refine=True, rat=[-1, -1, -1, -1])
            i += 1
        iadw.encode(mq, None)
    iaex.encode(mq, inputs)
    iaex.encode(mq, len(symbols))
    return body + mq.flush()


class TextCoder:
    def __init__(self, codelen):
        self.iadt, self.iafs, self.iads, self.iait = ArithInt(), ArithInt(), ArithInt(), ArithInt()
        self.iari, self.iardw, self.iardh, self.iardx, self.iardy = (ArithInt() for _ in range(5))
        self.iaid = ArithIaid(codelen)


def encode_text(mq, tc, gr, insts, symbols, w, h, refine=False, rat=None, strips=1, ds_offset=0):
    """Arithmetic text region (§6.4), reference corner TOPLEFT, not transposed.
    `insts` is a list of (symbol id, s, t[, refinement]) sorted by strip and s,
    where a refinement is (rdw, rdh, rdx, rdy, bitmap)."""
    logs = ceil_log2(strips)
    strip_of = lambda t: (t // strips) * strips  # noqa: E731
    tc.iadt.encode(mq, 0)
    stript = 0
    firsts = 0
    idx = 0
    while idx < len(insts):
        st = strip_of(insts[idx][2])
        tc.iadt.encode(mq, (st - stript) // strips)
        stript = st
        first = True
        curs = 0
        while idx < len(insts) and strip_of(insts[idx][2]) == st:
            sid, s, t = insts[idx][:3]
            ref = insts[idx][3] if len(insts[idx]) > 3 else None
            if first:
                tc.iafs.encode(mq, s - firsts)
                firsts = s
                first = False
            else:
                tc.iads.encode(mq, s - curs - ds_offset)
            if strips != 1:
                tc.iait.encode(mq, t - st)
            tc.iaid.encode(mq, sid)
            sym = symbols[sid]
            if refine:
                tc.iari.encode(mq, 1 if ref else 0)
                if ref:
                    rdw, rdh, rdx, rdy, target = ref
                    for c, v in ((tc.iardw, rdw), (tc.iardh, rdh), (tc.iardx, rdx), (tc.iardy, rdy)):
                        c.encode(mq, v)
                    encode_refinement(mq, gr, target, sym, (rdw >> 1) + rdx, (rdh >> 1) + rdy, 0, rat)
                    sym = target
            curs = s + len(sym[0]) - 1
            idx += 1
        tc.iads.encode(mq, None)
    _ = logs


def text_segment_arith(insts, symbols, w, h, x=0, y=0, op=0, refine=False, strips=1, combop=0, defpixel=0):
    logs = ceil_log2(strips)
    flags = (2 if refine else 0) | (logs << 2) | (1 << 4) | (combop << 7) | (defpixel << 9)
    body = region_info(w, h, x, y, op) + struct.pack(">H", flags)
    rat = [-1, -1, -1, -1]
    if refine:
        body += struct.pack(">4b", *rat)
    body += struct.pack(">I", len(insts))
    mq = MQEncoder()
    tc = TextCoder(ceil_log2(len(symbols)))
    encode_text(mq, tc, Stats(), insts, symbols, w, h, refine=refine, rat=rat, strips=strips)
    return body + mq.flush()


def symdict_huff(symbols, use_mmr=False, custom_dh=None):
    """Huffman symbol dictionary (SDREFAGG = 0): collective bitmaps per
    height class, uncompressed or MMR."""
    flags = 1 | ((3 if custom_dh else 0) << 2)
    body = struct.pack(">H", flags) + struct.pack(">II", len(symbols), len(symbols))
    bw = BitWriter()
    dh = custom_dh or huff(4)
    dw = huff(2)
    bms = huff(1)
    i = 0
    hc = 0
    while i < len(symbols):
        h = len(symbols[i])
        dh.encode(bw, h - hc)
        hc = h
        sw = 0
        cls = []
        while i < len(symbols) and len(symbols[i]) == h:
            w = len(symbols[i][0])
            dw.encode(bw, w - sw)
            sw = w
            cls.append(symbols[i])
            i += 1
        dw.encode(bw, None)
        coll = [sum((s[y] for s in cls), []) for y in range(h)]
        if use_mmr:
            data = mmr(coll)
            bms.encode(bw, len(data))
            bw.raw(data)
        else:
            bms.encode(bw, 0)
            bw.align()
            for row in coll:
                for k in range(0, len(row), 8):
                    chunk = row[k:k + 8] + [0] * (8 - len(row[k:k + 8]))
                    bw.put(int("".join(map(str, chunk)), 2), 8)
    huff(1).encode(bw, 0)
    huff(1).encode(bw, len(symbols))
    return body + bw.data()


def text_segment_huff(insts, symbols, w, h, x=0, y=0, op=0, refine=False, strips=1, custom_dt=None):
    logs = ceil_log2(strips)
    # Refinement template 1 (no SBRAT field): jbig2dec does not read SBRAT
    # in Huffman mode, unlike T.88 §7.4.4.1.3.
    flags = 1 | (2 if refine else 0) | (logs << 2) | (1 << 4) | (0x8000 if refine else 0)
    # Huffman table selectors: FS B.6, DS B.8, DT B.11 or custom, RDx B.15.
    hflags = (0) | (0 << 2) | ((3 if custom_dt else 0) << 4) | (1 << 6) | (1 << 8) | (1 << 10) | (1 << 12)
    body = region_info(w, h, x, y, op) + struct.pack(">HH", flags, hflags)
    rat = [0, 0, 0, 0]
    body += struct.pack(">I", len(insts))
    bw = BitWriter()
    # Symbol ID code lengths: every run code has length 6; symbol codes get
    # varied lengths 2..(something) forming a valid prefix code.
    n = len(symbols)
    lens = []
    for k in range(n):
        lens.append(ceil_log2(n) + (1 if VARY and k % 3 == 0 and n > 2 else 0))
    # Make the lengths a valid prefix code (Kraft): fall back to fixed length.
    if sum(2.0 ** -l for l in lens) > 1:
        lens = [max(ceil_log2(n), 1)] * n
    for _ in range(35):
        bw.put(6, 4)
    run_codes = assign_codes([(6, 0, i, 0) for i in range(35)])
    for l in lens:
        bw.put(*run_codes[l])
    bw.align()
    sym_codes = assign_codes([(l, 0, i, 0) for i, l in enumerate(lens)])
    fs, ds, dt = huff(6), huff(8), (custom_dt or huff(11))
    r15 = huff(15)
    strip_of = lambda t: (t // strips) * strips  # noqa: E731
    dt.encode(bw, 0)
    stript = 0
    firsts = 0
    idx = 0
    gr = Stats()
    while idx < len(insts):
        st = strip_of(insts[idx][2])
        dt.encode(bw, (st - stript) // strips)
        stript = st
        first = True
        curs = 0
        while idx < len(insts) and strip_of(insts[idx][2]) == st:
            sid, s, t = insts[idx][:3]
            ref = insts[idx][3] if len(insts[idx]) > 3 else None
            if first:
                fs.encode(bw, s - firsts)
                firsts = s
                first = False
            else:
                ds.encode(bw, s - curs)
            if strips != 1:
                bw.put(t - st, logs)
            bw.put(*sym_codes[sid])
            sym = symbols[sid]
            if refine:
                bw.put(1 if ref else 0, 1)
                if ref:
                    rdw, rdh, rdx, rdy, target = ref
                    for v in (rdw, rdh, rdx, rdy):
                        r15.encode(bw, v)
                    mq = MQEncoder()
                    encode_refinement(mq, gr, target, sym, (rdw >> 1) + rdx, (rdh >> 1) + rdy, 1, rat)
                    data = mq.flush()  # terminated with 0xFF 0xAC, counted in BMSIZE
                    huff(1).encode(bw, len(data))
                    bw.raw(data)
                    sym = target
            curs = s + len(sym[0]) - 1
            idx += 1
        ds.encode(bw, None)
    return body + bw.data()


def custom_table_segment(lines_spec, htlow, hthigh, low_pl, high_pl, oob_pl=None, htps=4, htrs=4):
    """A code table segment (§7.4.13) and the matching encoder."""
    flags = (1 if oob_pl is not None else 0) | ((htps - 1) << 1) | ((htrs - 1) << 4)
    bw = BitWriter()
    lines = []
    cur = htlow
    for pl, rl in lines_spec:
        bw.put(pl, htps)
        bw.put(rl, htrs)
        lines.append((pl, rl, cur, 0))
        cur += 1 << rl
    assert cur == hthigh
    bw.put(low_pl, htps)
    bw.put(high_pl, htps)
    lines.append((low_pl, 32, htlow - 1, 1))
    lines.append((high_pl, 32, hthigh, 2))
    if oob_pl is not None:
        bw.put(oob_pl, htps)
        lines.append((oob_pl, 0, 0, 3))
    # One spare byte: jbig2dec wants a bit beyond the last line's prefix.
    data = struct.pack(">Bii", flags, htlow, hthigh) + bw.data() + bytes(1)
    return data, HuffEncoder(lines)


def pattern_dict_segment(patterns, use_mmr=False, tmpl=0):
    pw, ph = len(patterns[0][0]), len(patterns[0])
    flags = (1 if use_mmr else 0) | (tmpl << 1)
    body = struct.pack(">BBBI", flags, pw, ph, len(patterns) - 1)
    coll = [sum((p[y] for p in patterns), []) for y in range(ph)]
    if use_mmr:
        return body + mmr(coll)
    at = [-pw, 0, -3, -1, 2, -2, -2, -2] if tmpl == 0 else [-pw, 0]
    mq = MQEncoder()
    encode_generic(mq, Stats(), coll, tmpl, at)
    return body + mq.flush()


def halftone_segment(grid, npats, pw, ph, w, h, x=0, y=0, op=0, use_mmr=False, tmpl=0,
                     hgx=0, hgy=0, hrx=None, hry=0, skip=False, combop=0, defpixel=0):
    gh_, gw_ = len(grid), len(grid[0])
    hrx = (pw << 8) if hrx is None else hrx
    flags = (1 if use_mmr else 0) | (tmpl << 1) | (8 if skip else 0) | (combop << 4) | (defpixel << 7)
    body = region_info(w, h, x, y, op) + bytes([flags])
    body += struct.pack(">IIiiHH", gw_, gh_, hgx, hgy, hrx, hry)
    bpp = ceil_log2(npats)
    skipmask = None
    if skip:
        skipmask = blank(gw_, gh_)
        for mg in range(gh_):
            for ng in range(gw_):
                xx = (hgx + mg * hry + ng * hrx) >> 8
                yy = (hgy + mg * hrx - ng * hry) >> 8
                if xx + pw <= 0 or xx >= w or yy + ph <= 0 or yy >= h:
                    skipmask[mg][ng] = 1
    gray = [[v ^ (v >> 1) for v in row] for row in grid]
    planes = [[[(gray[r][c] >> j) & 1 for c in range(gw_)] for r in range(gh_)] for j in range(bpp)]
    if skipmask:
        for j in range(bpp):
            for r in range(gh_):
                for c in range(gw_):
                    if skipmask[r][c]:
                        planes[j][r][c] = 0
    if use_mmr:
        data = b"".join(mmr(planes[j]) for j in range(bpp - 1, -1, -1))
        return body + data
    at = [3 if tmpl <= 1 else 2, -1, -3, -1, 2, -2, -2, -2]
    mq = MQEncoder()
    stats = Stats()
    for j in range(bpp - 1, -1, -1):
        encode_generic(mq, stats, planes[j], tmpl, at[:8 if tmpl == 0 else 2], skip=skipmask)
    return body + mq.flush()


def refinement_segment(target, ref, w, h, x, y, op=0, tmpl=0, tpgron=False):
    flags = tmpl | (2 if tpgron else 0)
    body = region_info(w, h, x, y, op) + bytes([flags])
    at = [-1, -1, -1, -1]
    if tmpl == 0:
        body += struct.pack(">4b", *at)
    mq = MQEncoder()
    encode_refinement(mq, Stats(), target, ref, 0, 0, tmpl, at, tpgron)
    return body + mq.flush()


# ---------------------------------------------------------------------------
# Oracle and output
# ---------------------------------------------------------------------------

def jbig2dec(page: bytes, glob: bytes | None) -> bytes:
    with tempfile.TemporaryDirectory() as d:
        pp = os.path.join(d, "page.jb2")
        with open(pp, "wb") as f:
            f.write(page)
        args = ["jbig2dec", "-e", "-q", "-t", "pbm", "-o", os.path.join(d, "out.pbm")]
        if glob:
            gp = os.path.join(d, "glob.jb2")
            with open(gp, "wb") as f:
                f.write(glob)
            args += [gp, pp]
        else:
            args += [pp]
        subprocess.run(args, check=True)
        with open(os.path.join(d, "out.pbm"), "rb") as f:
            return f.read()


def write(name, page: Stream, glob: Stream | None = None, oracle_page: Stream | None = None):
    pb = page.bytes()
    gb = glob.bytes() if glob else None
    pbm = jbig2dec((oracle_page or page).bytes(), gb)
    with open(os.path.join(OUT, f"{name}.jb2"), "wb") as f:
        f.write(pb)
    if gb:
        with open(os.path.join(OUT, f"{name}.glob"), "wb") as f:
            f.write(gb)
    with open(os.path.join(OUT, f"{name}.pbm"), "wb") as f:
        f.write(pbm)
    print(f"{name}: {len(pb)} bytes" + (f" + {len(gb)} globals" if gb else ""))


def render_text(insts, symbols, w, h):
    """What a TOPLEFT, OR-combined text region with these instances shows."""
    bm = blank(w, h)
    for inst in insts:
        sid, sx, ty = inst[:3]
        sym = inst[3][4] if len(inst) > 3 and inst[3] else symbols[sid]
        for y in range(len(sym)):
            for x in range(len(sym[0])):
                if 0 <= ty + y < h and 0 <= sx + x < w and sym[y][x]:
                    bm[ty + y][sx + x] = 1
    return bm


def pbm_diff(pbm, bm, ox, oy):
    """Pixels of `bm` placed at (ox, oy) that the PBM page shows differently."""
    lines = pbm.split(bytes([10]), 2)
    w = int(lines[1].split()[0])
    st = (w + 7) // 8
    px = lines[2]
    return sum(((px[(oy + y) * st + (ox + x) // 8] >> (7 - (ox + x) % 8)) & 1) != bm[y][x]
               for y in range(len(bm)) for x in range(len(bm[0])))


def write_expected(name, page: Stream, bm):
    """A fixture whose expected page is `bm` (no oracle decode)."""
    w, h = len(bm[0]), len(bm)
    st = (w + 7) // 8
    rows = bytearray()
    for row in bm:
        bits = row + [0] * (st * 8 - w)
        rows += bytes(int("".join(map(str, bits[k:k + 8])), 2) for k in range(0, len(bits), 8))
    with open(os.path.join(OUT, f"{name}.jb2"), "wb") as f:
        f.write(page.bytes())
    with open(os.path.join(OUT, f"{name}.pbm"), "wb") as f:
        f.write(b"P4" + bytes([10]) + f"{w} {h}".encode() + bytes([10]) + bytes(rows))
    print(f"{name}: {len(page.bytes())} bytes (expected page from the encoder)")


def end_of_page(s):
    s.add(49, b"")


# ---------------------------------------------------------------------------
# Fixtures
# ---------------------------------------------------------------------------

def main():
    W, H = 83, 61

    # Generic regions: each template, TPGDON, AT pixels, offset placement
    # and every combination operator on a default-black page.
    for tmpl in range(4):
        s = Stream()
        s.add(48, page_info(W, H))
        at = [2, -1, -2, -1, 1, -2, -3, -2] if tmpl == 0 else [1, -2]
        s.add(38, generic_segment(picture(57, 41, tmpl), x=9, y=7, tmpl=tmpl, at=at, tpgdon=(tmpl % 2 == 0)))
        end_of_page(s)
        write(f"ext_generic_t{tmpl}", s)
    s = Stream()
    s.add(48, page_info(W, H, default=1))
    for k, op in enumerate((0, 1, 2, 3, 4)):
        s.add(38, generic_segment(picture(30, 20, k), x=5 + k * 9, y=3 + k * 7, op=op, tmpl=k % 4))
    end_of_page(s)
    write("ext_generic_combops", s)

    # MMR generic region.
    s = Stream()
    s.add(48, page_info(W, H))
    s.add(38, generic_segment(picture(71, 50, 3), x=4, y=5, use_mmr=True))
    end_of_page(s)
    write("ext_generic_mmr", s)

    # Striped page with unknown height: unknown-length immediate generic
    # regions and end-of-stripe segments.
    s = Stream()
    s.add(48, page_info(W, 0xFFFFFFFF, striped=True, stripe=20))
    for k in range(3):
        bm = picture(W, 20, k + 5)
        body = generic_segment(bm, x=0, y=k * 20, tmpl=1)
        body = body[:4] + struct.pack(">I", 0xFFFFFFFF) + body[8:] + struct.pack(">I", 20)
        s.add(38, body, length=0xFFFFFFFF)
        s.add(50, struct.pack(">I", k * 20 + 19))
    end_of_page(s)
    write("ext_striped_unknown_height", s)

    # Two pages in one stream: the first is decoded.
    s = Stream()
    s.add(48, page_info(W, H), page=1)
    s.add(38, generic_segment(picture(W, H, 1)), page=1)
    s.add(49, b"", page=1)
    first_only = Stream()
    first_only.segs = list(s.segs)
    s.add(48, page_info(40, 30), page=2)
    s.add(38, generic_segment(picture(40, 30, 2)), page=2)
    s.add(49, b"", page=2)
    write("ext_two_pages", s, oracle_page=first_only)

    # Intermediate generic region refined onto the page, and a refinement
    # of page content (template 1 with TPGRON).
    # Refinement regions: one refines an intermediate generic region, one
    # refines page content (template 1, TPGRON). jbig2dec 0.20 has no
    # intermediate generic regions and builds the page reference of a
    # refinement region differently from T.88 §7.4.7.4, so the expected page
    # is the encoder's intended rendering.
    base = picture(50, 40, 7)
    target = [[base[y][x] ^ (1 if (x * 5 + y * 3) % 23 == 0 else 0) for x in range(50)] for y in range(40)]
    pg = picture(30, 25, 9)
    pg2 = [[pg[y][x] ^ (1 if (x + y) % 11 == 0 else 0) for x in range(30)] for y in range(25)]
    p3 = picture(25, 15, 4)
    s = Stream()
    s.add(48, page_info(W, H))
    inter = s.add(36, generic_segment(base, x=10, y=8))
    s.add(42, refinement_segment(target, base, 50, 40, 10, 8), refs=[inter])
    s.add(38, generic_segment(pg, x=40, y=30, op=4))
    page = blank(W, H)
    for y in range(40):
        for x in range(50):
            page[8 + y][10 + x] = target[y][x]
    for y in range(25):
        for x in range(30):
            page[30 + y][40 + x] = pg[y][x]
    # The page area under the second refinement, as the encoder sees it.
    ref = [[page[30 + y][40 + x] for x in range(30)] for y in range(25)]
    s.add(42, refinement_segment(pg2, ref, 30, 25, 40, 30, op=4, tmpl=1, tpgron=True))
    for y in range(25):
        for x in range(30):
            page[30 + y][40 + x] = pg2[y][x]
    s.add(38, generic_segment(p3, x=55, y=44, op=2))
    for y in range(15):
        for x in range(25):
            if 44 + y < H and 55 + x < W:
                page[44 + y][55 + x] ^= p3[y][x]
    end_of_page(s)
    write_expected("ext_refinement", s, page)

    # Arithmetic symbol dictionary in the globals; text region with strips
    # and refinement on the page.
    syms = sorted((glyph(k, 5 + k % 4, 7 + k // 4) for k in range(10)), key=lambda b: (len(b), len(b[0])))
    g = Stream()
    sd = g.add(0, symdict_arith(syms, tmpl=1), page=0)
    s = Stream()
    s.next = g.next
    s.add(48, page_info(W, H))
    insts = []
    for row in range(4):
        x = 2
        for k in range(6):
            sid = (row * 3 + k) % len(syms)
            insts.append((sid, x, 4 + row * 14))
            x += len(syms[sid][0]) + 2
    s.add(6, text_segment_arith(insts, syms, 76, 58, x=3, y=1, strips=2), refs=[sd])
    rinsts = []
    for k in range(5):
        sym = syms[k]
        tgt = [[sym[y][x] ^ (1 if (x + y + k) % 4 == 0 else 0) for x in range(len(sym[0]))] for y in range(len(sym))]
        rinsts.append((k, 3 + k * 9, 2, (0, 0, 0, 0, tgt)))
    s.add(6, text_segment_arith(rinsts, syms, 50, 12, x=20, y=47, refine=True), refs=[sd])
    end_of_page(s)
    write("ext_text_arith", s, glob=g)

    # Refinement / aggregate symbol dictionary (arithmetic).
    s = Stream()
    s.add(48, page_info(W, H))
    base_syms = sorted((glyph(k + 20, 6, 8) for k in range(3)), key=lambda b: (len(b), len(b[0])))
    sd0 = s.add(0, symdict_arith(base_syms))
    r0 = [[base_syms[0][y][x] ^ (1 if x == y else 0) for x in range(6)] for y in range(8)]
    agg_insts = [(0, 0, 0), (1, 7, 0)]
    agg = blank(13, 8)
    for sid, sx, sy in agg_insts:
        for y in range(8):
            for x in range(6):
                agg[sy + y][sx + x] |= base_syms[sid][y][x]
    new = [r0, agg]
    sd1 = s.add(0, symdict_arith(new, refine={0: (0, 0, 0)}, aggregate={1: agg_insts}, input_syms=base_syms), refs=[sd0])
    s.add(6, text_segment_arith([(0, 2, 10), (1, 12, 10), (0, 30, 30)], new, 60, 45, x=5, y=5), refs=[sd1])
    end_of_page(s)
    write("ext_symdict_refagg", s)

    # Huffman symbol dictionaries (uncompressed and MMR collective bitmaps)
    # and a Huffman text region with refinement and a custom DT table.
    s = Stream()
    s.add(48, page_info(W, H))
    hs = sorted((glyph(k + 40, 4 + k % 5, 6 + (k // 3) * 2) for k in range(9)), key=lambda b: (len(b), len(b[0])))
    sdh = s.add(0, symdict_huff(hs))
    hs2 = sorted((glyph(k + 60, 7 + k % 3, 9 + (k // 2) * 3) for k in range(6)), key=lambda b: (len(b), len(b[0])))
    sdm = s.add(0, symdict_huff(hs2, use_mmr=True))
    tab, dt_enc = custom_table_segment([(2, 3), (2, 4), (3, 6), (3, 8)], htlow=-8, hthigh=336, low_pl=4, high_pl=4)
    tseg = s.add(53, tab)
    allh = hs + hs2
    hinsts = []
    for row in range(3):
        x = 1
        for k in range(7):
            sid = (row * 5 + k * 2) % len(allh)
            ref = None
            if k == 3:
                sym = allh[sid]
                ref = (0, 0, 0, 0, [[sym[y][x2] ^ (1 if (x2 + y) % 3 == 0 else 0) for x2 in range(len(sym[0]))]
                                    for y in range(len(sym))])
            hinsts.append((sid, x, 3 + row * 17, *([ref] if ref else [])))
            x += len(allh[sid][0]) + 1
    plain = [i[:3] for i in hinsts]
    s.add(6, text_segment_huff(plain, allh, 80, 58, x=1, y=1, custom_dt=dt_enc), refs=[sdh, sdm, tseg])
    end_of_page(s)
    write("ext_huffman", s)
    with open(os.path.join(OUT, "ext_huffman.pbm"), "rb") as f:
        assert pbm_diff(f.read(), render_text(plain, allh, 80, 58), 1, 1) == 0, "ext_huffman: unexpected page"

    # The same text region with per-instance refinement. jbig2dec 0.20
    # renders Huffman-coded refinements differently from the generic
    # refinement procedure it uses everywhere else (its arithmetic text
    # regions match), so this fixture's expected page is the encoder's
    # intended rendering instead of jbig2dec output.
    s2 = Stream()
    s2.add(48, page_info(W, H))
    s2.segs += s.segs[1:4]
    s2.next = s.next
    s2.add(6, text_segment_huff(hinsts, allh, 80, 58, x=1, y=1, refine=True, custom_dt=dt_enc),
           refs=[sdh, sdm, tseg])
    end_of_page(s2)
    page = blank(W, H)
    rt = render_text(hinsts, allh, 80, 58)
    for y in range(58):
        for x in range(80):
            page[1 + y][1 + x] = rt[y][x]
    write_expected("ext_huffman_refine", s2, page)

    # Pattern dictionary + halftone region, arithmetic with skip, and MMR.
    pats = []
    for gval in range(16):
        p = blank(4, 4)
        order = [(0, 0), (2, 2), (2, 0), (0, 2), (1, 1), (3, 3), (3, 1), (1, 3),
                 (1, 0), (3, 2), (3, 0), (1, 2), (0, 1), (2, 3), (2, 1), (0, 3)]
        for k in range(gval):
            xx, yy = order[k]
            p[yy][xx] = 1
        pats.append(p)
    grid = [[(c * 3 + r * 2) % 16 for c in range(22)] for r in range(16)]
    for use_mmr in (False, True):
        s = Stream()
        s.add(48, page_info(W, H))
        pd = s.add(16, pattern_dict_segment(pats, use_mmr=use_mmr))
        s.add(22, halftone_segment(grid, 16, 4, 4, 80, 58, x=2, y=2, use_mmr=use_mmr, skip=not use_mmr,
                                   hgx=-6 << 8, hgy=-2 << 8, combop=0), refs=[pd])
        end_of_page(s)
        write("ext_halftone_mmr" if use_mmr else "ext_halftone", s)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Generate the extended DCTDecode fixtures (`ext_*`).

Covers what the baseline corpus (generate_fixtures.py) does not:
  - extended sequential (SOF1) JPEGs with 12-bit samples, grey and
    YCbCr 4:2:0 — written by the small JPEG encoder below, since the
    installed libjpeg-turbo (2.1.x) has no 12-bit support;
  - an 8-bit SOF1 file (a baseline file relabelled; SOF1 is a superset);
  - lossless (SOF3) JPEGs: every predictor, a point transform on 16-bit
    samples, and RGB with restart intervals — also from the encoder below;
  - a progressive 4:2:0 JPEG whose size is not a multiple of the MCU
    (Pillow/libjpeg);
  - an RGB JPEG without colour transform (Adobe marker, `cjpeg -rgb`).

`<name>.pixels` is the expected RGBA8 image: the source itself for the
lossless and 12-bit files (lossless must match exactly; 12-bit is gated by
PSNR), and libjpeg's decode (via Pillow / djpeg) for the others.

Run under Linux (e.g. WSL Ubuntu 24.04) with Pillow, cjpeg and djpeg:
    python3 generate_fixtures_ext.py
"""

from __future__ import annotations

import heapq
import io
import math
import os
import subprocess
import tempfile

from PIL import Image

OUT = os.path.dirname(os.path.abspath(__file__))

ZIGZAG = [0, 1, 8, 16, 9, 2, 3, 10, 17, 24, 32, 25, 18, 11, 4, 5, 12, 19, 26, 33, 40, 48, 41, 34, 27, 20,
          13, 6, 7, 14, 21, 28, 35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51, 58, 59, 52,
          45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63]


# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------

def plane(w, h, k, maxv, smooth=False):
    out = []
    for y in range(h):
        row = []
        for x in range(w):
            f = 0.05 if smooth else 0.31
            v = 0.5 + 0.3 * math.sin(x * f * (k + 1) + y * 0.17 * f / 0.31) + 0.15 * math.cos(y * 0.23 + k)
            if not smooth and ((x // 7) + (y // 5) + k) % 4 == 0:
                v = 1 - v
            row.append(max(0, min(maxv, int(round(v * maxv)))))
        out.append(row)
    return out


def to8(v, maxv):
    return v if maxv == 255 else (v * 255 + maxv // 2) // maxv


def rgba_from_planes(planes, maxv, gray=False):
    h, w = len(planes[0]), len(planes[0][0])
    out = bytearray()
    for y in range(h):
        for x in range(w):
            if gray:
                g = to8(planes[0][y][x], maxv)
                out += bytes((g, g, g, 255))
            else:
                out += bytes((to8(planes[0][y][x], maxv), to8(planes[1][y][x], maxv),
                              to8(planes[2][y][x], maxv), 255))
    return bytes(out)


# ---------------------------------------------------------------------------
# JPEG writing
# ---------------------------------------------------------------------------

class BitWriter:
    def __init__(self):
        self.out = bytearray()
        self.acc = 0
        self.n = 0

    def put(self, v, n):
        for i in range(n - 1, -1, -1):
            self.acc = (self.acc << 1) | ((v >> i) & 1)
            self.n += 1
            if self.n == 8:
                self.out.append(self.acc)
                if self.acc == 0xFF:
                    self.out.append(0)
                self.acc = 0
                self.n = 0

    def flush(self):
        if self.n:
            self.put(0x7F, 8 - self.n)  # pad with 1 bits

    def marker(self, m):
        self.flush()
        self.out += bytes((0xFF, m))


def seg(m, body):
    return bytes((0xFF, m)) + (len(body) + 2).to_bytes(2, "big") + body


def huff_lengths(freq):
    """Code lengths (max 16) for the symbols in `freq` — T.81 Annex K.2."""
    freq = dict(freq)
    freq[256] = 1  # reserve the all-ones code
    heap = [(f, i, [s]) for i, (s, f) in enumerate(sorted(freq.items()))]
    heapq.heapify(heap)
    length = {s: 0 for s in freq}
    cnt = len(heap)
    while len(heap) > 1:
        f1, _, s1 = heapq.heappop(heap)
        f2, _, s2 = heapq.heappop(heap)
        for s in s1 + s2:
            length[s] += 1
        cnt += 1
        heapq.heappush(heap, (f1 + f2, cnt, s1 + s2))
    bits = [0] * 33
    for s, l in length.items():
        bits[max(l, 1)] += 1
    # Annex K.2 Figure K.3: limit code lengths to 16.
    i = 32
    while i > 16:
        while bits[i] > 0:
            j = i - 2
            while bits[j] == 0:
                j -= 1
            bits[i] -= 2
            bits[i - 1] += 1
            bits[j + 1] += 2
            bits[j] -= 1
        i -= 1
    while bits[i] == 0:
        i -= 1
    bits[i] -= 1  # remove the reserved code
    order = sorted((s for s in freq if s != 256), key=lambda s: (length[s], s))
    lens = {}
    k = 0
    for l in range(1, 17):
        for _ in range(bits[l]):
            lens[order[k]] = l
            k += 1
    return bits[1:17], order, lens


def huff_codes(bits, order):
    codes = {}
    code = 0
    k = 0
    for l in range(1, 17):
        for _ in range(bits[l - 1]):
            codes[order[k]] = (code, l)
            code += 1
            k += 1
        code <<= 1
    return codes


def dht(tc, th, bits, order):
    return seg(0xC4, bytes([(tc << 4) | th]) + bytes(bits) + bytes(order))


def category(v):
    v = abs(v)
    n = 0
    while v:
        n += 1
        v >>= 1
    return n


def magnitude_bits(v, n):
    return v if v >= 0 else v + (1 << n) - 1


def jfif():
    return seg(0xE0, b"JFIF\x00\x01\x01\x00\x00\x01\x00\x01\x00\x00")


# --- 12-bit extended sequential (SOF1) ---

def fdct(block):
    out = [0.0] * 64
    for v in range(8):
        for u in range(8):
            s = 0.0
            for y in range(8):
                for x in range(8):
                    s += block[y * 8 + x] * math.cos((2 * x + 1) * u * math.pi / 16) * math.cos((2 * y + 1) * v * math.pi / 16)
            cu = 1 / math.sqrt(2) if u == 0 else 1
            cv = 1 / math.sqrt(2) if v == 0 else 1
            out[v * 8 + u] = 0.25 * cu * cv * s
    return out


def encode_sof1_12bit(planes, sampling):
    """planes: per component a 2-D list of 12-bit samples at that
    component's resolution; sampling: per component (H, V)."""
    P = 12
    maxh = max(h for h, _ in sampling)
    maxv = max(v for _, v in sampling)
    H = len(planes[0])
    W = len(planes[0][0])
    mcux = (W * 1 + maxh * 8 - 1) // (maxh * 8) if sampling[0][0] == maxh else None
    width = W * maxh // sampling[0][0]
    height = H * maxv // sampling[0][1]
    mcux = (width + maxh * 8 - 1) // (maxh * 8)
    mcuy = (height + maxv * 8 - 1) // (maxv * 8)
    q = [[max(1, 2 + (i // 8 + i % 8) // 3) for i in range(64)], [max(1, 3 + (i // 8 + i % 8) // 2) for i in range(64)]]

    def block_of(ci, bx, by):
        p = planes[ci]
        hh, ww = len(p), len(p[0])
        b = []
        for y in range(8):
            for x in range(8):
                yy, xx = min(by * 8 + y, hh - 1), min(bx * 8 + x, ww - 1)
                b.append(p[yy][xx] - (1 << (P - 1)))
        c = fdct(b)
        qt = q[0 if ci == 0 else 1]
        return [int(round(c[ZIGZAG[k]] / qt[ZIGZAG[k]])) for k in range(64)]

    units = []  # (component, zigzag coefficients) in MCU order
    for my in range(mcuy):
        for mx in range(mcux):
            for ci, (h, v) in enumerate(sampling):
                for yy in range(v):
                    for xx in range(h):
                        units.append((ci, block_of(ci, mx * h + xx, my * v + yy)))
    nc = len(planes)
    tab = lambda ci: 0 if ci == 0 else 1  # noqa: E731
    dcf = [{}, {}]
    acf = [{}, {}]
    pred = [0] * nc
    syms = []
    for ci, z in units:
        d = z[0] - pred[ci]
        pred[ci] = z[0]
        s = category(d)
        assert s <= P + 3
        dcf[tab(ci)][s] = dcf[tab(ci)].get(s, 0) + 1
        ac = []
        run = 0
        for k in range(1, 64):
            if z[k] == 0:
                run += 1
                continue
            while run > 15:
                ac.append((0xF0, 0, 0))
                run -= 16
            n = category(z[k])
            assert n <= P + 2
            ac.append(((run << 4) | n, magnitude_bits(z[k], n), n))
            run = 0
        if run:
            ac.append((0x00, 0, 0))
        for sym, _, _ in ac:
            acf[tab(ci)][sym] = acf[tab(ci)].get(sym, 0) + 1
        syms.append((ci, s, magnitude_bits(d, s), ac))
    tables = []
    for t in range(2 if nc > 1 else 1):
        tables.append((huff_lengths(dcf[t]), huff_lengths(acf[t])))
    out = bytearray(b"\xff\xd8")
    if nc == 3:
        out += jfif()
    for t in range(2 if nc > 1 else 1):
        out += seg(0xDB, bytes([0x10 | t]) + b"".join(q[t][ZIGZAG[k]].to_bytes(2, "big") for k in range(64)))
    sof = bytes([P]) + height.to_bytes(2, "big") + width.to_bytes(2, "big") + bytes([nc])
    for ci, (h, v) in enumerate(sampling):
        sof += bytes([ci + 1, (h << 4) | v, tab(ci)])
    out += seg(0xC1, sof)
    codes = []
    for t, ((db, do, _), (ab, ao, _)) in enumerate(tables):
        out += dht(0, t, db, do) + dht(1, t, ab, ao)
        codes.append((huff_codes(db, do), huff_codes(ab, ao)))
    sos = bytes([nc]) + b"".join(bytes([ci + 1, (tab(ci) << 4) | tab(ci)]) for ci in range(nc)) + bytes([0, 63, 0])
    out += seg(0xDA, sos)
    bw = BitWriter()
    for ci, s, mb, ac in syms:
        dcc, acc = codes[tab(ci)]
        bw.put(*dcc[s])
        bw.put(mb, s)
        for sym, bits_, n in ac:
            bw.put(*acc[sym])
            bw.put(bits_, n)
    bw.flush()
    out += bw.out + b"\xff\xd9"
    return bytes(out)


# --- lossless (SOF3) ---

def predict(psv, ra, rb, rc):
    return {1: ra, 2: rb, 3: rc, 4: ra + rb - rc, 5: ra + ((rb - rc) >> 1),
            6: rb + ((ra - rc) >> 1), 7: (ra + rb) >> 1}[psv]


def encode_sof3(planes, P, psv, pt=0, ids=None, restart_rows=0):
    """Interleaved lossless JPEG of equally sampled components (one sample
    per component per MCU). `restart_rows`: restart interval in image rows."""
    nc = len(planes)
    H, W = len(planes[0]), len(planes[0][0])
    vals = [[[v >> pt for v in row] for row in p] for p in planes]
    init = 1 << (P - pt - 1)
    diffs = []  # (component, category, bits)
    freq = {}
    reset_row = 0
    for y in range(H):
        if restart_rows and y and y % restart_rows == 0:
            reset_row = y
            diffs.append(None)  # restart marker
        for x in range(W):
            for c in range(nc):
                p = vals[c]
                if y == reset_row and x == 0:
                    pr = init
                elif y == reset_row:
                    pr = p[y][x - 1]
                elif x == 0:
                    pr = p[y - 1][x]
                else:
                    pr = predict(psv, p[y][x - 1], p[y - 1][x], p[y - 1][x - 1])
                d = (p[y][x] - pr) & 0xFFFF
                if d >= 0x8000:
                    d -= 0x10000
                if d == -0x8000:
                    s, b = 16, 0
                else:
                    s = category(d)
                    b = magnitude_bits(d, s)
                freq[s] = freq.get(s, 0) + 1
                diffs.append((c, s, b))
    bits, order, _ = huff_lengths(freq)
    codes = huff_codes(bits, order)
    out = bytearray(b"\xff\xd8")
    sof = bytes([P]) + H.to_bytes(2, "big") + W.to_bytes(2, "big") + bytes([nc])
    ids = ids or list(range(1, nc + 1))
    for c in range(nc):
        sof += bytes([ids[c], 0x11, 0])
    out += seg(0xC3, sof)
    out += dht(0, 0, bits, order)
    if restart_rows:
        out += seg(0xDD, (restart_rows * W).to_bytes(2, "big"))
    out += seg(0xDA, bytes([nc]) + b"".join(bytes([ids[c], 0x00]) for c in range(nc)) + bytes([psv, 0, pt]))
    bw = BitWriter()
    rst = 0
    for d in diffs:
        if d is None:
            bw.marker(0xD0 + (rst & 7))
            rst += 1
            continue
        _, s, b = d
        bw.put(*codes[s])
        if s and s != 16:
            bw.put(b, s)
    bw.flush()
    out += bw.out + b"\xff\xd9"
    return bytes(out)


def write(name, data, pixels):
    with open(os.path.join(OUT, f"{name}.jpg"), "wb") as f:
        f.write(data)
    with open(os.path.join(OUT, f"{name}.pixels"), "wb") as f:
        f.write(pixels)
    print(f"{name}.jpg: {len(data)} bytes")


def main():
    W, H = 37, 29

    # 12-bit extended sequential: grey, and YCbCr 4:2:0 converted from RGB.
    g12 = plane(W, H, 0, 4095)
    write("ext_sof1_12bit_gray", encode_sof1_12bit([g12], [(1, 1)]), rgba_from_planes([g12], 4095, gray=True))
    # Smooth colour, so 4:2:0 chroma subsampling itself costs little.
    rgb12 = [plane(W, H, k, 4095, smooth=True) for k in range(3)]
    ycc = [[[0] * W for _ in range(H)] for _ in range(3)]
    for y in range(H):
        for x in range(W):
            r, g, b = (rgb12[k][y][x] for k in range(3))
            ycc[0][y][x] = max(0, min(4095, round(0.299 * r + 0.587 * g + 0.114 * b)))
            ycc[1][y][x] = max(0, min(4095, round(-0.168736 * r - 0.331264 * g + 0.5 * b + 2048)))
            ycc[2][y][x] = max(0, min(4095, round(0.5 * r - 0.418688 * g - 0.081312 * b + 2048)))
    cw, ch = (W + 1) // 2, (H + 1) // 2
    sub = [[[sum(ycc[k][min(2 * y + j, H - 1)][min(2 * x + i, W - 1)] for i in (0, 1) for j in (0, 1)) // 4
             for x in range(cw)] for y in range(ch)] for k in (1, 2)]
    write("ext_sof1_12bit_ycc420", encode_sof1_12bit([ycc[0]] + sub, [(2, 2), (1, 1), (1, 1)]),
          rgba_from_planes(rgb12, 4095))

    # 8-bit SOF1: a baseline file relabelled; expected = its baseline decode.
    src = Image.new("RGB", (W, H))
    p8 = [plane(W, H, k, 255) for k in range(3)]
    src.putdata([(p8[0][y][x], p8[1][y][x], p8[2][y][x]) for y in range(H) for x in range(W)])
    buf = io.BytesIO()
    src.save(buf, "JPEG", quality=90, subsampling=2)
    base = bytearray(buf.getvalue())
    i = base.index(b"\xff\xc0")
    base[i + 1] = 0xC1
    write("ext_sof1_8bit", bytes(base), Image.open(io.BytesIO(buf.getvalue())).convert("RGBA").tobytes())

    # Lossless: each predictor on 8-bit grey; a point transform on 16-bit
    # grey; RGB ('R','G','B' component IDs) with restart intervals.
    g8 = plane(W, H, 1, 255)
    for psv in range(1, 8):
        write(f"ext_sof3_psv{psv}", encode_sof3([g8], 8, psv), rgba_from_planes([g8], 255, gray=True))
    g16 = plane(W, H, 2, 65535)
    g16pt = [[(v >> 3) << 3 for v in row] for row in g16]
    write("ext_sof3_16bit_pt3", encode_sof3([g16], 16, 6, pt=3), rgba_from_planes([g16pt], 65535, gray=True))
    write("ext_sof3_rgb_restart", encode_sof3(p8, 8, 4, ids=[ord("R"), ord("G"), ord("B")], restart_rows=5),
          rgba_from_planes(p8, 255))

    # Progressive 4:2:0 whose size is not a multiple of the 16x16 MCU.
    buf = io.BytesIO()
    src.save(buf, "JPEG", quality=90, subsampling=2, progressive=True)
    write("ext_progressive_odd", buf.getvalue(), Image.open(io.BytesIO(buf.getvalue())).convert("RGBA").tobytes())

    # RGB without colour transform (Adobe APP14, transform 0).
    with tempfile.TemporaryDirectory() as d:
        ppm = os.path.join(d, "in.ppm")
        src.save(ppm)
        jpg = subprocess.run(["cjpeg", "-rgb", "-quality", "92", ppm], check=True, capture_output=True).stdout
        dec = subprocess.run(["djpeg", "-pnm"], input=jpg, check=True, capture_output=True).stdout
    write("ext_rgb_adobe", jpg, Image.open(io.BytesIO(dec)).convert("RGBA").tobytes())


if __name__ == "__main__":
    main()

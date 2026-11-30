#!/usr/bin/env python3
"""Generate the extended CCITT fixtures (`ext_*`) for /CCITTFaxDecode.

  - ext_g3_2d: Group 3 two-dimensional data (K > 0, EOL before every row,
    a 1D/2D tag bit after it), encoded by libtiff (T4Options 2D) via Pillow.
  - ext_g4_uncompressed: Group 4 data whose rows alternate between
    uncompressed mode (T.6 §2.2.6, extension 0000001 111) and vertical
    mode; assembled here bit by bit.
  - ext_g3_1d_uncompressed: Group 3 one-dimensional rows coded entirely
    in uncompressed mode (entrance 000000001 111); assembled here.

The libtiff stream is also checked against Ghostscript (drawn 1:1 as a
/CCITTFaxDecode image in a one-page PDF and rendered to PBM). No available
decoder implements uncompressed mode (libtiff, Ghostscript and poppler
reject it, MuPDF mis-renders it), so the two hand-assembled streams follow
the code tables of T.4 Table 5 / T.6 §2.2.6 and expect their source. Each fixture is `<name>.fax` (the coded data)
and `<name>.pbm` (the expected image, 1 = black).

Run under Linux (e.g. WSL Ubuntu 24.04) with Pillow built against libtiff:
    python3 generate_fixtures_ext.py
"""

from __future__ import annotations

import io
import os
import subprocess
import tempfile

from PIL import Image

OUT = os.path.dirname(os.path.abspath(__file__))
W, H = 53, 21


def source():
    bm = []
    for y in range(H):
        row = []
        for x in range(W):
            v = ((x // 3 + y // 2) % 4 == 0) or (abs(x - 26) < y // 2) or (x * y) % 37 == 5
            row.append(1 if v else 0)
        bm.append(row)
    return bm


def pbm(bm):
    w = len(bm[0])
    st = (w + 7) // 8
    out = bytearray(f"P4\n{w} {len(bm)}\n".encode())
    for row in bm:
        bits = row + [0] * (st * 8 - w)
        out += bytes(int("".join(map(str, bits[k:k + 8])), 2) for k in range(0, len(bits), 8))
    return bytes(out)


def to_image(bm):
    img = Image.new("1", (len(bm[0]), len(bm)), 0)
    px = img.load()
    for y, row in enumerate(bm):
        for x, v in enumerate(row):
            if v:
                px[x, y] = 1
    return img


def from_image(img):
    px = img.load()
    return [[1 if px[x, y] else 0 for x in range(img.width)] for y in range(img.height)]


class Bits:
    def __init__(self):
        self.bits = []

    def put(self, s):
        self.bits += [int(c) for c in s]

    def data(self):
        b = self.bits + [0] * (-len(self.bits) % 8)
        return bytes(int("".join(map(str, b[i:i + 8])), 2) for i in range(0, len(b), 8))


def uncompressed_codes(pixels, next_colour=0):
    """Uncompressed-mode codewords for `pixels`, then the exit code."""
    s = ""
    whites = 0
    for v in pixels:
        if v == 0:
            whites += 1
            if whites == 5:
                s += "000001"
                whites = 0
        else:
            s += "0" * whites + "1"
            whites = 0
    s += "0" * (6 + whites) + "1" + str(next_colour)
    return s


def changes(row):
    out, prev = [], 0
    for x, v in enumerate(row):
        if v != prev:
            out.append(x)
            prev = v
    return out


def ghostscript(data, k):
    """Render `data` as a W x H /CCITTFaxDecode image with Ghostscript."""
    nl = bytes([10])
    content = f"q {W} 0 0 {H} 0 0 cm /Im Do Q".encode()
    image = (f"<< /Type /XObject /Subtype /Image /Width {W} /Height {H} /ColorSpace /DeviceGray "
             f"/BitsPerComponent 1 /Filter /CCITTFaxDecode /DecodeParms << /K {k} /Columns {W} /Rows {H} "
             f"/Uncompressed true >> /Length {len(data)} >>").encode()
    objs = [
        b"<< /Type /Catalog /Pages 2 0 R >>",
        b"<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 {W} {H}] /Resources << /XObject << /Im 4 0 R >> >> "
        f"/Contents 5 0 R >>".encode(),
        image + nl + b"stream" + nl + data + nl + b"endstream",
        f"<< /Length {len(content)} >>".encode() + nl + b"stream" + nl + content + nl + b"endstream",
    ]
    pdf = bytearray(b"%PDF-1.4" + nl)
    offs = []
    for i, o in enumerate(objs, 1):
        offs.append(len(pdf))
        pdf += f"{i} 0 obj".encode() + nl + o + nl + b"endobj" + nl
    xref = len(pdf)
    pdf += f"xref".encode() + nl + f"0 {len(objs) + 1}".encode() + nl + b"0000000000 65535 f " + nl
    for o in offs:
        pdf += f"{o:010d} 00000 n ".encode() + nl
    pdf += (f"trailer << /Size {len(objs) + 1} /Root 1 0 R >>".encode() + nl + b"startxref" + nl
            + str(xref).encode() + nl + b"%%EOF" + nl)
    with tempfile.TemporaryDirectory() as d:
        pp, out = os.path.join(d, "f.pdf"), os.path.join(d, "f.pbm")
        with open(pp, "wb") as f:
            f.write(pdf)
        subprocess.run(["gs", "-q", "-dNOPAUSE", "-dBATCH", "-dSAFER", "-sDEVICE=pbmraw", "-r72",
                        "-dGraphicsAlphaBits=1", "-dTextAlphaBits=1", f"-sOutputFile={out}", pp], check=True)
        img = Image.open(out).convert("1")
        px = img.load()
        # Pillow reads PBM black as 0.
        return [[0 if px[x, y] else 1 for x in range(img.width)] for y in range(img.height)]


def write(name, data, bm):
    with open(os.path.join(OUT, f"{name}.fax"), "wb") as f:
        f.write(data)
    with open(os.path.join(OUT, f"{name}.pbm"), "wb") as f:
        f.write(pbm(bm))
    print(f"{name}.fax: {len(data)} bytes")


def main():
    src = source()

    # Group 3 2D from libtiff (T4Options bit 0 = 2D coding).
    buf = io.BytesIO()
    to_image(src).save(buf, "TIFF", compression="group3", tiffinfo={292: 1})
    t = Image.open(io.BytesIO(buf.getvalue()))
    assert t.tag_v2.get(292, 0) & 1, "libtiff did not write 2D Group 3"
    off, cnt = t.tag_v2[273][0], t.tag_v2[279][0]
    g3 = buf.getvalue()[off:off + cnt]
    assert from_image(t.convert("1")) == src
    assert ghostscript(g3, 1) == src, "Ghostscript disagrees with libtiff's Group 3 2D stream"
    write("ext_g3_2d", g3, src)

    # Group 4: even rows in uncompressed mode, odd rows in vertical mode
    # against the row above (one V0 per change, plus one to reach the end).
    b = Bits()
    ref = [0] * W
    for y, row in enumerate(src):
        if y % 2 == 0:
            b.put("0000001111" + uncompressed_codes(row))
        else:
            row[:] = ref  # odd rows repeat the row above
            b.put("1" * (len(changes(ref)) + 1))
        ref = row
    g4 = b.data()
    write("ext_g4_uncompressed", g4, src)

    # Group 3 1D: every row wholly in uncompressed mode.
    src2 = source()
    b = Bits()
    for row in src2:
        b.put("000000001111" + uncompressed_codes(row))
    g31 = b.data()
    write("ext_g3_1d_uncompressed", g31, src2)


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
"""Generate blend_modes.pdf and poppler's renders of it (page<N>.ppm).

Page 1: a 4 x 4 grid, one cell per blend mode (§11.3.5). Each cell has a
two-colour backdrop (left half orange, right half teal) and a centred
square in a mid-tone colour painted through an ExtGState with that /BM.
Page 2: black text under a yellow Highlight annotation whose appearance
stream uses /BM /Multiply — the text must stay readable.

Run under Linux (e.g. WSL Ubuntu 24.04) with poppler-utils:
    python3 generate_fixtures.py
"""

import os
import subprocess
import tempfile

OUT = os.path.dirname(os.path.abspath(__file__))
NL = bytes([10])
MODES = ["Normal", "Multiply", "Screen", "Overlay", "Darken", "Lighten", "ColorDodge", "ColorBurn",
         "HardLight", "SoftLight", "Difference", "Exclusion", "Hue", "Saturation", "Color", "Luminosity"]


def build():
    objs = {}

    def add(n, body):
        objs[n] = body

    def stream(header, data):
        return header.encode() + f" /Length {len(data)} >>".encode() + NL + b"stream" + NL + data + NL + b"endstream"

    # Page 1: blend mode grid.
    parts = []
    gs = []
    for i, m in enumerate(MODES):
        cx, cy = (i % 4) * 50, 150 - (i // 4) * 50
        parts.append(f"0.95 0.55 0.15 rg {cx} {cy} 25 50 re f 0.1 0.6 0.6 rg {cx + 25} {cy} 25 50 re f")
        parts.append(f"q /G{i} gs 0.4 0.3 0.8 rg {cx + 10} {cy + 10} 30 30 re f Q")
        gs.append(f"/G{i} << /Type /ExtGState /BM /{m} >>")
    c1 = " ".join(parts).encode()
    add(3, f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 200] /Resources << /ExtGState << {' '.join(gs)} >> >> "
           f"/Contents 4 0 R >>".encode())
    add(4, stream("<<", c1))

    # Page 2: text under a Multiply highlight annotation.
    c2 = b"BT /F 28 Tf 10 20 Td (HELLO) Tj ET"
    ap = b"q /GS0 gs 1 1 0 rg 5 12 140 30 re f Q"
    add(5, f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 150 60] /Resources << /Font << /F 7 0 R >> >> "
           f"/Contents 6 0 R /Annots [8 0 R] >>".encode())
    add(6, stream("<<", c2))
    add(7, b"<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>")
    add(8, b"<< /Type /Annot /Subtype /Highlight /Rect [5 12 145 42] /QuadPoints [5 42 145 42 5 12 145 12] "
           b"/C [1 1 0] /AP << /N 9 0 R >> >>")
    add(9, stream("<< /Type /XObject /Subtype /Form /BBox [5 12 145 42] "
                  "/Resources << /ExtGState << /GS0 << /Type /ExtGState /BM /Multiply >> >> >>", ap))

    objs[1] = b"<< /Type /Catalog /Pages 2 0 R >>"
    objs[2] = b"<< /Type /Pages /Kids [3 0 R 5 0 R] /Count 2 >>"
    out = bytearray(b"%PDF-1.7" + NL)
    offs = {}
    for k in sorted(objs):
        offs[k] = len(out)
        out += f"{k} 0 obj".encode() + NL + objs[k] + NL + b"endobj" + NL
    xref = len(out)
    size = max(objs) + 1
    out += b"xref" + NL + f"0 {size}".encode() + NL + b"0000000000 65535 f " + NL
    for k in range(1, size):
        out += f"{offs[k]:010d} 00000 n ".encode() + NL
    out += f"trailer << /Size {size} /Root 1 0 R >>".encode() + NL + b"startxref" + NL + str(xref).encode()
    out += NL + b"%%EOF" + NL
    return bytes(out)


def main():
    data = build()
    path = os.path.join(OUT, "blend_modes.pdf")
    with open(path, "wb") as f:
        f.write(data)
    with tempfile.TemporaryDirectory() as d:
        subprocess.run(["pdftoppm", "-r", "72", "-aa", "no", "-aaVector", "no", path, os.path.join(d, "p")],
                       check=True)
        for name in sorted(os.listdir(d)):
            n = int(name.split("-")[1].split(".")[0])
            with open(os.path.join(d, name), "rb") as src, open(os.path.join(OUT, f"page{n}.ppm"), "wb") as dst:
                dst.write(src.read())
    print("blend_modes.pdf", len(data), "bytes")


if __name__ == "__main__":
    main()

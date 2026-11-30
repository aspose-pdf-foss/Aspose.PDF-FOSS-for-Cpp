#!/usr/bin/env python3
"""Generate symbol_fonts.pdf (non-embedded Symbol and ZapfDingbats) and
poppler's renders of it (page<N>.ppm, 72 dpi, no anti-aliasing).

Page 1: a grid of single Symbol glyphs, one per 30 x 30 cell.
Page 2: the same for ZapfDingbats.
Page 3: one long run per font (spacing must follow the AFM widths), and
a Symbol font whose /Differences maps 'A' to /pi and 'B' to /Omega.

Poppler substitutes URW fonts, which share the Adobe metrics but not the
outlines, so the test compares ink positions, not pixels.

Run under Linux (e.g. WSL Ubuntu 24.04) with poppler-utils:
    python3 generate_fixtures.py
"""

import os
import subprocess
import tempfile

OUT = os.path.dirname(os.path.abspath(__file__))
NL = bytes([10])
SYMBOL_CODES = [0x61, 0x62, 0x67, 0x64, 0x70, 0x53, 0x57, 0x22, 0x24, 0xA5, 0xB6, 0xD6, 0xE5, 0xF2, 0xAE, 0xDE,
                0xC6, 0xB9, 0xA3, 0xB3, 0xC7, 0xC8, 0xCE, 0xA7]
DINGBAT_CODES = [0x33, 0x34, 0x35, 0x36, 0x6C, 0x6E, 0x48, 0x4E, 0x2A, 0x2B, 0x28, 0x25, 0x75, 0x73, 0xA4, 0xAB,
                 0xAC, 0xB6, 0xC0, 0xCA, 0xD4, 0xE0, 0xEF, 0xFE]
COLS = 6


def hexstr(codes):
    return "<" + "".join(f"{c:02X}" for c in codes) + ">"


def grid(font, codes):
    ops = []
    for i, c in enumerate(codes):
        x, y = 5 + (i % COLS) * 30, 155 - (i // COLS) * 30 - 25
        ops.append(f"BT /{font} 20 Tf {x} {y} Td {hexstr([c])} Tj ET")
    return " ".join(ops).encode()


def main():
    objs = {}

    def stream(data):
        return f"<< /Length {len(data)} >>".encode() + NL + b"stream" + NL + data + NL + b"endstream"

    fonts = "/Font << /S 10 0 R /Z 11 0 R /D 12 0 R >>"
    page3 = (b"BT /S 16 Tf 5 120 Td " + hexstr([0x61, 0x62, 0x67, 0x64, 0x65, 0x7A, 0x68, 0x71]).encode()
             + b" Tj ET BT /Z 16 Tf 5 80 Td " + hexstr([0x33, 0x34, 0x6C, 0x6E, 0x48, 0x75, 0x41, 0x42]).encode()
             + b" Tj ET BT /D 24 Tf 5 30 Td (AB) Tj ET")
    contents = [grid("S", SYMBOL_CODES), grid("Z", DINGBAT_CODES), page3]
    kids = []
    for i, c in enumerate(contents):
        pn, cn = 3 + 2 * i, 4 + 2 * i
        objs[pn] = (f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 185 160] /Resources << {fonts} >> "
                    f"/Contents {cn} 0 R >>").encode()
        objs[cn] = stream(c)
        kids.append(f"{pn} 0 R")
    objs[10] = b"<< /Type /Font /Subtype /Type1 /BaseFont /Symbol >>"
    objs[11] = b"<< /Type /Font /Subtype /Type1 /BaseFont /ZapfDingbats >>"
    objs[12] = b"<< /Type /Font /Subtype /Type1 /BaseFont /Symbol /Encoding << /Differences [65 /pi /Omega] >> >>"
    objs[1] = b"<< /Type /Catalog /Pages 2 0 R >>"
    objs[2] = f"<< /Type /Pages /Kids [{' '.join(kids)}] /Count {len(kids)} >>".encode()

    out = bytearray(b"%PDF-1.7" + NL)
    offs = {}
    for k in sorted(objs):
        offs[k] = len(out)
        out += f"{k} 0 obj".encode() + NL + objs[k] + NL + b"endobj" + NL
    xref = len(out)
    size = max(objs) + 1
    out += b"xref" + NL + f"0 {size}".encode() + NL
    for k in range(size):
        out += (f"{offs[k]:010d} 00000 n " if k in offs else "0000000000 65535 f ").encode() + NL
    out += f"trailer << /Size {size} /Root 1 0 R >>".encode() + NL + b"startxref" + NL + str(xref).encode()
    out += NL + b"%%EOF" + NL

    path = os.path.join(OUT, "symbol_fonts.pdf")
    with open(path, "wb") as f:
        f.write(out)
    with tempfile.TemporaryDirectory() as d:
        # Restrict fontconfig to the URW base-35 fonts (Adobe metrics) so a
        # stray system symbol.ttf cannot stand in for Symbol.
        conf = os.path.join(d, "fonts.conf")
        with open(conf, "w") as f:
            f.write("<?xml version='1.0'?><fontconfig>"
                    "<dir>/usr/share/fonts/opentype/urw-base35</dir>"
                    "<include ignore_missing='yes'>/etc/fonts/conf.d</include>"
                    f"<cachedir>{d}/cache</cachedir></fontconfig>")
        env = dict(os.environ, FONTCONFIG_FILE=conf)
        subprocess.run(["pdftoppm", "-r", "72", "-aa", "no", "-aaVector", "no", path, os.path.join(d, "p")],
                       check=True, env=env)
        for name in sorted(n for n in os.listdir(d) if n.endswith(".ppm")):
            n = int(name.split("-")[1].split(".")[0])
            with open(os.path.join(d, name), "rb") as src, open(os.path.join(OUT, f"page{n}.ppm"), "wb") as dst:
                dst.write(src.read())
    print("symbol_fonts.pdf", len(out), "bytes")


if __name__ == "__main__":
    main()

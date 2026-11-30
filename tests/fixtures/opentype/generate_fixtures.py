#!/usr/bin/env python3
"""Generate opentype_fonts.pdf: three pages showing "AB" in a font whose
glyphs are simple shapes (A = a square, B = a triangle), embedded as
  1. /FontFile3 /Subtype /OpenType with CFF outlines ('OTTO'),
  2. /FontFile3 /Subtype /Type1C — the same CFF table on its own,
  3. /FontFile3 /Subtype /OpenType with TrueType outlines.
All three pages must render the same glyphs. Built with fontTools.

    python generate_fixtures.py
"""

import io
import os

from fontTools.fontBuilder import FontBuilder
from fontTools.pens.t2CharStringPen import T2CharStringPen
from fontTools.pens.ttGlyphPen import TTGlyphPen

OUT = os.path.dirname(os.path.abspath(__file__))
ORDER = [".notdef", "A", "B"]
SHAPES = {
    ".notdef": [],
    "A": [(100, 0), (600, 0), (600, 500), (100, 500)],
    "B": [(100, 0), (700, 0), (400, 600)],
}


def draw(pen, pts):
    if pts:
        pen.moveTo(pts[0])
        for p in pts[1:]:
            pen.lineTo(p)
        pen.closePath()


def otf_cff():
    fb = FontBuilder(1000, isTTF=False)
    fb.setupGlyphOrder(ORDER)
    cs = {}
    for n in ORDER:
        pen = T2CharStringPen(800, None)
        draw(pen, SHAPES[n])
        cs[n] = pen.getCharString()
    fb.setupCFF("ShapesCFF", {"FullName": "ShapesCFF"}, cs, {})
    return finish(fb)


def otf_tt():
    fb = FontBuilder(1000, isTTF=True)
    fb.setupGlyphOrder(ORDER)
    glyphs = {}
    for n in ORDER:
        pen = TTGlyphPen(None)
        draw(pen, list(reversed(SHAPES[n])))
        glyphs[n] = pen.glyph()
    fb.setupGlyf(glyphs)
    return finish(fb)


def finish(fb):
    fb.setupCharacterMap({ord("A"): "A", ord("B"): "B"})
    fb.setupHorizontalMetrics({n: (800, 0) for n in ORDER})
    fb.setupHorizontalHeader(ascent=800, descent=-200)
    fb.setupNameTable({"familyName": "Shapes", "styleName": "Regular"})
    fb.setupOS2()
    fb.setupPost()
    buf = io.BytesIO()
    fb.save(buf)
    return buf.getvalue(), fb.font


def build_pdf(programs):
    """programs: list of (font subtype, FontFile3 subtype, bytes)."""
    objs = {}
    n = 2 + len(programs)  # 1 catalog, 2 pages, then page objects
    kids = []
    next_id = 3
    page_ids = []
    for _ in programs:
        page_ids.append(next_id)
        next_id += 1
    nl = b"\n"
    for i, (font_subtype, ff_subtype, data) in enumerate(programs):
        font_id, desc_id, file_id, content_id = next_id, next_id + 1, next_id + 2, next_id + 3
        next_id += 4
        content = b"BT /F 100 Tf 10 20 Td (AB) Tj ET"
        objs[page_ids[i]] = (f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 120] "
                             f"/Resources << /Font << /F {font_id} 0 R >> >> /Contents {content_id} 0 R >>").encode()
        objs[font_id] = (f"<< /Type /Font /Subtype /{font_subtype} /BaseFont /Shapes /FirstChar 65 /LastChar 66 "
                         f"/Widths [800 800] /FontDescriptor {desc_id} 0 R >>").encode()
        objs[desc_id] = (f"<< /Type /FontDescriptor /FontName /Shapes /Flags 32 /FontBBox [0 0 800 800] "
                         f"/ItalicAngle 0 /Ascent 800 /Descent -200 /CapHeight 600 /StemV 80 "
                         f"/FontFile3 {file_id} 0 R >>").encode()
        objs[file_id] = (f"<< /Subtype /{ff_subtype} /Length {len(data)} >>".encode() + nl + b"stream" + nl + data
                         + nl + b"endstream")
        objs[content_id] = f"<< /Length {len(content)} >>".encode() + nl + b"stream" + nl + content + nl + b"endstream"
        kids.append(f"{page_ids[i]} 0 R")
    objs[1] = b"<< /Type /Catalog /Pages 2 0 R >>"
    objs[2] = f"<< /Type /Pages /Kids [{' '.join(kids)}] /Count {len(kids)} >>".encode()
    pdf = bytearray(b"%PDF-1.7" + nl)
    offs = {}
    for k in sorted(objs):
        offs[k] = len(pdf)
        pdf += f"{k} 0 obj".encode() + nl + objs[k] + nl + b"endobj" + nl
    xref = len(pdf)
    size = max(objs) + 1
    pdf += b"xref" + nl + f"0 {size}".encode() + nl + b"0000000000 65535 f " + nl
    for k in range(1, size):
        pdf += f"{offs[k]:010d} 00000 n ".encode() + nl
    pdf += f"trailer << /Size {size} /Root 1 0 R >>".encode() + nl + b"startxref" + nl + str(xref).encode() + nl
    pdf += b"%%EOF" + nl
    return bytes(pdf)


def main():
    otf, font = otf_cff()
    cff = font.getTableData("CFF ")
    ttf, _ = otf_tt()
    assert otf[:4] == b"OTTO" and ttf[:4] == b"\x00\x01\x00\x00"
    pdf = build_pdf([("Type1", "OpenType", otf), ("Type1", "Type1C", cff), ("TrueType", "OpenType", ttf)])
    with open(os.path.join(OUT, "opentype_fonts.pdf"), "wb") as f:
        f.write(pdf)
    print("opentype_fonts.pdf", len(pdf), "bytes")


if __name__ == "__main__":
    main()

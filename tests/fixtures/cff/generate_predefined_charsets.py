#!/usr/bin/env python3
"""Generate bare CFF fonts whose Top DICT uses a predefined charset.

fontTools writes charset offset 0 (ISOAdobe), 1 (Expert) or 2
(ExpertSubset) when the glyph order is a prefix of that predefined
charset (Adobe TN 5176 Appendix C). Each font has a few simple glyphs;
the test checks the glyph names the parser derives from the charset.

    python generate_predefined_charsets.py
"""

import os

from fontTools.cffLib import CFFFontSet
from fontTools.fontBuilder import FontBuilder
from fontTools.pens.t2CharStringPen import T2CharStringPen

OUT = os.path.dirname(os.path.abspath(__file__))

FONTS = {
    "predefined_isoadobe.cff": (0, [".notdef", "space", "exclam", "quotedbl", "numbersign"]),
    "predefined_expert.cff": (1, [".notdef", "space", "exclamsmall", "Hungarumlautsmall", "dollaroldstyle"]),
    "predefined_expertsubset.cff": (2, [".notdef", "space", "dollaroldstyle", "dollarsuperior", "parenleftsuperior"]),
}


def build(order):
    fb = FontBuilder(1000, isTTF=False)
    fb.setupGlyphOrder(order)
    charstrings = {}
    for i, name in enumerate(order):
        pen = T2CharStringPen(500, None)
        if i:
            pen.moveTo((50, 0))
            pen.lineTo((50 + 40 * i, 0))
            pen.lineTo((50 + 40 * i, 300 + 50 * i))
            pen.closePath()
        charstrings[name] = pen.getCharString()
    fb.setupCFF("Predef", {"FullName": "Predef"}, charstrings, {})
    fb.setupHorizontalMetrics({n: (500, 0) for n in order})
    fb.setupHorizontalHeader(ascent=800, descent=-200)
    fb.setupMaxp()
    fb.setupPost()
    return fb.font


def main():
    for name, (expected, order) in FONTS.items():
        font = build(order)
        data = font.getTableData("CFF ")
        cff = CFFFontSet()
        import io
        cff.decompile(io.BytesIO(data), None)
        top = cff[cff.fontNames[0]]
        raw = top.rawDict.get("charset", 0)
        assert raw == expected, f"{name}: charset offset {raw}, expected {expected}"
        with open(os.path.join(OUT, name), "wb") as f:
            f.write(data)
        print(name, len(data), "bytes, charset", raw)


if __name__ == "__main__":
    main()

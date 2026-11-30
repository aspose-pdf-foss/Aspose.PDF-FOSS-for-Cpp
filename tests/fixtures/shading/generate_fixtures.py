#!/usr/bin/env python3
"""Generate shadings.pdf (one page per case, 100 x 100 pt) and the
reference renders `page<N>.ppm` made by poppler (`pdftoppm -r 72`).

Cases: function-based shadings (sampled and PostScript-calculator
functions) painted with `sh`, the first inside a circular clip; axial with
a stitching function as a pattern fill with /Background; radial with
`sh`; free-form, lattice, Coons and tensor-product meshes; and colour
spaces for sc/scn: DeviceN with a calculator tint transform, Separation,
Indexed and Lab.

Run under Linux (e.g. WSL Ubuntu 24.04) with poppler-utils:
    python3 generate_fixtures.py
"""

import os
import struct
import subprocess
import tempfile

OUT = os.path.dirname(os.path.abspath(__file__))
NL = bytes([10])


class Pdf:
    def __init__(self):
        self.objs = {}
        self.pages = []
        self.next = 3

    def add(self, body):
        n = self.next
        self.next += 1
        self.objs[n] = body
        return n

    def stream(self, header, data):
        return self.add(header.encode() + f" /Length {len(data)} >>".encode() + NL + b"stream" + NL + data + NL
                        + b"endstream")

    def page(self, content, resources):
        c = self.stream("<<", content.encode())
        self.pages.append(self.add(f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 100 100] /Resources {resources} "
                                   f"/Contents {c} 0 R >>".encode()))

    def bytes(self):
        self.objs[1] = b"<< /Type /Catalog /Pages 2 0 R >>"
        kids = " ".join(f"{p} 0 R" for p in self.pages)
        self.objs[2] = f"<< /Type /Pages /Kids [{kids}] /Count {len(self.pages)} >>".encode()
        out = bytearray(b"%PDF-1.7" + NL)
        offs = {}
        for k in sorted(self.objs):
            offs[k] = len(out)
            out += f"{k} 0 obj".encode() + NL + self.objs[k] + NL + b"endobj" + NL
        xref = len(out)
        size = max(self.objs) + 1
        out += b"xref" + NL + f"0 {size}".encode() + NL + b"0000000000 65535 f " + NL
        for k in range(1, size):
            out += f"{offs[k]:010d} 00000 n ".encode() + NL
        out += f"trailer << /Size {size} /Root 1 0 R >>".encode() + NL + b"startxref" + NL + str(xref).encode()
        out += NL + b"%%EOF" + NL
        return bytes(out)


def circle(cx, cy, r):
    k = 0.5523 * r
    return (f"{cx + r} {cy} m {cx + r} {cy + k} {cx + k} {cy + r} {cx} {cy + r} c "
            f"{cx - k} {cy + r} {cx - r} {cy + k} {cx - r} {cy} c "
            f"{cx - r} {cy - k} {cx - k} {cy - r} {cx} {cy - r} c "
            f"{cx + k} {cy - r} {cx + r} {cy - k} {cx + r} {cy} c h")


def coord(x, y):
    return struct.pack(">HH", int(x / 100 * 65535), int(y / 100 * 65535))


def rgb(r, g, b):
    return bytes((int(r * 255), int(g * 255), int(b * 255)))


def main():
    pdf = Pdf()

    # 1. Function-based shading, sampled function (2 in, 3 out), circle clip.
    samples = bytearray()
    for j in range(4):
        for i in range(4):
            samples += bytes((i * 85, j * 85, 255 - (i + j) * 42))
    f0 = pdf.stream("<< /FunctionType 0 /Domain [0 1 0 1] /Range [0 1 0 1 0 1] /Size [4 4] /BitsPerSample 8",
                    bytes(samples))
    sh1 = pdf.add(f"<< /ShadingType 1 /ColorSpace /DeviceRGB /Domain [0 1 0 1] /Matrix [80 0 0 80 10 10] "
                  f"/Function {f0} 0 R >>".encode())
    pdf.page(f"q {circle(50, 50, 40)} W n /S sh Q", f"<< /Shading << /S {sh1} 0 R >> >>")

    # 2. Function-based shading, PostScript calculator function.
    f4 = pdf.stream("<< /FunctionType 4 /Domain [0 1 0 1] /Range [0 1 0 1 0 1]",
                    b"{ 2 copy mul 3 1 roll exch dup 0.5 gt { 1 exch sub } if }")
    sh2 = pdf.add(f"<< /ShadingType 1 /ColorSpace /DeviceRGB /Matrix [100 0 0 100 0 0] /Function {f4} 0 R >>".encode())
    pdf.page("/S sh", f"<< /Shading << /S {sh2} 0 R >> >>")

    # 3. Axial shading with a stitching function as a pattern fill.
    fa = pdf.add(b"<< /FunctionType 2 /Domain [0 1] /C0 [1 0 0] /C1 [0 0 1] /N 1 >>")
    fb = pdf.add(b"<< /FunctionType 2 /Domain [0 1] /C0 [0 0 1] /C1 [0 1 0] /N 2 >>")
    f3 = pdf.add(f"<< /FunctionType 3 /Domain [0 1] /Functions [{fa} 0 R {fb} 0 R] /Bounds [0.4] "
                 f"/Encode [0 1 0 1] >>".encode())
    sh3 = pdf.add(f"<< /ShadingType 2 /ColorSpace /DeviceRGB /Coords [20 20 80 60] /Function {f3} 0 R "
                  f"/Background [1 1 0] >>".encode())
    pat = pdf.add(f"<< /Type /Pattern /PatternType 2 /Shading {sh3} 0 R >>".encode())
    pdf.page("/Pattern cs /P scn 5 5 90 90 re f", f"<< /Pattern << /P {pat} 0 R >> >>")

    # 4. Radial shading with extension.
    sh4 = pdf.add(f"<< /ShadingType 3 /ColorSpace /DeviceRGB /Coords [40 40 5 55 55 40] /Function {fa} 0 R "
                  f"/Extend [true true] >>".encode())
    pdf.page("/S sh", f"<< /Shading << /S {sh4} 0 R >> >>")

    # 5. Free-form triangle mesh with edge flags 0, 1, 2.
    v = [(0, 10, 10, (1, 0, 0)), (0, 90, 10, (0, 1, 0)), (0, 50, 60, (0, 0, 1)),
         (1, 90, 90, (1, 1, 0)), (2, 10, 90, (0, 1, 1))]
    data = b"".join(bytes((f,)) + coord(x, y) + rgb(*c) for f, x, y, c in v)
    sh5 = pdf.stream("<< /ShadingType 4 /ColorSpace /DeviceRGB /BitsPerCoordinate 16 /BitsPerComponent 8 "
                     "/BitsPerFlag 8 /Decode [0 100 0 100 0 1 0 1 0 1]", data)
    pdf.page("/S sh", f"<< /Shading << /S {sh5} 0 R >> >>")

    # 6. Lattice-form mesh with a function of t.
    rows = []
    for j in range(3):
        for i in range(4):
            t = (i + j) / 5
            rows.append(coord(10 + i * 27, 10 + j * 40 + (i % 2) * 5) + bytes((int(t * 255),)))
    sh6 = pdf.stream(f"<< /ShadingType 5 /ColorSpace /DeviceRGB /BitsPerCoordinate 16 /BitsPerComponent 8 "
                     f"/VerticesPerRow 4 /Decode [0 100 0 100 0 1] /Function {fa} 0 R", b"".join(rows))
    pdf.page("/S sh", f"<< /Shading << /S {sh6} 0 R >> >>")

    # 7. Coons patch mesh: two patches sharing an edge (flag 1).
    p0 = [(10, 10), (10, 30), (10, 60), (10, 80), (25, 85), (40, 75), (50, 80), (45, 60), (55, 30), (50, 10),
          (35, 5), (20, 15)]
    patch0 = bytes((0,)) + b"".join(coord(*q) for q in p0) + rgb(1, 0, 0) + rgb(0, 1, 0) + rgb(0, 0, 1) + rgb(1, 1, 0)
    p1 = [(65, 85), (80, 80), (90, 75), (85, 50), (90, 20), (85, 10), (70, 15), (60, 5)]
    patch1 = bytes((1,)) + b"".join(coord(*q) for q in p1) + rgb(0, 1, 1) + rgb(1, 0, 1)
    sh7 = pdf.stream("<< /ShadingType 6 /ColorSpace /DeviceRGB /BitsPerCoordinate 16 /BitsPerComponent 8 "
                     "/BitsPerFlag 8 /Decode [0 100 0 100 0 1 0 1 0 1]", patch0 + patch1)
    pdf.page("/S sh", f"<< /Shading << /S {sh7} 0 R >> >>")

    # 8. Tensor-product patch.
    t16 = [(10, 10), (10, 40), (15, 70), (10, 90), (40, 95), (60, 85), (90, 90), (85, 60), (95, 35), (90, 10),
           (60, 15), (35, 5), (35, 35), (40, 65), (70, 60), (65, 30)]
    patch = bytes((0,)) + b"".join(coord(*q) for q in t16) + rgb(1, 0, 0) + rgb(0, 1, 0) + rgb(0, 0, 1) + rgb(1, 1, 1)
    sh8 = pdf.stream("<< /ShadingType 7 /ColorSpace /DeviceRGB /BitsPerCoordinate 16 /BitsPerComponent 8 "
                     "/BitsPerFlag 8 /Decode [0 100 0 100 0 1 0 1 0 1]", patch)
    pdf.page("/S sh", f"<< /Shading << /S {sh8} 0 R >> >>")

    # 9. Colour spaces for scn: DeviceN (calculator tint), Separation,
    # Indexed and Lab.
    tint = pdf.stream("<< /FunctionType 4 /Domain [0 1 0 1] /Range [0 1 0 1 0 1 0 1]",
                      b"{ 0 0 }")  # c m -> c m 0 0
    dn = pdf.add(f"[/DeviceN [/Cyan /Magenta] /DeviceCMYK {tint} 0 R]".encode())
    sep_tint = pdf.add(b"<< /FunctionType 2 /Domain [0 1] /C0 [1 1 1] /C1 [0.2 0.5 0.1] /N 1 >>")
    sep = pdf.add(f"[/Separation /Spot /DeviceRGB {sep_tint} 0 R]".encode())
    idx = pdf.add(b"[/Indexed /DeviceRGB 2 <ff0000 00ff00 3060c0>]")
    lab = pdf.add(b"[/Lab << /WhitePoint [0.9505 1 1.089] /Range [-100 100 -100 100] >>]")
    content = ("/DN cs 0.8 0.3 scn 5 55 40 40 re f /SP cs 0.7 scn 55 55 40 40 re f "
               "/IX cs 2 scn 5 5 40 40 re f /LB cs 60 40 -50 scn 55 5 40 40 re f")
    pdf.page(content, f"<< /ColorSpace << /DN {dn} 0 R /SP {sep} 0 R /IX {idx} 0 R /LB {lab} 0 R >> >>")

    # 10. The DeviceN square's colour as plain DeviceCMYK: renderers differ in
    # their CMYK conversion, so page 9's DeviceN square is checked against
    # the same renderer's `k`.
    pdf.page("0.8 0.3 0 0 k 5 55 40 40 re f", "<< >>")

    data = pdf.bytes()
    with open(os.path.join(OUT, "shadings.pdf"), "wb") as f:
        f.write(data)
    with tempfile.TemporaryDirectory() as d:
        subprocess.run(["pdftoppm", "-r", "72", "-aa", "no", "-aaVector", "no", os.path.join(OUT, "shadings.pdf"),
                        os.path.join(d, "p")], check=True)
        for name in sorted(os.listdir(d)):
            n = int(name.split("-")[1].split(".")[0])
            with open(os.path.join(d, name), "rb") as src, open(os.path.join(OUT, f"page{n}.ppm"), "wb") as dst:
                dst.write(src.read())
    print("shadings.pdf", len(data), "bytes,", len(pdf.pages), "pages")


if __name__ == "__main__":
    main()

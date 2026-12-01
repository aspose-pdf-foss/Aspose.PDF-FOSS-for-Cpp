#!/usr/bin/env python3
"""Generate ICC / CalRGB / CalGray fixtures with Little CMS 2 as the oracle.

Writes into this directory:
  *.icc        profiles of every shape foundation::icc evaluates:
                 rgb_matrix_v2   matrix/TRC, curv gamma 1.8 (v2.1)
                 rgb_para_v4     matrix/TRC, para type 4 curves (v4.3)
                 gray_table_v2   kTRC as a 256-entry curv table (v2.1)
                 cmyk_lut16_v2   CMYK -> Lab, lut16 (mft2), 9^4 CLUT (v2.1)
                 cmyk_mab_v4     the same CLUT as lutAtoB (mAB ) (v4.3)
                 rgb_mab_xyz_v4  RGB -> XYZ lutAtoB with A curves, CLUT,
                                 M curves, matrix + offset, B curves (v4.3)
                 rgb_lut8_lab    RGB -> Lab lut8 (mft1), written here by
                                 hand (Little CMS never writes lut8)
  cases.txt    per profile, 8-bit inputs and Little CMS's sRGB output
               (relative colorimetric, no black point compensation, float
               pipeline, no optimisation); plus CalRGB / CalGray cases
               computed through an equivalent cmsCreateRGBProfile /
               cmsCreateGrayProfile.
  icc_render.pdf + render_expected.txt
               a page with ICCBased / CalRGB / CalGray fills and images
               (raw RGB, Indexed over ICC RGB, a CMYK JPEG with an ICC
               profile) and the sRGB colour Little CMS gives each cell.

Run under Linux (WSL Ubuntu 24.04: liblcms2.so.2, python3-pil):
    python3 generate_fixtures.py
"""

from __future__ import annotations

import ctypes as C
import io
import math
import os
import struct
import zlib

from PIL import Image

OUT = os.path.dirname(os.path.abspath(__file__))
lc = C.CDLL("liblcms2.so.2")


class XYZ(C.Structure):
    _fields_ = [("X", C.c_double), ("Y", C.c_double), ("Z", C.c_double)]


class XyY(C.Structure):
    _fields_ = [("x", C.c_double), ("y", C.c_double), ("Y", C.c_double)]


class XyYTriple(C.Structure):
    _fields_ = [("Red", XyY), ("Green", XyY), ("Blue", XyY)]


VP = C.c_void_p
for name, res, args in [
    ("cmsBuildGamma", VP, [VP, C.c_double]),
    ("cmsBuildParametricToneCurve", VP, [VP, C.c_int, C.POINTER(C.c_double)]),
    ("cmsBuildTabulatedToneCurve16", VP, [VP, C.c_uint32, C.POINTER(C.c_uint16)]),
    ("cmsCreateRGBProfile", VP, [C.POINTER(XyY), C.POINTER(XyYTriple), C.POINTER(VP)]),
    ("cmsCreateGrayProfile", VP, [C.POINTER(XyY), VP]),
    ("cmsCreate_sRGBProfile", VP, []),
    ("cmsCreateProfilePlaceholder", VP, [VP]),
    ("cmsSetProfileVersion", None, [VP, C.c_double]),
    ("cmsSetDeviceClass", None, [VP, C.c_uint32]),
    ("cmsSetColorSpace", None, [VP, C.c_uint32]),
    ("cmsSetPCS", None, [VP, C.c_uint32]),
    ("cmsSaveProfileToMem", C.c_int, [VP, VP, C.POINTER(C.c_uint32)]),
    ("cmsOpenProfileFromMem", VP, [VP, C.c_uint32]),
    ("cmsCloseProfile", C.c_int, [VP]),
    ("cmsCreateTransform", VP, [VP, C.c_uint32, VP, C.c_uint32, C.c_uint32, C.c_uint32]),
    ("cmsDoTransform", None, [VP, VP, VP, C.c_uint32]),
    ("cmsDeleteTransform", None, [VP]),
    ("cmsPipelineAlloc", VP, [VP, C.c_uint32, C.c_uint32]),
    ("cmsPipelineInsertStage", C.c_int, [VP, C.c_int, VP]),
    ("cmsStageAllocCLut16bit", VP, [VP, C.c_uint32, C.c_uint32, C.c_uint32, VP]),
    ("cmsStageSampleCLut16bit", C.c_int, [VP, VP, VP, C.c_uint32]),
    ("cmsStageAllocToneCurves", VP, [VP, C.c_uint32, C.POINTER(VP)]),
    ("cmsStageAllocMatrix", VP, [VP, C.c_uint32, C.c_uint32, C.POINTER(C.c_double), C.POINTER(C.c_double)]),
    ("cmsWriteTag", C.c_int, [VP, C.c_uint32, VP]),
    ("cmsD50_XYZ", C.POINTER(XYZ), []),
    ("cmsXYZ2xyY", None, [C.POINTER(XyY), C.POINTER(XYZ)]),
]:
    f = getattr(lc, name)
    f.restype = res
    f.argtypes = args

SAMPLER = C.CFUNCTYPE(C.c_int, C.POINTER(C.c_uint16), C.POINTER(C.c_uint16), VP)


def sig(s: str) -> int:
    return struct.unpack(">I", s.encode())[0]


def fmt(pt: int, ch: int, nbytes: int, flt: bool = False) -> int:
    return (1 << 22 if flt else 0) | (pt << 16) | (ch << 3) | nbytes


PT = {"GRAY": 3, "RGB": 4, "CMYK": 6}
NOOPTIMIZE = 0x0100
RELATIVE = 1


def save(h) -> bytes:
    n = C.c_uint32(0)
    assert lc.cmsSaveProfileToMem(h, None, C.byref(n))
    buf = C.create_string_buffer(n.value)
    assert lc.cmsSaveProfileToMem(h, buf, C.byref(n))
    return buf.raw[: n.value]


def to_srgb(profile: bytes, space: str, samples: list[list[int]]) -> list[tuple[float, float, float]]:
    """8-bit input tuples -> sRGB floats via Little CMS."""
    hin = lc.cmsOpenProfileFromMem(profile, len(profile))
    hout = lc.cmsCreate_sRGBProfile()
    nch = {"GRAY": 1, "RGB": 3, "CMYK": 4}[space]
    xf = lc.cmsCreateTransform(hin, fmt(PT[space], nch, 2), hout, fmt(PT["RGB"], 3, 0, True), RELATIVE, NOOPTIMIZE)
    assert xf, "transform"
    out = []
    for s in samples:
        inp = (C.c_uint16 * nch)(*[v * 257 for v in s])
        res = (C.c_double * 3)()
        lc.cmsDoTransform(xf, inp, res, 1)
        out.append((res[0], res[1], res[2]))
    lc.cmsDeleteTransform(xf)
    lc.cmsCloseProfile(hin)
    lc.cmsCloseProfile(hout)
    return out


def xyy(x, y, Y=1.0):
    return XyY(x, y, Y)


def curves3(make):
    arr = (VP * 3)(make(), make(), make())
    return arr


# --- colour models used to fill CLUTs ---

def srgb_lin(v):
    return v / 12.92 if v <= 0.04045 else ((v + 0.055) / 1.055) ** 2.4


# sRGB (D65 primaries) -> XYZ D50 (Bradford), the usual ICC matrix.
M_SRGB_D50 = [[0.4360747, 0.3850649, 0.1430804], [0.2225045, 0.7168786, 0.0606169], [0.0139322, 0.0971045, 0.7141733]]
D50 = (0.9642, 1.0, 0.8249)


def rgb_to_xyz50(r, g, b):
    lin = [srgb_lin(r), srgb_lin(g), srgb_lin(b)]
    return [sum(M_SRGB_D50[i][k] * lin[k] for k in range(3)) for i in range(3)]


def xyz_to_lab(X, Y, Z, w=D50):
    def f(t):
        return t ** (1 / 3) if t > (6 / 29) ** 3 else t / (3 * (6 / 29) ** 2) + 4 / 29
    fx, fy, fz = f(X / w[0]), f(Y / w[1]), f(Z / w[2])
    return 116 * fy - 16, 500 * (fx - fy), 200 * (fy - fz)


def cmyk_model(c, m, y, k):
    # A non-linear subtractive press: dot gain on each ink, K adds density.
    def gain(t):
        return 1 - (1 - t) ** 1.3
    r = (1 - 0.92 * gain(c)) * (1 - 0.1 * gain(m)) * (1 - 0.9 * gain(k))
    g = (1 - 0.88 * gain(m)) * (1 - 0.15 * gain(c)) * (1 - 0.9 * gain(k))
    b = (1 - 0.85 * gain(y)) * (1 - 0.12 * gain(m)) * (1 - 0.9 * gain(k))
    return xyz_to_lab(*rgb_to_xyz50(r, g, b))


def lab_v4_16(L, a, b):
    enc = [L / 100 * 65535, (a + 128) * 257, (b + 128) * 257]
    return [max(0, min(65535, int(round(v)))) for v in enc]


# --- profiles ---

def prof_rgb_matrix_v2():
    prim = XyYTriple(xyy(0.64, 0.33), xyy(0.21, 0.71), xyy(0.15, 0.06))
    tc = curves3(lambda: lc.cmsBuildGamma(None, 1.8))
    h = lc.cmsCreateRGBProfile(C.byref(xyy(0.3127, 0.3290)), C.byref(prim), tc)
    lc.cmsSetProfileVersion(h, 2.1)
    return save(h)


def prof_rgb_para_v4():
    prim = XyYTriple(xyy(0.68, 0.32), xyy(0.265, 0.69), xyy(0.15, 0.06))
    params = (C.c_double * 5)(2.4, 1 / 1.055, 0.055 / 1.055, 1 / 12.92, 0.04045)
    tc = curves3(lambda: lc.cmsBuildParametricToneCurve(None, 4, params))
    h = lc.cmsCreateRGBProfile(C.byref(xyy(0.3457, 0.3585)), C.byref(prim), tc)
    lc.cmsSetProfileVersion(h, 4.3)
    return save(h)


def prof_gray_table_v2():
    tab = (C.c_uint16 * 256)(*[int(round(((i / 255) ** 2.2) * 65535)) for i in range(256)])
    curve = lc.cmsBuildTabulatedToneCurve16(None, 256, tab)
    h = lc.cmsCreateGrayProfile(C.byref(xyy(0.3457, 0.3585)), curve)
    lc.cmsSetProfileVersion(h, 2.1)
    return save(h)


def clut_profile(in_space, in_ch, pcs, version, stages):
    h = lc.cmsCreateProfilePlaceholder(None)
    lc.cmsSetProfileVersion(h, version)
    lc.cmsSetDeviceClass(h, sig("prtr" if in_space == "CMYK" else "scnr"))
    lc.cmsSetColorSpace(h, sig({"CMYK": "CMYK", "RGB": "RGB "}[in_space]))
    lc.cmsSetPCS(h, sig(pcs))
    lut = lc.cmsPipelineAlloc(None, in_ch, 3)
    for st in stages:
        assert lc.cmsPipelineInsertStage(lut, 1, st)
    assert lc.cmsWriteTag(h, sig("A2B0"), lut)
    assert lc.cmsWriteTag(h, sig("wtpt"), lc.cmsD50_XYZ())
    return save(h)


_keep = []


def cmyk_clut_stage(grid):
    def sampler(inp, out, cargo):
        L, a, b = cmyk_model(*[inp[i] / 65535 for i in range(4)])
        out[0], out[1], out[2] = lab_v4_16(L, a, b)
        return 1
    cb = SAMPLER(sampler)
    _keep.append(cb)
    st = lc.cmsStageAllocCLut16bit(None, grid, 4, 3, None)
    assert lc.cmsStageSampleCLut16bit(st, cb, None, 0)
    return st


def prof_cmyk_lut16_v2():
    return clut_profile("CMYK", 4, "Lab ", 2.1, [cmyk_clut_stage(9)])


def prof_cmyk_mab_v4():
    # lutAtoB needs B curves; give it A curves too (gamma 1.1 on each ink).
    a = (VP * 4)(*[lc.cmsBuildGamma(None, 1.1) for _ in range(4)])
    b = (VP * 3)(*[lc.cmsBuildGamma(None, 1.0) for _ in range(3)])
    return clut_profile("CMYK", 4, "Lab ", 4.3, [lc.cmsStageAllocToneCurves(None, 4, a), cmyk_clut_stage(9),
                                                 lc.cmsStageAllocToneCurves(None, 3, b)])


def prof_rgb_mab_xyz_v4():
    xyz_scale = 32768 / 65535  # u1Fixed15 encoding of XYZ in [0, 1] stages

    def sampler(inp, out, cargo):
        r, g, b = [inp[i] / 65535 for i in range(3)]
        # A mild hue twist so the CLUT is not a plain matrix.
        r2, g2, b2 = r * 0.9 + g * 0.1, g * 0.85 + b * 0.15, b * 0.95 + r * 0.05
        X, Y, Z = rgb_to_xyz50(r2, g2, b2)
        for i, v in enumerate((X, Y, Z)):
            out[i] = max(0, min(65535, int(round(v * xyz_scale * 65535 * 0.95))))
        return 1
    cb = SAMPLER(sampler)
    _keep.append(cb)
    a_curves = lc.cmsStageAllocToneCurves(None, 3, curves3(lambda: lc.cmsBuildGamma(None, 1.15)))
    clut = lc.cmsStageAllocCLut16bit(None, 7, 3, 3, None)
    assert lc.cmsStageSampleCLut16bit(clut, cb, None, 0)
    params = (C.c_double * 3)(0.9, 1.0, 0.0)  # type 1: (a x + b)^g
    m_curves = lc.cmsStageAllocToneCurves(
        None, 3, curves3(lambda: lc.cmsBuildParametricToneCurve(None, 1, params)))
    mat = (C.c_double * 9)(0.98, 0.02, 0.0, 0.01, 0.97, 0.02, 0.0, 0.03, 0.96)
    off = (C.c_double * 3)(0.004, 0.003, 0.002)
    matrix = lc.cmsStageAllocMatrix(None, 3, 3, mat, off)
    b_curves = lc.cmsStageAllocToneCurves(None, 3, curves3(lambda: lc.cmsBuildGamma(None, 0.95)))
    return clut_profile("RGB", 3, "XYZ ", 4.3, [a_curves, clut, m_curves, matrix, b_curves])


def prof_rgb_lut8_lab():
    """A v2 RGB -> Lab lut8 (mft1) profile, assembled by hand."""
    grid = 5
    in_tab = bytes(int(round(((i / 255) ** 0.9) * 255)) for i in range(256))
    out_tab = bytes(range(256))
    clut = bytearray()
    for ri in range(grid):
        for gi in range(grid):
            for bi in range(grid):
                r, g, b = ri / (grid - 1), gi / (grid - 1), bi / (grid - 1)
                L, a, bb = xyz_to_lab(*rgb_to_xyz50(r, g, b))
                clut += bytes([max(0, min(255, int(round(L * 255 / 100)))),
                               max(0, min(255, int(round(a + 128)))),
                               max(0, min(255, int(round(bb + 128))))])
    ident = b"".join(struct.pack(">i", v) for v in (65536, 0, 0, 0, 65536, 0, 0, 0, 65536))
    mft1 = b"mft1" + b"\0" * 4 + bytes([3, 3, grid, 0]) + ident + in_tab * 3 + bytes(clut) + out_tab * 3
    wtpt = b"XYZ " + b"\0" * 4 + struct.pack(">iii", 63190, 65536, 54061)
    desc_text = b"lut8 test\0"
    desc = b"desc" + b"\0" * 4 + struct.pack(">I", len(desc_text)) + desc_text + b"\0" * 8 + b"\0" * 3 + b"\0" * 67
    tags = [(b"A2B0", mft1), (b"wtpt", wtpt), (b"desc", desc)]
    off = 128 + 4 + 12 * len(tags)
    table, data = b"", b""
    for name, body in tags:
        while (off + len(data)) % 4:
            data += b"\0"
        table += name + struct.pack(">II", off + len(data), len(body))
        data += body
    body = struct.pack(">I", len(tags)) + table + data
    size = 128 + len(body)
    hdr = bytearray(128)
    struct.pack_into(">I", hdr, 0, size)
    hdr[8:12] = bytes([2, 0x10, 0, 0])
    hdr[12:16] = b"scnr"
    hdr[16:20] = b"RGB "
    hdr[20:24] = b"Lab "
    hdr[36:40] = b"acsp"
    hdr[68:80] = struct.pack(">iii", 63190, 65536, 54061)
    return bytes(hdr) + body


PROFILES = [
    ("rgb_matrix_v2", "RGB", prof_rgb_matrix_v2),
    ("rgb_para_v4", "RGB", prof_rgb_para_v4),
    ("gray_table_v2", "GRAY", prof_gray_table_v2),
    ("cmyk_lut16_v2", "CMYK", prof_cmyk_lut16_v2),
    ("cmyk_mab_v4", "CMYK", prof_cmyk_mab_v4),
    ("rgb_mab_xyz_v4", "RGB", prof_rgb_mab_xyz_v4),
    ("rgb_lut8_lab", "RGB", prof_rgb_lut8_lab),
]


def samples_for(space):
    import random
    rnd = random.Random(1234 + len(space))
    n = {"GRAY": 1, "RGB": 3, "CMYK": 4}[space]
    out = [[0] * n, [255] * n, [128] * n]
    if n > 1:
        for i in range(n):
            out.append([255 if j == i else 0 for j in range(n)])
    for _ in range(40):
        out.append([rnd.randrange(256) for _ in range(n)])
    return out


# --- CalRGB / CalGray through equivalent ICC profiles ---

CALRGB = [
    # white point, gamma, matrix (XA YA ZA XB YB ZB XC YC ZC); columns sum
    # to the white point.
    ((0.9505, 1.0, 1.089), (2.2, 2.2, 2.2),
     (0.4124, 0.2126, 0.0193, 0.3576, 0.7152, 0.1192, 0.1805, 0.0722, 0.9505)),
    ((0.9642, 1.0, 0.8249), (1.8, 1.8, 1.8),
     (0.4360747, 0.2225045, 0.0139322, 0.3850649, 0.7168786, 0.0971045, 0.1430604, 0.0606169, 0.7138633)),
    ((0.9505, 1.0, 1.089), (1.0, 1.0, 1.0),
     (0.4124, 0.2126, 0.0193, 0.3576, 0.7152, 0.1192, 0.1805, 0.0722, 0.9505)),
]
CALGRAY = [((0.9505, 1.0, 1.089), 2.2), ((0.9642, 1.0, 0.8249), 1.0)]


def calrgb_profile(wp, gamma, m):
    def to_xyy(X, Y, Z):
        s = X + Y + Z
        return xyy(X / s, Y / s, Y)
    white = to_xyy(*wp)
    prim = XyYTriple(to_xyy(m[0], m[1], m[2]), to_xyy(m[3], m[4], m[5]), to_xyy(m[6], m[7], m[8]))
    tc = (VP * 3)(*[lc.cmsBuildGamma(None, g) for g in gamma])
    h = lc.cmsCreateRGBProfile(C.byref(white), C.byref(prim), tc)
    lc.cmsSetProfileVersion(h, 4.3)
    return save(h)


def calgray_profile(wp, gamma):
    s = sum(wp)
    h = lc.cmsCreateGrayProfile(C.byref(xyy(wp[0] / s, wp[1] / s, 1.0)), lc.cmsBuildGamma(None, gamma))
    lc.cmsSetProfileVersion(h, 4.3)
    return save(h)


def fnum(v):
    return f"{v:.6f}"


def write_cases(profiles):
    lines = ["# kind name inputs(8-bit) -> sRGB r g b (Little CMS 2, relative colorimetric)"]
    for name, space, _ in PROFILES:
        smp = samples_for(space)
        for s, rgb in zip(smp, to_srgb(profiles[name], space, smp)):
            lines.append(f"icc {name} {' '.join(map(str, s))} -> {' '.join(fnum(v) for v in rgb)}")
    for i, (wp, gamma, m) in enumerate(CALRGB):
        prof = calrgb_profile(wp, gamma, m)
        params = " ".join(fnum(v) for v in (*wp, *gamma, *m))
        smp = samples_for("RGB")
        for s, rgb in zip(smp, to_srgb(prof, "RGB", smp)):
            lines.append(f"calrgb {params} | {' '.join(map(str, s))} -> {' '.join(fnum(v) for v in rgb)}")
    for wp, gamma in CALGRAY:
        prof = calgray_profile(wp, gamma)
        params = " ".join(fnum(v) for v in (*wp, gamma))
        smp = samples_for("GRAY")
        for s, rgb in zip(smp, to_srgb(prof, "GRAY", smp)):
            lines.append(f"calgray {params} | {' '.join(map(str, s))} -> {' '.join(fnum(v) for v in rgb)}")
    with open(os.path.join(OUT, "cases.txt"), "w", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")


# --- render fixture ---

NL = b"\n"


def to8(rgb):
    return tuple(max(0, min(255, int(round(v * 255)))) for v in rgb)


def build_pdf(profiles):
    objs = {}

    def stream(header: str, data: bytes) -> bytes:
        return header.encode() + f" /Length {len(data)} >>".encode() + NL + b"stream" + NL + data + NL + b"endstream"

    def icc_obj(num, name, n):
        objs[num] = stream(f"<< /N {n} /Filter /FlateDecode", zlib.compress(profiles[name]))

    icc_obj(10, "cmyk_lut16_v2", 4)
    icc_obj(11, "rgb_matrix_v2", 3)
    icc_obj(12, "rgb_para_v4", 3)
    icc_obj(13, "cmyk_mab_v4", 4)
    icc_obj(14, "gray_table_v2", 1)

    wp, gamma, m = CALRGB[1]
    calrgb = (f"[/CalRGB << /WhitePoint [{' '.join(map(str, wp))}] /Gamma [{' '.join(map(str, gamma))}] "
              f"/Matrix [{' '.join(map(str, m))}] >>]")
    gwp, gg = CALGRAY[0]
    calgray = f"[/CalGray << /WhitePoint [{' '.join(map(str, gwp))}] /Gamma {gg} >>]"

    expected = []  # (x, y in page pixels at 72 dpi, top-down) -> rgb8
    cells = []
    content = []
    # Row 1 (top): fills.
    fills = [
        ("CSa", "cmyk_lut16_v2", "CMYK", [30, 180, 60, 20]),
        ("CSb", "rgb_matrix_v2", "RGB", [200, 90, 40]),
        ("CSc", "calrgb", "RGB", [60, 160, 220]),
        ("CSd", "calgray", "GRAY", [100]),
        ("CSe", "gray_table_v2", "GRAY", [170]),
    ]
    for i, (res, prof, space, vals) in enumerate(fills):
        x = 10 + i * 40
        comps = " ".join(f"{v / 255:.6f}" for v in vals)
        content.append(f"/{res} cs {comps} sc {x} 110 30 30 re f")
        if prof == "calrgb":
            rgb = to_srgb(calrgb_profile(*CALRGB[1]), "RGB", [vals])[0]
        elif prof == "calgray":
            rgb = to_srgb(calgray_profile(*CALGRAY[0]), "GRAY", [vals])[0]
        else:
            rgb = to_srgb(profiles[prof], space, [vals])[0]
        expected.append((x + 15, 150 - 125, to8(rgb), f"fill {prof}"))
    cs_res = ("/CSa [/ICCBased 10 0 R] /CSb [/ICCBased 11 0 R] "
              f"/CSc {calrgb} /CSd {calgray} /CSe [/ICCBased 14 0 R]")

    # Row 2: images, each drawn 30x30 at y=60.
    xobjs = []
    # Im1: raw 2x1 RGB, ICC para v4, Flate.
    px = [[220, 40, 90], [30, 200, 120]]
    objs[20] = stream("<< /Type /XObject /Subtype /Image /Width 2 /Height 1 /BitsPerComponent 8 "
                      "/ColorSpace [/ICCBased 12 0 R] /Filter /FlateDecode",
                      zlib.compress(bytes(sum(px, []))))
    xobjs.append(("Im1", 20))
    rgbs = to_srgb(profiles["rgb_para_v4"], "RGB", px)
    content.append("q 30 0 0 30 10 60 cm /Im1 Do Q")
    expected.append((10 + 7, 150 - 75, to8(rgbs[0]), "image icc rgb left"))
    expected.append((10 + 22, 150 - 75, to8(rgbs[1]), "image icc rgb right"))
    # Im2: 1x2 Indexed over ICC RGB (matrix v2), 8-bit indices.
    pal = [[250, 200, 30], [20, 60, 180]]
    objs[21] = stream("<< /Type /XObject /Subtype /Image /Width 1 /Height 2 /BitsPerComponent 8 "
                      f"/ColorSpace [/Indexed [/ICCBased 11 0 R] 1 <{bytes(sum(pal, [])).hex()}>]",
                      bytes([0, 1]))
    xobjs.append(("Im2", 21))
    rgbs = to_srgb(profiles["rgb_matrix_v2"], "RGB", pal)
    content.append("q 30 0 0 30 50 60 cm /Im2 Do Q")
    expected.append((50 + 15, 150 - 82, to8(rgbs[0]), "indexed icc top"))
    expected.append((50 + 15, 150 - 67, to8(rgbs[1]), "indexed icc bottom"))
    # Im3: a flat 16x16 CMYK JPEG (Adobe, inverted), ICC mAB v4.
    cmyk = (40, 150, 200, 30)
    im = Image.new("CMYK", (16, 16), cmyk)
    buf = io.BytesIO()
    im.save(buf, "JPEG", quality=100, subsampling=0)
    jpeg = buf.getvalue()
    decoded = Image.open(io.BytesIO(jpeg)).getpixel((8, 8))
    objs[22] = stream("<< /Type /XObject /Subtype /Image /Width 16 /Height 16 /BitsPerComponent 8 "
                      "/ColorSpace [/ICCBased 13 0 R] /Filter /DCTDecode", jpeg)
    xobjs.append(("Im3", 22))
    rgb = to_srgb(profiles["cmyk_mab_v4"], "CMYK", [list(decoded)])[0]
    content.append("q 30 0 0 30 90 60 cm /Im3 Do Q")
    expected.append((90 + 15, 150 - 75, to8(rgb), f"cmyk jpeg icc (decoded {decoded})"))
    # Im4: 2x1 CalRGB raw image.
    px = [[30, 220, 90], [240, 120, 10]]
    objs[23] = stream("<< /Type /XObject /Subtype /Image /Width 2 /Height 1 /BitsPerComponent 8 "
                      f"/ColorSpace {calrgb}", bytes(sum(px, [])))
    xobjs.append(("Im4", 23))
    rgbs = to_srgb(calrgb_profile(*CALRGB[1]), "RGB", px)
    content.append("q 30 0 0 30 130 60 cm /Im4 Do Q")
    expected.append((130 + 7, 150 - 75, to8(rgbs[0]), "calrgb image left"))
    expected.append((130 + 22, 150 - 75, to8(rgbs[1]), "calrgb image right"))

    xo = " ".join(f"/{n} {o} 0 R" for n, o in xobjs)
    page_content = " ".join(content).encode()
    objs[3] = (f"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 210 150] "
               f"/Resources << /ColorSpace << {cs_res} >> /XObject << {xo} >> >> /Contents 4 0 R >>").encode()
    objs[4] = stream("<<", page_content)
    objs[1] = b"<< /Type /Catalog /Pages 2 0 R >>"
    objs[2] = b"<< /Type /Pages /Kids [3 0 R] /Count 1 >>"

    out = bytearray(b"%PDF-1.7" + NL + b"%\xe2\xe3\xcf\xd3" + NL)
    offsets = {}
    for n in sorted(objs):
        offsets[n] = len(out)
        out += f"{n} 0 obj".encode() + NL + objs[n] + NL + b"endobj" + NL
    size = max(objs) + 1
    xref = len(out)
    out += f"xref\n0 {size}\n0000000000 65535 f \n".encode()
    for n in range(1, size):
        if n in offsets:
            out += f"{offsets[n]:010d} 00000 n \n".encode()
        else:
            out += b"0000000000 65535 f \n"
    out += f"trailer\n<< /Size {size} /Root 1 0 R >>\nstartxref\n{xref}\n%%EOF\n".encode()
    with open(os.path.join(OUT, "icc_render.pdf"), "wb") as fh:
        fh.write(out)
    with open(os.path.join(OUT, "render_expected.txt"), "w", newline="\n") as fh:
        fh.write("# x y r g b  (72 dpi, top-down pixel; Little CMS sRGB) # what\n")
        for x, y, rgb, what in expected:
            fh.write(f"{x} {y} {rgb[0]} {rgb[1]} {rgb[2]} # {what}\n")


def main():
    profiles = {}
    for name, _, make in PROFILES:
        profiles[name] = make()
        with open(os.path.join(OUT, name + ".icc"), "wb") as fh:
            fh.write(profiles[name])
    write_cases(profiles)
    build_pdf(profiles)


if __name__ == "__main__":
    main()

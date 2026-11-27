#!/usr/bin/env python3
"""Generate the extended JPEG 2000 fixtures (`ext_*`) and their oracle
sidecars for the JPX decoder.

These fixtures cover what `generate_fixtures.py` (Pillow-driven) cannot:
all progression orders and progression order changes, precincts,
sub-sampled components, image and tile offsets, code-block style
switches, SOP/EPH markers, region of interest, tile-parts, packed packet
headers (PPM/PPT), tile-part and per-component coding/quantization
overrides, palettised and alpha-carrying JP2 files, and a truncated
codestream.

The encoder and the oracle decoder are OpenJPEG 2.5 (libopenjp2.so.7),
driven through `opj_ctypes.py`. OpenJPEG cannot write PPM/PPT or
tile-part/component overrides itself; those fixtures are made by
rewriting an OpenJPEG codestream encoded with SOP and EPH markers, which
mark every packet's header and body boundaries.

For each fixture `<name>.j2k|.jp2` the sidecar `<name>.pixels` is the
oracle decode turned into RGBA8 with the same rules the decoder documents
(component replication onto the image grid, rounding scale to 8 bits,
sYCC and CMYK conversion). `<name>.alpha` holds the 8-bit opacity
channel when the image has one. Lossless fixtures are also checked
against their source samples here.

Run under Linux (e.g. WSL Ubuntu 24.04) from any directory:
    python3 generate_fixtures_ext.py
"""

from __future__ import annotations

import math
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import opj_ctypes as opj  # noqa: E402

OUT = os.path.dirname(os.path.abspath(__file__))


# ---------------------------------------------------------------------------
# Source patterns (deterministic integers)
# ---------------------------------------------------------------------------

def pattern(w, h, k, prec=8):
    """Smooth gradients plus a hard-edged disc and stripes: low and high
    frequencies, different per component index `k`."""
    maxv = (1 << prec) - 1
    out = []
    cx, cy, rad = w * 0.55, h * 0.45, min(w, h) * 0.3
    for y in range(h):
        for x in range(w):
            v = 0.5 + 0.35 * math.sin((x * (k + 1) * 0.21) + (y * 0.13) + k)
            if (x - cx) ** 2 + (y - cy) ** 2 < rad * rad:
                v = 0.15 + 0.1 * k
            if (x // 5 + k) % 7 == 0:
                v = 1.0 - v
            out.append(max(0, min(maxv, int(round(v * maxv)))))
    return out


def comps_rgb(w, h, prec=8):
    return [opj.Component(w, h, pattern(w, h, k, prec), prec=prec) for k in range(3)]


def comp_gray(w, h, prec=8):
    return [opj.Component(w, h, pattern(w, h, 0, prec), prec=prec)]


# ---------------------------------------------------------------------------
# Oracle decode -> RGBA8, mirroring the decoder's documented output rules
# ---------------------------------------------------------------------------

def _round_half_away(v):
    return int(math.floor(v + 0.5)) if v >= 0 else -int(math.floor(-v + 0.5))


def to8(v, maxv):
    if maxv == 255:
        return v
    return (v * 255 + maxv // 2) // maxv


def rgba_from_decoded(d: opj.Decoded, model: str, alpha_index: int | None = None,
                      colour: list[int] | None = None):
    w, h = d.x1 - d.x0, d.y1 - d.y0
    comps = d.comps

    def unsigned(c, v):
        return v + (1 << (c.prec - 1)) if c.sgnd else v

    def sample(ci, x, y):
        c = comps[ci]
        cx = min(max((d.x0 + x) // c.dx - c.x0, 0), c.w - 1)
        cy = min(max((d.y0 + y) // c.dy - c.y0, 0), c.h - 1)
        return unsigned(c, c.data[cy * c.w + cx])

    def maxv(ci):
        return (1 << comps[ci].prec) - 1

    if colour is None:
        colour = [i for i in range(len(comps)) if i != alpha_index]
    pix = bytearray()
    alpha = bytearray()
    for y in range(h):
        for x in range(w):
            if model == "gray":
                g = to8(sample(colour[0], x, y), maxv(colour[0]))
                rgb = (g, g, g)
            elif model == "rgb":
                rgb = tuple(to8(sample(colour[k], x, y), maxv(colour[k])) for k in range(3))
            elif model == "ycc":
                m = maxv(colour[0])
                yy = sample(colour[0], x, y)
                cb = sample(colour[1], x, y) - (maxv(colour[1]) + 1) / 2.0
                cr = sample(colour[2], x, y) - (maxv(colour[2]) + 1) / 2.0
                vals = (yy + 1.402 * cr, yy - 0.344136 * cb - 0.714136 * cr, yy + 1.772 * cb)
                rgb = tuple(to8(min(max(_round_half_away(v), 0), m), m) for v in vals)
            elif model == "cmyk":
                f = [1.0 - sample(colour[k], x, y) / maxv(colour[k]) for k in range(4)]
                rgb = tuple(int(255.0 * f[k] * f[3]) for k in range(3))
            else:
                raise ValueError(model)
            pix += bytes((rgb[0], rgb[1], rgb[2], 255))
            if alpha_index is not None:
                alpha.append(to8(sample(alpha_index, x, y), maxv(alpha_index)))
    return bytes(pix), bytes(alpha)


def write_fixture(name, data, model, alpha_index=None, source=None, ext=None, oracle=None,
                  colour=None):
    ext = ext or ("jp2" if data[:4] == b"\x00\x00\x00\x0c" else "j2k")
    d = opj.decode(oracle if oracle is not None else data)
    if source is not None:
        got = [c.data for c in d.comps]
        if got != [c.data for c in source]:
            raise RuntimeError(f"{name}: OpenJPEG does not round-trip the lossless source")
    pix, alpha = rgba_from_decoded(d, model, alpha_index, colour)
    with open(os.path.join(OUT, f"{name}.{ext}"), "wb") as f:
        f.write(data)
    with open(os.path.join(OUT, f"{name}.pixels"), "wb") as f:
        f.write(pix)
    if alpha_index is not None:
        with open(os.path.join(OUT, f"{name}.alpha"), "wb") as f:
            f.write(alpha)
    print(f"{name}.{ext}: {len(data)} bytes, {d.x1 - d.x0}x{d.y1 - d.y0}")


# ---------------------------------------------------------------------------
# Codestream rewriting (for features OpenJPEG cannot write)
# ---------------------------------------------------------------------------

def parse_codestream(cs: bytes):
    """Split a codestream into main-header marker segments and tile-parts
    (each: Isot, TPsot, TNsot, header segments, data)."""
    assert cs[:2] == b"\xff\x4f"
    pos = 2
    main = []
    while True:
        (m,) = struct.unpack(">H", cs[pos:pos + 2])
        if m == 0xFF90:
            break
        (lm,) = struct.unpack(">H", cs[pos + 2:pos + 4])
        main.append((m, cs[pos + 4:pos + 2 + lm]))
        pos += 2 + lm
    parts = []
    while True:
        (m,) = struct.unpack(">H", cs[pos:pos + 2])
        if m == 0xFFD9:
            break
        assert m == 0xFF90
        _, isot, psot, tpsot, tnsot = struct.unpack(">HHIBB", cs[pos + 2:pos + 12])
        end = pos + psot
        p = pos + 12
        hdr = []
        while True:
            (mm,) = struct.unpack(">H", cs[p:p + 2])
            if mm == 0xFF93:
                p += 2
                break
            (lm,) = struct.unpack(">H", cs[p + 2:p + 4])
            hdr.append((mm, cs[p + 4:p + 2 + lm]))
            p += 2 + lm
        parts.append({"isot": isot, "tpsot": tpsot, "tnsot": tnsot, "hdr": hdr, "data": cs[p:end]})
        pos = end
    return main, parts


def build_codestream(main, parts) -> bytes:
    out = bytearray(b"\xff\x4f")
    for m, body in main:
        out += struct.pack(">HH", m, len(body) + 2) + body
    for tp in parts:
        hdr = b"".join(struct.pack(">HH", m, len(b) + 2) + b for m, b in tp["hdr"])
        psot = 12 + len(hdr) + 2 + len(tp["data"])
        out += struct.pack(">HHHIBB", 0xFF90, 10, tp["isot"], psot, tp["tpsot"], tp["tnsot"])
        out += hdr + b"\xff\x93" + tp["data"]
    out += b"\xff\xd9"
    return bytes(out)


def split_packets(data: bytes):
    """Split SOP/EPH-delimited tile-part data into (header, body) pairs."""
    packets = []
    starts = [i for i in range(len(data) - 1) if data[i] == 0xFF and data[i + 1] == 0x91]
    starts.append(len(data))
    assert starts[0] == 0, "tile-part data must start with SOP"
    for a, b in zip(starts, starts[1:]):
        pkt = data[a + 6:b]
        e = pkt.find(b"\xff\x92")
        assert e >= 0, "packet without EPH"
        packets.append((pkt[:e], pkt[e + 2:]))
    return packets


def clear_sop_eph(main):
    out = []
    for m, body in main:
        if m == 0xFF52:
            body = bytes([body[0] & 0x01]) + body[1:]
        out.append((m, body))
    return out


def make_ppt(cs: bytes) -> bytes:
    main, parts = parse_codestream(cs)
    for tp in parts:
        pk = split_packets(tp["data"])
        headers = b"".join(h for h, _ in pk)
        tp["data"] = b"".join(b for _, b in pk)
        chunks = [headers[i:i + 60000] for i in range(0, len(headers), 60000)] or [b""]
        tp["hdr"] = [h for h in tp["hdr"]] + [(0xFF61, bytes([z]) + c) for z, c in enumerate(chunks)]
    return build_codestream(clear_sop_eph(main), parts)


def make_ppm(cs: bytes) -> bytes:
    main, parts = parse_codestream(cs)
    stream = bytearray()
    for tp in parts:
        pk = split_packets(tp["data"])
        headers = b"".join(h for h, _ in pk)
        tp["data"] = b"".join(b for _, b in pk)
        stream += struct.pack(">I", len(headers)) + headers
    chunks = [bytes(stream[i:i + 60000]) for i in range(0, len(stream), 60000)]
    # Emit the PPM segments out of Zppm order to exercise the re-ordering.
    ppm = [(0xFF60, bytes([z]) + c) for z, c in enumerate(chunks)][::-1]
    main = clear_sop_eph(main)
    return build_codestream(main + ppm, parts)


def _bogus_cod(body: bytes) -> bytes:
    # Same SGcod, but one fewer decomposition level and 16x16 code-blocks.
    b = bytearray(body)
    b[5] = max(b[5] - 1, 0)
    b[6], b[7] = 2, 2
    if b[0] & 0x01:
        b = b[:10 + b[5] + 1]
    return bytes(b)


def _bogus_q(body: bytes) -> bytes:
    b = bytearray(body)
    for i in range(1, len(b)):
        b[i] = (b[i] + 0x18) & 0xFF
    return bytes(b)


def make_tile_overrides(cs: bytes) -> bytes:
    """Move the real COD/QCD into every tile's first tile-part header and
    leave misleading values in the main header."""
    main, parts = parse_codestream(cs)
    cod = next(b for m, b in main if m == 0xFF52)
    qcd = next(b for m, b in main if m == 0xFF5C)
    seen = set()
    for tp in parts:
        if tp["isot"] not in seen:
            seen.add(tp["isot"])
            tp["hdr"] = [(0xFF52, cod), (0xFF5C, qcd)] + tp["hdr"]
    main = [(m, _bogus_cod(b) if m == 0xFF52 else _bogus_q(b) if m == 0xFF5C else b) for m, b in main]
    return build_codestream(main, parts)


def make_component_overrides(cs: bytes, ncomp: int) -> bytes:
    """Express the real coding style and quantization as COC/QCC for every
    component, with misleading COD/QCD defaults."""
    main, parts = parse_codestream(cs)
    cod = next(b for m, b in main if m == 0xFF52)
    qcd = next(b for m, b in main if m == 0xFF5C)
    coc = [(0xFF53, bytes([c, cod[0] & 0x01]) + cod[5:]) for c in range(ncomp)]
    qcc = [(0xFF5D, bytes([c]) + qcd) for c in range(ncomp)]
    out = []
    for m, b in main:
        if m == 0xFF52:
            out.append((m, _bogus_cod(b)))
            out += coc
        elif m == 0xFF5C:
            out.append((m, _bogus_q(b)))
            out += qcc
        else:
            out.append((m, b))
    return build_codestream(out, parts)


# ---------------------------------------------------------------------------
# JP2 boxes
# ---------------------------------------------------------------------------

def box(tbox: bytes, content: bytes) -> bytes:
    return struct.pack(">I", 8 + len(content)) + tbox + content


def jp2_wrap(cs: bytes, w: int, h: int, nc: int, bpc: int, enum_cs: int, extra: bytes = b"") -> bytes:
    ihdr = box(b"ihdr", struct.pack(">IIHBBBB", h, w, nc, bpc - 1, 7, 0, 0))
    colr = box(b"colr", struct.pack(">BBBI", 1, 0, 0, enum_cs))
    return (box(b"jP  ", b"\x0d\x0a\x87\x0a") + box(b"ftyp", b"jp2 \x00\x00\x00\x00jp2 ")
            + box(b"jp2h", ihdr + colr + extra) + box(b"jp2c", cs))


# ---------------------------------------------------------------------------
# Fixtures
# ---------------------------------------------------------------------------

def main():
    W, H = 61, 47  # odd sizes: partial code-blocks, precincts and tiles

    # Progression orders with precincts and several quality layers, lossless.
    for prog in ("RPCL", "PCRL", "CPRL"):
        src = comps_rgb(W, H)
        data = opj.encode(src, opj.EncodeOptions(
            numresolution=4, prog=prog, mct=True, layers=[30.0, 8.0, 0.0],
            precincts=[(32, 32), (32, 32), (16, 16), (16, 16)], cblk=(16, 16)))
        write_fixture(f"ext_prog_{prog.lower()}", data, "rgb", source=src)

    # Progression order changes: RLCP for the low resolutions, then LRCP.
    src = comps_rgb(W, H)
    data = opj.encode(src, opj.EncodeOptions(
        numresolution=4, layers=[20.0, 0.0], cblk=(16, 16),
        pocs=[(0, 0, 2, 2, 3, "RLCP"), (2, 0, 2, 4, 3, "CPRL")]))
    write_fixture("ext_poc", data, "rgb", source=src)

    # Sub-sampled chroma (4:2:0), sYCC in a JP2 box; and 4:2:2 raw RGB with
    # CPRL so position progression meets sub-sampling.
    y = pattern(W, H, 0)
    cw, ch = (W + 1) // 2, (H + 1) // 2
    src = [opj.Component(W, H, y), opj.Component(cw, ch, pattern(cw, ch, 1), dx=2, dy=2),
           opj.Component(cw, ch, pattern(cw, ch, 2), dx=2, dy=2)]
    cs = opj.encode(src, opj.EncodeOptions(numresolution=3, cblk=(16, 16)))
    write_fixture("ext_sycc420", jp2_wrap(cs, W, H, 3, 8, 18), "ycc", source=src)
    src = [opj.Component(W, H, y), opj.Component(cw, H, pattern(cw, H, 1), dx=2),
           opj.Component(cw, H, pattern(cw, H, 2), dx=2)]
    data = opj.encode(src, opj.EncodeOptions(numresolution=3, prog="CPRL", cblk=(16, 16),
                                             precincts=[(16, 16)] * 3))
    write_fixture("ext_sub422_cprl", data, "rgb", source=src)

    # Image and tile-grid offsets: tile-components start at odd coordinates,
    # exercising the parity-aware synthesis. Lossless and lossy.
    src = comps_rgb(W, H)
    opts = dict(numresolution=4, mct=True, image_origin=(5, 3), tile=(24, 20), tile_origin=(2, 1),
                cblk=(16, 16))
    write_fixture("ext_offsets_53", opj.encode(src, opj.EncodeOptions(**opts)), "rgb", source=src)
    write_fixture("ext_offsets_97", opj.encode(src, opj.EncodeOptions(
        **opts, irreversible=True, layers=[12.0])), "rgb")

    # Code-block style switches, one at a time and all together, lossless
    # (5/3) and lossy multi-layer (9/7).
    modes = {"bypass": opj.MODE_BYPASS, "reset": opj.MODE_RESET, "termall": opj.MODE_TERMALL,
             "vsc": opj.MODE_VSC, "pterm": opj.MODE_PTERM, "segsym": opj.MODE_SEGSYM}
    modes["all"] = sum(modes.values())
    gsrc = comp_gray(W, H)
    for name, mode in modes.items():
        write_fixture(f"ext_cblk_{name}_53",
                      opj.encode(gsrc, opj.EncodeOptions(numresolution=3, mode=mode, cblk=(32, 32))),
                      "gray", source=gsrc)
    write_fixture("ext_cblk_all_97", opj.encode(comps_rgb(W, H), opj.EncodeOptions(
        numresolution=3, mode=modes["all"], irreversible=True, mct=True, layers=[40.0, 10.0, 4.0])), "rgb")

    # SOP/EPH markers.
    src = comps_rgb(W, H)
    sop = opj.encode(src, opj.EncodeOptions(numresolution=3, mct=True, sop=True, eph=True,
                                            layers=[20.0, 0.0], cblk=(16, 16), tile=(32, 32)))
    write_fixture("ext_sop_eph", sop, "rgb", source=src)

    # Packed packet headers, from the SOP/EPH codestream.
    write_fixture("ext_ppt", make_ppt(sop), "rgb", source=src)
    write_fixture("ext_ppm", make_ppm(sop), "rgb", source=src)

    # Tile-parts split by resolution, interleaved per tile.
    write_fixture("ext_tileparts", opj.encode(src, opj.EncodeOptions(
        numresolution=3, mct=True, tile=(32, 32), tile_parts="R", cblk=(16, 16))), "rgb", source=src)

    # Coding/quantization overrides: in tile-part headers, and per
    # component (COC/QCC), with misleading defaults left in COD/QCD.
    write_fixture("ext_tile_overrides", make_tile_overrides(sop), "rgb", source=src)
    lossy = opj.encode(src, opj.EncodeOptions(numresolution=4, irreversible=True, mct=True,
                                              layers=[10.0], cblk=(16, 16)))
    write_fixture("ext_comp_overrides", make_component_overrides(lossy, 3), "rgb")

    # Region of interest (Maxshift) on component 0, lossy so the ROI's
    # priority shows, and lossless.
    write_fixture("ext_roi_97", opj.encode(gsrc, opj.EncodeOptions(
        numresolution=3, irreversible=True, roi=(0, 6), layers=[15.0])), "gray")
    write_fixture("ext_roi_53", opj.encode(gsrc, opj.EncodeOptions(numresolution=3, roi=(0, 5))),
                  "gray", source=gsrc)

    # 12-bit samples, lossless.
    src12 = comp_gray(W, H, prec=12)
    write_fixture("ext_gray12", opj.encode(src12, opj.EncodeOptions(numresolution=3)), "gray", source=src12)

    # Palettised JP2: an 8-bit index component and a 3-column palette.
    idx = [v // 16 for v in pattern(W, H, 0)]
    pal_cs = opj.encode([opj.Component(W, H, idx)], opj.EncodeOptions(numresolution=2))
    entries = 16
    pclr = struct.pack(">HB", entries, 3) + bytes([7, 7, 7])
    for e in range(entries):
        pclr += bytes(((e * 16) & 0xFF, (255 - e * 13) & 0xFF, (e * 37 + 40) & 0xFF))
    cmap = b"".join(struct.pack(">HBB", 0, 1, col) for col in range(3))
    write_fixture("ext_palette", jp2_wrap(pal_cs, W, H, 1, 8, 16, box(b"pclr", pclr) + box(b"cmap", cmap)),
                  "rgb")

    # RGBA JP2: the opacity channel is the first component and the colour
    # channels follow in B, G, R order, all said by cdef.
    a = pattern(W, H, 3)
    rgba_src = [opj.Component(W, H, a)] + comps_rgb(W, H)[::-1]
    rgba_cs = opj.encode(rgba_src, opj.EncodeOptions(numresolution=3))
    cdef = struct.pack(">H", 4) + struct.pack(">HHH", 0, 1, 0) + struct.pack(">HHH", 1, 0, 3) \
        + struct.pack(">HHH", 2, 0, 2) + struct.pack(">HHH", 3, 0, 1)
    rgba = jp2_wrap(rgba_cs, W, H, 4, 8, 16, box(b"cdef", cdef))
    # The oracle decodes the bare codestream (components A, B, G, R) and
    # applies the cdef roles itself.
    write_fixture("ext_rgba_cdef", rgba, "rgb", alpha_index=0, oracle=rgba_cs, colour=[3, 2, 1],
                  source=rgba_src)

    # Truncated codestream: three quality layers, cut inside the last one.
    full = opj.encode(comps_rgb(W, H), opj.EncodeOptions(numresolution=3, mct=True, irreversible=True,
                                                         layers=[60.0, 20.0, 5.0]))
    cut = full[: int(len(full) * 0.6)]
    with open(os.path.join(OUT, "ext_truncated.j2k"), "wb") as f:
        f.write(cut)
    pix, _ = rgba_from_decoded(opj.decode(full), "rgb")
    with open(os.path.join(OUT, "ext_truncated.pixels"), "wb") as f:
        f.write(pix)
    print(f"ext_truncated.j2k: {len(cut)} of {len(full)} bytes")


if __name__ == "__main__":
    main()

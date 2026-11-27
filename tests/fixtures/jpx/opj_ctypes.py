"""Minimal ctypes binding to the system OpenJPEG library (libopenjp2.so.7,
2.5.x) used as the fixture oracle for the JPX decoder.

Pillow exposes only a subset of OpenJPEG's encoder options. The fixtures for
the extended decoder features (sub-sampling, code-block style switches,
SOP/EPH, region of interest, progression order changes, precincts) need the
full `opj_cparameters_t`, so this module drives the C API directly.

Struct layouts follow openjpeg.h of OpenJPEG 2.5.0 (BSD-2-Clause). Only the
fields that the fixtures set are named; the rest of `opj_cparameters_t` is a
raw buffer initialised by `opj_set_default_encoder_parameters`, and the
offsets below are checked against those defaults at load time.

Linux only (WSL Ubuntu 24.04 ships libopenjp2.so.7).
"""

from __future__ import annotations

import ctypes as C
import os
import tempfile
from dataclasses import dataclass, field

_lib = C.CDLL("libopenjp2.so.7")

# --- opj_cparameters_t field offsets (LP64) ---------------------------------
_SIZEOF_POC = 148
_OFF = {
    "tile_size_on": 0, "cp_tx0": 4, "cp_ty0": 8, "cp_tdx": 12, "cp_tdy": 16,
    "cp_disto_alloc": 20, "cp_fixed_alloc": 24, "cp_fixed_quality": 28,
    "csty": 48, "prog_order": 52, "POC": 56,
}
_OFF["numpocs"] = _OFF["POC"] + 32 * _SIZEOF_POC          # 4792
_OFF["tcp_numlayers"] = _OFF["numpocs"] + 4               # 4796
_OFF["tcp_rates"] = _OFF["tcp_numlayers"] + 4             # 4800
_OFF["tcp_distoratio"] = _OFF["tcp_rates"] + 400          # 5200
_OFF["numresolution"] = _OFF["tcp_distoratio"] + 400      # 5600
_OFF["cblockw_init"] = _OFF["numresolution"] + 4
_OFF["cblockh_init"] = _OFF["numresolution"] + 8
_OFF["mode"] = _OFF["numresolution"] + 12
_OFF["irreversible"] = _OFF["numresolution"] + 16
_OFF["roi_compno"] = _OFF["numresolution"] + 20
_OFF["roi_shift"] = _OFF["numresolution"] + 24
_OFF["res_spec"] = _OFF["numresolution"] + 28
_OFF["prcw_init"] = _OFF["numresolution"] + 32            # int[33]
_OFF["prch_init"] = _OFF["prcw_init"] + 33 * 4
_OFF["infile"] = _OFF["prch_init"] + 33 * 4
_OFF["outfile"] = _OFF["infile"] + 4096
_OFF["index_on"] = _OFF["outfile"] + 4096
_OFF["index"] = _OFF["index_on"] + 4
_OFF["image_offset_x0"] = _OFF["index"] + 4096
_OFF["image_offset_y0"] = _OFF["image_offset_x0"] + 4
_OFF["subsampling_dx"] = _OFF["image_offset_x0"] + 8
_OFF["subsampling_dy"] = _OFF["image_offset_x0"] + 12
_OFF["decod_format"] = _OFF["image_offset_x0"] + 16
_OFF["cod_format"] = _OFF["image_offset_x0"] + 20
_jpwl = _OFF["cod_format"] + 4
# jpwl_epc_on, jpwl_hprot_MH, TPH_tileno[16], TPH[16], pprot_tileno[16],
# pprot_packno[16], pprot[16], sens_size, sens_addr, sens_range, sens_MH,
# sens_TPH_tileno[16], sens_TPH[16]
_after_jpwl = _jpwl + 4 * (2 + 16 * 5 + 4 + 16 * 2)
_OFF["cp_cinema"] = _after_jpwl
_OFF["max_comp_size"] = _after_jpwl + 4
_OFF["cp_rsiz"] = _after_jpwl + 8
_OFF["tp_on"] = _after_jpwl + 12      # char
_OFF["tp_flag"] = _after_jpwl + 13    # char
_OFF["tcp_mct"] = _after_jpwl + 14    # char
_CPARAMS_SIZE = 32 * 1024             # generous; the real struct is ~18.7 KB

# opj_poc_t member offsets
_POC = {"resno0": 0, "compno0": 4, "layno1": 8, "resno1": 12, "compno1": 16,
        "prg1": 32, "tile": 48}

PROG = {"LRCP": 0, "RLCP": 1, "RPCL": 2, "PCRL": 3, "CPRL": 4}
CLRSPC = {"unspecified": 0, "srgb": 1, "gray": 2, "sycc": 3, "cmyk": 5}
CODEC_J2K, CODEC_JP2 = 0, 2

# Code-block style switches (cblk "mode" bit field, Table A.19).
MODE_BYPASS, MODE_RESET, MODE_TERMALL = 1, 2, 4
MODE_VSC, MODE_PTERM, MODE_SEGSYM = 8, 16, 32


class _ImageCmptParm(C.Structure):
    _fields_ = [("dx", C.c_uint32), ("dy", C.c_uint32), ("w", C.c_uint32),
                ("h", C.c_uint32), ("x0", C.c_uint32), ("y0", C.c_uint32),
                ("prec", C.c_uint32), ("bpp", C.c_uint32), ("sgnd", C.c_uint32)]


class _ImageComp(C.Structure):
    _fields_ = [("dx", C.c_uint32), ("dy", C.c_uint32), ("w", C.c_uint32),
                ("h", C.c_uint32), ("x0", C.c_uint32), ("y0", C.c_uint32),
                ("prec", C.c_uint32), ("bpp", C.c_uint32), ("sgnd", C.c_uint32),
                ("resno_decoded", C.c_uint32), ("factor", C.c_uint32),
                ("data", C.POINTER(C.c_int32)), ("alpha", C.c_uint16)]


class _Image(C.Structure):
    _fields_ = [("x0", C.c_uint32), ("y0", C.c_uint32), ("x1", C.c_uint32),
                ("y1", C.c_uint32), ("numcomps", C.c_uint32),
                ("color_space", C.c_int), ("comps", C.POINTER(_ImageComp)),
                ("icc_profile_buf", C.c_void_p), ("icc_profile_len", C.c_uint32)]


_MSG_CB = C.CFUNCTYPE(None, C.c_char_p, C.c_void_p)


def _fn(name, restype, *argtypes):
    f = getattr(_lib, name)
    f.restype = restype
    f.argtypes = list(argtypes)
    return f


_set_default_enc = _fn("opj_set_default_encoder_parameters", None, C.c_void_p)
_set_default_dec = _fn("opj_set_default_decoder_parameters", None, C.c_void_p)
_create_compress = _fn("opj_create_compress", C.c_void_p, C.c_int)
_create_decompress = _fn("opj_create_decompress", C.c_void_p, C.c_int)
_setup_encoder = _fn("opj_setup_encoder", C.c_int, C.c_void_p, C.c_void_p, C.POINTER(_Image))
_setup_decoder = _fn("opj_setup_decoder", C.c_int, C.c_void_p, C.c_void_p)
_image_create = _fn("opj_image_create", C.POINTER(_Image), C.c_uint32,
                    C.POINTER(_ImageCmptParm), C.c_int)
_image_destroy = _fn("opj_image_destroy", None, C.POINTER(_Image))
_stream_file = _fn("opj_stream_create_default_file_stream", C.c_void_p, C.c_char_p, C.c_int)
_stream_destroy = _fn("opj_stream_destroy", None, C.c_void_p)
_start_compress = _fn("opj_start_compress", C.c_int, C.c_void_p, C.POINTER(_Image), C.c_void_p)
_encode = _fn("opj_encode", C.c_int, C.c_void_p, C.c_void_p)
_end_compress = _fn("opj_end_compress", C.c_int, C.c_void_p, C.c_void_p)
_read_header = _fn("opj_read_header", C.c_int, C.c_void_p, C.c_void_p,
                   C.POINTER(C.POINTER(_Image)))
_decode = _fn("opj_decode", C.c_int, C.c_void_p, C.c_void_p, C.POINTER(_Image))
_end_decompress = _fn("opj_end_decompress", C.c_int, C.c_void_p, C.c_void_p)
_destroy_codec = _fn("opj_destroy_codec", None, C.c_void_p)
_set_error_handler = _fn("opj_set_error_handler", C.c_int, C.c_void_p, _MSG_CB, C.c_void_p)
_set_warning_handler = _fn("opj_set_warning_handler", C.c_int, C.c_void_p, _MSG_CB, C.c_void_p)
_set_info_handler = _fn("opj_set_info_handler", C.c_int, C.c_void_p, _MSG_CB, C.c_void_p)
_encoder_extra = _fn("opj_encoder_set_extra_options", C.c_int, C.c_void_p,
                     C.POINTER(C.c_char_p))


def _check_layout():
    buf = C.create_string_buffer(_CPARAMS_SIZE)
    _set_default_enc(buf)
    raw = bytearray(buf.raw)
    expect = {"numresolution": 6, "cblockw_init": 64, "cblockh_init": 64,
              "roi_compno": -1, "subsampling_dx": 1, "subsampling_dy": 1,
              "decod_format": -1, "cod_format": -1}
    for name, v in expect.items():
        got = int.from_bytes(raw[_OFF[name]:_OFF[name] + 4], "little", signed=True)
        if got != v:
            raise RuntimeError(f"opj_cparameters_t layout mismatch at {name}: {got} != {v}")


_check_layout()

_errors: list[str] = []
_err_cb = _MSG_CB(lambda msg, _ud: _errors.append(msg.decode(errors="replace").strip()))
_quiet_cb = _MSG_CB(lambda msg, _ud: None)


@dataclass
class Component:
    """One input component: `data` is a row-major list of ints, `w`x`h`
    samples, sub-sampled by (dx, dy) on the reference grid."""
    w: int
    h: int
    data: list[int]
    prec: int = 8
    sgnd: bool = False
    dx: int = 1
    dy: int = 1


@dataclass
class EncodeOptions:
    codec: str = "j2k"            # "j2k" (raw codestream) or "jp2"
    color_space: str = "unspecified"
    numresolution: int = 6
    cblk: tuple[int, int] = (64, 64)
    irreversible: bool = False
    mct: bool = False
    prog: str = "LRCP"
    layers: list[float] = field(default_factory=lambda: [0.0])  # 0 = lossless
    precincts: list[tuple[int, int]] = field(default_factory=list)
    tile: tuple[int, int] | None = None
    tile_origin: tuple[int, int] = (0, 0)
    image_origin: tuple[int, int] = (0, 0)
    mode: int = 0                 # code-block style switches (MODE_*)
    sop: bool = False
    eph: bool = False
    roi: tuple[int, int] | None = None   # (component, shift)
    pocs: list[tuple[int, int, int, int, int, str]] = field(default_factory=list)
    # each POC: (resno0, compno0, layno1, resno1, compno1, progression)
    tile_parts: str | None = None  # "R", "L" or "C": split tiles into tile-parts
    plt: bool = False


def encode(comps: list[Component], opts: EncodeOptions) -> bytes:
    n = len(comps)
    parms = (_ImageCmptParm * n)()
    ox, oy = opts.image_origin
    for i, c in enumerate(comps):
        p = parms[i]
        p.dx, p.dy, p.w, p.h = c.dx, c.dy, c.w, c.h
        p.x0, p.y0 = -(-ox // c.dx), -(-oy // c.dy)
        p.prec, p.bpp, p.sgnd = c.prec, c.prec, int(c.sgnd)
    image = _image_create(n, parms, CLRSPC[opts.color_space])
    if not image:
        raise RuntimeError("opj_image_create failed")
    try:
        img = image.contents
        img.x0, img.y0 = ox, oy
        # Reference-grid extent from component 0; every component's size
        # must be ceil(x1/dx) - ceil(x0/dx) (Annex B.2).
        img.x1 = ox + comps[0].w * comps[0].dx
        img.y1 = oy + comps[0].h * comps[0].dy
        for c in comps:
            if (c.w != -(-img.x1 // c.dx) - -(-ox // c.dx)
                    or c.h != -(-img.y1 // c.dy) - -(-oy // c.dy)):
                raise ValueError("component size does not match the reference grid")
        for i, c in enumerate(comps):
            if len(c.data) != c.w * c.h:
                raise ValueError("component data size mismatch")
            dst = img.comps[i].data
            for k, v in enumerate(c.data):
                dst[k] = v

        buf = C.create_string_buffer(_CPARAMS_SIZE)
        _set_default_enc(buf)
        mv = memoryview(buf).cast("B")

        def put(name, v, off=0):
            C.c_int32.from_buffer(buf, _OFF[name] + off).value = v

        def put_f(name, v, off=0):
            C.c_float.from_buffer(buf, _OFF[name] + off).value = v

        put("tcp_numlayers", len(opts.layers))
        for i, rate in enumerate(opts.layers):
            put_f("tcp_rates", float(rate), 4 * i)
        put("cp_disto_alloc", 1)
        put("numresolution", opts.numresolution)
        put("cblockw_init", opts.cblk[0])
        put("cblockh_init", opts.cblk[1])
        put("irreversible", int(opts.irreversible))
        put("prog_order", PROG[opts.prog])
        put("mode", opts.mode)
        csty = 0
        if opts.precincts:
            csty |= 0x01
            put("res_spec", len(opts.precincts))
            for i, (pw, ph) in enumerate(opts.precincts):
                put("prcw_init", pw, 4 * i)
                put("prch_init", ph, 4 * i)
        if opts.sop:
            csty |= 0x02
        if opts.eph:
            csty |= 0x04
        put("csty", csty)
        if opts.tile:
            put("tile_size_on", 1)
            put("cp_tx0", opts.tile_origin[0])
            put("cp_ty0", opts.tile_origin[1])
            put("cp_tdx", opts.tile[0])
            put("cp_tdy", opts.tile[1])
        put("image_offset_x0", ox)
        put("image_offset_y0", oy)
        if opts.roi:
            put("roi_compno", opts.roi[0])
            put("roi_shift", opts.roi[1])
        for i, (r0, c0, l1, r1, c1, prg) in enumerate(opts.pocs):
            base = _OFF["POC"] + i * _SIZEOF_POC
            for name, v in (("resno0", r0), ("compno0", c0), ("layno1", l1),
                            ("resno1", r1), ("compno1", c1), ("prg1", PROG[prg]),
                            ("tile", 1)):
                C.c_int32.from_buffer(buf, base + _POC[name]).value = v
        put("numpocs", len(opts.pocs))
        mv[_OFF["tcp_mct"]] = 1 if opts.mct else 0
        if opts.tile_parts:
            mv[_OFF["tp_on"]] = 1
            mv[_OFF["tp_flag"]] = ord(opts.tile_parts)

        codec = _create_compress(CODEC_JP2 if opts.codec == "jp2" else CODEC_J2K)
        _errors.clear()
        _set_error_handler(codec, _err_cb, None)
        _set_warning_handler(codec, _quiet_cb, None)
        _set_info_handler(codec, _quiet_cb, None)
        try:
            if not _setup_encoder(codec, buf, image):
                raise RuntimeError("opj_setup_encoder failed: " + "; ".join(_errors))
            if opts.plt:
                arr = (C.c_char_p * 2)(b"PLT=YES", None)
                if not _encoder_extra(codec, arr):
                    raise RuntimeError("PLT option rejected")
            fd, path = tempfile.mkstemp(suffix="." + opts.codec)
            os.close(fd)
            try:
                stream = _stream_file(path.encode(), 0)
                try:
                    ok = (_start_compress(codec, image, stream) and _encode(codec, stream)
                          and _end_compress(codec, stream))
                finally:
                    _stream_destroy(stream)
                if not ok:
                    raise RuntimeError("encode failed: " + "; ".join(_errors))
                with open(path, "rb") as f:
                    return f.read()
            finally:
                os.unlink(path)
        finally:
            _destroy_codec(codec)
    finally:
        _image_destroy(image)


@dataclass
class DecodedComponent:
    w: int
    h: int
    dx: int
    dy: int
    x0: int
    y0: int
    prec: int
    sgnd: bool
    alpha: int
    data: list[int]


@dataclass
class Decoded:
    x0: int
    y0: int
    x1: int
    y1: int
    color_space: int
    comps: list[DecodedComponent]


def decode(data: bytes) -> Decoded:
    """Decode a raw codestream or JP2 file with OpenJPEG (palette and channel
    definitions are applied by the library for JP2)."""
    codec_id = CODEC_J2K if data[:2] == b"\xff\x4f" else CODEC_JP2
    fd, path = tempfile.mkstemp(suffix=".j2k" if codec_id == CODEC_J2K else ".jp2")
    os.close(fd)
    try:
        with open(path, "wb") as f:
            f.write(data)
        codec = _create_decompress(codec_id)
        _errors.clear()
        _set_error_handler(codec, _err_cb, None)
        _set_warning_handler(codec, _quiet_cb, None)
        _set_info_handler(codec, _quiet_cb, None)
        dparams = C.create_string_buffer(16 * 1024)
        _set_default_dec(dparams)
        stream = _stream_file(path.encode(), 1)
        image = C.POINTER(_Image)()
        try:
            if not _setup_decoder(codec, dparams):
                raise RuntimeError("opj_setup_decoder failed")
            if not _read_header(stream, codec, C.byref(image)):
                raise RuntimeError("opj_read_header failed: " + "; ".join(_errors))
            if not (_decode(codec, stream, image) and _end_decompress(codec, stream)):
                raise RuntimeError("opj_decode failed: " + "; ".join(_errors))
            img = image.contents
            comps = []
            for i in range(img.numcomps):
                c = img.comps[i]
                comps.append(DecodedComponent(
                    c.w, c.h, c.dx, c.dy, c.x0, c.y0, c.prec, bool(c.sgnd), c.alpha,
                    [c.data[k] for k in range(c.w * c.h)]))
            return Decoded(img.x0, img.y0, img.x1, img.y1, img.color_space, comps)
        finally:
            if image:
                _image_destroy(image)
            _stream_destroy(stream)
            _destroy_codec(codec)
    finally:
        os.unlink(path)

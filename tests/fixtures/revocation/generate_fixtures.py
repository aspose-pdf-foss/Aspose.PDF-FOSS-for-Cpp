#!/usr/bin/env python3
"""Generate the offline revocation-checking fixtures (CRL / OCSP).

Test material only: throwaway RSA keys. Run under Linux with python3-cryptography
(WSL Ubuntu 24.04 ships 41.x):
    python3 generate_fixtures.py

PKI (valid 2024-01-01 .. 2124-01-01):
  root.pem                FOSS Rev Root (the trust anchor)
  FOSS Rev Intermediate   issued by the root
  FOSS Rev Good           never revoked
  FOSS Rev Revoked        revoked 2025-06-01 (superseded)
  FOSS Rev Later          revoked 2026-03-01 (superseded) - after signing
  FOSS Rev Compromised    revoked 2026-03-01 (keyCompromise)
  FOSS Rev OCSP           delegated OCSP responder of the intermediate
  FOSS Rev Rogue OCSP     an OCSP responder certified by the root, not by
                          the intermediate

Every PDF is signed at 2025-09-01 12:00:00Z (CMS signingTime). Its CMS
carries the signer and the intermediate unless noted.

Revocation data:
  inter.crl.pem      intermediate's CRL (PEM): Revoked, Later, Compromised;
                     thisUpdate 2026-04-01, nextUpdate 2126-01-01
  root.crl           root's CRL (DER), empty
  inter_stale.crl    intermediate's CRL that expired 2024-02-01 (lists
                     nothing)
  inter_forged.crl   names the intermediate as issuer, signed by another key
  ocsp_good.der      Good: good, signed by FOSS Rev OCSP (included)
  ocsp_revoked.der   Revoked: revoked 2025-06-01, signed by the intermediate
  ocsp_rogue.der     Revoked claimed good, signed by FOSS Rev Rogue OCSP
  ocsp_inter.der     the intermediate: good, signed by the root

PDFs:
  signed_good.pdf / signed_revoked.pdf   no revocation data
  dss_good.pdf        Good; CMS carries only the signer; /DSS holds the
                      intermediate (/Certs) and both CRLs
  dss_revoked.pdf     Revoked; /DSS with both CRLs
  dss_later.pdf       Later; /DSS with both CRLs
  dss_compromised.pdf Compromised; /DSS with both CRLs
  archival_good.pdf   Good; adbe-revocationInfoArchival: ocsp_good + root CRL
  archival_revoked.pdf Revoked; adbe-revocationInfoArchival: ocsp_revoked
"""

from __future__ import annotations

import datetime as dt
import hashlib
import os

from cryptography import x509
from cryptography.hazmat.primitives import hashes, serialization
from cryptography.hazmat.primitives.asymmetric import padding, rsa
from cryptography.x509 import ocsp
from cryptography.x509.oid import ExtendedKeyUsageOID, NameOID

OUT = os.path.dirname(os.path.abspath(__file__))
UTC = dt.timezone.utc
NOT_BEFORE = dt.datetime(2024, 1, 1, tzinfo=UTC)
NOT_AFTER = dt.datetime(2124, 1, 1, tzinfo=UTC)
SIGNING_TIME = dt.datetime(2025, 9, 1, 12, 0, 0, tzinfo=UTC)
CRL_THIS = dt.datetime(2026, 4, 1, tzinfo=UTC)
CRL_NEXT = dt.datetime(2126, 1, 1, tzinfo=UTC)


def key():
    return rsa.generate_private_key(public_exponent=65537, key_size=2048)


def name(cn):
    return x509.Name([x509.NameAttribute(NameOID.COMMON_NAME, cn)])


_serial = [0x1000]


def issue(cn, pub, issuer_cert, issuer_key, ca=False, eku=None):
    _serial[0] += 1
    b = (x509.CertificateBuilder()
         .subject_name(name(cn))
         .issuer_name(issuer_cert.subject if issuer_cert is not None else name(cn))
         .public_key(pub)
         .serial_number(_serial[0])
         .not_valid_before(NOT_BEFORE)
         .not_valid_after(NOT_AFTER)
         .add_extension(x509.BasicConstraints(ca=ca, path_length=None), critical=True))
    if ca:
        b = b.add_extension(x509.KeyUsage(False, False, False, False, False, True, True, False, False), critical=True)
    else:
        b = b.add_extension(x509.KeyUsage(True, True, False, False, False, False, False, False, False), critical=True)
    if eku:
        b = b.add_extension(x509.ExtendedKeyUsage(eku), critical=False)
    return b.sign(issuer_key, hashes.SHA256())


def der(cert):
    return cert.public_bytes(serialization.Encoding.DER)


# --- minimal DER writer ---

def tlv(tag, content):
    n = len(content)
    if n < 0x80:
        length = bytes([n])
    else:
        b = n.to_bytes((n.bit_length() + 7) // 8, "big")
        length = bytes([0x80 | len(b)]) + b
    return bytes([tag]) + length + content


def seq(*items):
    return tlv(0x30, b"".join(items))


def set_of(*items):
    return tlv(0x31, b"".join(sorted(items)))


def oid(dotted):
    parts = [int(p) for p in dotted.split(".")]
    body = bytes([40 * parts[0] + parts[1]])
    for p in parts[2:]:
        chunk = [p & 0x7F]
        p >>= 7
        while p:
            chunk.append(0x80 | (p & 0x7F))
            p >>= 7
        body += bytes(reversed(chunk))
    return tlv(0x06, body)


def integer(v):
    b = v.to_bytes(max(1, (v.bit_length() + 8) // 8), "big")
    return tlv(0x02, b)


def octets(b):
    return tlv(0x04, b)


def explicit(n, content):
    return tlv(0xA0 | n, content)


def utctime(t):
    return tlv(0x17, t.strftime("%y%m%d%H%M%SZ").encode())


SHA256 = seq(oid("2.16.840.1.101.3.4.2.1"), b"\x05\x00")
SHA256_RSA = seq(oid("1.2.840.113549.1.1.11"), b"\x05\x00")


def cms_sign(content, signer_cert, signer_key, certs, archival=None):
    """Detached CMS SignedData over `content`, signingTime fixed."""
    digest = hashlib.sha256(content).digest()
    attrs = [
        seq(oid("1.2.840.113549.1.9.3"), set_of(oid("1.2.840.113549.1.7.1"))),
        seq(oid("1.2.840.113549.1.9.5"), set_of(utctime(SIGNING_TIME))),
        seq(oid("1.2.840.113549.1.9.4"), set_of(octets(digest))),
    ]
    if archival is not None:
        crls, ocsps = archival
        parts = b""
        if crls:
            parts += explicit(0, seq(*crls))
        if ocsps:
            parts += explicit(1, seq(*ocsps))
        attrs.append(seq(oid("1.2.840.113583.1.1.8"), set_of(seq(parts))))
    signed = set_of(*attrs)
    signature = signer_key.sign(signed, padding.PKCS1v15(), hashes.SHA256())
    issuer_serial = seq(signer_cert.issuer.public_bytes(), integer(signer_cert.serial_number))
    signer_info = seq(integer(1), issuer_serial, SHA256, tlv(0xA0, _content_of(signed)), SHA256_RSA,
                      octets(signature))
    signed_data = seq(integer(1), set_of(SHA256), seq(oid("1.2.840.113549.1.7.1")),
                      tlv(0xA0, b"".join(der(c) for c in certs)), set_of(signer_info))
    return seq(oid("1.2.840.113549.1.7.2"), explicit(0, signed_data))


def _content_of(encoded):
    """The value bytes of a DER TLV."""
    n = encoded[1]
    if n < 0x80:
        return encoded[2:]
    k = n & 0x7F
    return encoded[2 + k:]


# --- PDF ---

CONTENTS_HEX = 24000  # placeholder size in hex digits


def signed_pdf(signer_cert, signer_key, certs, archival=None):
    objs = {
        1: b"<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [5 0 R] /SigFlags 3 >> >>",
        2: b"<< /Type /Pages /Kids [3 0 R] /Count 1 >>",
        3: b"<< /Type /Page /Parent 2 0 R /MediaBox [0 0 200 100] /Contents 4 0 R /Annots [5 0 R] "
           b"/Resources << /Font << /F 7 0 R >> >> >>",
        4: None,
        5: b"<< /FT /Sig /T (Signature1) /V 6 0 R /Type /Annot /Subtype /Widget /Rect [0 0 0 0] /P 3 0 R /F 132 >>",
        6: None,
        7: b"<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica >>",
    }
    text = b"BT /F 12 Tf 20 50 Td (Revocation test) Tj ET"
    objs[4] = b"<< /Length %d >>\nstream\n" % len(text) + text + b"\nendstream"
    br_placeholder = b"[0 0000000000 0000000000 0000000000]"
    objs[6] = (b"<< /Type /Sig /Filter /Adobe.PPKLite /SubFilter /adbe.pkcs7.detached /M (D:20250901120000Z) "
               b"/ByteRange " + br_placeholder + b" /Contents <" + b"0" * CONTENTS_HEX + b"> >>")
    out = bytearray(b"%PDF-1.7\n%\xe2\xe3\xcf\xd3\n")
    offsets = {}
    for n in sorted(objs):
        offsets[n] = len(out)
        out += b"%d 0 obj\n" % n + objs[n] + b"\nendobj\n"
    xref = len(out)
    out += b"xref\n0 8\n0000000000 65535 f \n"
    for n in range(1, 8):
        out += b"%010d 00000 n \n" % offsets[n]
    out += b"trailer\n<< /Size 8 /Root 1 0 R >>\nstartxref\n%d\n%%%%EOF\n" % xref
    c0 = out.index(b"/Contents <") + len(b"/Contents ")
    c1 = c0 + CONTENTS_HEX + 2
    br = b"[0 %010d %010d %010d]" % (c0, c1, len(out) - c1)
    at = out.index(br_placeholder)
    out[at:at + len(br_placeholder)] = br
    content = bytes(out[:c0]) + bytes(out[c1:])
    cms = cms_sign(content, signer_cert, signer_key, certs, archival)
    hexed = cms.hex().encode()
    assert len(hexed) <= CONTENTS_HEX
    out[c0 + 1:c0 + 1 + len(hexed)] = hexed
    return bytes(out)


def add_dss(pdf, crls=(), ocsps=(), certs=()):
    """Append an incremental update: catalog /DSS with the given streams."""
    out = bytearray(pdf)
    prev = int(pdf[pdf.rindex(b"startxref") + 10:].split()[0])
    objs = {}
    n = 8
    refs = {"CRLs": [], "OCSPs": [], "Certs": []}
    for key_, items in (("CRLs", crls), ("OCSPs", ocsps), ("Certs", certs)):
        for item in items:
            objs[n] = b"<< /Length %d >>\nstream\n" % len(item) + item + b"\nendstream"
            refs[key_].append(n)
            n += 1
    dss = b"<< " + b" ".join(
        b"/%s [%s]" % (k.encode(), b" ".join(b"%d 0 R" % r for r in v)) for k, v in refs.items() if v) + b" >>"
    objs[n] = dss
    dss_id = n
    objs[1] = (b"<< /Type /Catalog /Pages 2 0 R /AcroForm << /Fields [5 0 R] /SigFlags 3 >> "
               b"/DSS %d 0 R >>" % dss_id)
    offsets = {}
    for k in sorted(objs):
        offsets[k] = len(out)
        out += b"%d 0 obj\n" % k + objs[k] + b"\nendobj\n"
    xref = len(out)
    out += b"xref\n0 1\n0000000000 65535 f \n1 1\n%010d 00000 n \n" % offsets[1]
    out += b"8 %d\n" % (dss_id - 7)
    for k in range(8, dss_id + 1):
        out += b"%010d 00000 n \n" % offsets[k]
    out += b"trailer\n<< /Size %d /Root 1 0 R /Prev %d >>\nstartxref\n%d\n%%%%EOF\n" % (dss_id + 1, prev, xref)
    return bytes(out)


def crl(issuer_cert, signing_key, revoked, this_update=CRL_THIS, next_update=CRL_NEXT):
    b = (x509.CertificateRevocationListBuilder().issuer_name(issuer_cert.subject)
         .last_update(this_update).next_update(next_update))
    for cert, when, reason in revoked:
        rb = (x509.RevokedCertificateBuilder().serial_number(cert.serial_number).revocation_date(when)
              .add_extension(x509.CRLReason(reason), critical=False))
        b = b.add_revoked_certificate(rb.build())
    return b.sign(signing_key, hashes.SHA256())


def ocsp_response(cert, issuer, status, responder_cert, responder_key, revoked_at=None, include=True):
    b = ocsp.OCSPResponseBuilder().add_response(
        cert=cert, issuer=issuer, algorithm=hashes.SHA1(), cert_status=status,
        this_update=dt.datetime(2026, 4, 1, tzinfo=UTC), next_update=None,
        revocation_time=revoked_at,
        revocation_reason=x509.ReasonFlags.superseded if revoked_at else None)
    b = b.responder_id(ocsp.OCSPResponderEncoding.HASH, responder_cert)
    if include and responder_cert is not issuer:
        b = b.certificates([responder_cert])
    return b.sign(responder_key, hashes.SHA256()).public_bytes(serialization.Encoding.DER)


def write(name_, data):
    with open(os.path.join(OUT, name_), "wb") as fh:
        fh.write(data)


def main():
    root_key = key()
    root = issue("FOSS Rev Root", root_key.public_key(), None, root_key, ca=True)
    inter_key = key()
    inter = issue("FOSS Rev Intermediate", inter_key.public_key(), root, root_key, ca=True)
    keys, certs = {}, {}
    for cn in ("Good", "Revoked", "Later", "Compromised"):
        keys[cn] = key()
        certs[cn] = issue("FOSS Rev " + cn, keys[cn].public_key(), inter, inter_key)
    resp_key = key()
    responder = issue("FOSS Rev OCSP", resp_key.public_key(), inter, inter_key, eku=[ExtendedKeyUsageOID.OCSP_SIGNING])
    rogue_key = key()
    rogue = issue("FOSS Rev Rogue OCSP", rogue_key.public_key(), root, root_key,
                  eku=[ExtendedKeyUsageOID.OCSP_SIGNING])

    write("root.pem", root.public_bytes(serialization.Encoding.PEM))

    june, march = dt.datetime(2025, 6, 1, tzinfo=UTC), dt.datetime(2026, 3, 1, tzinfo=UTC)
    inter_crl = crl(inter, inter_key, [(certs["Revoked"], june, x509.ReasonFlags.superseded),
                                       (certs["Later"], march, x509.ReasonFlags.superseded),
                                       (certs["Compromised"], march, x509.ReasonFlags.key_compromise)])
    root_crl = crl(root, root_key, [])
    stale = crl(inter, inter_key, [], dt.datetime(2024, 1, 1, tzinfo=UTC), dt.datetime(2024, 2, 1, tzinfo=UTC))
    forged = crl(inter, key(), [])
    write("inter.crl.pem", inter_crl.public_bytes(serialization.Encoding.PEM))
    inter_crl_der = inter_crl.public_bytes(serialization.Encoding.DER)
    root_crl_der = root_crl.public_bytes(serialization.Encoding.DER)
    write("root.crl", root_crl_der)
    write("inter_stale.crl", stale.public_bytes(serialization.Encoding.DER))
    write("inter_forged.crl", forged.public_bytes(serialization.Encoding.DER))

    ocsp_good = ocsp_response(certs["Good"], inter, ocsp.OCSPCertStatus.GOOD, responder, resp_key)
    ocsp_revoked = ocsp_response(certs["Revoked"], inter, ocsp.OCSPCertStatus.REVOKED, inter, inter_key,
                                 revoked_at=june)
    ocsp_rogue = ocsp_response(certs["Revoked"], inter, ocsp.OCSPCertStatus.GOOD, rogue, rogue_key)
    ocsp_inter = ocsp_response(inter, root, ocsp.OCSPCertStatus.GOOD, root, root_key)
    write("ocsp_good.der", ocsp_good)
    write("ocsp_revoked.der", ocsp_revoked)
    write("ocsp_rogue.der", ocsp_rogue)
    write("ocsp_inter.der", ocsp_inter)

    def pdf(cn, cms_certs=None, archival=None):
        return signed_pdf(certs[cn], keys[cn], cms_certs or [certs[cn], inter], archival)

    write("signed_good.pdf", pdf("Good"))
    write("signed_revoked.pdf", pdf("Revoked"))
    crls = (inter_crl_der, root_crl_der)
    write("dss_good.pdf", add_dss(pdf("Good", cms_certs=[certs["Good"]]), crls=crls, certs=(der(inter),)))
    write("dss_revoked.pdf", add_dss(pdf("Revoked"), crls=crls))
    write("dss_later.pdf", add_dss(pdf("Later"), crls=crls))
    write("dss_compromised.pdf", add_dss(pdf("Compromised"), crls=crls))
    write("archival_good.pdf", pdf("Good", archival=([root_crl_der], [ocsp_good])))
    write("archival_revoked.pdf", pdf("Revoked", archival=([], [ocsp_revoked])))


if __name__ == "__main__":
    main()

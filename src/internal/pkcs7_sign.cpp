#include "pkcs7_sign.hpp"

#include <random>
#include <stdexcept>
#include <string>

#include "bigint.hpp"
#include "digest.hpp"
#include "pkcs7_keymat.hpp"
#include "pkcs12.hpp"
#include "crypto.hpp"
#include "ec.hpp"

namespace foundation::pkcs7 {

namespace {

using Bytes = std::vector<std::byte>;

void Append(Bytes& dst, const Bytes& src) {
    dst.insert(dst.end(), src.begin(), src.end());
}

Bytes FromHex(const char* hex) {
    Bytes out;
    for (const char* p = hex; p[0] && p[1]; p += 2) {
        auto nib = [](char c) -> int {
            if (c >= '0' && c <= '9') return c - '0';
            if (c >= 'a' && c <= 'f') return c - 'a' + 10;
            if (c >= 'A' && c <= 'F') return c - 'A' + 10;
            throw std::runtime_error("foundation::pkcs7: bad hex digit");
        };
        out.push_back(static_cast<std::byte>((nib(p[0]) << 4) | nib(p[1])));
    }
    return out;
}

// ---- DER primitives --------------------------------------------------------

Bytes DerLen(std::size_t n) {
    Bytes out;
    if (n < 0x80) {
        out.push_back(static_cast<std::byte>(n));
        return out;
    }
    Bytes tmp;
    while (n > 0) {
        tmp.push_back(static_cast<std::byte>(n & 0xFF));
        n >>= 8;
    }
    out.push_back(static_cast<std::byte>(0x80 | tmp.size()));
    for (auto it = tmp.rbegin(); it != tmp.rend(); ++it) out.push_back(*it);
    return out;
}

// Tag-length-value with an explicit single-byte tag.
Bytes Tlv(std::uint8_t tag, const Bytes& content) {
    Bytes out;
    out.push_back(static_cast<std::byte>(tag));
    Append(out, DerLen(content.size()));
    Append(out, content);
    return out;
}

Bytes DerInteger(const Bytes& magnitude) {
    // Strip leading zero bytes, then prepend 0x00 if the top bit is set
    // (the value is unsigned).
    std::size_t i = 0;
    while (i + 1 < magnitude.size() &&
           static_cast<std::uint8_t>(magnitude[i]) == 0) {
        ++i;
    }
    Bytes v(magnitude.begin() + static_cast<std::ptrdiff_t>(i),
            magnitude.end());
    if (v.empty()) v.push_back(std::byte{0});
    if (static_cast<std::uint8_t>(v.front()) & 0x80) {
        v.insert(v.begin(), std::byte{0});
    }
    return Tlv(0x02, v);
}

Bytes DerIntSmall(std::uint8_t v) { return Tlv(0x02, Bytes{std::byte{v}}); }

Bytes DerOid(const Bytes& body) { return Tlv(0x06, body); }
Bytes DerNull() { return Tlv(0x05, {}); }
Bytes DerSeq(const Bytes& c) { return Tlv(0x30, c); }
Bytes DerSet(const Bytes& c) { return Tlv(0x31, c); }
Bytes DerOctet(const Bytes& c) { return Tlv(0x04, c); }

Bytes Concat(std::initializer_list<Bytes> parts) {
    Bytes out;
    for (const auto& p : parts) Append(out, p);
    return out;
}

// OID value bytes (after tag/len).
const Bytes kOidSha256 =
    FromHex("608648016503040201");                    // 2.16.840.1.101.3.4.2.1
const Bytes kOidData = FromHex("2a864886f70d010701");  // 1.2.840.113549.1.7.1
const Bytes kOidSignedData =
    FromHex("2a864886f70d010702");                     // ...1.7.2
const Bytes kOidRsa = FromHex("2a864886f70d010101");   // ...1.1.1
const Bytes kOidCtype = FromHex("2a864886f70d010903");  // ...1.9.3
const Bytes kOidMdigest = FromHex("2a864886f70d010904");  // ...1.9.4
const Bytes kOidSigTime = FromHex("2a864886f70d010905");  // ...1.9.5

Bytes AlgSha256() { return DerSeq(Concat({DerOid(kOidSha256), DerNull()})); }

Bytes AlgDigest(crypto::Hash h) {
    switch (h) {
        case crypto::Hash::Sha384:
            return DerSeq(Concat({DerOid(FromHex("608648016503040202")), DerNull()}));
        case crypto::Hash::Sha512:
            return DerSeq(Concat({DerOid(FromHex("608648016503040203")), DerNull()}));
        default:
            return AlgSha256();
    }
}

// ecdsa-with-SHA256 / 384 / 512 (no parameters, RFC 5758).
Bytes AlgEcdsa(crypto::Hash h) {
    switch (h) {
        case crypto::Hash::Sha384: return DerSeq(DerOid(FromHex("2a8648ce3d040303")));
        case crypto::Hash::Sha512: return DerSeq(DerOid(FromHex("2a8648ce3d040304")));
        default: return DerSeq(DerOid(FromHex("2a8648ce3d040302")));
    }
}
Bytes AlgRsa() { return DerSeq(Concat({DerOid(kOidRsa), DerNull()})); }

// ---- RSA PKCS#1 v1.5 signature over SHA-256(message) -----------------------

Bytes RsaSignSha256(const Bytes& message, const Signer& signer) {
    const Bytes& n_raw = signer.modulus;
    const Bytes& d_raw = signer.private_exponent;
    const auto n = bigint::BigUint::FromBytesBE(
        std::span<const std::byte>(n_raw.data(), n_raw.size()));
    const auto d = bigint::BigUint::FromBytesBE(
        std::span<const std::byte>(d_raw.data(), d_raw.size()));
    const std::size_t k = (n.BitLength() + 7) / 8;  // modulus byte length

    // DigestInfo ::= SEQUENCE { AlgorithmIdentifier(sha256,NULL), OCTET digest }
    const auto digest = digest::Sha256(
        std::span<const std::byte>(message.data(), message.size()));
    const Bytes digest_info =
        DerSeq(Concat({AlgSha256(), DerOctet(digest)}));

    // EMSA-PKCS1-v1.5: 0x00 0x01 [0xFF * ps] 0x00 DigestInfo, total length k.
    if (digest_info.size() + 11 > k) {
        throw std::runtime_error("foundation::pkcs7: modulus too small");
    }
    Bytes em;
    em.push_back(std::byte{0x00});
    em.push_back(std::byte{0x01});
    const std::size_t ps = k - digest_info.size() - 3;
    em.insert(em.end(), ps, std::byte{0xFF});
    em.push_back(std::byte{0x00});
    Append(em, digest_info);

    const auto m = bigint::BigUint::FromBytesBE(
        std::span<const std::byte>(em.data(), em.size()));
    const auto s = m.ModPow(d, n);
    return s.ToBytesBE(k);
}

// MGF1 with SHA-256 (RFC 8017 B.2.1).
Bytes Mgf1Sha256(const Bytes& seed, std::size_t len) {
    Bytes out;
    for (std::uint32_t counter = 0; out.size() < len; ++counter) {
        Bytes block = seed;
        for (int shift = 24; shift >= 0; shift -= 8)
            block.push_back(static_cast<std::byte>((counter >> shift) & 0xFF));
        Append(out, digest::Sha256(std::span<const std::byte>(block.data(), block.size())));
    }
    out.resize(len);
    return out;
}

// RSASSA-PSS signature over SHA-256(message): EMSA-PSS-ENCODE (RFC 8017
// §9.1.1) with a random 32-byte salt, then the private-key operation.
Bytes RsaPssSignSha256(const Bytes& message, const Signer& signer) {
    const auto n = bigint::BigUint::FromBytesBE(
        std::span<const std::byte>(signer.modulus.data(), signer.modulus.size()));
    const auto d = bigint::BigUint::FromBytesBE(
        std::span<const std::byte>(signer.private_exponent.data(), signer.private_exponent.size()));
    const std::size_t mod_bits = n.BitLength();
    const std::size_t k = (mod_bits + 7) / 8;
    const std::size_t em_bits = mod_bits - 1;
    const std::size_t em_len = (em_bits + 7) / 8;
    constexpr std::size_t h_len = 32, s_len = 32;
    if (em_len < h_len + s_len + 2) throw std::runtime_error("foundation::pkcs7: modulus too small for PSS");

    const Bytes m_hash = digest::Sha256(std::span<const std::byte>(message.data(), message.size()));
    Bytes salt(s_len);
    std::random_device rd;
    for (auto& b : salt) b = static_cast<std::byte>(rd() & 0xFF);
    Bytes m_prime(8, std::byte{0});
    Append(m_prime, m_hash);
    Append(m_prime, salt);
    const Bytes h = digest::Sha256(std::span<const std::byte>(m_prime.data(), m_prime.size()));

    Bytes db(em_len - s_len - h_len - 2, std::byte{0});
    db.push_back(std::byte{0x01});
    Append(db, salt);
    const Bytes mask = Mgf1Sha256(h, db.size());
    for (std::size_t i = 0; i < db.size(); ++i) db[i] ^= mask[i];
    db[0] &= static_cast<std::byte>(0xFF >> (8 * em_len - em_bits));

    Bytes em = db;
    Append(em, h);
    em.push_back(std::byte{0xBC});
    const auto m = bigint::BigUint::FromBytesBE(std::span<const std::byte>(em.data(), em.size()));
    return m.ModPow(d, n).ToBytesBE(k);
}

// id-RSASSA-PSS with RSASSA-PSS-params { sha256, mgf1(sha256), salt 32 }.
Bytes AlgRsaPss() {
    const Bytes hash_alg = AlgSha256();
    const Bytes mgf = DerSeq(Concat({DerOid(FromHex("2a864886f70d010108")), hash_alg}));  // id-mgf1
    const Bytes params = DerSeq(Concat({Tlv(0xA0, hash_alg), Tlv(0xA1, mgf), Tlv(0xA2, DerIntSmall(32))}));
    return DerSeq(Concat({DerOid(FromHex("2a864886f70d01010a")), params}));
}

}  // namespace

std::string BundledSignerName() { return "Aspose.PDF FOSS Test Signer"; }

Signer BundledSigner() {
    Signer s;
    s.modulus = FromHex(keymat::kModulusHex);
    s.private_exponent = FromHex(keymat::kPrivExpHex);
    s.certificate = FromHex(keymat::kCertDerHex);
    s.issuer = FromHex(keymat::kIssuerDerHex);
    s.serial = FromHex(keymat::kSerialTlvHex);
    s.name = BundledSignerName();
    return s;
}

Signer SignerFromPkcs12(std::span<const std::byte> pfx, const std::string& password) {
    const auto c = pkcs12::Parse(pfx, password);
    Signer s;
    s.modulus = c.key.modulus;
    s.private_exponent = c.key.private_exponent;
    s.certificate = c.signer.der;
    s.issuer = c.signer.issuer;
    s.serial = c.signer.serial;
    for (const auto& cert : c.chain) s.chain.push_back(cert.der);
    s.name = c.signer.subject_cn;
    s.ec_curve_oid = c.key.ec_curve_oid;
    s.ec_private = c.key.ec_private;
    return s;
}

Bytes SignDetached(std::span<const std::byte> content,
                   const std::string& signing_time_utc) {
    return SignDetached(content, signing_time_utc, BundledSigner());
}

Bytes SignDetached(std::span<const std::byte> content,
                   const std::string& signing_time_utc,
                   const Signer& signer) {
    const Bytes content_vec(content.begin(), content.end());
    const ec::Curve* curve = nullptr;
    if (!signer.ec_curve_oid.empty()) {
        curve = ec::CurveByOid(signer.ec_curve_oid);
        if (curve == nullptr)
            throw std::runtime_error("foundation::pkcs7: unsupported EC curve");
    }
    const crypto::Hash hash = curve ? curve->hash : crypto::Hash::Sha256;
    const auto content_digest = crypto::HashOf(hash, content);

    // Authenticated (signed) attributes, in ascending DER order
    // (contentType < messageDigest < signingTime by OID value).
    const Bytes attr_ctype =
        DerSeq(Concat({DerOid(kOidCtype), DerSet(DerOid(kOidData))}));
    const Bytes attr_mdigest = DerSeq(
        Concat({DerOid(kOidMdigest), DerSet(DerOctet(content_digest))}));
    Bytes utc;
    for (char c : signing_time_utc) utc.push_back(static_cast<std::byte>(c));
    const Bytes attr_sigtime =
        DerSeq(Concat({DerOid(kOidSigTime), DerSet(Tlv(0x17, utc))}));

    const Bytes attrs_concat =
        Concat({attr_ctype, attr_mdigest, attr_sigtime});

    // Sign the DER of the attributes as an explicit SET OF (tag 0x31).
    const Bytes signed_attrs_der = DerSet(attrs_concat);
    const Bytes signature =
        curve ? ec::SignDigest(*curve, signer.ec_private,
                               crypto::HashOf(hash, signed_attrs_der), hash)
              : signer.rsa_pss ? RsaPssSignSha256(signed_attrs_der, signer)
                               : RsaSignSha256(signed_attrs_der, signer);

    // SignerInfo.
    const Bytes sid = DerSeq(Concat({signer.issuer, signer.serial}));
    const Bytes signer_info = DerSeq(Concat({
        DerIntSmall(1),                     // version
        sid,                                // issuerAndSerialNumber
        AlgDigest(hash),                    // digestAlgorithm
        Tlv(0xA0, attrs_concat),            // signedAttrs [0] IMPLICIT
        curve ? AlgEcdsa(hash) : signer.rsa_pss ? AlgRsaPss() : AlgRsa(),  // signatureAlgorithm
        DerOctet(signature),                // signature
    }));

    // EncapContentInfo (detached: eContentType only, no eContent).
    const Bytes encap = DerSeq(DerOid(kOidData));

    // SignedData.
    const Bytes signed_data = DerSeq(Concat({
        DerIntSmall(1),                     // version
        DerSet(AlgDigest(hash)),            // digestAlgorithms
        encap,                              // encapContentInfo
        Tlv(0xA0, [&] {                     // certificates [0] IMPLICIT
            Bytes certs = signer.certificate;
            for (const auto& c : signer.chain) Append(certs, c);
            return certs;
        }()),
        DerSet(signer_info),                // signerInfos
    }));

    // ContentInfo.
    return DerSeq(Concat({DerOid(kOidSignedData), Tlv(0xA0, signed_data)}));
}

}  // namespace foundation::pkcs7

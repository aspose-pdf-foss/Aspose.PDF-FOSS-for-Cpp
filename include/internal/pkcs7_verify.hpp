#pragma once

// =============================================================================
// foundation::pkcs7 (verify) — check a detached CMS / PKCS#7 SignedData
// (RFC 5652) over its content: the signer's certificate is found by its
// issuer and serial number (or tried in turn), the content digest
// (SHA-1/256/384/512) must equal the signed messageDigest attribute, and the
// RSA PKCS#1 v1.5, RSASSA-PSS (MGF1) or ECDSA (P-256/384/521) signature over the signed
// attributes must verify with the certificate's public key. Certificate
// trust and revocation are NOT
// checked. Also accepts adbe.pkcs7.sha1 (the SHA-1 of the content as
// encapsulated content).
// =============================================================================

#include <cstddef>
#include <span>
#include <string>
#include <vector>

#include "der.hpp"

namespace foundation::pkcs7 {

struct Verification {
    bool valid = false;
    std::string error;          // why not valid ("" when valid)
    der::Certificate signer;    // the signer's certificate (when found)
};

// `cms` may carry trailing zero padding (a PDF /Contents placeholder).
Verification VerifyDetached(std::span<const std::byte> cms,
                            std::span<const std::byte> content);

// The certificates a CMS SignedData carries, and its signingTime attribute
// ("YYYYMMDDHHMMSS", "" when absent).
struct CmsInfo {
    std::vector<der::Certificate> certificates;
    std::string signing_time;
    // Revocation data the CMS carries (DER): the SignedData crls field and
    // the adbe-revocationInfoArchival signed attribute
    // (1.2.840.113583.1.1.8: CRLs and OCSPResponses).
    std::vector<std::vector<std::byte>> crls;
    std::vector<std::vector<std::byte>> ocsp_responses;
};
CmsInfo ReadCms(std::span<const std::byte> cms);

// Whether `cert`'s signature verifies with `issuer`'s public key (RSA
// PKCS#1 v1.5, RSASSA-PSS or ECDSA).
bool VerifyCertificateSignature(const der::Certificate& cert, const der::Certificate& issuer);

// Whether `signature` over `message` verifies with `key`'s public key under
// the DER AlgorithmIdentifier `alg_der` (RSA PKCS#1 v1.5, RSASSA-PSS,
// ECDSA) — for CRLs and OCSP responses.
bool VerifySignedData(const der::Certificate& key, std::span<const std::byte> alg_der,
                      std::span<const std::byte> message, std::span<const std::byte> signature);

// Certificate path validation (RFC 5280 §6, without policies or name
// constraints): from `leaf` up through `pool` to one of `trusted`, each
// link's signature verified, each certificate valid at `time`
// ("YYYYMMDDHHMMSS"), and every issuer a CA (basicConstraints, or a
// trusted certificate). Revocation is checked separately
// (foundation::revocation).
struct ChainCheck {
    bool valid = false;
    std::string error;
    std::vector<std::string> path;  // subject common names, leaf first
    std::vector<der::Certificate> certs;  // the path itself, leaf first
};
ChainCheck VerifyChain(const der::Certificate& leaf, const std::vector<der::Certificate>& pool,
                       const std::vector<der::Certificate>& trusted, const std::string& time);

}  // namespace foundation::pkcs7

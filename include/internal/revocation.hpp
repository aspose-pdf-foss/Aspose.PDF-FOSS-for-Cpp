#pragma once

// =============================================================================
// foundation::revocation — offline certificate revocation checking from
// CRLs (RFC 5280 §5) and OCSP responses (RFC 6960) the caller already has:
// embedded in the signature (adbe-revocationInfoArchival), in the
// document's /DSS, or given by the application. Nothing is fetched.
//
// A certificate's status is judged at a point in time (the signing time):
// a source counts when it is signed by the certificate's issuer (a CRL)
// or by the issuer or a delegated OCSP responder the issuer certified
// (id-kp-OCSPSigning), and when it was current then (no nextUpdate, or
// nextUpdate at or after that time). An entry revoked after that time
// leaves the certificate good, unless the reason is keyCompromise or
// cACompromise; removeFromCRL is not a revocation. Indirect and delta
// CRLs are not supported.
// =============================================================================

#include <cstddef>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "der.hpp"

namespace foundation::revocation {

struct CrlEntry {
    std::vector<std::byte> serial;  // userCertificate INTEGER TLV, DER
    std::string date;               // "YYYYMMDDHHMMSS"
    int reason = -1;                // CRLReason, -1 when absent
};

struct Crl {
    std::vector<std::byte> issuer;  // Name, DER
    std::string this_update, next_update;
    std::vector<CrlEntry> entries;
    std::vector<std::byte> tbs, signature_alg, signature;
};

// nullopt when `der` is not a CertificateList.
std::optional<Crl> ParseCrl(std::span<const std::byte> der);

enum class Status { Good, Revoked, Unknown };

struct OcspSingle {
    std::string hash_oid;
    std::vector<std::byte> issuer_name_hash, issuer_key_hash;
    std::vector<std::byte> serial;  // INTEGER TLV, DER
    Status status = Status::Unknown;
    std::string revocation_time;
    int reason = -1;
    std::string this_update, next_update;
};

struct Ocsp {
    std::string produced_at;
    std::vector<OcspSingle> responses;
    std::vector<der::Certificate> certs;  // carried by the response
    std::vector<std::byte> tbs, signature_alg, signature;
};

// An OCSPResponse (status successful, id-pkix-ocsp-basic) or a bare
// BasicOCSPResponse; nullopt otherwise.
std::optional<Ocsp> ParseOcsp(std::span<const std::byte> der);

struct Sources {
    std::vector<Crl> crls;
    std::vector<Ocsp> ocsps;
    bool Empty() const { return crls.empty() && ocsps.empty(); }
};

struct Result {
    Status status = Status::Unknown;
    std::string source;  // "CRL" or "OCSP" for Good / Revoked
    std::string date;    // revocation date for Revoked
};

// The status of `cert` (issued by `issuer`) at `time` ("YYYYMMDDHHMMSS").
// `pool` holds extra certificates where a delegated OCSP responder may be
// found. A Revoked from any usable source wins over a Good.
Result Check(const der::Certificate& cert, const der::Certificate& issuer, const Sources& sources,
             const std::string& time, bool use_ocsp, bool use_crl, const std::vector<der::Certificate>& pool);

}  // namespace foundation::revocation

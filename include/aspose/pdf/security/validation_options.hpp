#pragma once

// =============================================================================
// Aspose::Pdf::Security::ValidationOptions / ValidationResult — options and
// outcome of a signature validation that goes beyond the cryptographic
// check (Signature::Verify(options, result),
// PdfFileSignature::VerifySignature(name, options, result)).
//
// Mirrors Aspose.Pdf.Security: ValidationMode, ValidationMethod,
// CheckCertificateChain and RequestTimeout. There is no system certificate
// store here, so the trust anchors are given explicitly with
// AddTrustedCertificate (a library extension).
//
// Revocation is checked offline, from CRLs and OCSP responses that are
// already at hand: embedded in the signature (adbe-revocationInfoArchival,
// the CMS crls field), in the document's /DSS (/CRLs, /OCSPs; /Certs also
// join the chain building), or given with AddCrl / AddOcspResponse (library
// extensions). Nothing is fetched over the network, so RequestTimeout has
// no effect. Every certificate of the chain below the trust anchor is
// checked at the signing time.
// =============================================================================

#include <string>
#include <utility>
#include <vector>

namespace Aspose::Pdf::Security {

enum class ValidationMode : int {
    None = 0,       // the cryptographic check only
    // Also the certificate chain when CheckCertificateChain; revocation
    // data that is available is used (a revoked certificate fails), and a
    // certificate without any is accepted.
    OnlyCheck = 1,
    // Like OnlyCheck, but every certificate below the trust anchor needs a
    // usable CRL or OCSP answer; without one the result is Undefined.
    Strict = 2,
};

// Which revocation sources count: Ocsp or Crl alone, or both (Auto, All;
// a revocation from either source wins).
enum class ValidationMethod : int {
    Auto = 0,
    Ocsp = 1,
    Crl = 2,
    All = 3,
};

enum class ValidationStatus : int {
    Valid = 0,
    Invalid = 1,
    Undefined = 2,
};

class ValidationOptions {
public:
    ValidationOptions() = default;

    ValidationMode Mode() const noexcept { return mode_; }
    void Mode(ValidationMode value) noexcept { mode_ = value; }

    ValidationMethod Method() const noexcept { return method_; }
    void Method(ValidationMethod value) noexcept { method_ = value; }

    // Build and check the signer's certificate chain to a trusted
    // certificate (default true).
    bool CheckCertificateChain() const noexcept { return check_chain_; }
    void CheckCertificateChain(bool value) noexcept { check_chain_ = value; }

    int RequestTimeout() const noexcept { return request_timeout_; }
    void RequestTimeout(int value) noexcept { request_timeout_ = value; }

    // A trust anchor: a certificate file, PEM (one or more certificates) or
    // DER.
    void AddTrustedCertificate(const std::string& file) { trusted_.push_back(file); }
    const std::vector<std::string>& TrustedCertificates() const noexcept { return trusted_; }

    // Revocation data from files: a CRL (DER, or PEM "X509 CRL"), an OCSP
    // response (DER OCSPResponse or BasicOCSPResponse, or PEM).
    void AddCrl(const std::string& file) { crls_.push_back(file); }
    const std::vector<std::string>& Crls() const noexcept { return crls_; }
    void AddOcspResponse(const std::string& file) { ocsps_.push_back(file); }
    const std::vector<std::string>& OcspResponses() const noexcept { return ocsps_; }

private:
    ValidationMode mode_ = ValidationMode::OnlyCheck;
    ValidationMethod method_ = ValidationMethod::Auto;
    bool check_chain_ = true;
    int request_timeout_ = 0;
    std::vector<std::string> trusted_;
    std::vector<std::string> crls_;
    std::vector<std::string> ocsps_;
};

class ValidationResult {
public:
    ValidationResult() = default;

    ValidationStatus Status() const noexcept { return status_; }
    void Status(ValidationStatus value) noexcept { status_ = value; }

    // Why the status is not Valid; the checked chain when it is.
    const std::string& Message() const noexcept { return message_; }
    void Message(std::string value) { message_ = std::move(value); }

private:
    ValidationStatus status_ = ValidationStatus::Undefined;
    std::string message_;
};

}  // namespace Aspose::Pdf::Security

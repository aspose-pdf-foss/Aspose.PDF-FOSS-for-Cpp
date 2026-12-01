// Offline revocation checking (CRL / OCSP) in signature validation:
// revocation data embedded in the CMS (adbe-revocationInfoArchival), in the
// document's /DSS, or given with ValidationOptions::AddCrl /
// AddOcspResponse. tests/fixtures/revocation/generate_fixtures.py builds the
// PKI, CRLs, OCSP responses and PDFs signed at 2025-09-01.

#include <filesystem>
#include <string>

#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_file_signature.hpp>
#include <aspose/pdf/security/validation_options.hpp>

#include <gtest/gtest.h>

using namespace Aspose::Pdf;
using namespace Aspose::Pdf::Security;

namespace {

std::string Fixture(const std::string& name) {
    return (std::filesystem::path(__FILE__).parent_path() / "fixtures" / "revocation" / name).string();
}

ValidationOptions Options(ValidationMode mode = ValidationMode::Strict) {
    ValidationOptions o;
    o.Mode(mode);
    o.AddTrustedCertificate(Fixture("root.pem"));
    return o;
}

ValidationResult Validate(const std::string& pdf, const ValidationOptions& options, bool* ok = nullptr) {
    Document doc{Fixture(pdf)};
    Facades::PdfFileSignature reader{doc};
    ValidationResult result;
    const bool r = reader.VerifySignature("Signature1", options, result);
    if (ok) *ok = r;
    return result;
}

bool Contains(const ValidationResult& r, const std::string& what) {
    return r.Message().find(what) != std::string::npos;
}

}  // namespace

TEST(SignatureRevocation, NoDataStrictIsUndefinedOnlyCheckIsValid) {
    const auto strict = Validate("signed_good.pdf", Options());
    EXPECT_EQ(strict.Status(), ValidationStatus::Undefined) << strict.Message();
    EXPECT_TRUE(Contains(strict, "no revocation information for \"FOSS Rev Good\", \"FOSS Rev Intermediate\""))
        << strict.Message();
    const auto only = Validate("signed_good.pdf", Options(ValidationMode::OnlyCheck));
    EXPECT_EQ(only.Status(), ValidationStatus::Valid) << only.Message();
    EXPECT_EQ(only.Message(), "certificate chain FOSS Rev Good -> FOSS Rev Intermediate -> FOSS Rev Root");
}

TEST(SignatureRevocation, DssCrlsAndCerts) {
    bool ok = false;
    const auto good = Validate("dss_good.pdf", Options(), &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(good.Status(), ValidationStatus::Valid) << good.Message();
    // The CMS holds only the signer: the intermediate comes from /DSS /Certs.
    EXPECT_EQ(good.Message(),
              "certificate chain FOSS Rev Good -> FOSS Rev Intermediate -> FOSS Rev Root; revocation: "
              "FOSS Rev Good good (CRL), FOSS Rev Intermediate good (CRL)");

    const auto revoked = Validate("dss_revoked.pdf", Options(), &ok);
    EXPECT_FALSE(ok);
    EXPECT_EQ(revoked.Status(), ValidationStatus::Invalid);
    EXPECT_EQ(revoked.Message(), "certificate \"FOSS Rev Revoked\" was revoked on 2025-06-01 (CRL)");
    // OnlyCheck also fails on a revocation it can see.
    EXPECT_EQ(Validate("dss_revoked.pdf", Options(ValidationMode::OnlyCheck)).Status(), ValidationStatus::Invalid);
}

TEST(SignatureRevocation, RevokedAfterSigningUnlessCompromised) {
    const auto later = Validate("dss_later.pdf", Options());
    EXPECT_EQ(later.Status(), ValidationStatus::Valid) << later.Message();
    const auto compromised = Validate("dss_compromised.pdf", Options());
    EXPECT_EQ(compromised.Status(), ValidationStatus::Invalid) << compromised.Message();
    EXPECT_TRUE(Contains(compromised, "\"FOSS Rev Compromised\" was revoked on 2026-03-01"));
}

TEST(SignatureRevocation, ArchivedInTheCms) {
    const auto good = Validate("archival_good.pdf", Options());
    EXPECT_EQ(good.Status(), ValidationStatus::Valid) << good.Message();
    EXPECT_TRUE(Contains(good, "FOSS Rev Good good (OCSP), FOSS Rev Intermediate good (CRL)")) << good.Message();
    const auto revoked = Validate("archival_revoked.pdf", Options());
    EXPECT_EQ(revoked.Status(), ValidationStatus::Invalid);
    EXPECT_EQ(revoked.Message(), "certificate \"FOSS Rev Revoked\" was revoked on 2025-06-01 (OCSP)");
}

TEST(SignatureRevocation, CallerSuppliedFilesAndMethod) {
    auto crls = Options();
    crls.AddCrl(Fixture("inter.crl.pem"));  // PEM
    crls.AddCrl(Fixture("root.crl"));       // DER
    EXPECT_EQ(Validate("signed_good.pdf", crls).Status(), ValidationStatus::Valid);
    EXPECT_EQ(Validate("signed_revoked.pdf", crls).Status(), ValidationStatus::Invalid);
    crls.Method(ValidationMethod::Ocsp);  // CRLs no longer count
    EXPECT_EQ(Validate("signed_good.pdf", crls).Status(), ValidationStatus::Undefined);

    auto ocsps = Options();
    ocsps.Method(ValidationMethod::Ocsp);
    ocsps.AddOcspResponse(Fixture("ocsp_good.der"));   // delegated responder
    ocsps.AddOcspResponse(Fixture("ocsp_inter.der"));  // signed by the root
    const auto r = Validate("signed_good.pdf", ocsps);
    EXPECT_EQ(r.Status(), ValidationStatus::Valid) << r.Message();
    EXPECT_TRUE(Contains(r, "FOSS Rev Good good (OCSP), FOSS Rev Intermediate good (OCSP)")) << r.Message();
    ocsps.AddOcspResponse(Fixture("ocsp_revoked.der"));
    EXPECT_EQ(Validate("signed_revoked.pdf", ocsps).Status(), ValidationStatus::Invalid);
}

TEST(SignatureRevocation, PartialDataStrictVersusOnlyCheck) {
    auto partial = Options();
    partial.AddCrl(Fixture("inter.crl.pem"));
    const auto s = Validate("signed_good.pdf", partial);
    EXPECT_EQ(s.Status(), ValidationStatus::Undefined);
    EXPECT_TRUE(Contains(s, "no revocation information for \"FOSS Rev Intermediate\"")) << s.Message();
    partial.Mode(ValidationMode::OnlyCheck);
    const auto o = Validate("signed_good.pdf", partial);
    EXPECT_EQ(o.Status(), ValidationStatus::Valid);
    EXPECT_TRUE(Contains(o, "FOSS Rev Good good (CRL); not checked: \"FOSS Rev Intermediate\"")) << o.Message();
}

TEST(SignatureRevocation, UnusableSourcesAreIgnored) {
    // Expired before the signing time, signed by a stranger, or answered by
    // a responder the issuer never certified: none of them count.
    for (const char* bad : {"inter_stale.crl", "inter_forged.crl"}) {
        auto o = Options();
        o.AddCrl(Fixture(bad));
        o.AddCrl(Fixture("root.crl"));
        const auto r = Validate("signed_good.pdf", o);
        EXPECT_EQ(r.Status(), ValidationStatus::Undefined) << bad << ": " << r.Message();
    }
    auto rogue = Options();
    rogue.AddOcspResponse(Fixture("ocsp_rogue.der"));
    rogue.AddCrl(Fixture("root.crl"));
    const auto r = Validate("signed_revoked.pdf", rogue);
    EXPECT_EQ(r.Status(), ValidationStatus::Undefined) << r.Message();
}

TEST(SignatureRevocation, MissingFileThrows) {
    auto o = Options();
    o.AddCrl(Fixture("no_such.crl"));
    EXPECT_THROW(Validate("signed_good.pdf", o), std::runtime_error);
}

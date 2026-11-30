// Signature validation with ValidationOptions: the signer's certificate
// chain to trusted certificates (tests/fixtures/pkcs12/generate_chain.sh,
// generate.sh), validity at the signing time, CA constraints, and the
// validation modes.

#include <filesystem>
#include <fstream>
#include <string>

#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_file_signature.hpp>
#include <aspose/pdf/forms/form.hpp>
#include <aspose/pdf/forms/pkcs7.hpp>
#include <aspose/pdf/forms/signature_field.hpp>
#include <aspose/pdf/security/validation_options.hpp>

#include "flatten_test_support.hpp"

#include <gtest/gtest.h>

using namespace Aspose::Pdf;
using namespace Aspose::Pdf::Security;

namespace {

std::string Fixture(const std::string& name) {
    return (std::filesystem::path(__FILE__).parent_path() / "fixtures" / "pkcs12" / name).string();
}

std::string SignWith(const std::string& pfx, const std::string& tag) {
    const std::string out = flatten_test::TmpPath(tag);
    Document doc{flatten_test::HelloWorldPdf()};
    Facades::PdfFileSignature sig{doc, out};
    Forms::PKCS7 cert{Fixture(pfx), "test"};
    sig.Sign("Signature1", "Approved", "signer@example.com", "Prague", cert);
    sig.Save();
    return out;
}

ValidationResult Validate(const std::string& file, const ValidationOptions& options, bool* ok = nullptr) {
    Document doc{file};
    Facades::PdfFileSignature reader{doc};
    ValidationResult result;
    const bool r = reader.VerifySignature("Signature1", options, result);
    if (ok) *ok = r;
    return result;
}

ValidationOptions Trusting(const std::string& pem) {
    ValidationOptions o;
    o.AddTrustedCertificate(Fixture(pem));
    return o;
}

}  // namespace

TEST(SignatureChainValidation, ChainThroughIntermediateIsValid) {
    const auto file = SignWith("chain_leaf.p12", "chain_ok");
    bool ok = false;
    const auto r = Validate(file, Trusting("chain_root.pem"), &ok);
    EXPECT_TRUE(ok);
    EXPECT_EQ(r.Status(), ValidationStatus::Valid) << r.Message();
    EXPECT_EQ(r.Message(), "certificate chain FOSS Chain Signer -> FOSS Chain Intermediate -> FOSS Chain Root");

    // Signature::Verify(options, result) on the loaded field does the same.
    Document doc{file};
    for (auto* f : doc.Form().Fields())
        if (auto* sf = dynamic_cast<Forms::SignatureField*>(f)) {
            ASSERT_NE(sf->Signature(), nullptr);
            ValidationResult res;
            EXPECT_TRUE(sf->Signature()->Verify(Trusting("chain_root.pem"), res)) << res.Message();
        }
    std::filesystem::remove(file);
}

TEST(SignatureChainValidation, TwoLevelChain) {
    const auto file = SignWith("signer_aes.p12", "chain_two");
    EXPECT_EQ(Validate(file, Trusting("ca.pem")).Status(), ValidationStatus::Valid);
    std::filesystem::remove(file);
}

TEST(SignatureChainValidation, UntrustedOrMissingAnchors) {
    const auto file = SignWith("chain_leaf.p12", "chain_untrusted");
    const auto other = Validate(file, Trusting("ca.pem"));
    EXPECT_EQ(other.Status(), ValidationStatus::Invalid);
    EXPECT_NE(other.Message().find("FOSS Chain Intermediate"), std::string::npos) << other.Message();
    const auto none = Validate(file, ValidationOptions{});
    EXPECT_EQ(none.Status(), ValidationStatus::Invalid);
    EXPECT_NE(none.Message().find("no trusted certificates"), std::string::npos);
    std::filesystem::remove(file);
}

TEST(SignatureChainValidation, ExpiredAndNonCaIssuer) {
    const auto expired = SignWith("chain_expired.p12", "chain_expired");
    const auto e = Validate(expired, Trusting("chain_root.pem"));
    EXPECT_EQ(e.Status(), ValidationStatus::Invalid);
    EXPECT_NE(e.Message().find("not valid at the signing time"), std::string::npos) << e.Message();
    std::filesystem::remove(expired);

    const auto noca = SignWith("chain_noca.p12", "chain_noca");
    const auto n = Validate(noca, Trusting("chain_root.pem"));
    EXPECT_EQ(n.Status(), ValidationStatus::Invalid);
    EXPECT_NE(n.Message().find("is not a CA"), std::string::npos) << n.Message();
    std::filesystem::remove(noca);
}

TEST(SignatureChainValidation, Modes) {
    const auto file = SignWith("chain_leaf.p12", "chain_modes");
    ValidationOptions strict = Trusting("chain_root.pem");
    strict.Mode(ValidationMode::Strict);
    bool ok = true;
    const auto s = Validate(file, strict, &ok);
    EXPECT_FALSE(ok);
    EXPECT_EQ(s.Status(), ValidationStatus::Undefined);
    EXPECT_NE(s.Message().find("revocation"), std::string::npos);

    ValidationOptions none;
    none.Mode(ValidationMode::None);
    EXPECT_EQ(Validate(file, none).Status(), ValidationStatus::Valid);
    ValidationOptions no_chain;
    no_chain.CheckCertificateChain(false);
    EXPECT_EQ(Validate(file, no_chain).Status(), ValidationStatus::Valid);

    // A modified document fails before any chain check.
    std::string bytes = flatten_test::ReadFile(file);
    bytes[bytes.find("Hello")] = 'J';
    const std::string bad = flatten_test::TmpPath("chain_modes_bad");
    std::ofstream(bad, std::ios::binary).write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    const auto b = Validate(bad, Trusting("chain_root.pem"));
    EXPECT_EQ(b.Status(), ValidationStatus::Invalid);
    std::filesystem::remove(file);
    std::filesystem::remove(bad);
}

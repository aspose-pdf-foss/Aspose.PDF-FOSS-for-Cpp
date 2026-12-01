#include "revocation.hpp"

#include <stdexcept>

#include "crypto.hpp"
#include "pkcs7_verify.hpp"

namespace foundation::revocation {

namespace {

using Bytes = std::vector<std::byte>;
using der::Children;
using der::Node;
using der::Oid;

Bytes Copy(std::span<const std::byte> s) { return {s.begin(), s.end()}; }

bool IsTime(const Node& n) { return n.tag == 0x17 || n.tag == 0x18; }

int Enumerated(const Node& n) {
    if (n.tag != 0x0A || n.content.empty() || n.content.size() > 2) return -1;
    int v = 0;
    for (std::byte b : n.content) v = (v << 8) | std::to_integer<int>(b);
    return v;
}

// Was it current at `time`?
bool Current(const std::string& next_update, const std::string& time) {
    return next_update.empty() || time.empty() || time <= next_update;
}

// Does a revocation on `date` for `reason` make the certificate revoked
// at `time`? keyCompromise (1) and cACompromise (2) taint everything the
// key signed; removeFromCRL (8) undoes a hold.
bool RevokedAt(const std::string& date, int reason, const std::string& time) {
    if (reason == 8) return false;
    if (reason == 1 || reason == 2) return true;
    return time.empty() || date.empty() || date <= time;
}

bool HashForOid(const std::string& oid, crypto::Hash& h) {
    if (oid == "1.3.14.3.2.26") { h = crypto::Hash::Sha1; return true; }
    if (oid == "2.16.840.1.101.3.4.2.1") { h = crypto::Hash::Sha256; return true; }
    if (oid == "2.16.840.1.101.3.4.2.2") { h = crypto::Hash::Sha384; return true; }
    if (oid == "2.16.840.1.101.3.4.2.3") { h = crypto::Hash::Sha512; return true; }
    return false;
}

std::optional<Ocsp> ParseBasic(const Node& basic) {
    const auto parts = Children(basic);
    if (parts.size() < 3 || parts[0].tag != 0x30) return std::nullopt;
    Ocsp o;
    o.tbs = Copy(parts[0].whole);
    o.signature_alg = Copy(parts[1].whole);
    if (parts[2].tag != 0x03 || parts[2].content.empty()) return std::nullopt;
    o.signature = Copy(parts[2].content.subspan(1));
    if (parts.size() > 3 && parts[3].tag == 0xA0)
        for (const Node& c : Children(der::ReadOne(parts[3].content)))
            if (c.tag == 0x30) {
                try {
                    o.certs.push_back(der::ParseCertificate(c.whole));
                } catch (const std::exception&) {
                }
            }
    const auto rd = Children(parts[0]);
    std::size_t i = 0;
    if (i < rd.size() && rd[i].tag == 0xA0) ++i;  // version
    if (i < rd.size() && (rd[i].tag == 0xA1 || rd[i].tag == 0xA2)) ++i;  // responderID
    if (i < rd.size() && rd[i].tag == 0x18) o.produced_at = der::TimeString(rd[i++]);
    if (i >= rd.size() || rd[i].tag != 0x30) return std::nullopt;
    for (const Node& single : Children(rd[i])) {
        const auto sp = Children(single);
        if (sp.size() < 3 || sp[0].tag != 0x30) continue;
        const auto id = Children(sp[0]);
        if (id.size() != 4) continue;
        OcspSingle s;
        s.hash_oid = Oid(Children(id[0]).at(0));
        s.issuer_name_hash = Copy(id[1].content);
        s.issuer_key_hash = Copy(id[2].content);
        s.serial = Copy(id[3].whole);
        if (sp[1].tag == 0x80) {
            s.status = Status::Good;
        } else if (sp[1].tag == 0xA1) {
            s.status = Status::Revoked;
            const auto ri = Children(sp[1]);
            if (!ri.empty() && IsTime(ri[0])) s.revocation_time = der::TimeString(ri[0]);
            if (ri.size() > 1 && ri[1].tag == 0xA0) s.reason = Enumerated(der::ReadOne(ri[1].content));
        } else {
            s.status = Status::Unknown;
        }
        if (IsTime(sp[2])) s.this_update = der::TimeString(sp[2]);
        for (std::size_t k = 3; k < sp.size(); ++k)
            if (sp[k].tag == 0xA0) {
                const Node t = der::ReadOne(sp[k].content);
                if (IsTime(t)) s.next_update = der::TimeString(t);
            }
        o.responses.push_back(std::move(s));
    }
    return o;
}

// Who may sign an OCSP response about certificates `issuer` issued: the
// issuer itself, or a responder it certified for id-kp-OCSPSigning
// (RFC 6960 §4.2.2.2).
bool OcspSignedFor(const Ocsp& o, const der::Certificate& issuer, const std::vector<der::Certificate>& pool) {
    if (pkcs7::VerifySignedData(issuer, o.signature_alg, o.tbs, o.signature)) return true;
    for (const auto* list : {&o.certs, &pool})
        for (const auto& c : *list) {
            bool ocsp_signing = false;
            for (const auto& p : c.ext_key_usage) ocsp_signing |= p == "1.3.6.1.5.5.7.3.9";
            if (!ocsp_signing || !pkcs7::VerifyCertificateSignature(c, issuer)) continue;
            if (!o.produced_at.empty() && ((!c.not_before.empty() && o.produced_at < c.not_before) ||
                                           (!c.not_after.empty() && c.not_after < o.produced_at)))
                continue;
            if (pkcs7::VerifySignedData(c, o.signature_alg, o.tbs, o.signature)) return true;
        }
    return false;
}

}  // namespace

std::optional<Crl> ParseCrl(std::span<const std::byte> bytes) {
    try {
        const Node list = der::ReadOne(bytes);
        const auto top = Children(list);
        if (list.tag != 0x30 || top.size() != 3 || top[0].tag != 0x30 || top[2].tag != 0x03 ||
            top[2].content.empty())
            return std::nullopt;
        Crl crl;
        crl.tbs = Copy(top[0].whole);
        crl.signature_alg = Copy(top[1].whole);
        crl.signature = Copy(top[2].content.subspan(1));
        const auto tbs = Children(top[0]);
        std::size_t i = 0;
        if (i < tbs.size() && tbs[i].tag == 0x02) ++i;  // version
        if (i + 3 > tbs.size()) return std::nullopt;
        ++i;  // signature AlgorithmIdentifier
        crl.issuer = Copy(tbs[i++].whole);
        if (!IsTime(tbs[i])) return std::nullopt;
        crl.this_update = der::TimeString(tbs[i++]);
        if (i < tbs.size() && IsTime(tbs[i])) crl.next_update = der::TimeString(tbs[i++]);
        if (i < tbs.size() && tbs[i].tag == 0x30) {
            for (const Node& entry : Children(tbs[i])) {
                const auto e = Children(entry);
                if (e.size() < 2 || e[0].tag != 0x02 || !IsTime(e[1])) continue;
                CrlEntry ce;
                ce.serial = Copy(e[0].whole);
                ce.date = der::TimeString(e[1]);
                if (e.size() > 2 && e[2].tag == 0x30)
                    for (const Node& ext : Children(e[2])) {
                        const auto x = Children(ext);
                        if (x.size() >= 2 && Oid(x[0]) == "2.5.29.21")
                            ce.reason = Enumerated(der::ReadOne(x.back().content));
                    }
                crl.entries.push_back(std::move(ce));
            }
        }
        return crl;
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

std::optional<Ocsp> ParseOcsp(std::span<const std::byte> bytes) {
    try {
        const Node top = der::ReadOne(bytes);
        const auto parts = Children(top);
        if (top.tag != 0x30 || parts.empty()) return std::nullopt;
        if (parts[0].tag == 0x0A) {  // OCSPResponse
            if (Enumerated(parts[0]) != 0 || parts.size() < 2 || parts[1].tag != 0xA0) return std::nullopt;
            const auto rb = Children(der::ReadOne(parts[1].content));
            if (rb.size() != 2 || Oid(rb[0]) != "1.3.6.1.5.5.7.48.1.1" || rb[1].tag != 0x04) return std::nullopt;
            return ParseBasic(der::ReadOne(rb[1].content));
        }
        return ParseBasic(top);
    } catch (const std::exception&) {
        return std::nullopt;
    }
}

Result Check(const der::Certificate& cert, const der::Certificate& issuer, const Sources& sources,
             const std::string& time, bool use_ocsp, bool use_crl, const std::vector<der::Certificate>& pool) {
    Result good, revoked;
    auto note = [&](bool is_revoked, const char* source, const std::string& date) {
        Result& r = is_revoked ? revoked : good;
        if (r.status != Status::Unknown) return;
        r.status = is_revoked ? Status::Revoked : Status::Good;
        r.source = source;
        r.date = date;
    };
    if (use_ocsp) {
        for (const auto& o : sources.ocsps) {
            bool verified = false, checked = false;
            for (const auto& s : o.responses) {
                crypto::Hash h;
                if (s.serial != cert.serial || !HashForOid(s.hash_oid, h)) continue;
                if (crypto::HashOf(h, issuer.subject) != s.issuer_name_hash ||
                    crypto::HashOf(h, issuer.public_key_bits) != s.issuer_key_hash)
                    continue;
                if (!Current(s.next_update, time) || s.status == Status::Unknown) continue;
                if (!checked) {
                    verified = OcspSignedFor(o, issuer, pool);
                    checked = true;
                }
                if (!verified) break;
                if (s.status == Status::Revoked && RevokedAt(s.revocation_time, s.reason, time))
                    note(true, "OCSP", s.revocation_time);
                else
                    note(false, "OCSP", {});
            }
        }
    }
    if (use_crl) {
        for (const auto& crl : sources.crls) {
            if (crl.issuer != cert.issuer || !Current(crl.next_update, time)) continue;
            if (!pkcs7::VerifySignedData(issuer, crl.signature_alg, crl.tbs, crl.signature)) continue;
            bool listed = false;
            for (const auto& e : crl.entries)
                if (e.serial == cert.serial && RevokedAt(e.date, e.reason, time)) {
                    note(true, "CRL", e.date);
                    listed = true;
                }
            if (!listed) note(false, "CRL", {});
        }
    }
    if (revoked.status == Status::Revoked) return revoked;
    return good;
}

}  // namespace foundation::revocation

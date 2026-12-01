#include <aspose/pdf/document.hpp>
#include <aspose/pdf/security/validation_options.hpp>
#include <aspose/pdf/annotations/annotation.hpp>
#include <aspose/pdf/annotations/annotation_collection.hpp>
#include <aspose/pdf/annotations/annotation_type.hpp>
#include <aspose/pdf/annotations/caret_annotation.hpp>
#include <aspose/pdf/annotations/circle_annotation.hpp>
#include <aspose/pdf/annotations/explicit_destination.hpp>
#include <aspose/pdf/annotations/explicit_destination_type.hpp>
#include <aspose/pdf/annotations/fit_b_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_bh_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_bv_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_h_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_r_explicit_destination.hpp>
#include <aspose/pdf/annotations/fit_v_explicit_destination.hpp>
#include <aspose/pdf/annotations/go_to_action.hpp>
#include <aspose/pdf/annotations/go_to_uri_action.hpp>
#include <aspose/pdf/annotations/highlight_annotation.hpp>
#include <aspose/pdf/annotations/named_destination.hpp>
#include <aspose/pdf/annotations/xyz_explicit_destination.hpp>
#include <aspose/pdf/annotations/link_annotation.hpp>
#include <aspose/pdf/annotations/redaction_annotation.hpp>
#include <aspose/pdf/annotations/square_annotation.hpp>
#include <aspose/pdf/annotations/squiggly_annotation.hpp>
#include <aspose/pdf/annotations/stamp_annotation.hpp>
#include <aspose/pdf/annotations/strike_out_annotation.hpp>
#include <aspose/pdf/annotations/markup_annotation.hpp>
#include <aspose/pdf/annotations/rich_media_annotation.hpp>
#include <aspose/pdf/annotations/color_bar_annotation.hpp>
#include <aspose/pdf/annotations/corner_printer_mark_annotation.hpp>
#include <aspose/pdf/annotations/registration_mark_annotation.hpp>
#include <aspose/pdf/annotations/text_annotation.hpp>
#include <aspose/pdf/annotations/underline_annotation.hpp>
#include <aspose/pdf/annotations/line_annotation.hpp>
#include <aspose/pdf/file_specification.hpp>
#include <aspose/pdf/annotations/default_appearance.hpp>
#include <aspose/pdf/annotations/file_attachment_annotation.hpp>
#include <aspose/pdf/annotations/polyline_annotation.hpp>
#include <aspose/pdf/annotations/polygon_annotation.hpp>
#include <aspose/pdf/annotations/ink_annotation.hpp>
#include <aspose/pdf/annotations/free_text_annotation.hpp>
#include <aspose/pdf/annotations/watermark_annotation.hpp>
#include <aspose/pdf/document_info.hpp>
#include <aspose/pdf/embedded_file_collection.hpp>
#include <aspose/pdf/named_destination_collection.hpp>
#include <aspose/pdf/border_info.hpp>
#include <aspose/pdf/cell.hpp>
#include <aspose/pdf/cells.hpp>
#include <aspose/pdf/drawing/circle.hpp>
#include <aspose/pdf/drawing/ellipse.hpp>
#include <aspose/pdf/drawing/gradient_axial_shading.hpp>
#include <aspose/pdf/drawing/gradient_radial_shading.hpp>
#include <aspose/pdf/drawing/graph.hpp>
#include <aspose/pdf/drawing/line.hpp>
#include <aspose/pdf/drawing/rectangle.hpp>
#include <aspose/pdf/drawing/shape.hpp>
#include <aspose/pdf/graph_info.hpp>
#include <aspose/pdf/outline_collection.hpp>
#include <aspose/pdf/outline_item_collection.hpp>
#include <aspose/pdf/outlines.hpp>
#include <aspose/pdf/page_label_collection.hpp>
#include <aspose/pdf/paragraphs.hpp>
#include <aspose/pdf/resources.hpp>
#include <aspose/pdf/row.hpp>
#include <aspose/pdf/rows.hpp>
#include <aspose/pdf/table.hpp>
#include <aspose/pdf/artifact.hpp>
#include <aspose/pdf/artifact_collection.hpp>
#include <aspose/pdf/floating_box.hpp>
#include <aspose/pdf/load_options.hpp>
#include <aspose/pdf/svg_load_options.hpp>
#include <aspose/pdf/x_image.hpp>
#include <aspose/pdf/x_image_collection.hpp>
#include <aspose/pdf/forms/button_field.hpp>
#include <aspose/pdf/forms/checkbox_field.hpp>
#include <aspose/pdf/forms/combo_box_field.hpp>
#include <aspose/pdf/forms/field.hpp>
#include <aspose/pdf/forms/file_select_box_field.hpp>
#include <aspose/pdf/forms/form.hpp>
#include <aspose/pdf/forms/list_box_field.hpp>
#include <aspose/pdf/forms/password_box_field.hpp>
#include <aspose/pdf/forms/radio_button_field.hpp>
#include <aspose/pdf/forms/rich_text_box_field.hpp>
#include <aspose/pdf/forms/signature.hpp>
#include <aspose/pdf/forms/signature_field.hpp>
#include <aspose/pdf/forms/text_box_field.hpp>
#include <aspose/pdf/metadata.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/rectangle.hpp>

#include "crypt_filter.hpp"
#include "encrypt_parser.hpp"
#include "encrypt_writer.hpp"
#include "flate.hpp"
#include "objects.hpp"
#include "standard14_metrics.hpp"
#include "flate.hpp"
#include "content_stream.hpp"
#include "digest.hpp"
#include "field_appearance.hpp"
#include "outlines.hpp"
#include "pages_tree.hpp"
#include "pkcs7_sign.hpp"
#include "pkcs7_verify.hpp"
#include "revocation.hpp"
#include "xml.hpp"
#include "png_decoder.hpp"
#include "truetype.hpp"
#include "pdf_writer_incremental.hpp"
#include "trailer.hpp"
#include "xref.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <set>
#include <cctype>
#include <map>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <ctime>
#include <functional>
#include <fstream>
#include <ios>
#include <random>
#include <span>
#include <stdexcept>
#include <sstream>
#include <string>
#include <system_error>
#include <variant>

namespace Aspose::Pdf {

namespace {

// PDF-string encoder shared by the metadata flush path. UTF-8 input;
// emits PDFDocEncoding (ASCII subset) when the value is pure ASCII,
// otherwise UTF-16BE with a BOM prefix per PDF 32000-1:2008 §7.9.2.2.
std::vector<std::byte> EncodePdfString(const std::string& s) {
    bool ascii_only = true;
    for (char c : s) {
        if (static_cast<unsigned char>(c) >= 0x80) {
            ascii_only = false;
            break;
        }
    }
    std::vector<std::byte> out;
    if (ascii_only) {
        out.reserve(s.size());
        for (char c : s) {
            out.push_back(static_cast<std::byte>(c));
        }
        return out;
    }
    out.push_back(static_cast<std::byte>(0xFE));
    out.push_back(static_cast<std::byte>(0xFF));
    for (std::size_t i = 0; i < s.size(); ) {
        unsigned char c0 = static_cast<unsigned char>(s[i]);
        std::uint32_t cp;
        if (c0 < 0x80) {
            cp = c0;
            i += 1;
        } else if ((c0 & 0xE0) == 0xC0 && i + 1 < s.size()) {
            cp = ((c0 & 0x1Fu) << 6) |
                 (static_cast<unsigned char>(s[i + 1]) & 0x3Fu);
            i += 2;
        } else if ((c0 & 0xF0) == 0xE0 && i + 2 < s.size()) {
            cp = ((c0 & 0x0Fu) << 12) |
                 ((static_cast<unsigned char>(s[i + 1]) & 0x3Fu) << 6) |
                 (static_cast<unsigned char>(s[i + 2]) & 0x3Fu);
            i += 3;
        } else if ((c0 & 0xF8) == 0xF0 && i + 3 < s.size()) {
            cp = ((c0 & 0x07u) << 18) |
                 ((static_cast<unsigned char>(s[i + 1]) & 0x3Fu) << 12) |
                 ((static_cast<unsigned char>(s[i + 2]) & 0x3Fu) << 6) |
                 (static_cast<unsigned char>(s[i + 3]) & 0x3Fu);
            i += 4;
        } else {
            cp = 0xFFFD;
            i += 1;
        }
        if (cp <= 0xFFFF) {
            out.push_back(static_cast<std::byte>((cp >> 8) & 0xFF));
            out.push_back(static_cast<std::byte>(cp & 0xFF));
        } else {
            cp -= 0x10000;
            std::uint32_t high = 0xD800 + (cp >> 10);
            std::uint32_t low  = 0xDC00 + (cp & 0x3FF);
            out.push_back(static_cast<std::byte>((high >> 8) & 0xFF));
            out.push_back(static_cast<std::byte>(high & 0xFF));
            out.push_back(static_cast<std::byte>((low >> 8) & 0xFF));
            out.push_back(static_cast<std::byte>(low & 0xFF));
        }
    }
    return out;
}

std::vector<std::byte> ReadAll(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary | std::ios::ate);
    if (!file) {
        throw std::system_error(
            std::error_code(errno, std::generic_category()),
            "Aspose::Pdf::Document: cannot open '" + filename + "' for reading");
    }
    const auto end = file.tellg();
    if (end < 0) {
        throw std::runtime_error(
            "Aspose::Pdf::Document: failed to size '" + filename + "'");
    }
    std::vector<std::byte> buffer(static_cast<std::size_t>(end));
    file.seekg(0, std::ios::beg);
    if (!buffer.empty() &&
        !file.read(reinterpret_cast<char*>(buffer.data()),
                   static_cast<std::streamsize>(buffer.size()))) {
        throw std::system_error(
            std::error_code(errno, std::generic_category()),
            "Aspose::Pdf::Document: read failed on '" + filename + "'");
    }
    return buffer;
}

void WriteAll(const std::string& filename,
              std::span<const std::byte> bytes) {
    std::ofstream out(filename, std::ios::binary | std::ios::trunc);
    if (!out) {
        throw std::system_error(
            std::error_code(errno, std::generic_category()),
            "Aspose::Pdf::Document: cannot open '" + filename +
                "' for writing");
    }
    if (!bytes.empty() &&
        !out.write(reinterpret_cast<const char*>(bytes.data()),
                   static_cast<std::streamsize>(bytes.size()))) {
        throw std::system_error(
            std::error_code(errno, std::generic_category()),
            "Aspose::Pdf::Document: write failed on '" + filename + "'");
    }
}

}  // namespace

namespace {

// Minimal empty-PDF byte sequence — a /Pages tree with /Count 0
// and /Kids[]. Same shape TS+csharp peers seed via the matching
// Document() no-arg ctor; not byte-identical across libs (offsets
// recompute) but semantically identical (parses to a 0-page
// document).
std::vector<std::byte> BuildEmptyPdf() {
    auto encode = [](const std::string& s) {
        std::vector<std::byte> out;
        out.reserve(s.size());
        for (char c : s) {
            out.push_back(static_cast<std::byte>(
                static_cast<unsigned char>(c)));
        }
        return out;
    };
    auto pad10 = [](std::size_t n) {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%010zu", n);
        return std::string(buf);
    };
    auto header = encode("%PDF-1.7\n");
    auto obj1 = encode("1 0 obj\n<</Type/Catalog/Pages 2 0 R>>\nendobj\n");
    auto obj2 = encode("2 0 obj\n<</Type/Pages/Count 0/Kids[]>>\nendobj\n");
    std::size_t obj1_off = header.size();
    std::size_t obj2_off = obj1_off + obj1.size();
    std::size_t xref_off = obj2_off + obj2.size();
    std::string xref_str =
        "xref\n0 3\n"
        "0000000000 65535 f \n" +
        pad10(obj1_off) + " 00000 n \n" +
        pad10(obj2_off) + " 00000 n \n"
        "trailer\n<</Size 3/Root 1 0 R>>\nstartxref\n" +
        std::to_string(xref_off) + "\n"
        "%%EOF\n";
    auto xref = encode(xref_str);
    std::vector<std::byte> total;
    total.reserve(header.size() + obj1.size() + obj2.size() + xref.size());
    total.insert(total.end(), header.begin(), header.end());
    total.insert(total.end(), obj1.begin(), obj1.end());
    total.insert(total.end(), obj2.begin(), obj2.end());
    total.insert(total.end(), xref.begin(), xref.end());
    return total;
}

// ---- Minimal SVG → PDF importer (S-1) --------------------------------------
// Sizes a single page to the SVG width/height (or viewBox) and renders the
// basic vector primitives. Text, transforms, curves, gradients and CSS
// styling are deferred (see SvgLoadOptions).

// Value of attribute `name` on an element's tag text, or "".
std::string SvgAttr(const std::string& el, const std::string& name) {
    std::size_t pos = 0;
    while ((pos = el.find(name, pos)) != std::string::npos) {
        const bool boundary =
            pos == 0 ||
            std::isspace(static_cast<unsigned char>(el[pos - 1]));
        std::size_t q = pos + name.size();
        while (q < el.size() &&
               std::isspace(static_cast<unsigned char>(el[q])))
            ++q;
        if (boundary && q < el.size() && el[q] == '=') {
            ++q;
            while (q < el.size() &&
                   std::isspace(static_cast<unsigned char>(el[q])))
                ++q;
            if (q < el.size() && (el[q] == '"' || el[q] == '\'')) {
                const char quote = el[q++];
                const std::size_t end = el.find(quote, q);
                if (end != std::string::npos) return el.substr(q, end - q);
            }
        }
        pos += name.size();
    }
    return {};
}

double SvgNum(const std::string& s, double dflt = 0.0) {
    if (s.empty()) return dflt;
    try {
        return std::stod(s);
    } catch (...) {
        return dflt;
    }
}

// Parse an SVG colour ("#rgb" / "#rrggbb" / a few named / "none") into 0..1
// RGB. Returns false for "none" / unrecognised.
bool SvgColor(std::string c, double& r, double& g, double& b) {
    auto trim = [](std::string& s) {
        while (!s.empty() &&
               std::isspace(static_cast<unsigned char>(s.front())))
            s.erase(s.begin());
        while (!s.empty() &&
               std::isspace(static_cast<unsigned char>(s.back())))
            s.pop_back();
    };
    trim(c);
    for (char& ch : c) ch = static_cast<char>(std::tolower(
                           static_cast<unsigned char>(ch)));
    if (c.empty() || c == "none" || c == "transparent") return false;
    if (c[0] == '#') {
        std::string h = c.substr(1);
        auto hx = [](const std::string& s) {
            return static_cast<double>(std::stoi(s, nullptr, 16));
        };
        try {
            if (h.size() == 3) {
                r = hx(std::string(2, h[0])) / 255.0;
                g = hx(std::string(2, h[1])) / 255.0;
                b = hx(std::string(2, h[2])) / 255.0;
                return true;
            }
            if (h.size() == 6) {
                r = hx(h.substr(0, 2)) / 255.0;
                g = hx(h.substr(2, 2)) / 255.0;
                b = hx(h.substr(4, 2)) / 255.0;
                return true;
            }
        } catch (...) {
            return false;
        }
        return false;
    }
    struct Named {
        const char* name;
        double r, g, b;
    };
    static const Named kNamed[] = {
        {"black", 0, 0, 0},       {"white", 1, 1, 1},
        {"red", 1, 0, 0},         {"green", 0, 0.5, 0},
        {"lime", 0, 1, 0},        {"blue", 0, 0, 1},
        {"yellow", 1, 1, 0},      {"gray", 0.5, 0.5, 0.5},
        {"grey", 0.5, 0.5, 0.5},  {"silver", 0.75, 0.75, 0.75},
        {"orange", 1, 0.65, 0},   {"purple", 0.5, 0, 0.5},
    };
    for (const auto& n : kNamed) {
        if (c == n.name) {
            r = n.r;
            g = n.g;
            b = n.b;
            return true;
        }
    }
    return false;
}

std::vector<std::byte> BuildSvgPdf(const std::string& svg) {
    auto encode = [](const std::string& s) {
        std::vector<std::byte> out;
        out.reserve(s.size());
        for (char c : s)
            out.push_back(static_cast<std::byte>(
                static_cast<unsigned char>(c)));
        return out;
    };

    // Root <svg ...> tag → page size.
    std::string root;
    {
        const std::size_t s = svg.find("<svg");
        if (s != std::string::npos) {
            const std::size_t e = svg.find('>', s);
            root = svg.substr(s, e == std::string::npos ? std::string::npos
                                                        : e - s);
        }
    }
    double page_w = SvgNum(SvgAttr(root, "width"), 0.0);
    double page_h = SvgNum(SvgAttr(root, "height"), 0.0);
    if (page_w <= 0.0 || page_h <= 0.0) {
        std::istringstream vb(SvgAttr(root, "viewBox"));
        double vx, vy, vw, vh;
        if (vb >> vx >> vy >> vw >> vh && vw > 0 && vh > 0) {
            page_w = vw;
            page_h = vh;
        }
    }
    if (page_w <= 0.0) page_w = 612.0;
    if (page_h <= 0.0) page_h = 792.0;

    std::string ops;
    auto paint = [&](const std::string& el, bool strokeShape) {
        double r = 0, g = 0, b = 0;
        const std::string fillA = SvgAttr(el, "fill");
        const std::string strokeA = SvgAttr(el, "stroke");
        const double sw = SvgNum(SvgAttr(el, "stroke-width"), 1.0);
        bool hasFill =
            !strokeShape && SvgColor(fillA.empty() ? "black" : fillA, r, g, b);
        double fr = r, fg = g, fb = b;
        double sr = 0, sg = 0, sb = 0;
        bool hasStroke = SvgColor(strokeA, sr, sg, sb);
        if (strokeShape && !hasStroke) {  // a line must be visible
            hasStroke = true;
            sr = sg = sb = 0;
        }
        char buf[128];
        if (hasFill) {
            std::snprintf(buf, sizeof(buf), "%.4f %.4f %.4f rg ", fr, fg, fb);
            ops += buf;
        }
        if (hasStroke) {
            std::snprintf(buf, sizeof(buf), "%.4f %.4f %.4f RG %.2f w ", sr, sg,
                          sb, sw);
            ops += buf;
        }
        ops += hasFill && hasStroke ? "B\n" : (hasFill ? "f\n" : "S\n");
    };
    auto ellipse = [&](double cx, double cy, double rx, double ry) {
        const double k = 0.5522847498307936;
        char b[256];
        std::snprintf(b, sizeof(b), "%.2f %.2f m ", cx + rx, cy);
        ops += b;
        std::snprintf(b, sizeof(b), "%.2f %.2f %.2f %.2f %.2f %.2f c ",
                      cx + rx, cy + k * ry, cx + k * rx, cy + ry, cx, cy + ry);
        ops += b;
        std::snprintf(b, sizeof(b), "%.2f %.2f %.2f %.2f %.2f %.2f c ",
                      cx - k * rx, cy + ry, cx - rx, cy + k * ry, cx - rx, cy);
        ops += b;
        std::snprintf(b, sizeof(b), "%.2f %.2f %.2f %.2f %.2f %.2f c ",
                      cx - rx, cy - k * ry, cx - k * rx, cy - ry, cx, cy - ry);
        ops += b;
        std::snprintf(b, sizeof(b), "%.2f %.2f %.2f %.2f %.2f %.2f c ",
                      cx + k * rx, cy - ry, cx + rx, cy - k * ry, cx + rx, cy);
        ops += b;
    };

    // Scan every element tag and render the shapes we support.
    std::size_t i = 0;
    while ((i = svg.find('<', i)) != std::string::npos) {
        const std::size_t e = svg.find('>', i);
        if (e == std::string::npos) break;
        const std::string el = svg.substr(i, e - i);
        i = e + 1;
        auto starts = [&](const char* t) {
            return el.rfind(std::string("<") + t, 0) == 0 &&
                   (el.size() == std::strlen(t) + 1 ||
                    !std::isalnum(static_cast<unsigned char>(
                        el[std::strlen(t) + 1])));
        };
        char buf[256];
        if (starts("rect")) {
            const double x = SvgNum(SvgAttr(el, "x"));
            const double y = SvgNum(SvgAttr(el, "y"));
            const double w = SvgNum(SvgAttr(el, "width"));
            const double h = SvgNum(SvgAttr(el, "height"));
            if (w > 0 && h > 0) {
                ops += "q ";
                std::snprintf(buf, sizeof(buf), "%.2f %.2f %.2f %.2f re ", x,
                              page_h - (y + h), w, h);
                ops += buf;
                paint(el, false);
                ops += "Q\n";
            }
        } else if (starts("line")) {
            const double x1 = SvgNum(SvgAttr(el, "x1"));
            const double y1 = SvgNum(SvgAttr(el, "y1"));
            const double x2 = SvgNum(SvgAttr(el, "x2"));
            const double y2 = SvgNum(SvgAttr(el, "y2"));
            ops += "q ";
            std::snprintf(buf, sizeof(buf), "%.2f %.2f m %.2f %.2f l ", x1,
                          page_h - y1, x2, page_h - y2);
            ops += buf;
            paint(el, true);
            ops += "Q\n";
        } else if (starts("circle")) {
            const double cx = SvgNum(SvgAttr(el, "cx"));
            const double cy = SvgNum(SvgAttr(el, "cy"));
            const double rr = SvgNum(SvgAttr(el, "r"));
            if (rr > 0) {
                ops += "q ";
                ellipse(cx, page_h - cy, rr, rr);
                paint(el, false);
                ops += "Q\n";
            }
        } else if (starts("ellipse")) {
            const double cx = SvgNum(SvgAttr(el, "cx"));
            const double cy = SvgNum(SvgAttr(el, "cy"));
            const double rx = SvgNum(SvgAttr(el, "rx"));
            const double ry = SvgNum(SvgAttr(el, "ry"));
            if (rx > 0 && ry > 0) {
                ops += "q ";
                ellipse(cx, page_h - cy, rx, ry);
                paint(el, false);
                ops += "Q\n";
            }
        } else if (starts("polyline") || starts("polygon")) {
            const bool closed = starts("polygon");
            std::istringstream ps(SvgAttr(el, "points"));
            std::string tok;
            bool first = true;
            std::string path;
            while (ps >> tok) {
                const std::size_t comma = tok.find(',');
                if (comma == std::string::npos) continue;
                const double px = SvgNum(tok.substr(0, comma));
                const double py = SvgNum(tok.substr(comma + 1));
                std::snprintf(buf, sizeof(buf), "%.2f %.2f %s ", px,
                              page_h - py, first ? "m" : "l");
                path += buf;
                first = false;
            }
            if (!first) {
                ops += "q ";
                ops += path;
                if (closed) ops += "h ";
                paint(el, !closed);
                ops += "Q\n";
            }
        } else if (starts("path")) {
            const std::string d = SvgAttr(el, "d");
            std::string path;
            double cx = 0, cy = 0;
            std::size_t p = 0;
            bool any = false;
            auto readNum = [&](double& out) -> bool {
                while (p < d.size() &&
                       (std::isspace(static_cast<unsigned char>(d[p])) ||
                        d[p] == ','))
                    ++p;
                const std::size_t st = p;
                while (p < d.size() &&
                       (std::isdigit(static_cast<unsigned char>(d[p])) ||
                        d[p] == '.' || d[p] == '-' || d[p] == '+' ||
                        d[p] == 'e' || d[p] == 'E'))
                    ++p;
                if (p == st) return false;
                out = SvgNum(d.substr(st, p - st));
                return true;
            };
            while (p < d.size()) {
                const char cmd = d[p];
                if (std::isalpha(static_cast<unsigned char>(cmd))) {
                    ++p;
                    double nx, ny;
                    if (cmd == 'M' || cmd == 'L') {
                        if (readNum(nx) && readNum(ny)) {
                            cx = nx;
                            cy = ny;
                            std::snprintf(buf, sizeof(buf), "%.2f %.2f %s ", cx,
                                          page_h - cy, cmd == 'M' ? "m" : "l");
                            path += buf;
                            any = true;
                        }
                    } else if (cmd == 'H') {
                        if (readNum(nx)) {
                            cx = nx;
                            std::snprintf(buf, sizeof(buf), "%.2f %.2f l ", cx,
                                          page_h - cy);
                            path += buf;
                        }
                    } else if (cmd == 'V') {
                        if (readNum(ny)) {
                            cy = ny;
                            std::snprintf(buf, sizeof(buf), "%.2f %.2f l ", cx,
                                          page_h - cy);
                            path += buf;
                        }
                    } else if (cmd == 'Z' || cmd == 'z') {
                        path += "h ";
                    }
                    // Unsupported commands (curves/arcs) are skipped.
                } else {
                    ++p;
                }
            }
            if (any) {
                ops += "q ";
                ops += path;
                paint(el, false);
                ops += "Q\n";
            }
        }
    }

    // Assemble a single-page PDF.
    auto pad10 = [](std::size_t n) {
        char buf[16];
        std::snprintf(buf, sizeof(buf), "%010zu", n);
        return std::string(buf);
    };
    char mb[128];
    std::snprintf(mb, sizeof(mb), "0 0 %.2f %.2f", page_w, page_h);
    const std::string stream_body = ops;
    const std::string obj1s = "1 0 obj\n<</Type/Catalog/Pages 2 0 R>>\nendobj\n";
    const std::string obj2s =
        "2 0 obj\n<</Type/Pages/Count 1/Kids[3 0 R]>>\nendobj\n";
    const std::string obj3s = "3 0 obj\n<</Type/Page/Parent 2 0 R/MediaBox[" +
                              std::string(mb) +
                              "]/Contents 4 0 R/Resources<<>>>>\nendobj\n";
    const std::string obj4s = "4 0 obj\n<</Length " +
                              std::to_string(stream_body.size()) + ">>\nstream\n" +
                              stream_body + "\nendstream\nendobj\n";
    const std::string header = "%PDF-1.7\n";
    const std::size_t o1 = header.size();
    const std::size_t o2 = o1 + obj1s.size();
    const std::size_t o3 = o2 + obj2s.size();
    const std::size_t o4 = o3 + obj3s.size();
    const std::size_t xref_off = o4 + obj4s.size();
    const std::string xref =
        "xref\n0 5\n0000000000 65535 f \n" + pad10(o1) + " 00000 n \n" +
        pad10(o2) + " 00000 n \n" + pad10(o3) + " 00000 n \n" + pad10(o4) +
        " 00000 n \ntrailer\n<</Size 5/Root 1 0 R>>\nstartxref\n" +
        std::to_string(xref_off) + "\n%%EOF\n";
    return encode(header + obj1s + obj2s + obj3s + obj4s + xref);
}

}  // namespace

Document::Document() {
    bytes_ = BuildEmptyPdf();
    auto bytes_view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    info_id_ = foundation::xref::Parse(bytes_view).info_id;
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(bytes_view));
}

Document::Document(const std::string& filename) {
    bytes_ = ReadAll(filename);
    source_filename_ = filename;
    auto bytes_view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    info_id_ = foundation::xref::Parse(bytes_view).info_id;
    // An encrypted file opens with the empty user password when it has
    // none; a file that needs a password is left as before (unread).
    try {
        AuthenticateOnOpen(std::string());
    } catch (const std::exception&) {
    }
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(bytes_view));
}

Document::Document(const std::string& filename,
                   const Aspose::Pdf::LoadOptions& options) {
    // v1: SvgLoadOptions drives an SVG → PDF import; any other LoadOptions
    // loads the file as a PDF.
    if (dynamic_cast<const Aspose::Pdf::SvgLoadOptions*>(&options) != nullptr) {
        std::ifstream f(filename, std::ios::binary);
        const std::string svg((std::istreambuf_iterator<char>(f)),
                              std::istreambuf_iterator<char>());
        bytes_ = BuildSvgPdf(svg);
    } else {
        bytes_ = ReadAll(filename);
    }
    source_filename_ = filename;
    auto bytes_view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    info_id_ = foundation::xref::Parse(bytes_view).info_id;
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(bytes_view));
}

namespace {

// Slice off the trailing PDF section that corresponds to the
// LAST `startxref/%%EOF` pair. The
// foundation::trailer::Parse uses a forward scan inside the last
// 4 KiB; on a PDF with an incremental update (two or more
// `startxref/%%EOF` blocks within 4 KiB of the file's end) it
// returns the FIRST one, which points at the original — pre-
// update — trailer and misses any /Encrypt entry added by the
// update. Slicing past every earlier `%%EOF` ensures only the
// last `startxref` survives in the input the parser sees.
//
// Byte offsets inside indirect objects are NOT affected — those
// continue to be resolved against the full bytes_ buffer when
// foundation::objects::Parse runs.
std::span<const std::byte> LastTrailerSlice(
        std::span<const std::byte> bytes) {
    static constexpr std::string_view kEof = "%%EOF";
    // Walk backwards finding `%%EOF` occurrences. The slice
    // starts JUST AFTER the second-to-last one.
    std::size_t found_count = 0;
    std::size_t second_to_last = 0;
    std::size_t i = bytes.size();
    while (i >= kEof.size()) {
        --i;
        if (i + kEof.size() > bytes.size()) continue;
        if (std::memcmp(bytes.data() + i,
                         kEof.data(), kEof.size()) == 0) {
            ++found_count;
            if (found_count == 2) {
                second_to_last = i + kEof.size();
                break;
            }
        }
        if (i == 0) break;
    }
    if (found_count >= 2) {
        return bytes.subspan(second_to_last);
    }
    return bytes;
}

// Manual scan for /ID[0] in the trailer dictionary. Required for
// V<5 encrypt-parser authentication (Algorithm 2 + Algorithm 5
// both consume /ID[0]). Returns an empty vector if /ID is not
// present (V=5 ignores file_id; an empty span is the canonical
// input there).
//
// Scans backwards for the LAST `trailer` keyword in the source,
// then forward for /ID followed by `[`, then a hex-string `<...>`
// (the standard pikepdf / qpdf emission). Literal-string /ID
// values (rare in the wild) are not handled — they'd return
// empty and V<5 authentication would then fail with a clear
// "file_id required" error from encrypt_parser.
std::vector<std::byte> ExtractFileIdFromTrailer(
        std::span<const std::byte> bytes) {
    static constexpr char kTrailer[] = "trailer";
    static constexpr std::size_t kTrailerLen = 7;
    auto is_ws = [](std::byte b) {
        const auto c = static_cast<unsigned char>(b);
        return c == ' ' || c == '\n' || c == '\r' || c == '\t' || c == '\f';
    };
    auto is_hex = [](std::byte b) {
        const auto c = static_cast<unsigned char>(b);
        return (c >= '0' && c <= '9') ||
               (c >= 'a' && c <= 'f') ||
               (c >= 'A' && c <= 'F');
    };
    auto nyb = [](std::byte b) -> int {
        const auto c = static_cast<unsigned char>(b);
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return 10 + (c - 'a');
        return 10 + (c - 'A');
    };

    // Last trailer keyword.
    std::size_t trailer_off = std::string::npos;
    if (bytes.size() < kTrailerLen) return {};
    for (std::size_t i = bytes.size() - kTrailerLen + 1; i > 0; ) {
        --i;
        if (std::memcmp(bytes.data() + i, kTrailer, kTrailerLen) == 0) {
            // boundary check — char before must be whitespace or
            // start-of-file; char after must be whitespace.
            const bool before_ok =
                (i == 0) || is_ws(bytes[i - 1]);
            const bool after_ok =
                (i + kTrailerLen >= bytes.size())
                || is_ws(bytes[i + kTrailerLen]);
            if (before_ok && after_ok) {
                trailer_off = i + kTrailerLen;
                break;
            }
        }
    }
    if (trailer_off == std::string::npos) {
        // No `trailer` keyword: a cross-reference stream (§7.5.8) whose
        // dictionary, at the `startxref` offset, carries /ID.
        static constexpr char kStart[] = "startxref";
        static constexpr std::size_t kStartLen = 9;
        for (std::size_t i = bytes.size() >= kStartLen ? bytes.size() - kStartLen + 1 : 0; i > 0;) {
            --i;
            if (std::memcmp(bytes.data() + i, kStart, kStartLen) != 0) continue;
            std::size_t p = i + kStartLen;
            while (p < bytes.size() && is_ws(bytes[p])) ++p;
            std::size_t off = 0;
            bool digits = false;
            while (p < bytes.size() && static_cast<unsigned char>(bytes[p]) >= '0' &&
                   static_cast<unsigned char>(bytes[p]) <= '9') {
                off = off * 10 + (static_cast<unsigned char>(bytes[p]) - '0');
                digits = true;
                ++p;
            }
            if (digits && off < bytes.size()) trailer_off = off;
            break;
        }
        if (trailer_off == std::string::npos) return {};
    }

    // Scan for `/ID` inside the trailer dict.
    std::size_t pos = trailer_off;
    while (pos + 3 <= bytes.size()) {
        if (static_cast<unsigned char>(bytes[pos])     == '/' &&
            static_cast<unsigned char>(bytes[pos + 1]) == 'I' &&
            static_cast<unsigned char>(bytes[pos + 2]) == 'D') {
            const std::size_t after = pos + 3;
            const bool boundary =
                (after >= bytes.size())
                || is_ws(bytes[after])
                || static_cast<unsigned char>(bytes[after]) == '['
                || static_cast<unsigned char>(bytes[after]) == '/';
            if (boundary) {
                pos = after;
                break;
            }
        }
        ++pos;
    }
    if (pos >= bytes.size()) return {};

    // Skip to `[`.
    while (pos < bytes.size() &&
           static_cast<unsigned char>(bytes[pos]) != '[') ++pos;
    if (pos >= bytes.size()) return {};
    ++pos;

    // Skip whitespace, expect `<` (hex string).
    while (pos < bytes.size() && is_ws(bytes[pos])) ++pos;
    if (pos >= bytes.size() ||
        static_cast<unsigned char>(bytes[pos]) != '<') {
        return {};
    }
    ++pos;

    // Collect hex digits up to `>`.
    std::vector<std::byte> out;
    out.reserve(16);
    int hi = -1;
    while (pos < bytes.size() &&
           static_cast<unsigned char>(bytes[pos]) != '>') {
        if (is_hex(bytes[pos])) {
            const int v = nyb(bytes[pos]);
            if (hi < 0) {
                hi = v;
            } else {
                out.push_back(static_cast<std::byte>((hi << 4) | v));
                hi = -1;
            }
        }
        ++pos;
    }
    if (hi >= 0) {
        // Trailing odd hex digit per PDF spec — pad with low nibble 0.
        out.push_back(static_cast<std::byte>(hi << 4));
    }
    return out;
}

// Helpers to project objects::Value variants into concrete types.

const foundation::objects::Dict* AsDict(
        const foundation::objects::Value& v) {
    return std::get_if<foundation::objects::Dict>(&v.v);
}

const foundation::objects::String* AsString(
        const foundation::objects::Value& v) {
    return std::get_if<foundation::objects::String>(&v.v);
}

const std::int64_t* AsInt(const foundation::objects::Value& v) {
    return std::get_if<std::int64_t>(&v.v);
}

const bool* AsBool(const foundation::objects::Value& v) {
    return std::get_if<bool>(&v.v);
}

const foundation::objects::Dict* FindEncryptDict(
        const foundation::objects::Dump& dump,
        std::uint32_t encrypt_id) {
    for (const auto& obj : dump.objects) {
        if (obj.id == encrypt_id) {
            return AsDict(obj.value);
        }
    }
    return nullptr;
}

const foundation::objects::Value* FindEntry(
        const foundation::objects::Dict& d,
        const std::string& key) {
    for (const auto& [k, v] : d.entries) {
        if (k == key) return &v;
    }
    return nullptr;
}

// Build an encrypt_parser::EncryptDict carrier from the parsed
// /Encrypt dictionary entries.
foundation::encrypt_parser::EncryptDict BuildEncryptDict(
        const foundation::objects::Dict& d) {
    foundation::encrypt_parser::EncryptDict enc{};
    if (auto* p = FindEntry(d, "V");      p && AsInt(*p)) enc.v = static_cast<int>(*AsInt(*p));
    if (auto* p = FindEntry(d, "R");      p && AsInt(*p)) enc.r = static_cast<int>(*AsInt(*p));
    if (auto* p = FindEntry(d, "Length"); p && AsInt(*p)) {
        enc.length_bits = static_cast<int>(*AsInt(*p));
    } else if (enc.v == 1) {
        enc.length_bits = 40;
    } else if (enc.v == 4) {
        enc.length_bits = 128;
    } else if (enc.v == 5) {
        enc.length_bits = 256;
    }
    if (auto* p = FindEntry(d, "P"); p && AsInt(*p)) {
        enc.p = static_cast<std::int32_t>(*AsInt(*p));
    }
    if (auto* p = FindEntry(d, "O");     p && AsString(*p)) enc.o     = AsString(*p)->bytes;
    if (auto* p = FindEntry(d, "U");     p && AsString(*p)) enc.u     = AsString(*p)->bytes;
    if (auto* p = FindEntry(d, "OE");    p && AsString(*p)) enc.oe    = AsString(*p)->bytes;
    if (auto* p = FindEntry(d, "UE");    p && AsString(*p)) enc.ue    = AsString(*p)->bytes;
    if (auto* p = FindEntry(d, "Perms"); p && AsString(*p)) enc.perms = AsString(*p)->bytes;
    enc.encrypt_metadata = true;
    if (auto* p = FindEntry(d, "EncryptMetadata"); p && AsBool(*p)) {
        enc.encrypt_metadata = *AsBool(*p);
    }
    return enc;
}

std::vector<std::byte> StringToBytes(const std::string& s) {
    std::vector<std::byte> out(s.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        out[i] = static_cast<std::byte>(
            static_cast<unsigned char>(s[i]));
    }
    return out;
}

}  // namespace

void Document::AuthenticateOnOpen(const std::string& password) {
    auto view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_view = LastTrailerSlice(view);
    const auto trailer_info = foundation::trailer::Parse(trailer_view);

    if (trailer_info.encrypt_id != 0) {
        // Resolve /Encrypt dict via objects::Parse and authenticate
        // the supplied password. objects::Parse runs on the FULL
        // buffer because xref offsets resolve into the original
        // (non-sliced) bytes.
        const auto dump = foundation::objects::Parse(view);
        const auto* enc_dict = FindEncryptDict(dump, trailer_info.encrypt_id);
        if (enc_dict == nullptr) {
            throw std::runtime_error(
                "Aspose::Pdf::Document: trailer references /Encrypt "
                "object id " + std::to_string(trailer_info.encrypt_id)
                + " but that object was not found or is not a dictionary");
        }

        auto enc = BuildEncryptDict(*enc_dict);
        const auto file_id = ExtractFileIdFromTrailer(view);
        const auto pwd = StringToBytes(password);

        const auto auth = foundation::encrypt_parser::Authenticate(
            enc,
            std::span<const std::byte>(pwd.data(), pwd.size()),
            std::span<const std::byte>(file_id.data(), file_id.size()));
        if (!auth.authenticated) {
            throw std::runtime_error(
                "Aspose::Pdf::Document: invalid password — neither "
                "the user (/U) nor owner (/O) entry of the "
                "trailer's /Encrypt dictionary matched");
        }
        is_encrypted_ = true;
        file_key_ = auth.file_key;
        opened_as_owner_ = auth.used_owner_path;
        // A user (open) password exists unless the empty one opens it.
        has_user_password_ = true;
        if (pwd.empty() && !auth.used_owner_path) {
            has_user_password_ = false;
        } else {
            try {
                const auto blank = foundation::encrypt_parser::Authenticate(
                    enc, std::span<const std::byte>(),
                    std::span<const std::byte>(file_id.data(), file_id.size()));
                has_user_password_ = !(blank.authenticated && !blank.used_owner_path);
            } catch (const std::exception&) {
            }
        }
    }
}

Document::Document(const std::string& filename,
                   const std::string& password) {
    bytes_ = ReadAll(filename);
    source_filename_ = filename;
    auto view = std::span<const std::byte>(bytes_.data(), bytes_.size());

    // Trailer parsing is performed against the slice past every
    // earlier `%%EOF` so the foundation::trailer::Parse
    // sees only the LAST startxref — see LastTrailerSlice's doc
    // comment for the underlying defect.
    info_id_ = foundation::trailer::Parse(LastTrailerSlice(view)).info_id;
    AuthenticateOnOpen(password);

    try {
        tree_ = std::make_unique<foundation::pages_tree::Tree>(
            foundation::pages_tree::Parse(view));
    } catch (const std::exception&) {
        // Encrypted object streams can only be read decrypted: take the
        // page tree (object ids and geometry) from a decrypted copy.
        if (!is_encrypted_) throw;
        const auto plain = DecryptedBytes();
        tree_ = std::make_unique<foundation::pages_tree::Tree>(foundation::pages_tree::Parse(
            std::span<const std::byte>(plain.data(), plain.size())));
    }
}

namespace {

const foundation::objects::Value* DictGet(const foundation::objects::Dict& d, std::string_view key);
std::vector<std::byte> WriteCompact(const foundation::objects::Dump& dump,
                                    const foundation::trailer::Trailer& tb);

// The crypt method of a standard security handler for strings or streams
// (§7.6.5): RC4 below /V 4, the named crypt filter's /CFM at /V 4, AES-256
// at /V 5. nullopt = /Identity (stored in the clear).
std::optional<foundation::crypt_filter::Method> CryptMethod(
        const foundation::objects::Dict& enc, const foundation::objects::Dump& dump, const char* filter_key) {
    using M = foundation::crypt_filter::Method;
    std::int64_t v = 0;
    if (const auto* vv = DictGet(enc, "V"))
        if (const auto* n = std::get_if<std::int64_t>(&vv->v)) v = *n;
    if (v < 4) return M::V2;
    std::string filter = "Identity";
    if (const auto* fv = DictGet(enc, filter_key))
        if (const auto* n = std::get_if<std::string>(&fv->v)) filter = *n;
    if (filter == "Identity") return std::nullopt;
    auto as_dict = [&](const foundation::objects::Value* val) -> const foundation::objects::Dict* {
        if (val == nullptr) return nullptr;
        if (const auto* d = std::get_if<foundation::objects::Dict>(&val->v)) return d;
        if (const auto* r = std::get_if<foundation::objects::Ref>(&val->v))
            for (const auto& o : dump.objects)
                if (o.id == r->id) return std::get_if<foundation::objects::Dict>(&o.value.v);
        return nullptr;
    };
    std::string cfm;
    if (const auto* cf = as_dict(DictGet(enc, "CF")))
        if (const auto* f = as_dict(DictGet(*cf, filter.c_str())))
            if (const auto* m = DictGet(*f, "CFM"))
                if (const auto* n = std::get_if<std::string>(&m->v)) cfm = *n;
    if (cfm == "None") return std::nullopt;
    if (cfm == "V2") return M::V2;
    if (cfm == "AESV2") return M::AESV2;
    if (cfm == "AESV3") return M::AESV3;
    return v >= 5 ? M::AESV3 : M::AESV2;
}

bool HasName(const foundation::objects::Dict& d, const char* key, const char* name) {
    const auto* v = DictGet(d, key);
    const auto* n = v ? std::get_if<std::string>(&v->v) : nullptr;
    return n != nullptr && *n == name;
}

// Decrypt every string under `v` (not the /Contents of a signature
// dictionary, which is stored in the clear, §7.6.2).
void DecryptStrings(foundation::objects::Value& v, std::uint32_t id, std::uint16_t gen,
                    foundation::crypt_filter::Method method, std::span<const std::byte> key) {
    if (auto* s = std::get_if<foundation::objects::String>(&v.v)) {
        try {
            s->bytes = foundation::crypt_filter::Decrypt(method, key, id, gen, s->bytes);
        } catch (const std::exception&) {
        }
        return;
    }
    if (auto* a = std::get_if<foundation::objects::Array>(&v.v)) {
        for (auto& it : a->items) DecryptStrings(it, id, gen, method, key);
        return;
    }
    foundation::objects::Dict* d = std::get_if<foundation::objects::Dict>(&v.v);
    if (auto* st = std::get_if<foundation::objects::Stream>(&v.v)) d = &st->header;
    if (d == nullptr) return;
    const bool sig = HasName(*d, "Type", "Sig") || HasName(*d, "Type", "DocTimeStamp");
    for (auto& [k, sub] : d->entries) {
        if (sig && k == "Contents") continue;
        DecryptStrings(sub, id, gen, method, key);
    }
}

}  // namespace

std::vector<std::byte> Document::DecryptedBytes() const {
    using foundation::objects::Dict;
    const auto view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer tb = foundation::trailer::Parse(LastTrailerSlice(view));
    if (tb.encrypt_id == 0 || file_key_.empty()) return bytes_;
    const std::span<const std::byte> key(file_key_.data(), file_key_.size());

    // The /Encrypt dictionary, read without decryption.
    const auto raw = foundation::objects::Parse(view, {});
    const Dict* enc = FindEncryptDict(raw, tb.encrypt_id);
    if (enc == nullptr) throw std::runtime_error("Aspose::Pdf::Document::Decrypt: /Encrypt not found");
    const auto str_method = CryptMethod(*enc, raw, "StrF");
    const auto stm_method = CryptMethod(*enc, raw, "StmF");
    bool encrypt_metadata = true;
    if (const auto* em = DictGet(*enc, "EncryptMetadata"))
        if (const auto* b = std::get_if<bool>(&em->v)) encrypt_metadata = *b;

    auto decrypt_body = [&](std::uint32_t id, std::uint16_t gen, std::span<const std::byte> body) {
        if (!stm_method) return std::vector<std::byte>(body.begin(), body.end());
        return foundation::crypt_filter::Decrypt(*stm_method, key, id, gen, body);
    };
    foundation::objects::Dump dump = foundation::objects::Parse(view, decrypt_body);

    // Stream bodies get new storage; spans in the dump point at it.
    std::vector<std::vector<std::byte>> owned;
    owned.reserve(dump.objects.size());
    for (auto& obj : dump.objects) {
        if (obj.id == tb.encrypt_id) continue;
        if (auto* st = std::get_if<foundation::objects::Stream>(&obj.value.v)) {
            const bool xref = HasName(st->header, "Type", "XRef");
            const bool clear_metadata = !encrypt_metadata && HasName(st->header, "Type", "Metadata");
            if (!xref && !clear_metadata && stm_method) {
                try {
                    owned.push_back(foundation::crypt_filter::Decrypt(*stm_method, key, obj.id,
                                                                      obj.generation, st->body));
                    st->body = std::span<const std::byte>(owned.back().data(), owned.back().size());
                } catch (const std::exception&) {
                }
            }
        }
        if (str_method && !obj.in_object_stream)
            DecryptStrings(obj.value, obj.id, obj.generation, *str_method, key);
    }
    tb.encrypt_id = 0;
    auto out = WriteCompact(dump, tb);
    if (out.empty()) throw std::runtime_error("Aspose::Pdf::Document::Decrypt: no reachable objects");
    return out;
}

bool Document::IsEncrypted() const noexcept {
    return is_encrypted_;
}

void Document::Decrypt() {
    if (!is_encrypted_) return;
    bytes_ = DecryptedBytes();
    is_encrypted_ = false;
    file_key_.clear();
    auto view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    info_id_ = foundation::trailer::Parse(LastTrailerSlice(view)).info_id;
    tree_ = std::make_unique<foundation::pages_tree::Tree>(foundation::pages_tree::Parse(view));
}

namespace {

// CryptoAlgorithm + usePdf20 -> (V, R, length_bits, crypt_filter::Method).
struct AlgoVariant {
    int v;
    int r;
    int length_bits;
    foundation::crypt_filter::Method method;
};

AlgoVariant ResolveVariant(CryptoAlgorithm a, bool use_pdf20) {
    switch (a) {
        case CryptoAlgorithm::RC4x40:
            return {1, 2, 40,  foundation::crypt_filter::Method::V2};
        case CryptoAlgorithm::RC4x128:
            return {2, 3, 128, foundation::crypt_filter::Method::V2};
        case CryptoAlgorithm::AESx128:
            return {4, 4, 128, foundation::crypt_filter::Method::AESV2};
        case CryptoAlgorithm::AESx256:
            return use_pdf20
                ? AlgoVariant{5, 6, 256, foundation::crypt_filter::Method::AESV3}
                : AlgoVariant{5, 5, 256, foundation::crypt_filter::Method::AESV3};
    }
    throw std::runtime_error(
        "Aspose::Pdf::Document::Encrypt: unsupported CryptoAlgorithm");
}

// Fill `out` with CSPRNG bytes via std::random_device. Used for
// /ID generation, salt buffers, and AES-CBC per-object IVs.
void FillRandomBytes(std::span<std::byte> out) {
    std::random_device rd;
    for (std::size_t i = 0; i < out.size(); ++i) {
        out[i] = static_cast<std::byte>(
            rd() & 0xFF);
    }
}

// Walk a Value tree, re-encrypting every String in-place AND
// replacing every Stream's body with a freshly-encrypted blob.
// New byte storage is appended to `owned_bufs` so the resulting
// span-typed Stream bodies survive past the call.
void EncryptValueInPlace(
        foundation::objects::Value& v,
        std::uint32_t obj_id,
        std::uint16_t generation,
        foundation::crypt_filter::Method method,
        std::span<const std::byte> file_key,
        std::vector<std::vector<std::byte>>& owned_bufs) {
    if (auto* s = std::get_if<foundation::objects::String>(&v.v)) {
        std::array<std::byte, 16> iv_buf{};
        if (method != foundation::crypt_filter::Method::V2) {
            FillRandomBytes(std::span<std::byte>(iv_buf));
        }
        const auto iv_span = (method == foundation::crypt_filter::Method::V2)
            ? std::span<const std::byte>{}
            : std::span<const std::byte>(iv_buf);
        s->bytes = foundation::crypt_filter::Encrypt(
            method, file_key, obj_id, generation,
            std::span<const std::byte>(s->bytes.data(), s->bytes.size()),
            iv_span);
        return;
    }
    if (auto* st = std::get_if<foundation::objects::Stream>(&v.v)) {
        std::array<std::byte, 16> iv_buf{};
        if (method != foundation::crypt_filter::Method::V2) {
            FillRandomBytes(std::span<std::byte>(iv_buf));
        }
        const auto iv_span = (method == foundation::crypt_filter::Method::V2)
            ? std::span<const std::byte>{}
            : std::span<const std::byte>(iv_buf);
        auto encrypted = foundation::crypt_filter::Encrypt(
            method, file_key, obj_id, generation,
            st->body, iv_span);
        owned_bufs.push_back(std::move(encrypted));
        st->body = std::span<const std::byte>(
            owned_bufs.back().data(),
            owned_bufs.back().size());
        // Walk into the stream's header dict too — its strings
        // (e.g. /Filter names are NAMES, not strings, so safe;
        // /DecodeParms can have nested dicts though, walked
        // recursively).
        for (auto& [k, sub] : st->header.entries) {
            EncryptValueInPlace(sub, obj_id, generation,
                                  method, file_key, owned_bufs);
        }
        return;
    }
    if (auto* a = std::get_if<foundation::objects::Array>(&v.v)) {
        for (auto& item : a->items) {
            EncryptValueInPlace(item, obj_id, generation,
                                  method, file_key, owned_bufs);
        }
        return;
    }
    if (auto* d = std::get_if<foundation::objects::Dict>(&v.v)) {
        for (auto& [k, sub] : d->entries) {
            EncryptValueInPlace(sub, obj_id, generation,
                                  method, file_key, owned_bufs);
        }
        return;
    }
    // Everything else (null / bool / int / real / name / ref)
    // doesn't carry encryptable content.
}

// Build the /Encrypt indirect object's Dict value from a
// populated EncryptDict (encrypt_writer output). All entries
// are caller-owned plaintext per PDF §7.6.2.
foundation::objects::Value BuildEncryptDictValue(
        const foundation::encrypt_parser::EncryptDict& enc) {
    foundation::objects::Dict d;
    auto add_int = [&](const char* k, int v) {
        foundation::objects::Value val;
        val.v = static_cast<std::int64_t>(v);
        d.entries.emplace_back(k, std::move(val));
    };
    auto add_name = [&](const char* k, std::string n) {
        foundation::objects::Value val;
        val.v = std::move(n);  // string -> Name on the wire
        d.entries.emplace_back(k, std::move(val));
    };
    auto add_hex = [&](const char* k,
                       const std::vector<std::byte>& bytes) {
        foundation::objects::String s;
        s.bytes = bytes;
        s.kind = foundation::objects::StringKind::Hex;
        foundation::objects::Value val;
        val.v = std::move(s);
        d.entries.emplace_back(k, std::move(val));
    };
    auto add_bool = [&](const char* k, bool b) {
        foundation::objects::Value val;
        val.v = b;
        d.entries.emplace_back(k, std::move(val));
    };

    add_name("Filter", "Standard");
    add_int("V", enc.v);
    add_int("R", enc.r);
    add_int("Length", enc.length_bits);
    add_int("P", enc.p);
    add_hex("O", enc.o);
    add_hex("U", enc.u);
    if (enc.v >= 5) {
        add_hex("OE", enc.oe);
        add_hex("UE", enc.ue);
        add_hex("Perms", enc.perms);
    }
    if (!enc.encrypt_metadata) {
        add_bool("EncryptMetadata", false);
    }

    foundation::objects::Value out;
    out.v = std::move(d);
    return out;
}

// Project a Permissions bitfield onto a signed-32-bit /P value
// per ISO 32000-1 §7.6.3.2 Table 22. Bits the canonical enum
// doesn't define (1-2, 7-8, 13+) are set to 1 — that's the PDF
// convention for "reserved / must be 1".
std::int32_t BuildPValue(Permissions p) {
    std::int32_t v = static_cast<std::int32_t>(0xFFFFF0C0u);
    // ^ bits 1, 2 set, 3-6 cleared, 7-8 set, 9-12 cleared,
    //   13+ all set (top half of the signed int).
    v |= static_cast<std::int32_t>(p);
    return v;
}

// Project a DocumentPrivilege onto a Permissions bitfield. See
// the header for the per-flag mapping notes.
Permissions PrivilegeToPermissions(
        const Aspose::Pdf::Facades::DocumentPrivilege& pr) {
    Permissions p = static_cast<Permissions>(0);
    if (pr.AllowPrint()) {
        p |= Permissions::PrintDocument | Permissions::PrintingQuality;
    } else if (pr.AllowDegradedPrinting()) {
        p |= Permissions::PrintDocument;
    }
    if (pr.AllowModifyContents())
        p |= Permissions::ModifyContent;
    if (pr.AllowCopy())
        p |= Permissions::ExtractContent;
    if (pr.AllowModifyAnnotations())
        p |= Permissions::ModifyTextAnnotations;
    if (pr.AllowFillIn())
        p |= Permissions::FillForm;
    if (pr.AllowScreenReaders())
        p |= Permissions::ExtractContentWithDisabilities;
    if (pr.AllowAssembly())
        p |= Permissions::AssembleDocument;
    return p;
}

}  // namespace

int Document::Permissions() const {
    if (encrypt_requested_) return BuildPValue(pending_permissions_);

    auto view = std::span<const std::byte>(bytes_.data(), bytes_.size());
    try {
        const auto trailer_view = LastTrailerSlice(view);
        const auto trailer_info = foundation::trailer::Parse(trailer_view);
        if (trailer_info.encrypt_id != 0) {
            const auto dump = foundation::objects::Parse(view);
            const auto* enc = FindEncryptDict(dump, trailer_info.encrypt_id);
            if (enc != nullptr) {
                for (const auto& kv : enc->entries) {
                    if (kv.first != "P") continue;
                    if (const auto* n = std::get_if<std::int64_t>(&kv.second.v))
                        return static_cast<int>(*n);
                }
            }
        }
    } catch (const std::exception&) {
    }

    // Not encrypted — every operation is permitted.
    const Aspose::Pdf::Permissions all =
        Aspose::Pdf::Permissions::PrintDocument |
        Aspose::Pdf::Permissions::ModifyContent |
        Aspose::Pdf::Permissions::ExtractContent |
        Aspose::Pdf::Permissions::ModifyTextAnnotations |
        Aspose::Pdf::Permissions::FillForm |
        Aspose::Pdf::Permissions::ExtractContentWithDisabilities |
        Aspose::Pdf::Permissions::AssembleDocument |
        Aspose::Pdf::Permissions::PrintingQuality;
    return BuildPValue(all);
}

void Document::Optimize() { optimize_requested_ = true; }
void Document::OptimizeResources() { optimize_requested_ = true; }

namespace {

// Collect every indirect-object id referenced by `v` (recursing dicts, arrays
// and stream headers).
void CollectObjectRefs(const foundation::objects::Value& v,
                       std::vector<std::uint32_t>& out) {
    if (const auto* r = std::get_if<foundation::objects::Ref>(&v.v)) {
        out.push_back(r->id);
    } else if (const auto* a =
                   std::get_if<foundation::objects::Array>(&v.v)) {
        for (const auto& it : a->items) CollectObjectRefs(it, out);
    } else if (const auto* d =
                   std::get_if<foundation::objects::Dict>(&v.v)) {
        for (const auto& kv : d->entries) CollectObjectRefs(kv.second, out);
    } else if (const auto* s =
                   std::get_if<foundation::objects::Stream>(&v.v)) {
        for (const auto& kv : s->header.entries) CollectObjectRefs(kv.second, out);
    }
}

// PDF name / dict-key escaping (matches the canonical writer).
std::string EscapeName(const std::string& name) {
    std::string out;
    for (unsigned char c : name) {
        if ((c >= 0x21 && c <= 0x7E) && c != '#' && c != '<' && c != '>' &&
            c != '(' && c != ')' && c != '[' && c != ']' && c != '{' &&
            c != '}' && c != '/' && c != '%') {
            out.push_back(static_cast<char>(c));
        } else {
            char buf[4];
            std::snprintf(buf, sizeof(buf), "#%02X", c);
            out += buf;
        }
    }
    return out;
}

std::string SerializeInline(const foundation::objects::Value& v);

std::string SerializeDictInline(const foundation::objects::Dict& dict) {
    if (dict.entries.empty()) return "<< >>";
    std::string out = "<<";
    for (const auto& kv : dict.entries) {
        out += " /" + EscapeName(kv.first) + " " + SerializeInline(kv.second);
    }
    out += " >>";
    return out;
}

std::string SerializeInline(const foundation::objects::Value& v) {
    namespace o = foundation::objects;
    if (std::holds_alternative<std::monostate>(v.v)) return "null";
    if (const auto* b = std::get_if<bool>(&v.v)) return *b ? "true" : "false";
    if (const auto* n = std::get_if<std::int64_t>(&v.v))
        return std::to_string(*n);
    if (const auto* d = std::get_if<double>(&v.v)) {
        std::ostringstream oss;
        oss << *d;
        return oss.str();
    }
    if (const auto* name = std::get_if<std::string>(&v.v))
        return "/" + EscapeName(*name);
    if (const auto* s = std::get_if<o::String>(&v.v)) {
        std::string out = "<";
        char buf[3];
        for (std::byte by : s->bytes) {
            std::snprintf(buf, sizeof(buf), "%02X",
                          static_cast<unsigned char>(by));
            out += buf;
        }
        out += ">";
        return out;
    }
    if (const auto* a = std::get_if<o::Array>(&v.v)) {
        if (a->items.empty()) return "[ ]";
        std::string out = "[";
        for (const auto& it : a->items) out += " " + SerializeInline(it);
        out += " ]";
        return out;
    }
    if (const auto* dd = std::get_if<o::Dict>(&v.v))
        return SerializeDictInline(*dd);
    if (const auto* r = std::get_if<o::Ref>(&v.v))
        return std::to_string(r->id) + " " + std::to_string(r->generation) +
               " R";
    return "null";  // a bare Stream never appears inline
}

}  // namespace

namespace {

// Serialise the objects of `dump` reachable from `tb`'s /Root and /Info as a
// fresh single-section PDF (no /Encrypt). Empty when nothing is reachable.
std::vector<std::byte> WriteCompact(const foundation::objects::Dump& dump,
                                    const foundation::trailer::Trailer& tb);

}  // namespace

std::vector<std::byte> Document::CompactDocument(
        const std::vector<std::byte>& working) const {
    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tb;
    foundation::objects::Dump dump;
    try {
        tb = foundation::trailer::Parse(LastTrailerSlice(span));
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    if (tb.root_id == 0) return working;
    // Compaction rewrites the trailer; a single-section trailer can't carry the
    // /Encrypt + /ID needed by an encrypted document, so skip those.
    if (tb.encrypt_id != 0 || encrypt_requested_) return working;
    auto out = WriteCompact(dump, tb);
    return out.empty() ? working : out;
}

namespace {

std::vector<std::byte> WriteCompact(const foundation::objects::Dump& dump,
                                    const foundation::trailer::Trailer& tb) {
    // Latest object per id (later occurrences override earlier — incremental
    // semantics).
    std::map<std::uint32_t, const foundation::objects::IndirectObject*> by_id;
    for (const auto& obj : dump.objects) by_id[obj.id] = &obj;

    // Reachability from the catalog (+ Info + Encrypt) following every Ref.
    std::set<std::uint32_t> reachable;
    std::vector<std::uint32_t> stack;
    auto visit = [&](std::uint32_t id) {
        if (id != 0 && by_id.count(id) && reachable.insert(id).second)
            stack.push_back(id);
    };
    visit(tb.root_id);
    if (tb.info_id != 0) visit(tb.info_id);
    while (!stack.empty()) {
        const std::uint32_t id = stack.back();
        stack.pop_back();
        std::vector<std::uint32_t> refs;
        CollectObjectRefs(by_id[id]->value, refs);
        for (std::uint32_t r : refs) visit(r);
    }
    if (reachable.empty()) return {};

    // Serialise a fresh single-section PDF.
    std::string out = "%PDF-1.7\n%\xE2\xE3\xCF\xD3\n";
    std::map<std::uint32_t, std::size_t> offsets;
    for (std::uint32_t id : reachable) {  // std::set iterates ascending
        const auto* obj = by_id[id];
        offsets[id] = out.size();
        out += std::to_string(id) + " " +
               std::to_string(obj->generation) + " obj\n";
        if (const auto* st =
                std::get_if<foundation::objects::Stream>(&obj->value.v)) {
            foundation::objects::Dict hdr;
            for (const auto& kv : st->header.entries) {
                if (kv.first != "Length") hdr.entries.push_back(kv);
            }
            foundation::objects::Value len;
            len.v = static_cast<std::int64_t>(st->body.size());
            hdr.entries.emplace_back("Length", std::move(len));
            out += SerializeDictInline(hdr);
            out += "\nstream\n";
            out.append(reinterpret_cast<const char*>(st->body.data()),
                       st->body.size());
            out += "\nendstream";
        } else {
            out += SerializeInline(obj->value);
        }
        out += "\nendobj\n";
    }

    const std::uint32_t size = reachable.empty() ? 1 : (*reachable.rbegin() + 1);
    const std::size_t xref_offset = out.size();
    out += "xref\n0 " + std::to_string(size) + "\n";

    // Free list: object 0 heads it; every id in [1,size) not reachable is free,
    // chained ascending, last pointing back to 0.
    std::vector<std::uint32_t> free_ids;
    for (std::uint32_t id = 1; id < size; ++id) {
        if (!reachable.count(id)) free_ids.push_back(id);
    }
    char buf[32];
    {
        const std::uint32_t next = free_ids.empty() ? 0 : free_ids.front();
        std::snprintf(buf, sizeof(buf), "%010u 65535 f \n", next);
        out += buf;
    }
    std::size_t fi = 0;
    for (std::uint32_t id = 1; id < size; ++id) {
        if (reachable.count(id)) {
            std::snprintf(buf, sizeof(buf), "%010zu %05u n \n",
                          offsets[id], by_id[id]->generation);
        } else {
            ++fi;
            const std::uint32_t next =
                fi < free_ids.size() ? free_ids[fi] : 0;
            std::snprintf(buf, sizeof(buf), "%010u 65535 f \n", next);
        }
        out += buf;
    }

    out += "trailer\n<< /Size " + std::to_string(size) + " /Root " +
           std::to_string(tb.root_id) + " 0 R";
    if (tb.info_id != 0 && reachable.count(tb.info_id))
        out += " /Info " + std::to_string(tb.info_id) + " 0 R";
    out += " >>\nstartxref\n" + std::to_string(xref_offset) + "\n%%EOF\n";

    std::vector<std::byte> result(out.size());
    for (std::size_t i = 0; i < out.size(); ++i)
        result[i] = static_cast<std::byte>(static_cast<unsigned char>(out[i]));
    return result;
}

}  // namespace

void Document::Encrypt(const std::string& userPassword,
                       const std::string& ownerPassword,
                       Aspose::Pdf::Permissions permissions,
                       CryptoAlgorithm cryptoAlgorithm) {
    Encrypt(userPassword, ownerPassword, permissions,
            cryptoAlgorithm, false);
}

void Document::Encrypt(const std::string& userPassword,
                       const std::string& ownerPassword,
                       Aspose::Pdf::Permissions permissions,
                       CryptoAlgorithm cryptoAlgorithm,
                       bool usePdf20) {
    encrypt_requested_ = true;
    pending_user_password_ = userPassword;
    pending_owner_password_ = ownerPassword;
    pending_permissions_ = permissions;
    pending_algorithm_ = cryptoAlgorithm;
    pending_use_pdf20_ = usePdf20;
}

void Document::Encrypt(
        const std::string& userPassword,
        const std::string& ownerPassword,
        const Aspose::Pdf::Facades::DocumentPrivilege& privileges,
        CryptoAlgorithm cryptoAlgorithm) {
    Encrypt(userPassword, ownerPassword, privileges,
            cryptoAlgorithm, false);
}

void Document::Encrypt(
        const std::string& userPassword,
        const std::string& ownerPassword,
        const Aspose::Pdf::Facades::DocumentPrivilege& privileges,
        CryptoAlgorithm cryptoAlgorithm,
        bool usePdf20) {
    Encrypt(userPassword, ownerPassword,
            PrivilegeToPermissions(privileges),
            cryptoAlgorithm, usePdf20);
}

Document::Document(Document&&) noexcept = default;
Document& Document::operator=(Document&&) noexcept = default;
Document::~Document() = default;

void Document::Save(const std::string& outputFileName) const {
    // Form::AutoRecalculate: run the calculations before writing values.
    if (form_ && form_->AutoRecalculate()) form_->Recalculate();
    const bool metadata_dirty = metadata_ && metadata_->Dirty();
    bool annots_dirty = false;
    for (const auto& slot : page_annotations_) {
        // Dirty when the page has annotations to (re)write, OR when loaded
        // annotations were removed (Count can drop to 0 on delete-all —
        // loaded_count_ still reflects that the page had annotations).
        if (slot && (slot->Count() > 0 || slot->loaded_count_ > 0 ||
                     !slot->flatten_items_.empty())) {
            annots_dirty = true;
            break;
        }
    }
    const bool embedded_dirty =
        embedded_files_ && (embedded_files_->Count() > 0 ||
                            embedded_files_->loaded_count_ > 0);
    const bool named_dests_dirty =
        named_destinations_ && (named_destinations_->Count() > 0 ||
                                named_destinations_->loaded_count_ > 0);
    const bool page_labels_dirty =
        page_labels_ && (!page_labels_->ranges_.empty() ||
                         page_labels_->loaded_count_ > 0);
    bool paragraphs_dirty = false;
    for (const auto& slot : page_paragraphs_)
        if (slot && slot->Count() > 0) paragraphs_dirty = true;
    for (const auto& bg : page_backgrounds_)
        if (bg && (bg->PatternColorSpace() || bg->A() > 0.0))
            paragraphs_dirty = true;
    // Images are dirty when a loaded page's collection has staged adds
    // (XImageCollection::Add) or had loaded images deleted (the surviving
    // loaded set is smaller than what was loaded).
    bool images_dirty = false;
    for (const auto& slot : page_resources_) {
        if (!slot) continue;
        const XImageCollection& coll = slot->images_;
        std::size_t surviving_loaded = 0;
        bool has_new = false;
        bool has_replaced = false;
        for (const auto& im : coll.images_) {
            if (im->is_new_)
                has_new = true;
            else {
                ++surviving_loaded;
                if (im->is_replaced_) has_replaced = true;
            }
        }
        if (has_new || has_replaced ||
            surviving_loaded < coll.loaded_names_.size()) {
            images_dirty = true;
            break;
        }
    }
    // Artifacts (watermarks) are dirty when any loaded page has artifacts to
    // render.
    bool artifacts_dirty = false;
    for (const auto& slot : page_artifacts_)
        if (slot && slot->Count() > 0) artifacts_dirty = true;
    // Dirty when the form has fields to (re)write, OR loaded fields were
    // removed / value-edited (Count can drop below loaded_count_), OR a
    // flatten was requested.
    const bool acroform_dirty =
        form_ && (form_->Count() > 0 || form_->loaded_count_ > 0 ||
                  form_->flatten_requested_ ||
                  !form_->flatten_single_.empty());
    const bool text_edits_dirty = !pending_text_edits_.empty();
    const bool redactions_dirty = !pending_redactions_.empty();
    // Sync the public outline tree (if it was accessed) into the staged-write
    // form so AppendOutlinesUpdate persists it. Takes precedence over the
    // PdfBookmarkEditor staging path.
    if (outlines_collection_) {
        std::vector<OutlineNode> nodes;
        for (int i = 1; i <= outlines_collection_->Count(); ++i)
            nodes.push_back(OutlineNodeFromItem((*outlines_collection_)[i]));
        if (!nodes.empty() || outlines_dirty_) {
            staged_outlines_ = std::move(nodes);
            outlines_dirty_ = true;
        }
    }
    if (!dirty_ && !metadata_dirty && !annots_dirty && !embedded_dirty
        && !named_dests_dirty && !page_labels_dirty && !acroform_dirty
        && !page_geom_dirty_ && !outlines_dirty_ && !encrypt_requested_
        && !text_edits_dirty && !optimize_requested_ && !paragraphs_dirty
        && !images_dirty && !artifacts_dirty && !redactions_dirty
        && pending_flatten_rules_.empty() && catalog_ops_.empty()
        && !(form_ && !form_->independent_pages_.empty())) {
        WriteAll(outputFileName,
                 std::span<const std::byte>(bytes_.data(), bytes_.size()));
        return;
    }

    std::vector<std::byte> working(bytes_.begin(), bytes_.end());

    if (dirty_) {
        // A document without /Info (e.g. one created from scratch) gets a
        // new /Info object referenced from the new trailer.
        std::uint32_t info_id = info_id_;
        foundation::pdf_writer_incremental::AppendOptions info_opts;
        if (info_id == 0) {
            const auto wspan = std::span<const std::byte>(working.data(), working.size());
            std::uint32_t next = foundation::trailer::Parse(wspan).size;
            for (const auto& o : foundation::objects::Parse(wspan).objects)
                next = std::max(next, o.id + 1);
            info_id = next;
            info_opts.info_id = info_id;
        }
        foundation::objects::Dict info_dict;
        info_dict.entries.reserve(info_entries_.size());
        for (const auto& [k, v] : info_entries_) {
            foundation::objects::String pdf_str;
            pdf_str.bytes = EncodePdfString(v);
            pdf_str.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value val;
            val.v = std::move(pdf_str);
            info_dict.entries.emplace_back(k, std::move(val));
        }
        foundation::pdf_writer_incremental::DirtyObject info_dirty;
        info_dirty.id = info_id;
        info_dirty.generation = 0;
        info_dirty.value.v = std::move(info_dict);
        working = foundation::pdf_writer_incremental::AppendIncremental(
            std::span<const std::byte>(working.data(), working.size()),
            std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                &info_dirty, 1),
            info_opts);
    }

    if (metadata_dirty) {
        working = AppendMetadataUpdate(working);
    }

    if (annots_dirty) {
        working = AppendAnnotationsUpdate(working);
    }

    if (embedded_dirty) {
        working = AppendEmbeddedFilesUpdate(working);
    }

    if (!catalog_ops_.empty()) {
        working = AppendCatalogOpsUpdate(working);
    }

    if (named_dests_dirty) {
        working = AppendNamedDestinationsUpdate(working);
    }

    if (page_labels_dirty) {
        working = AppendPageLabelsUpdate(working);
    }

    if (paragraphs_dirty) {
        working = AppendParagraphsUpdate(working);
    }

    if (images_dirty) {
        working = AppendImagesUpdate(working);
    }

    if (artifacts_dirty) {
        working = AppendArtifactsUpdate(working);
    }

    if (acroform_dirty) {
        working = AppendAcroFormUpdate(working);
    }

    if (form_ && !form_->independent_pages_.empty()) {
        working = AppendIndependentFieldsUpdate(working);
    }

    if (!pending_flatten_rules_.empty()) {
        FlattenRequest req;
        req.rules = pending_flatten_rules_;
        std::set<std::uint32_t> removed;
        working = AppendFlattenUpdate(working, req, &removed);
        working = RemoveFieldsFromAcroForm(working, removed);
    }

    if (text_edits_dirty) {
        working = AppendTextEditsUpdate(working);
    }

    if (redactions_dirty) {
        working = AppendRedactionsUpdate(working);
    }

    if (page_geom_dirty_) {
        working = AppendPageGeometryUpdate(working);
    }

    if (outlines_dirty_) {
        working = AppendOutlinesUpdate(working);
    }

    if (encrypt_requested_) {
        // Resolve the algorithm variant and source the randomness
        // for /ID, salt, and per-object IVs.
        const auto variant = ResolveVariant(
            pending_algorithm_, pending_use_pdf20_);

        std::vector<std::byte> file_id(16);
        FillRandomBytes(std::span<std::byte>(file_id));

        const std::size_t salt_len = (variant.r < 5) ? 16 : 68;
        std::vector<std::byte> salt(salt_len);
        FillRandomBytes(std::span<std::byte>(salt));

        const std::int32_t p_value = BuildPValue(pending_permissions_);

        // Lower the user/owner passwords to raw byte spans.
        std::vector<std::byte> user_pwd(pending_user_password_.size());
        for (std::size_t i = 0; i < pending_user_password_.size(); ++i) {
            user_pwd[i] = static_cast<std::byte>(
                static_cast<unsigned char>(pending_user_password_[i]));
        }
        std::vector<std::byte> owner_pwd(pending_owner_password_.size());
        for (std::size_t i = 0; i < pending_owner_password_.size(); ++i) {
            owner_pwd[i] = static_cast<std::byte>(
                static_cast<unsigned char>(pending_owner_password_[i]));
        }

        // Compute /O, /U, /OE, /UE, /Perms + the file encryption
        // key via the encrypt_writer foundation primitive.
        auto out_enc = foundation::encrypt_writer::BuildEncryptDict(
            std::span<const std::byte>(user_pwd.data(), user_pwd.size()),
            std::span<const std::byte>(owner_pwd.data(), owner_pwd.size()),
            p_value,
            variant.v,
            variant.r,
            variant.length_bits,
            std::span<const std::byte>(file_id.data(), file_id.size()),
            /*encrypt_metadata=*/true,
            std::span<const std::byte>(salt.data(), salt.size()));

        // Parse the working buffer's indirect objects, encrypt
        // each object's strings + streams in place, and build the
        // dirty list.
        const auto dump = foundation::objects::Parse(
            std::span<const std::byte>(working.data(), working.size()));

        // Allocate a fresh id for the /Encrypt object — one past
        // the maximum object id observed in the current dump.
        std::uint32_t encrypt_id = 0;
        for (const auto& o : dump.objects) {
            if (o.id > encrypt_id) encrypt_id = o.id;
        }
        ++encrypt_id;

        std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
        dirty.reserve(dump.objects.size() + 1);
        std::vector<std::vector<std::byte>> owned_bufs;

        for (const auto& obj : dump.objects) {
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = obj.id;
            d.generation = obj.generation;
            d.value = obj.value;
            EncryptValueInPlace(d.value, d.id, d.generation,
                                  variant.method,
                                  std::span<const std::byte>(
                                      out_enc.file_key.data(),
                                      out_enc.file_key.size()),
                                  owned_bufs);
            dirty.push_back(std::move(d));
        }

        // The /Encrypt indirect object itself — PLAINTEXT per
        // PDF §7.6.2.
        {
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = encrypt_id;
            d.generation = 0;
            d.value = BuildEncryptDictValue(out_enc.encrypt_dict);
            dirty.push_back(std::move(d));
        }

        foundation::pdf_writer_incremental::AppendOptions options;
        options.has_encrypt_ref = true;
        options.encrypt_id = encrypt_id;
        options.encrypt_gen = 0;
        options.has_file_id = true;
        options.file_id_first = file_id;
        options.file_id_second = file_id;

        working = foundation::pdf_writer_incremental::AppendIncremental(
            std::span<const std::byte>(working.data(), working.size()),
            std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                dirty.data(), dirty.size()),
            options);
    }

    if (optimize_requested_) {
        working = CompactDocument(working);
    }

    WriteAll(outputFileName,
             std::span<const std::byte>(working.data(), working.size()));
}

void Document::Save() const {
    if (!source_filename_.has_value()) {
        throw std::runtime_error(
            "Aspose::Pdf::Document::Save: no source filename to save to. "
            "This Document was constructed without a filename; use "
            "Save(outputFileName) instead.");
    }
    Save(*source_filename_);
}

void Document::SetTitle(const std::string& title) {
    Info().Title(title);
}

DocumentInfo& Document::Info() {
    if (!info_) {
        info_ = std::make_unique<DocumentInfo>(*this);
    }
    return *info_;
}

namespace {

const foundation::objects::Value* DictGet(
        const foundation::objects::Dict& d,
        std::string_view key) {
    for (const auto& [k, v] : d.entries) {
        if (k == key) return &v;
    }
    return nullptr;
}

const foundation::objects::IndirectObject* FindObject(
        const foundation::objects::Dump& dump, std::uint32_t id) {
    for (const auto& obj : dump.objects) {
        if (obj.id == id) return &obj;
    }
    return nullptr;
}

std::string FmtNum(double v);

// A FreeText appearance laid out as one line of styled runs.
struct FreeTextSegment {
    std::string font_key;  // resource name of the run's face
    std::string text;
};
struct FreeTextLayout {
    double size = 11.0;
    // Resource name -> standard-14 base font; the regular face first.
    std::vector<std::pair<std::string, std::string>> fonts;
    std::vector<FreeTextSegment> segments;
    // The text wrapped to the box: each line's styled segments.
    std::vector<std::vector<FreeTextSegment>> lines;
    std::string rich_text;  // /RC XHTML; empty when no run is styled
};

// Lay out `text` with the SetTextStyle runs ({from, to, style} in call
// order, style = RichTextFontStyles: 1 italic, 2 bold) in the font family
// named by `da` (Times* / Courier*, else Helvetica).
FreeTextLayout LayOutFreeText(
        const std::string& text, const std::vector<std::array<int, 3>>& runs,
        const Aspose::Pdf::Annotations::DefaultAppearance& da,
        double max_width) {
    FreeTextLayout lay;
    if (da.FontSize() > 0.0) lay.size = da.FontSize();
    std::string family = da.FontName();
    for (auto& c : family)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    // Faces indexed by style bits: 0 regular, 1 italic, 2 bold, 3 both.
    std::array<std::pair<std::string, std::string>, 4> faces;
    if (family.find("times") != std::string::npos) {
        faces = {{{"TiRo", "Times-Roman"}, {"TiIt", "Times-Italic"},
                  {"TiBo", "Times-Bold"}, {"TiBI", "Times-BoldItalic"}}};
    } else if (family.find("courier") != std::string::npos) {
        faces = {{{"Cour", "Courier"}, {"CoOb", "Courier-Oblique"},
                  {"CoBo", "Courier-Bold"}, {"CoBO", "Courier-BoldOblique"}}};
    } else {
        faces = {{{"Helv", "Helvetica"}, {"HeOb", "Helvetica-Oblique"},
                  {"HeBo", "Helvetica-Bold"}, {"HeBO", "Helvetica-BoldOblique"}}};
    }

    // Per-character style; later runs override earlier ones.
    const int n = static_cast<int>(text.size());
    std::vector<int> style(static_cast<std::size_t>(n), 0);
    for (const auto& r : runs) {
        const int from = std::max(0, r[0]);
        const int to = std::min(n, r[1]);
        for (int i = from; i < to; ++i) style[static_cast<std::size_t>(i)] = r[2] & 3;
    }

    std::array<bool, 4> used{true, false, false, false};
    std::string body;
    auto xml_escape = [](const std::string& s) {
        std::string o;
        for (char c : s) {
            if (c == '&') o += "&amp;";
            else if (c == '<') o += "&lt;";
            else if (c == '>') o += "&gt;";
            else o += c;
        }
        return o;
    };
    bool styled = false;
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && style[static_cast<std::size_t>(j)] ==
                            style[static_cast<std::size_t>(i)])
            ++j;
        const int s = style[static_cast<std::size_t>(i)];
        const std::string run = text.substr(static_cast<std::size_t>(i),
                                            static_cast<std::size_t>(j - i));
        used[static_cast<std::size_t>(s)] = true;
        lay.segments.push_back({faces[static_cast<std::size_t>(s)].first, run});
        if (s == 0) {
            body += xml_escape(run);
        } else {
            styled = true;
            std::string css;
            if (s & 2) css += "font-weight:bold";
            if (s & 1) css += std::string(css.empty() ? "" : ";") +
                              "font-style:italic";
            body += "<span style=\"" + css + "\">" + xml_escape(run) +
                    "</span>";
        }
        i = j;
    }
    for (std::size_t k = 0; k < faces.size(); ++k)
        if (used[k]) lay.fonts.push_back(faces[k]);

    // Wrap to `max_width`: break at the last space that fits, inside a word
    // longer than a line, and at '\n'; each character measured in its face.
    std::array<foundation::field_appearance::FontMetrics, 4> metrics;
    for (std::size_t k = 0; k < faces.size(); ++k)
        metrics[k].base_font = faces[k].second;
    auto char_width = [&](int i) {
        return metrics[static_cast<std::size_t>(style[static_cast<std::size_t>(i)])]
                   .Width(static_cast<unsigned char>(text[static_cast<std::size_t>(i)])) *
               lay.size / 1000.0;
    };
    auto add_line = [&](int from, int to) {
        std::vector<FreeTextSegment> line;
        for (int i = from; i < to;) {
            int j = i;
            while (j < to && style[static_cast<std::size_t>(j)] ==
                                 style[static_cast<std::size_t>(i)])
                ++j;
            line.push_back(
                {faces[static_cast<std::size_t>(style[static_cast<std::size_t>(i)])].first,
                 text.substr(static_cast<std::size_t>(i),
                             static_cast<std::size_t>(j - i))});
            i = j;
        }
        lay.lines.push_back(std::move(line));
    };
    for (int i = 0; i <= n;) {
        const int start = i;
        int j = i, last_space = -1;
        double width = 0.0;
        while (j < n && text[static_cast<std::size_t>(j)] != '\n') {
            const double cw = char_width(j);
            if (width + cw > max_width && j > start) break;
            if (text[static_cast<std::size_t>(j)] == ' ') last_space = j;
            width += cw;
            ++j;
        }
        if (j < n && text[static_cast<std::size_t>(j)] != '\n') {  // overflow
            if (last_space > start) {
                add_line(start, last_space);
                i = last_space + 1;
            } else {
                add_line(start, j);
                i = j;
            }
            continue;
        }
        add_line(start, j);
        if (j >= n) break;
        i = j + 1;  // past the '\n'
    }
    if (styled) {
        lay.rich_text =
            "<?xml version=\"1.0\"?><body xmlns=\"http://www.w3.org/1999/xhtml\""
            " xmlns:xfa=\"http://www.xfa.org/schema/xfa-data/1.0/\""
            " xfa:APIVersion=\"Acrobat:11.0.0\" xfa:spec=\"2.0.2\"><p>" +
            body + "</p></body>";
    }
    return lay;
}

// A page's /Annots entries. /Annots may be an inline array or an indirect
// reference to one (PDF §7.7.3.3); anything else yields an empty array.
foundation::objects::Array PageAnnotsArray(
        const foundation::objects::Dict& page,
        const foundation::objects::Dump& dump) {
    const auto* v = DictGet(page, "Annots");
    if (v == nullptr) return {};
    if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v)) {
        const auto* obj = FindObject(dump, r->id);
        v = obj ? &obj->value : nullptr;
        if (v == nullptr) return {};
    }
    if (const auto* a = std::get_if<foundation::objects::Array>(&v->v))
        return *a;
    return {};
}

bool HasFlateFilter(const foundation::objects::Dict& header) {
    auto* filter = DictGet(header, "Filter");
    if (filter == nullptr) return false;
    if (auto* name = std::get_if<std::string>(&filter->v)) {
        return *name == "FlateDecode";
    }
    if (auto* arr = std::get_if<foundation::objects::Array>(&filter->v)) {
        for (const auto& it : arr->items) {
            if (auto* n = std::get_if<std::string>(&it.v)) {
                if (*n == "FlateDecode") return true;
            }
        }
    }
    return false;
}

std::vector<std::byte> ExtractXmpPacket(
        std::span<const std::byte> source,
        std::uint32_t root_id) {
    auto dump = foundation::objects::Parse(source);
    auto* catalog = FindObject(dump, root_id);
    if (catalog == nullptr) return {};
    auto* cat_dict = std::get_if<foundation::objects::Dict>(&catalog->value.v);
    if (cat_dict == nullptr) return {};
    auto* meta_entry = DictGet(*cat_dict, "Metadata");
    if (meta_entry == nullptr) return {};
    auto* meta_ref = std::get_if<foundation::objects::Ref>(&meta_entry->v);
    if (meta_ref == nullptr) return {};
    auto* meta_obj = FindObject(dump, meta_ref->id);
    if (meta_obj == nullptr) return {};
    auto* stream = std::get_if<foundation::objects::Stream>(&meta_obj->value.v);
    if (stream == nullptr) return {};
    (void)source;  // body span now carries the slice directly
    if (HasFlateFilter(stream->header)) {
        return foundation::flate::Decode(stream->body);
    }
    return std::vector<std::byte>(
        stream->body.begin(), stream->body.end());
}

}  // namespace

Aspose::Pdf::Metadata& Document::Metadata() {
    if (!metadata_) {
        auto bytes_view = std::span<const std::byte>(
            bytes_.data(), bytes_.size());
        auto root_id = foundation::trailer::Parse(bytes_view).root_id;
        if (root_id != 0) {
            auto packet = ExtractXmpPacket(bytes_view, root_id);
            metadata_ = std::unique_ptr<Aspose::Pdf::Metadata>(
                new Aspose::Pdf::Metadata(
                    std::span<const std::byte>(
                        packet.data(), packet.size())));
        } else {
            metadata_ = std::unique_ptr<Aspose::Pdf::Metadata>(
                new Aspose::Pdf::Metadata());
        }
    }
    return *metadata_;
}

std::vector<std::byte> Document::AppendMetadataUpdate(
        const std::vector<std::byte>& working) const {
    if (!metadata_) return working;

    auto working_span = std::span<const std::byte>(
        working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0) return working;

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    const foundation::objects::IndirectObject* catalog = nullptr;
    for (const auto& obj : dump.objects) {
        if (obj.id == trailer_bundle.root_id) {
            catalog = &obj;
            break;
        }
    }
    if (catalog == nullptr) return working;
    const auto* catalog_dict =
        std::get_if<foundation::objects::Dict>(&catalog->value.v);
    if (catalog_dict == nullptr) return working;

    // Decide the stream object id: reuse existing /Metadata Ref
    // or allocate trailer.size (next free id).
    std::uint32_t stream_id = 0;
    std::uint16_t stream_gen = 0;
    bool catalog_dirty;
    const foundation::objects::Ref* existing_meta = nullptr;
    for (const auto& kv : catalog_dict->entries) {
        if (kv.first == "Metadata") {
            existing_meta = std::get_if<foundation::objects::Ref>(
                &kv.second.v);
            break;
        }
    }
    if (existing_meta != nullptr) {
        stream_id = existing_meta->id;
        stream_gen = existing_meta->generation;
        catalog_dirty = false;
    } else {
        // Next free id: the trailer's /Size can be stale on a file with
        // several revisions, so also stay above every existing object.
        stream_id = trailer_bundle.size;
        for (const auto& o : dump.objects) stream_id = std::max(stream_id, o.id + 1);
        stream_gen = 0;
        catalog_dirty = true;
    }

    auto xmp_body = metadata_->ToXmpPacket();
    foundation::objects::Stream stream_value;
    {
        foundation::objects::Value type_val;
        type_val.v = std::string("Metadata");
        stream_value.header.entries.emplace_back("Type",
            std::move(type_val));
        foundation::objects::Value subtype_val;
        subtype_val.v = std::string("XML");
        stream_value.header.entries.emplace_back("Subtype",
            std::move(subtype_val));
        stream_value.body = std::span<const std::byte>(
            xmp_body.data(), xmp_body.size());
    }

    std::vector<foundation::pdf_writer_incremental::DirtyObject>
        dirty;
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = stream_id;
        d.generation = stream_gen;
        d.value.v = std::move(stream_value);
        dirty.push_back(std::move(d));
    }
    if (catalog_dirty) {
        foundation::objects::Dict updated_catalog = *catalog_dict;
        foundation::objects::Ref meta_ref{stream_id, stream_gen};
        foundation::objects::Value meta_val;
        meta_val.v = meta_ref;
        updated_catalog.entries.emplace_back("Metadata",
            std::move(meta_val));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = catalog->id;
        d.generation = catalog->generation;
        d.value.v = std::move(updated_catalog);
        dirty.push_back(std::move(d));
    }

    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

PageCollection& Document::Pages() {
    if (!pages_) {
        pages_ = std::unique_ptr<PageCollection>(new PageCollection(*this));
    }
    return *pages_;
}

EmbeddedFileCollection& Document::EmbeddedFiles() {
    if (!embedded_files_) {
        embedded_files_ = std::make_unique<EmbeddedFileCollection>();
        LoadEmbeddedFiles(*embedded_files_);
    }
    return *embedded_files_;
}

NamedDestinationCollection& Document::NamedDestinations() {
    if (!named_destinations_) {
        named_destinations_ = std::make_unique<NamedDestinationCollection>();
        LoadNamedDestinations(*named_destinations_);
    }
    return *named_destinations_;
}

OutlineCollection& Document::Outlines() {
    if (!outlines_collection_) {
        outlines_collection_ = std::make_unique<OutlineCollection>();
        LoadOutlines(*outlines_collection_);
    }
    return *outlines_collection_;
}

PageLabelCollection& Document::PageLabels() {
    if (!page_labels_) {
        page_labels_ = std::make_unique<PageLabelCollection>();
        LoadPageLabels(*page_labels_);
    }
    return *page_labels_;
}

Aspose::Pdf::Forms::Form& Document::Form() {
    if (!form_) {
        form_ = std::make_unique<Aspose::Pdf::Forms::Form>();
        LoadAcroFormFields(*form_);
    }
    return *form_;
}

namespace {

// Defined further down (same unnamed namespace).
bool DecodeImageForXObject(const std::vector<std::byte>& file_bytes, int& w,
                           int& h, std::vector<std::byte>& body,
                           const char*& filter, const char*& colorspace);
void SetDictKey(foundation::objects::Dict& d, const char* key,
                foundation::objects::Value v);
void EraseDictKey(foundation::objects::Dict& d, const char* key);

// Map an AnnotationType enum to the PDF /Subtype name per
// ISO 32000-1 §12.5.6. Returns nullptr for types whose canonical
// /Subtype is not in scope for v1 baseline write-through (the
// printer-mark subclasses, PDF3D, TrapNet, Unknown).
const char* PdfSubtypeName(
        Aspose::Pdf::Annotations::AnnotationType t) noexcept {
    using AT = Aspose::Pdf::Annotations::AnnotationType;
    switch (t) {
        case AT::Text:            return "Text";
        case AT::Link:            return "Link";
        case AT::FreeText:        return "FreeText";
        case AT::Line:            return "Line";
        case AT::Square:          return "Square";
        case AT::Circle:          return "Circle";
        case AT::Polygon:         return "Polygon";
        case AT::PolyLine:        return "PolyLine";
        case AT::Highlight:       return "Highlight";
        case AT::Underline:       return "Underline";
        case AT::Squiggly:        return "Squiggly";
        case AT::StrikeOut:       return "StrikeOut";
        case AT::Stamp:           return "Stamp";
        case AT::Caret:           return "Caret";
        case AT::Ink:             return "Ink";
        case AT::Popup:           return "Popup";
        case AT::FileAttachment:  return "FileAttachment";
        case AT::Sound:           return "Sound";
        case AT::Movie:           return "Movie";
        case AT::Widget:          return "Widget";
        case AT::Screen:          return "Screen";
        case AT::Watermark:       return "Watermark";
        case AT::Redaction:       return "Redact";  // PDF spec /Subtype name
        case AT::RichMedia:       return "RichMedia";
        case AT::TrimMark:
        case AT::BleedMark:
        case AT::RegistrationMark:
        case AT::ColorBar:
        case AT::PageInformation: return "PrinterMark";
        // v1 baseline doesn't emit printer-mark subclasses,
        // PDF3D, TrapNet, RichMedia, or Unknown — subtype-specific
        // entries (/Page /MarkStyle /etc.) needed before round-trip
        // is meaningful.
        default:                  return nullptr;
    }
}

// Build the v1 baseline /Annot dictionary for a concrete
// Annotation. /Type /Subtype /Rect /Contents /P. Returns nullopt
// for annotations whose subtype is out of v1 scope.
std::optional<foundation::objects::Dict> BuildAnnotDict(
        const Aspose::Pdf::Annotations::Annotation& a,
        foundation::objects::Ref page_ref) {
    const char* subtype = PdfSubtypeName(a.AnnotationType());
    if (subtype == nullptr) return std::nullopt;

    foundation::objects::Dict d;

    {
        foundation::objects::Value v;
        v.v = std::string("Annot");
        d.entries.emplace_back("Type", std::move(v));
    }
    {
        foundation::objects::Value v;
        v.v = std::string(subtype);
        d.entries.emplace_back("Subtype", std::move(v));
    }
    {
        const auto& rect = a.Rect();
        foundation::objects::Array rect_arr;
        rect_arr.items.reserve(4);
        for (double d_value :
                 {rect.LLX(), rect.LLY(), rect.URX(), rect.URY()}) {
            foundation::objects::Value v;
            v.v = d_value;
            rect_arr.items.push_back(std::move(v));
        }
        foundation::objects::Value v;
        v.v = std::move(rect_arr);
        d.entries.emplace_back("Rect", std::move(v));
    }
    if (!a.Contents().empty()) {
        foundation::objects::String pdf_str;
        pdf_str.bytes = EncodePdfString(a.Contents());
        pdf_str.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v;
        v.v = std::move(pdf_str);
        d.entries.emplace_back("Contents", std::move(v));
    }
    {
        foundation::objects::Value v;
        v.v = page_ref;
        d.entries.emplace_back("P", std::move(v));
    }
    return d;
}

}  // namespace

namespace {
// Defined later in this TU; used by the appearance-stream emitters below.
foundation::objects::Value PageNameValue(const char* name);
std::vector<std::byte> ReadFileBytes(const std::string& path);
}  // namespace

std::vector<std::byte> Document::AppendAnnotationsUpdate(
        const std::vector<std::byte>& working) const {
    auto working_span = std::span<const std::byte>(
        working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.size == 0) return working;

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    // ---- Annotation appearance-stream support -------------------------------
    // Markup/figure annotations get a pre-rendered /AP so viewers draw them
    // (Acrobat does not synthesise markup appearances). Bodies are parked for
    // stable addresses (Stream.body is a non-owning span).
    std::vector<std::unique_ptr<std::vector<std::byte>>> ap_bodies;
    using FontList = std::vector<std::pair<std::string, std::string>>;
    auto emit_annot_ap =
        [&](double llx, double lly, double urx, double ury,
            const std::string& content, bool need_font,
            bool need_extgstate,
            const FontList* font_list = nullptr) -> std::uint32_t {
        foundation::objects::Dict resources;
        if (font_list != nullptr) {
            // Explicit fonts: resource name -> standard-14 base font.
            foundation::objects::Dict fonts;
            for (const auto& [key, base] : *font_list) {
                foundation::objects::Dict fi;
                fi.entries.emplace_back("Type", PageNameValue("Font"));
                fi.entries.emplace_back("Subtype", PageNameValue("Type1"));
                fi.entries.emplace_back("BaseFont", PageNameValue(base.c_str()));
                fi.entries.emplace_back("Encoding",
                                        PageNameValue("WinAnsiEncoding"));
                foundation::objects::Value v; v.v = std::move(fi);
                fonts.entries.emplace_back(key, std::move(v));
            }
            foundation::objects::Value v; v.v = std::move(fonts);
            resources.entries.emplace_back("Font", std::move(v));
        } else if (need_font) {
            foundation::objects::Dict font_inner;
            font_inner.entries.emplace_back("Type", PageNameValue("Font"));
            font_inner.entries.emplace_back("Subtype", PageNameValue("Type1"));
            font_inner.entries.emplace_back("BaseFont",
                                            PageNameValue("Helvetica"));
            foundation::objects::Dict fonts;
            { foundation::objects::Value v; v.v = std::move(font_inner);
              fonts.entries.emplace_back("Helv", std::move(v)); }
            foundation::objects::Value v; v.v = std::move(fonts);
            resources.entries.emplace_back("Font", std::move(v));
        }
        if (need_extgstate) {
            foundation::objects::Dict gs;
            gs.entries.emplace_back("Type", PageNameValue("ExtGState"));
            gs.entries.emplace_back("BM", PageNameValue("Multiply"));
            foundation::objects::Dict ext;
            { foundation::objects::Value v; v.v = std::move(gs);
              ext.entries.emplace_back("GS0", std::move(v)); }
            foundation::objects::Value v; v.v = std::move(ext);
            resources.entries.emplace_back("ExtGState", std::move(v));
        }
        foundation::objects::Array bbox;
        for (double dv : {llx, lly, urx, ury}) {
            foundation::objects::Value v; v.v = dv; bbox.items.push_back(std::move(v));
        }
        foundation::objects::Dict header;
        header.entries.emplace_back("Type", PageNameValue("XObject"));
        header.entries.emplace_back("Subtype", PageNameValue("Form"));
        { foundation::objects::Value v; v.v = static_cast<std::int64_t>(1);
          header.entries.emplace_back("FormType", std::move(v)); }
        { foundation::objects::Value v; v.v = std::move(bbox);
          header.entries.emplace_back("BBox", std::move(v)); }
        { foundation::objects::Value v; v.v = std::move(resources);
          header.entries.emplace_back("Resources", std::move(v)); }
        ap_bodies.push_back(std::make_unique<std::vector<std::byte>>(
            reinterpret_cast<const std::byte*>(content.data()),
            reinterpret_cast<const std::byte*>(content.data()) +
                content.size()));
        foundation::objects::Stream st;
        st.header = std::move(header);
        st.body = std::span<const std::byte>(ap_bodies.back()->data(),
                                             ap_bodies.back()->size());
        const std::uint32_t id = next_id++;
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = id; d.generation = 0; d.value.v = std::move(st);
        dirty.push_back(std::move(d));
        return id;
    };

    // Object ids of annotations Flatten() took out of a collection.
    std::set<std::uint32_t> flatten_ids;
    for (std::size_t leaf_idx = 0;
         leaf_idx < page_annotations_.size(); ++leaf_idx) {
        const auto& slot = page_annotations_[leaf_idx];
        if (!slot) continue;
        if (leaf_idx >= tree_->leaves.size()) continue;

        const std::uint32_t page_id = tree_->leaves[leaf_idx].id;
        const foundation::objects::Ref page_ref{page_id, 0};

        // Partition the collection into loaded (already-persisted) and
        // newly-added annotations. Loaded annotations are preserved by
        // their original /Annots refs — never rewritten (lossless).
        std::set<std::uint32_t> present_loaded;
        std::vector<const Aspose::Pdf::Annotations::Annotation*> new_annots;
        auto partition = [&](const Aspose::Pdf::Annotations::Annotation* ptr) {
            auto it = slot->loaded_ids_.find(ptr);
            if (it != slot->loaded_ids_.end())
                present_loaded.insert(it->second);
            else
                new_annots.push_back(ptr);
        };
        for (int i = 0; i < slot->Count(); ++i) partition(&(*slot)[i]);
        // Flattened annotations stay in /Annots for the flatten pass below.
        const std::set<const Aspose::Pdf::Annotations::Annotation*> flattened(
            slot->flatten_items_.begin(), slot->flatten_items_.end());
        for (const auto* ptr : slot->flatten_items_) {
            partition(ptr);
            if (auto it = slot->loaded_ids_.find(ptr);
                    it != slot->loaded_ids_.end())
                flatten_ids.insert(it->second);
        }
        const bool removed_loaded =
            present_loaded.size() < slot->loaded_count_;

        // Loaded annotations whose properties changed: rewrite just those
        // entries of the original dictionary.
        for (int i = 0; i < slot->Count(); ++i) {
            namespace AN = Aspose::Pdf::Annotations;
            const AN::Annotation* ptr = &(*slot)[i];
            auto id_it = slot->loaded_ids_.find(ptr);
            auto pr_it = slot->loaded_props_.find(ptr);
            if (id_it == slot->loaded_ids_.end() || pr_it == slot->loaded_props_.end()) continue;
            const auto& was = pr_it->second;
            const auto* m = dynamic_cast<const AN::MarkupAnnotation*>(ptr);
            const auto* tx = dynamic_cast<const AN::TextAnnotation*>(ptr);
            const Aspose::Pdf::Color c = ptr->Color();
            const bool has_c = c.A() > 0.0;
            const bool color_changed =
                has_c != was.has_color ||
                (has_c && (c.r_ != was.r || c.g_ != was.g || c.b_ != was.b));
            const bool changed = ptr->Contents() != was.contents ||
                                 (m && (m->Title() != was.title || m->Subject() != was.subject)) ||
                                 (tx && tx->Open() != was.open) || color_changed;
            if (!changed) continue;
            const auto* aobj = FindObject(dump, id_it->second);
            const auto* adict = aobj ? std::get_if<foundation::objects::Dict>(&aobj->value.v) : nullptr;
            if (adict == nullptr) continue;
            foundation::objects::Dict upd = *adict;
            auto set_str = [&](const char* key, const std::string& value) {
                if (value.empty()) { EraseDictKey(upd, key); return; }
                foundation::objects::String s;
                s.bytes = EncodePdfString(value);
                s.kind = foundation::objects::StringKind::Literal;
                SetDictKey(upd, key, foundation::objects::Value(std::move(s)));
            };
            set_str("Contents", ptr->Contents());
            if (m) {
                set_str("T", m->Title());
                set_str("Subj", m->Subject());
            }
            if (tx) SetDictKey(upd, "Open", foundation::objects::Value(tx->Open()));
            if (color_changed) {
                if (has_c) {
                    foundation::objects::Array ca;
                    for (double v : {c.r_, c.g_, c.b_}) ca.items.push_back(foundation::objects::Value(v));
                    SetDictKey(upd, "C", foundation::objects::Value(std::move(ca)));
                } else {
                    EraseDictKey(upd, "C");
                }
            }
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = id_it->second;
            d.generation = aobj->generation;
            d.value.v = std::move(upd);
            dirty.push_back(std::move(d));
        }

        // Page unchanged — leave its /Annots untouched.
        if (new_annots.empty() && !removed_loaded) continue;

        const auto* page_obj = FindObject(dump, page_id);
        const auto* page_dict_in =
            page_obj ? std::get_if<foundation::objects::Dict>(
                           &page_obj->value.v)
                     : nullptr;
        if (page_dict_in == nullptr) continue;

        // The existing /Annots entries, in original order, minus the loaded
        // annotations removed from the collection. Entries the collection
        // never modelled (form widgets, popups, unsupported subtypes) are
        // kept as they are.
        std::set<std::uint32_t> removed_loaded_ids;
        for (const auto& [annot, id] : slot->loaded_ids_)
            if (!present_loaded.count(id)) removed_loaded_ids.insert(id);
        foundation::objects::Array annots_arr;
        for (const auto& it : PageAnnotsArray(*page_dict_in, dump).items) {
            const auto* ref = std::get_if<foundation::objects::Ref>(&it.v);
            if (ref && removed_loaded_ids.count(ref->id)) continue;
            annots_arr.items.push_back(it);
        }

        // Emit each newly-added annotation as a new object.
        for (const auto* ptr : new_annots) {
            auto annot_dict = BuildAnnotDict(*ptr, page_ref);
            if (!annot_dict)
                throw std::logic_error(
                    "Aspose::Pdf::Document::Save: saving this annotation type "
                    "is not implemented");

            // Link navigation — serialise the activated action / destination
            // so the hyperlink actually jumps. A GoToURIAction becomes
            // /A << /S /URI /URI (…) >>; an in-document GoToAction (or a
            // Destination set directly on the link) becomes a /Dest array
            // [<dest-page-ref> <verb> <ops…>] resolved against the page tree.
            namespace ANav = Aspose::Pdf::Annotations;
            if (const auto* link =
                    dynamic_cast<const ANav::LinkAnnotation*>(ptr)) {
                // Suppress the viewer-drawn link box: a Link with no /Border or
                // /BS defaults to /Border [0 0 1] (a 1-pt frame). Emit a
                // zero-width border so the hyperlink is invisible chrome.
                {
                    foundation::objects::Array b;
                    for (int n = 0; n < 3; ++n) {
                        foundation::objects::Value v;
                        v.v = static_cast<std::int64_t>(0);
                        b.items.push_back(std::move(v));
                    }
                    foundation::objects::Value bv; bv.v = std::move(b);
                    annot_dict->entries.emplace_back("Border", std::move(bv));
                }
                // Resolve a 1-based page number → page object ref.
                auto dest_page_ref =
                    [&](int pn, foundation::objects::Ref& out) -> bool {
                    if (pn < 1 ||
                        static_cast<std::size_t>(pn) > tree_->leaves.size())
                        return false;
                    out = foundation::objects::Ref{
                        tree_->leaves[static_cast<std::size_t>(pn - 1)].id, 0};
                    return true;
                };
                // Build a /Dest array from an ExplicitDestination (page + the
                // typed verb/operands parsed from its ToString()).
                auto build_dest =
                    [&](const ANav::ExplicitDestination& ed,
                        foundation::objects::Array& dest) -> bool {
                    foundation::objects::Ref pr;
                    if (!dest_page_ref(ed.PageNumber(), pr)) return false;
                    foundation::objects::Value prv; prv.v = pr;
                    dest.items.push_back(std::move(prv));
                    std::istringstream iss(ed.ToString());
                    std::string page_tok, verb;
                    iss >> page_tok >> verb;
                    foundation::objects::Value vv;
                    vv.v = verb.empty() ? std::string("Fit") : verb;
                    dest.items.push_back(std::move(vv));
                    double op;
                    while (iss >> op) {
                        foundation::objects::Value ov; ov.v = op;
                        dest.items.push_back(std::move(ov));
                    }
                    return true;
                };
                const ANav::IAppointment* dest_app = link->Destination();
                const ANav::PdfAction* act = link->Action();
                if (const auto* uri =
                        dynamic_cast<const ANav::GoToURIAction*>(act)) {
                    foundation::objects::Dict a;
                    a.entries.emplace_back("S", foundation::objects::Value{
                                                    std::string("URI")});
                    foundation::objects::String us;
                    us.bytes = EncodePdfString(uri->URI());
                    us.kind = foundation::objects::StringKind::Literal;
                    foundation::objects::Value uv; uv.v = std::move(us);
                    a.entries.emplace_back("URI", std::move(uv));
                    foundation::objects::Value av; av.v = std::move(a);
                    annot_dict->entries.emplace_back("A", std::move(av));
                } else {
                    // GoToAction → its ExplicitDestination, else a Destination
                    // set directly on the link.
                    const ANav::ExplicitDestination* ed = nullptr;
                    if (const auto* g =
                            dynamic_cast<const ANav::GoToAction*>(act))
                        ed = dynamic_cast<const ANav::ExplicitDestination*>(
                            g->Destination());
                    if (ed == nullptr)
                        ed = dynamic_cast<const ANav::ExplicitDestination*>(
                            dest_app);
                    foundation::objects::Array dest;
                    if (ed != nullptr && build_dest(*ed, dest)) {
                        foundation::objects::Value dv; dv.v = std::move(dest);
                        annot_dict->entries.emplace_back("Dest",
                                                         std::move(dv));
                    }
                }
            }

            // Subtype geometry + colour + a pre-rendered /AP appearance so the
            // annotation paints in a viewer (conventional colours — the public
            // Color type exposes no RGB getter to read the authored value).
            {
                namespace AN = Aspose::Pdf::Annotations;
                const AN::AnnotationType t = ptr->AnnotationType();
                const auto& r = ptr->Rect();
                const double llx = r.LLX(), lly = r.LLY();
                const double urx = r.URX(), ury = r.URY();
                const double w = urx - llx, h = ury - lly;
                auto push_num = [](foundation::objects::Array& a, double v) {
                    foundation::objects::Value x; x.v = v; a.items.push_back(std::move(x));
                };
                auto set_arr = [&](const char* key, foundation::objects::Array a) {
                    foundation::objects::Value v; v.v = std::move(a);
                    annot_dict->entries.emplace_back(key, std::move(v));
                };
                auto color_arr = [&](double cr, double cg, double cb) {
                    foundation::objects::Array a; push_num(a, cr); push_num(a, cg);
                    push_num(a, cb); return a;
                };
                auto quad = [&]() {
                    foundation::objects::Array a;
                    const auto* tm = dynamic_cast<const AN::TextMarkupAnnotation*>(ptr);
                    if (tm != nullptr && !tm->QuadPoints().empty() &&
                        tm->QuadPoints().size() % 4 == 0) {
                        for (const auto& p : tm->QuadPoints()) {
                            push_num(a, p.X());
                            push_num(a, p.Y());
                        }
                    } else {
                        for (double v : {llx, ury, urx, ury, llx, lly, urx, lly})
                            push_num(a, v);
                    }
                    set_arr("QuadPoints", std::move(a));
                };
                std::ostringstream cs;
                bool has_ap = true, need_font = false, need_extg = false;
                FontList free_text_fonts;  // FreeText: its font family
                // Stroke/fill colour: the annotation's authored Color when set
                // (alpha > 0), else a per-type default.
                const Aspose::Pdf::Color ac = ptr->Color();
                const bool has_c = ac.A() > 0.0;
                double cr = 1.0, cg = 0.0, cb = 0.0;  // default red
                auto use_color = [&](double dr, double dg, double db) {
                    if (has_c) { cr = ac.r_; cg = ac.g_; cb = ac.b_; }
                    else { cr = dr; cg = dg; cb = db; }
                };
                auto rgb = [](double a, double b, double c) {
                    std::ostringstream o; o << a << ' ' << b << ' ' << c;
                    return o.str();
                };
                auto esc = [&](const std::string& s) {
                    for (char c : s) {
                        if (c == '(' || c == ')' || c == '\\') cs << '\\';
                        cs << c;
                    }
                };
                auto bezier_ellipse = [&](double cx, double cy, double rx,
                                          double ry) {
                    const double k = 0.5523;
                    cs << cx << ' ' << (cy + ry) << " m "
                       << (cx + k * rx) << ' ' << (cy + ry) << ' '
                       << (cx + rx) << ' ' << (cy + k * ry) << ' '
                       << (cx + rx) << ' ' << cy << " c "
                       << (cx + rx) << ' ' << (cy - k * ry) << ' '
                       << (cx + k * rx) << ' ' << (cy - ry) << ' '
                       << cx << ' ' << (cy - ry) << " c "
                       << (cx - k * rx) << ' ' << (cy - ry) << ' '
                       << (cx - rx) << ' ' << (cy - k * ry) << ' '
                       << (cx - rx) << ' ' << cy << " c "
                       << (cx - rx) << ' ' << (cy + k * ry) << ' '
                       << (cx - k * rx) << ' ' << (cy + ry) << ' '
                       << cx << ' ' << (cy + ry) << " c ";
                };
                switch (t) {
                    case AN::AnnotationType::Highlight:
                        use_color(1, 1, 0); need_extg = true; quad();
                        cs << "q /GS0 gs " << rgb(cr, cg, cb) << " rg " << llx
                           << ' ' << lly << ' ' << w << ' ' << h << " re f Q\n";
                        break;
                    case AN::AnnotationType::Underline:
                    case AN::AnnotationType::Squiggly:
                        use_color(0, 0, 1); quad();
                        cs << "q " << rgb(cr, cg, cb) << " rg " << llx << ' '
                           << lly << ' ' << w << " 1.5 re f Q\n";
                        break;
                    case AN::AnnotationType::StrikeOut:
                        use_color(1, 0, 0); quad();
                        cs << "q " << rgb(cr, cg, cb) << " rg " << llx << ' '
                           << (lly + h * 0.5) << ' ' << w << " 1.5 re f Q\n";
                        break;
                    case AN::AnnotationType::Square:
                        use_color(1, 0, 0);
                        cs << "q 1 1 0.6 rg " << rgb(cr, cg, cb) << " RG 1.5 w "
                           << (llx + 1) << ' ' << (lly + 1) << ' ' << (w - 2)
                           << ' ' << (h - 2) << " re B Q\n";  // fill + stroke
                        break;
                    case AN::AnnotationType::Circle:
                        use_color(0, 0.6, 0);
                        cs << "q " << rgb(cr, cg, cb) << " RG 1.5 w [3 3] 0 d ";
                        bezier_ellipse((llx + urx) / 2, (lly + ury) / 2,
                                       w / 2 - 1, h / 2 - 1);
                        cs << "S Q\n";  // dashed, no fill
                        break;
                    case AN::AnnotationType::Line:
                        if (auto* la = dynamic_cast<const AN::LineAnnotation*>(ptr)) {
                            use_color(0, 0, 1);
                            const auto& s = la->Starting();
                            const auto& e = la->Ending();
                            foundation::objects::Array a;
                            push_num(a, s.X()); push_num(a, s.Y());
                            push_num(a, e.X()); push_num(a, e.Y());
                            set_arr("L", std::move(a));
                            const double dx = e.X() - s.X(), dy = e.Y() - s.Y();
                            const double len = std::max(
                                1e-3, std::sqrt(dx * dx + dy * dy));
                            const double ux = dx / len, uy = dy / len, az = 8.0;
                            auto head = [&](double px, double py, double vx,
                                            double vy) {
                                cs << (px + (vx * 0.866 - vy * 0.5) * az) << ' '
                                   << (py + (vy * 0.866 + vx * 0.5) * az)
                                   << " m " << px << ' ' << py << " l "
                                   << (px + (vx * 0.866 + vy * 0.5) * az) << ' '
                                   << (py + (vy * 0.866 - vx * 0.5) * az)
                                   << " l S\n";
                            };
                            cs << "q " << rgb(cr, cg, cb) << " RG 1.5 w "
                               << s.X() << ' ' << s.Y() << " m " << e.X() << ' '
                               << e.Y() << " l S\n";
                            head(s.X(), s.Y(), ux, uy);
                            head(e.X(), e.Y(), -ux, -uy);
                            cs << "Q\n";
                        } else has_ap = false;
                        break;
                    case AN::AnnotationType::Ink:
                        if (auto* ia = dynamic_cast<const AN::InkAnnotation*>(ptr)) {
                            use_color(0.6, 0, 0.6);
                            const auto& strokes = ia->InkList();
                            foundation::objects::Array outer;
                            cs << "q " << rgb(cr, cg, cb) << " RG 1.5 w ";
                            for (const auto& st : strokes) {
                                foundation::objects::Array inner;
                                for (std::size_t i = 0; i < st.size(); ++i) {
                                    push_num(inner, st[i].X());
                                    push_num(inner, st[i].Y());
                                    cs << st[i].X() << ' ' << st[i].Y()
                                       << (i == 0 ? " m " : " l ");
                                }
                                foundation::objects::Value iv;
                                iv.v = std::move(inner);
                                outer.items.push_back(std::move(iv));
                            }
                            cs << "S Q\n";
                            set_arr("InkList", std::move(outer));
                        } else has_ap = false;
                        break;
                    case AN::AnnotationType::FreeText: {
                        use_color(0, 0, 0);
                        const auto* ft =
                            dynamic_cast<const AN::FreeTextAnnotation*>(ptr);
                        std::vector<std::array<int, 3>> runs;
                        for (const auto& r : ft->style_runs_)
                            runs.push_back({r.from, r.to,
                                            static_cast<int>(r.style)});
                        const FreeTextLayout lay = LayOutFreeText(
                            ft->Contents(), runs,
                            ft->DefaultAppearanceObject(), w - 12.0);
                        free_text_fonts = lay.fonts;
                        cs << "q 1 1 0.7 rg " << llx << ' ' << lly << ' ' << w
                           << ' ' << h << " re f 0 0 0 RG 1 w " << (llx + 0.5)
                           << ' ' << (lly + 0.5) << ' ' << (w - 1) << ' '
                           << (h - 1) << " re S " << rgb(cr, cg, cb)
                           << " rg BT " << (llx + 6) << ' '
                           << (ury - 4 - lay.size * 0.85) << " Td ";
                        // Lines top-down; each line's runs in their faces.
                        bool first_line = true;
                        for (const auto& line : lay.lines) {
                            if (!first_line)
                                cs << "0 " << -(lay.size * 1.15) << " Td ";
                            first_line = false;
                            for (const auto& seg : line) {
                                cs << '/' << seg.font_key << ' ' << lay.size
                                   << " Tf (";
                                esc(seg.text);
                                cs << ") Tj ";
                            }
                        }
                        cs << "ET Q\n";
                        foundation::objects::String da;
                        da.bytes = EncodePdfString(
                            "/" + lay.fonts.front().first + " " +
                            FmtNum(lay.size) + " Tf " + rgb(cr, cg, cb) + " rg");
                        da.kind = foundation::objects::StringKind::Literal;
                        { foundation::objects::Value v; v.v = std::move(da);
                          annot_dict->entries.emplace_back("DA", std::move(v)); }
                        if (!lay.rich_text.empty()) {
                            foundation::objects::String rc;
                            rc.bytes = EncodePdfString(lay.rich_text);
                            rc.kind = foundation::objects::StringKind::Literal;
                            foundation::objects::Value v; v.v = std::move(rc);
                            annot_dict->entries.emplace_back("RC", std::move(v));
                        }
                        break;
                    }
                    case AN::AnnotationType::Stamp: {
                        use_color(0, 0.5, 0); need_font = true;
                        const std::string label =
                            ptr->Contents().empty() ? "APPROVED" : ptr->Contents();
                        cs << "q " << rgb(cr, cg, cb) << " RG 2 w " << (llx + 1)
                           << ' ' << (lly + 1) << ' ' << (w - 2) << ' '
                           << (h - 2) << " re S " << rgb(cr, cg, cb)
                           << " rg BT /Helv " << (h * 0.42) << " Tf "
                           << (llx + w * 0.12) << ' ' << (lly + h * 0.32)
                           << " Td (";
                        esc(label);
                        cs << ") Tj ET Q\n";
                        break;
                    }
                    case AN::AnnotationType::RichMedia: {
                        namespace fo = foundation::objects;
                        const auto& rm = dynamic_cast<const AN::RichMediaAnnotation&>(*ptr);
                        if (rm.content_name_.empty() || rm.content_.empty())
                            throw std::runtime_error(
                                "Aspose::Pdf::Document::Save: RichMediaAnnotation without "
                                "content (call SetContent)");
                        has_ap = false;  // its own appearance below
                        auto name_v = [](const char* n) { return fo::Value(std::string(n)); };
                        auto str_v = [](const std::string& s) {
                            fo::String ps;
                            ps.bytes = EncodePdfString(s);
                            ps.kind = fo::StringKind::Literal;
                            return fo::Value(std::move(ps));
                        };
                        auto ref_v = [](std::uint32_t id) { return fo::Value(fo::Ref{id, 0}); };
                        auto add_obj = [&](fo::Value v) {
                            const std::uint32_t id = next_id++;
                            foundation::pdf_writer_incremental::DirtyObject d;
                            d.id = id; d.generation = 0; d.value = std::move(v);
                            dirty.push_back(std::move(d));
                            return id;
                        };
                        auto add_stream = [&](fo::Dict header, const std::vector<std::byte>& body) {
                            ap_bodies.push_back(std::make_unique<std::vector<std::byte>>(body));
                            fo::Stream st;
                            st.header = std::move(header);
                            st.body = std::span<const std::byte>(ap_bodies.back()->data(),
                                                                 ap_bodies.back()->size());
                            return add_obj(fo::Value(std::move(st)));
                        };
                        auto mime = [](const std::string& n) -> const char* {
                            auto ends = [&](const char* e) {
                                const std::string s(e);
                                return n.size() >= s.size() &&
                                       n.compare(n.size() - s.size(), s.size(), s) == 0;
                            };
                            if (ends(".swf")) return "application/x-shockwave-flash";
                            if (ends(".mp4") || ends(".m4v")) return "video/mp4";
                            if (ends(".mp3")) return "audio/mpeg";
                            return nullptr;
                        };
                        // Embedded file + file specification per asset.
                        auto embed = [&](const std::string& name, const std::vector<std::byte>& data) {
                            fo::Dict ef;
                            ef.entries.emplace_back("Type", name_v("EmbeddedFile"));
                            if (const char* m = mime(name)) ef.entries.emplace_back("Subtype", name_v(m));
                            const std::uint32_t sid = add_stream(std::move(ef), data);
                            fo::Dict efd;
                            efd.entries.emplace_back("F", ref_v(sid));
                            fo::Dict fs;
                            fs.entries.emplace_back("Type", name_v("Filespec"));
                            fs.entries.emplace_back("F", str_v(name));
                            fs.entries.emplace_back("UF", str_v(name));
                            fs.entries.emplace_back("EF", fo::Value(std::move(efd)));
                            return add_obj(fo::Value(std::move(fs)));
                        };
                        const bool flash = !rm.custom_player_.empty();
                        std::vector<std::pair<std::string, const std::vector<std::byte>*>> assets;
                        if (flash) assets.emplace_back("player.swf", &rm.custom_player_);
                        assets.emplace_back(rm.content_name_, &rm.content_);
                        for (const auto& [n, d] : rm.custom_data_) assets.emplace_back(n, &d);
                        std::sort(assets.begin(), assets.end(),
                                  [](const auto& a, const auto& b) { return a.first < b.first; });
                        fo::Array names;
                        std::uint32_t player_fs = 0, content_fs = 0;
                        for (const auto& [n, d] : assets) {
                            const std::uint32_t fs = embed(n, *d);
                            names.items.push_back(str_v(n));
                            names.items.push_back(ref_v(fs));
                            if (flash && n == "player.swf") player_fs = fs;
                            if (n == rm.content_name_) content_fs = fs;
                        }
                        using CT = AN::RichMediaAnnotation::ContentType;
                        const char* kind = rm.type_ == CT::Video   ? "Video"
                                           : rm.type_ == CT::Audio ? "Sound"
                                                                   : nullptr;
                        // Instance: the Flash player with FlashVars, or the media itself.
                        fo::Dict instance;
                        instance.entries.emplace_back("Type", name_v("RichMediaInstance"));
                        instance.entries.emplace_back("Subtype", name_v(flash ? "Flash" : (kind ? kind : "Video")));
                        instance.entries.emplace_back("Asset", ref_v(flash ? player_fs : content_fs));
                        if (flash) {
                            std::string vars = rm.custom_flash_variables_;
                            if (vars.empty())
                                vars = "src=" + rm.content_name_ +
                                       (rm.type_ == CT::Video ? "&autoPlay=true" : "");
                            fo::Dict params;
                            params.entries.emplace_back("Type", name_v("RichMediaParams"));
                            params.entries.emplace_back("Binding", name_v("Background"));
                            params.entries.emplace_back("FlashVars", str_v(vars));
                            instance.entries.emplace_back("Params", fo::Value(std::move(params)));
                        }
                        const std::uint32_t inst_id = add_obj(fo::Value(std::move(instance)));
                        fo::Dict config;
                        config.entries.emplace_back("Type", name_v("RichMediaConfiguration"));
                        if (rm.type_ == CT::Video) config.entries.emplace_back("Subtype", name_v("Video"));
                        else if (rm.type_ == CT::Audio) config.entries.emplace_back("Subtype", name_v("Sound"));
                        { fo::Array insts; insts.items.push_back(ref_v(inst_id));
                          config.entries.emplace_back("Instances", fo::Value(std::move(insts))); }
                        const std::uint32_t conf_id = add_obj(fo::Value(std::move(config)));
                        fo::Dict content;
                        content.entries.emplace_back("Type", name_v("RichMediaContent"));
                        { fo::Dict a; a.entries.emplace_back("Names", fo::Value(std::move(names)));
                          content.entries.emplace_back("Assets", fo::Value(std::move(a))); }
                        { fo::Array cs2; cs2.items.push_back(ref_v(conf_id));
                          content.entries.emplace_back("Configurations", fo::Value(std::move(cs2))); }
                        annot_dict->entries.emplace_back("RichMediaContent", ref_v(add_obj(fo::Value(std::move(content)))));
                        using AE = AN::RichMediaAnnotation::ActivationEvent;
                        const char* cond = rm.activate_on_ == AE::PageOpen      ? "PO"
                                           : rm.activate_on_ == AE::PageVisible ? "PV"
                                                                                : "XA";
                        fo::Dict presentation;
                        presentation.entries.emplace_back("Type", name_v("RichMediaPresentation"));
                        presentation.entries.emplace_back("Style", name_v("Embedded"));
                        presentation.entries.emplace_back("Toolbar", fo::Value(true));
                        presentation.entries.emplace_back("Transparent", fo::Value(false));
                        presentation.entries.emplace_back("PassContextClick", fo::Value(false));
                        presentation.entries.emplace_back("NavigationPane", fo::Value(false));
                        fo::Dict activation;
                        activation.entries.emplace_back("Type", name_v("RichMediaActivation"));
                        activation.entries.emplace_back("Condition", name_v(cond));
                        activation.entries.emplace_back("Configuration", ref_v(conf_id));
                        activation.entries.emplace_back("Presentation", fo::Value(std::move(presentation)));
                        fo::Dict deactivation;
                        deactivation.entries.emplace_back("Type", name_v("RichMediaDeactivation"));
                        deactivation.entries.emplace_back("Condition", name_v("XD"));
                        fo::Dict settings;
                        settings.entries.emplace_back("Type", name_v("RichMediaSettings"));
                        settings.entries.emplace_back("Activation", fo::Value(std::move(activation)));
                        settings.entries.emplace_back("Deactivation", fo::Value(std::move(deactivation)));
                        annot_dict->entries.emplace_back("RichMediaSettings", ref_v(add_obj(fo::Value(std::move(settings)))));
                        // Appearance: the poster, else a frame with a play triangle.
                        std::ostringstream ap;
                        fo::Dict res;
                        int pw = 0, ph = 0;
                        std::vector<std::byte> pbody;
                        const char* pfilter = nullptr;
                        const char* pcs = nullptr;
                        if (!rm.poster_.empty() &&
                            DecodeImageForXObject(rm.poster_, pw, ph, pbody, pfilter, pcs)) {
                            fo::Dict ih;
                            ih.entries.emplace_back("Type", name_v("XObject"));
                            ih.entries.emplace_back("Subtype", name_v("Image"));
                            ih.entries.emplace_back("Width", fo::Value(static_cast<std::int64_t>(pw)));
                            ih.entries.emplace_back("Height", fo::Value(static_cast<std::int64_t>(ph)));
                            ih.entries.emplace_back("ColorSpace", name_v(pcs));
                            ih.entries.emplace_back("BitsPerComponent", fo::Value(static_cast<std::int64_t>(8)));
                            ih.entries.emplace_back("Filter", name_v(pfilter));
                            const std::uint32_t img = add_stream(std::move(ih), pbody);
                            fo::Dict xo;
                            xo.entries.emplace_back("Im0", ref_v(img));
                            res.entries.emplace_back("XObject", fo::Value(std::move(xo)));
                            ap << "q " << w << " 0 0 " << h << ' ' << llx << ' ' << lly << " cm /Im0 Do Q\n";
                        } else {
                            const double a = std::min(20.0, h / 2);
                            const double th = std::sqrt(3.0) * a / 2;
                            const double tx = llx + (w - th) / 2, ty = lly + h / 2;
                            ap << "q 1 g 0 G " << llx << ' ' << lly << ' ' << w << ' ' << h << " re b "
                               << "0.83 g " << tx << ' ' << (ty - a / 2) << " m " << tx << ' '
                               << (ty + a / 2) << " l " << (tx + th) << ' ' << ty << " l b Q\n";
                        }
                        fo::Dict apx;
                        apx.entries.emplace_back("Type", name_v("XObject"));
                        apx.entries.emplace_back("Subtype", name_v("Form"));
                        { fo::Array bb; for (double dv : {llx, lly, urx, ury}) bb.items.push_back(fo::Value(dv));
                          apx.entries.emplace_back("BBox", fo::Value(std::move(bb))); }
                        apx.entries.emplace_back("Resources", fo::Value(std::move(res)));
                        const std::string aps = ap.str();
                        const std::uint32_t apid = add_stream(
                            std::move(apx), std::vector<std::byte>(reinterpret_cast<const std::byte*>(aps.data()),
                                                                   reinterpret_cast<const std::byte*>(aps.data()) + aps.size()));
                        fo::Dict apd;
                        apd.entries.emplace_back("N", ref_v(apid));
                        annot_dict->entries.emplace_back("AP", fo::Value(std::move(apd)));
                        break;
                    }
                    case AN::AnnotationType::TrimMark:
                    case AN::AnnotationType::BleedMark: {
                        // Two 1.25 pt registration-black strokes pointing at
                        // the box corner (trim: 15 pt long, 9 pt away; bleed:
                        // 18 pt, 3 pt).
                        const bool trim = t == AN::AnnotationType::TrimMark;
                        const double len = trim ? 15 : 18, off = trim ? 9 : 3;
                        using C = AN::PrinterMarkCornerPosition;
                        const auto* cm = dynamic_cast<const AN::CornerPrinterMarkAnnotation*>(ptr);
                        const C pos = cm ? cm->Position() : C::TopLeft;
                        const bool left = pos == C::TopLeft || pos == C::BottomLeft;
                        const bool top = pos == C::TopLeft || pos == C::TopRight;
                        // Horizontal stroke on the box's edge line, vertical one too.
                        const double hy = top ? lly : ury;
                        const double hx0 = left ? urx - off : llx + off;
                        const double hx1 = left ? hx0 - len : hx0 + len;
                        const double vx = left ? urx : llx;
                        const double vy0 = top ? lly + off : ury - off;
                        const double vy1 = top ? vy0 + len : vy0 - len;
                        cs << "q 1 1 1 1 K 1.25 w " << hx0 << ' ' << hy << " m " << hx1 << ' ' << hy
                           << " l " << vx << ' ' << vy0 << " m " << vx << ' ' << vy1 << " l S Q\n";
                        break;
                    }
                    case AN::AnnotationType::RegistrationMark: {
                        // A cross with a circle and a filled inner disc,
                        // centred in the mark square.
                        using S = AN::PrinterMarkSidePosition;
                        const auto* rm = dynamic_cast<const AN::RegistrationMarkAnnotation*>(ptr);
                        const S side = rm ? rm->Position() : S::Top;
                        const double half = 16;
                        const double cx = side == S::Left ? urx - half : llx + half;
                        const double cy = side == S::Bottom ? ury - half : lly + half;
                        auto circle = [&](double r) {
                            const double k = 0.5523 * r;
                            cs << (cx + r) << ' ' << cy << " m "
                               << (cx + r) << ' ' << (cy + k) << ' ' << (cx + k) << ' ' << (cy + r) << ' ' << cx << ' ' << (cy + r) << " c "
                               << (cx - k) << ' ' << (cy + r) << ' ' << (cx - r) << ' ' << (cy + k) << ' ' << (cx - r) << ' ' << cy << " c "
                               << (cx - r) << ' ' << (cy - k) << ' ' << (cx - k) << ' ' << (cy - r) << ' ' << cx << ' ' << (cy - r) << " c "
                               << (cx + k) << ' ' << (cy - r) << ' ' << (cx + r) << ' ' << (cy - k) << ' ' << (cx + r) << ' ' << cy << " c ";
                        };
                        cs << "q 1 1 1 1 k 1 1 1 1 K 0.25 w " << (cx - 6) << ' ' << cy << " m " << (cx + 6) << ' ' << cy
                           << " l " << cx << ' ' << (cy - 6) << " m " << cx << ' ' << (cy + 6) << " l S ";
                        circle(5);
                        cs << "S ";
                        circle(3);
                        cs << "f Q q 0 0 0 0 K 0.25 w " << (cx - 3) << ' ' << cy << " m " << (cx + 3) << ' ' << cy
                           << " l " << cx << ' ' << (cy - 3) << " m " << cx << ' ' << (cy + 3) << " l S Q\n";
                        break;
                    }
                    case AN::AnnotationType::ColorBar: {
                        // Seven tint steps of one process colour, labelled
                        // when they fit.
                        const auto* cb = dynamic_cast<const AN::ColorBarAnnotation*>(ptr);
                        const int which = cb ? static_cast<int>(cb->ColorOfCMYK()) : 3;
                        auto cmyk = [&](double v, const char* op) {
                            double c[4] = {0, 0, 0, 0};
                            c[which] = v;
                            cs << c[0] << ' ' << c[1] << ' ' << c[2] << ' ' << c[3] << ' ' << op << ' ';
                        };
                        const double steps[7] = {0, 0.05, 0.25, 0.5, 0.75, 0.95, 1};
                        const char* labels[7] = {"0", "5", "25", "50", "75", "95", "100"};
                        const bool vertical = w < h;
                        cs << "q 1 w ";
                        cmyk(1, "K");
                        cs << llx << ' ' << lly << ' ' << w << ' ' << h << " re S ";
                        const double cell = (vertical ? h : w) / 7;
                        for (int i = 0; i < 7; ++i) {
                            cmyk(steps[i], "k");
                            if (vertical) cs << llx << ' ' << (lly + i * cell) << ' ' << w << ' ' << cell << " re B ";
                            else cs << (llx + i * cell) << ' ' << lly << ' ' << cell << ' ' << h << " re B ";
                        }
                        const bool labels_fit = vertical ? (w - 3 > 11.7 && cell - 3 > 6.5)
                                                         : (cell - 3 > 11.7 && h - 3 > 6.5);
                        if (labels_fit) {
                            need_font = true;
                            for (int i = 0; i < 7; ++i) {
                                cs << "BT /Helv 7 Tf ";
                                cmyk(steps[6 - i], "k");
                                if (vertical) cs << (llx + 2) << ' ' << (lly + i * cell + 2);
                                else cs << (llx + i * cell + 2) << ' ' << (lly + 2);
                                cs << " Td (" << labels[i] << ") Tj ET ";
                            }
                        }
                        cs << "Q\n";
                        break;
                    }
                    case AN::AnnotationType::PageInformation: {
                        // File name, page number, date and time.
                        need_font = true;
                        std::string file = std::filesystem::path(source_filename_.value_or(std::string())).filename().string();
                        char when[32] = {};
                        const std::time_t now = std::time(nullptr);
                        std::tm tm_now{};
#if defined(_WIN32)
                        localtime_s(&tm_now, &now);
#else
                        localtime_r(&now, &tm_now);
#endif
                        std::strftime(when, sizeof when, "%Y-%m-%d %H:%M:%S", &tm_now);
                        const double fs = 7;
                        const double ty = lly + std::max(0.0, (h - fs) / 2);
                        auto text = [&](const std::string& s, double x) {
                            cs << "BT /Helv " << fs << " Tf " << x << ' ' << ty << " Td (";
                            esc(s);
                            cs << ") Tj ET ";
                        };
                        cs << "q 0 g ";
                        double x = llx;
                        if (!file.empty()) {
                            text(file, x);
                            x += (file.size() + 4) * fs * 0.5;
                        }
                        text(std::to_string(leaf_idx + 1), x);
                        text(when, std::max(llx, urx - std::strlen(when) * fs * 0.5));
                        cs << "Q\n";
                        break;
                    }
                    default:
                        has_ap = false;  // Text(sticky)/Link/FileAttachment
                        break;
                }
                if (std::strcmp(PdfSubtypeName(t) ? PdfSubtypeName(t) : "", "PrinterMark") == 0) {
                    const char* mn = t == AN::AnnotationType::TrimMark ? "TrimMarks"
                                     : t == AN::AnnotationType::BleedMark ? "BleedMarks"
                                     : t == AN::AnnotationType::RegistrationMark ? "RegistrationTarget"
                                     : t == AN::AnnotationType::ColorBar ? "ColorBar"
                                                                         : "PageInformation";
                    annot_dict->entries.emplace_back("MN", PageNameValue(mn));
                    annot_dict->entries.emplace_back("F", foundation::objects::Value(static_cast<std::int64_t>(4 | 64)));
                }
                if (!has_ap && has_c)
                    set_arr("C", color_arr(ac.r_, ac.g_, ac.b_));
                if (const auto* m = dynamic_cast<const AN::MarkupAnnotation*>(ptr)) {
                    if (!m->Title().empty()) {
                        foundation::objects::String s;
                        s.bytes = EncodePdfString(m->Title());
                        s.kind = foundation::objects::StringKind::Literal;
                        annot_dict->entries.emplace_back("T", foundation::objects::Value(std::move(s)));
                    }
                    if (!m->Subject().empty()) {
                        foundation::objects::String s;
                        s.bytes = EncodePdfString(m->Subject());
                        s.kind = foundation::objects::StringKind::Literal;
                        annot_dict->entries.emplace_back("Subj", foundation::objects::Value(std::move(s)));
                    }
                }
                if (const auto* tx = dynamic_cast<const AN::TextAnnotation*>(ptr); tx && tx->Open())
                    annot_dict->entries.emplace_back("Open", foundation::objects::Value(true));
                // FileAttachment: /FS (required) — a file specification with the
                // file embedded — and the icon /Name.
                if (const auto* fa = dynamic_cast<const AN::FileAttachmentAnnotation*>(ptr)) {
                    namespace fo = foundation::objects;
                    const auto& spec = fa->File();
                    const std::vector<std::byte> data =
                        !spec.content_.empty() ? spec.content_ : ReadFileBytes(spec.Name());
                    std::string fname = spec.UnicodeName();
                    if (fname.empty())
                        fname = std::filesystem::path(spec.Name()).filename().string();
                    auto str_v = [](const std::string& v) {
                        fo::String ps;
                        ps.bytes = EncodePdfString(v);
                        ps.kind = fo::StringKind::Literal;
                        return fo::Value(std::move(ps));
                    };
                    auto add_obj = [&](fo::Value v) {
                        const std::uint32_t id = next_id++;
                        foundation::pdf_writer_incremental::DirtyObject d;
                        d.id = id; d.generation = 0; d.value = std::move(v);
                        dirty.push_back(std::move(d));
                        return id;
                    };
                    fo::Dict fsd;
                    fsd.entries.emplace_back("Type", PageNameValue("Filespec"));
                    fsd.entries.emplace_back("F", str_v(fname));
                    fsd.entries.emplace_back("UF", str_v(fname));
                    if (!spec.Description().empty())
                        fsd.entries.emplace_back("Desc", str_v(spec.Description()));
                    if (!data.empty()) {
                        ap_bodies.push_back(std::make_unique<std::vector<std::byte>>(data));
                        fo::Stream st;
                        st.header.entries.emplace_back("Type", PageNameValue("EmbeddedFile"));
                        st.body = std::span<const std::byte>(ap_bodies.back()->data(),
                                                             ap_bodies.back()->size());
                        fo::Dict efd;
                        efd.entries.emplace_back("F", fo::Value(fo::Ref{add_obj(fo::Value(std::move(st))), 0}));
                        fsd.entries.emplace_back("EF", fo::Value(std::move(efd)));
                    }
                    annot_dict->entries.emplace_back(
                        "FS", fo::Value(fo::Ref{add_obj(fo::Value(std::move(fsd))), 0}));
                    const char* icon = "PushPin";
                    switch (fa->Icon()) {
                        case AN::FileIcon::Graph: icon = "Graph"; break;
                        case AN::FileIcon::Paperclip: icon = "Paperclip"; break;
                        case AN::FileIcon::Tag: icon = "Tag"; break;
                        default: break;
                    }
                    annot_dict->entries.emplace_back("Name", PageNameValue(icon));
                }
                if (has_ap) {
                    set_arr("C", color_arr(cr, cg, cb));
                    const std::uint32_t apid = emit_annot_ap(
                        llx, lly, urx, ury, cs.str(), need_font, need_extg,
                        free_text_fonts.empty() ? nullptr : &free_text_fonts);
                    foundation::objects::Dict apd;
                    foundation::objects::Value nref;
                    nref.v = foundation::objects::Ref{apid, 0};
                    apd.entries.emplace_back("N", std::move(nref));
                    foundation::objects::Value apv;
                    apv.v = std::move(apd);
                    annot_dict->entries.emplace_back("AP", std::move(apv));
                }
            }

            const std::uint32_t annot_id = next_id++;
            if (flattened.count(ptr)) flatten_ids.insert(annot_id);
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = annot_id;
            d.generation = 0;
            d.value.v = std::move(*annot_dict);
            dirty.push_back(std::move(d));
            foundation::objects::Value rv;
            rv.v = foundation::objects::Ref{annot_id, 0};
            annots_arr.items.push_back(std::move(rv));
        }

        foundation::objects::Dict updated = *page_dict_in;
        for (auto it = updated.entries.begin();
             it != updated.entries.end();) {
            if (it->first == "Annots")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        foundation::objects::Value annots_val;
        annots_val.v = std::move(annots_arr);
        updated.entries.emplace_back("Annots", std::move(annots_val));

        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    std::vector<std::byte> result =
        dirty.empty()
            ? working
            : foundation::pdf_writer_incremental::AppendIncremental(
                  working_span,
                  std::span<const foundation::pdf_writer_incremental::
                                DirtyObject>(dirty.data(), dirty.size()));
    if (flatten_ids.empty()) return result;
    FlattenRequest req;
    req.ids = std::move(flatten_ids);
    return AppendFlattenUpdate(result, req);
}

// ===== Page geometry =========================================================

Aspose::Pdf::Rectangle Document::GetPageRectInternal(
        std::size_t leaf_index) const {
    if (auto it = pending_mediabox_.find(leaf_index);
            it != pending_mediabox_.end()) {
        const auto& b = it->second;
        return Aspose::Pdf::Rectangle(b[0], b[1], b[2], b[3], false);
    }
    if (tree_ && leaf_index < tree_->leaves.size()) {
        const auto& m = tree_->leaves[leaf_index].media_box;
        return Aspose::Pdf::Rectangle(m[0], m[1], m[2], m[3], false);
    }
    return Aspose::Pdf::Rectangle(0.0, 0.0, 0.0, 0.0, false);
}

Aspose::Pdf::Rectangle Document::GetPageCropBoxInternal(
        std::size_t leaf_index) const {
    if (auto it = pending_cropbox_.find(leaf_index);
            it != pending_cropbox_.end()) {
        const auto& b = it->second;
        return Aspose::Pdf::Rectangle(b[0], b[1], b[2], b[3], false);
    }
    // The page's (possibly inherited) /CropBox, clipped to the media box;
    // the MediaBox when there is none (§14.11.2).
    if (pending_mediabox_.count(leaf_index) == 0 && tree_ && leaf_index < tree_->leaves.size() &&
        tree_->leaves[leaf_index].has_crop_box) {
        const auto& c = tree_->leaves[leaf_index].crop_box;
        return Aspose::Pdf::Rectangle(c[0], c[1], c[2], c[3], false);
    }
    return GetPageRectInternal(leaf_index);
}

int Document::GetPageRotationInternal(std::size_t leaf_index) const {
    if (auto it = pending_rotation_.find(leaf_index);
            it != pending_rotation_.end()) {
        return it->second;
    }
    if (tree_ && leaf_index < tree_->leaves.size()) {
        return static_cast<int>(tree_->leaves[leaf_index].rotation);
    }
    return 0;
}

void Document::SetPageRectInternal(std::size_t leaf_index,
                                   const Aspose::Pdf::Rectangle& rect) {
    pending_mediabox_[leaf_index] = {rect.LLX(), rect.LLY(), rect.URX(),
                                     rect.URY()};
    page_geom_dirty_ = true;
}

void Document::SetPageCropBoxInternal(std::size_t leaf_index,
                                      const Aspose::Pdf::Rectangle& rect) {
    pending_cropbox_[leaf_index] = {rect.LLX(), rect.LLY(), rect.URX(),
                                    rect.URY()};
    page_geom_dirty_ = true;
}

namespace {

// Read a named box array (e.g. /TrimBox) from a page dict in `dump`. Returns
// the four [llx lly urx ury] doubles when present.
std::optional<std::array<double, 4>> ReadPageBox(
        const foundation::objects::Dump& dump, std::uint32_t page_id,
        const char* key) {
    const auto* page = FindObject(dump, page_id);
    const auto* dict =
        page ? std::get_if<foundation::objects::Dict>(&page->value.v) : nullptr;
    if (dict == nullptr) return std::nullopt;
    const auto* v = DictGet(*dict, key);
    const auto* arr =
        v ? std::get_if<foundation::objects::Array>(&v->v) : nullptr;
    if (arr == nullptr || arr->items.size() < 4) return std::nullopt;
    std::array<double, 4> box{};
    for (int i = 0; i < 4; ++i) {
        const auto& iv = arr->items[static_cast<std::size_t>(i)].v;
        if (const auto* d = std::get_if<double>(&iv))
            box[static_cast<std::size_t>(i)] = *d;
        else if (const auto* n = std::get_if<std::int64_t>(&iv))
            box[static_cast<std::size_t>(i)] = static_cast<double>(*n);
        else
            return std::nullopt;
    }
    return box;
}

}  // namespace

// Resolve a Trim/Bleed/Art box: staged write → the page dict entry from file →
// the CropBox default.
Aspose::Pdf::Rectangle Document::ResolvePageBoxInternal(
        std::size_t leaf_index,
        const std::map<std::size_t, std::array<double, 4>>& pending,
        const char* key) const {
    if (auto it = pending.find(leaf_index); it != pending.end()) {
        const auto& b = it->second;
        return Aspose::Pdf::Rectangle(b[0], b[1], b[2], b[3], false);
    }
    if (tree_ && leaf_index < tree_->leaves.size()) {
        auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
        try {
            auto dump = foundation::objects::Parse(span);
            if (auto box =
                    ReadPageBox(dump, tree_->leaves[leaf_index].id, key)) {
                return Aspose::Pdf::Rectangle((*box)[0], (*box)[1], (*box)[2],
                                              (*box)[3], false);
            }
        } catch (const std::exception&) {
        }
    }
    return GetPageCropBoxInternal(leaf_index);
}

Aspose::Pdf::Rectangle Document::GetPageTrimBoxInternal(
        std::size_t leaf_index) const {
    return ResolvePageBoxInternal(leaf_index, pending_trimbox_, "TrimBox");
}

void Document::SetPageTrimBoxInternal(std::size_t leaf_index,
                                      const Aspose::Pdf::Rectangle& rect) {
    pending_trimbox_[leaf_index] = {rect.LLX(), rect.LLY(), rect.URX(),
                                    rect.URY()};
    page_geom_dirty_ = true;
}

Aspose::Pdf::Rectangle Document::GetPageBleedBoxInternal(
        std::size_t leaf_index) const {
    return ResolvePageBoxInternal(leaf_index, pending_bleedbox_, "BleedBox");
}

void Document::SetPageBleedBoxInternal(std::size_t leaf_index,
                                       const Aspose::Pdf::Rectangle& rect) {
    pending_bleedbox_[leaf_index] = {rect.LLX(), rect.LLY(), rect.URX(),
                                     rect.URY()};
    page_geom_dirty_ = true;
}

Aspose::Pdf::Rectangle Document::GetPageArtBoxInternal(
        std::size_t leaf_index) const {
    return ResolvePageBoxInternal(leaf_index, pending_artbox_, "ArtBox");
}

void Document::SetPageArtBoxInternal(std::size_t leaf_index,
                                     const Aspose::Pdf::Rectangle& rect) {
    pending_artbox_[leaf_index] = {rect.LLX(), rect.LLY(), rect.URX(),
                                   rect.URY()};
    page_geom_dirty_ = true;
}

void Document::SetPageRotationInternal(std::size_t leaf_index, int degrees) {
    int norm = degrees % 360;
    if (norm < 0) norm += 360;
    pending_rotation_[leaf_index] = norm;
    page_geom_dirty_ = true;
}

namespace {

// Build a /MediaBox-style 4-number array [llx lly urx ury].
foundation::objects::Value BuildRectArray(const std::array<double, 4>& b) {
    foundation::objects::Array arr;
    arr.items.reserve(4);
    for (double d_value : b) {
        foundation::objects::Value v;
        v.v = d_value;
        arr.items.push_back(std::move(v));
    }
    foundation::objects::Value out;
    out.v = std::move(arr);
    return out;
}

}  // namespace

std::vector<std::byte> Document::AppendPageGeometryUpdate(
        const std::vector<std::byte>& working) const {
    auto working_span = std::span<const std::byte>(
        working.data(), working.size());

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (!tree_) return working;

    std::vector<std::size_t> leaves;
    auto note = [&leaves](std::size_t idx) {
        if (std::find(leaves.begin(), leaves.end(), idx) == leaves.end())
            leaves.push_back(idx);
    };
    for (const auto& kv : pending_mediabox_) note(kv.first);
    for (const auto& kv : pending_cropbox_) note(kv.first);
    for (const auto& kv : pending_trimbox_) note(kv.first);
    for (const auto& kv : pending_bleedbox_) note(kv.first);
    for (const auto& kv : pending_artbox_) note(kv.first);
    for (const auto& kv : pending_rotation_) note(kv.first);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    for (std::size_t leaf_idx : leaves) {
        if (leaf_idx >= tree_->leaves.size()) continue;
        const std::uint32_t page_id = tree_->leaves[leaf_idx].id;

        const foundation::objects::IndirectObject* page_obj = nullptr;
        for (const auto& obj : dump.objects) {
            if (obj.id == page_id) { page_obj = &obj; break; }
        }
        if (page_obj == nullptr) continue;
        const auto* page_dict_in =
            std::get_if<foundation::objects::Dict>(&page_obj->value.v);
        if (page_dict_in == nullptr) continue;

        foundation::objects::Dict updated = *page_dict_in;
        auto strip = [&updated](const char* key) {
            for (auto it = updated.entries.begin();
                 it != updated.entries.end();) {
                if (it->first == key) it = updated.entries.erase(it);
                else ++it;
            }
        };

        if (auto it = pending_mediabox_.find(leaf_idx);
                it != pending_mediabox_.end()) {
            strip("MediaBox");
            updated.entries.emplace_back("MediaBox",
                                         BuildRectArray(it->second));
        }
        if (auto it = pending_cropbox_.find(leaf_idx);
                it != pending_cropbox_.end()) {
            strip("CropBox");
            updated.entries.emplace_back("CropBox",
                                         BuildRectArray(it->second));
        }
        if (auto it = pending_trimbox_.find(leaf_idx);
                it != pending_trimbox_.end()) {
            strip("TrimBox");
            updated.entries.emplace_back("TrimBox",
                                         BuildRectArray(it->second));
        }
        if (auto it = pending_bleedbox_.find(leaf_idx);
                it != pending_bleedbox_.end()) {
            strip("BleedBox");
            updated.entries.emplace_back("BleedBox",
                                         BuildRectArray(it->second));
        }
        if (auto it = pending_artbox_.find(leaf_idx);
                it != pending_artbox_.end()) {
            strip("ArtBox");
            updated.entries.emplace_back("ArtBox",
                                         BuildRectArray(it->second));
        }
        if (auto it = pending_rotation_.find(leaf_idx);
                it != pending_rotation_.end()) {
            strip("Rotate");
            foundation::objects::Value v;
            v.v = static_cast<std::int64_t>(it->second);
            updated.entries.emplace_back("Rotate", std::move(v));
        }

        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return working;
    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

// ===== Page-tree mutation ====================================================

namespace {

std::uint32_t FindPagesRootId(const foundation::objects::Dump& dump,
                              std::uint32_t catalog_id) {
    for (const auto& obj : dump.objects) {
        if (obj.id != catalog_id) continue;
        const auto* d =
            std::get_if<foundation::objects::Dict>(&obj.value.v);
        if (d == nullptr) return 0;
        for (const auto& kv : d->entries) {
            if (kv.first == "Pages") {
                if (auto* r = std::get_if<foundation::objects::Ref>(
                        &kv.second.v))
                    return r->id;
            }
        }
    }
    return 0;
}

const foundation::objects::IndirectObject* FindPageObj(
        const foundation::objects::Dump& dump, std::uint32_t id) {
    for (const auto& obj : dump.objects) {
        if (obj.id == id) return &obj;
    }
    return nullptr;
}

foundation::objects::Value PageNameValue(const char* name) {
    foundation::objects::Value v;
    v.v = std::string(name);
    return v;
}

}  // namespace

std::size_t Document::AddPageInternal(int insertAt1Based, bool copy,
                                      std::size_t srcLeaf, double width,
                                      double height) {
    FlattenPageTreeInternal();
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);
    if (trailer_bundle.root_id == 0)
        throw std::runtime_error(
            "Aspose::Pdf::PageCollection: document has no catalog");

    const std::uint32_t root_id =
        FindPagesRootId(dump, trailer_bundle.root_id);
    const auto* root_obj = root_id ? FindPageObj(dump, root_id) : nullptr;
    const auto* root_dict =
        root_obj ? std::get_if<foundation::objects::Dict>(&root_obj->value.v)
                 : nullptr;
    if (root_dict == nullptr)
        throw std::runtime_error(
            "Aspose::Pdf::PageCollection: no /Pages tree root");

    const foundation::objects::Array* kids_in = nullptr;
    for (const auto& kv : root_dict->entries) {
        if (kv.first == "Kids")
            kids_in = std::get_if<foundation::objects::Array>(&kv.second.v);
    }
    if (kids_in == nullptr ||
        kids_in->items.size() != tree_->leaves.size())
        throw std::runtime_error(
            "Aspose::Pdf::PageCollection: nested /Pages tree mutation "
            "not supported in v1 (flat tree required)");

    std::uint32_t add_maxid = 0;
    for (const auto& o : dump.objects) add_maxid = std::max(add_maxid, o.id);
    const std::uint32_t new_id =
        std::max(trailer_bundle.size, add_maxid + 1);
    const foundation::objects::Ref root_ref{root_id, 0};

    foundation::objects::Dict page;
    page.entries.emplace_back("Type", PageNameValue("Page"));
    {
        foundation::objects::Value pv;
        pv.v = root_ref;
        page.entries.emplace_back("Parent", std::move(pv));
    }
    {
        double w = width, h = height;
        if (copy && srcLeaf < tree_->leaves.size()) {
            w = tree_->leaves[srcLeaf].width;
            h = tree_->leaves[srcLeaf].height;
        }
        foundation::objects::Array mb;
        for (double d_value : {0.0, 0.0, w, h}) {
            foundation::objects::Value v;
            v.v = d_value;
            mb.items.push_back(std::move(v));
        }
        foundation::objects::Value mbv;
        mbv.v = std::move(mb);
        page.entries.emplace_back("MediaBox", std::move(mbv));
    }
    if (copy && srcLeaf < tree_->leaves.size()) {
        const auto* src = FindPageObj(dump, tree_->leaves[srcLeaf].id);
        const auto* src_dict =
            src ? std::get_if<foundation::objects::Dict>(&src->value.v)
                : nullptr;
        if (src_dict != nullptr) {
            for (const char* key :
                 {"Contents", "Resources", "Rotate", "CropBox"}) {
                for (const auto& kv : src_dict->entries) {
                    if (kv.first == key) {
                        page.entries.emplace_back(key, kv.second);
                        break;
                    }
                }
            }
        }
    } else {
        foundation::objects::Value res;
        res.v = foundation::objects::Dict{};
        page.entries.emplace_back("Resources", std::move(res));
    }

    foundation::objects::Array kids = *kids_in;
    std::size_t pos =
        (insertAt1Based <= 0 ||
         static_cast<std::size_t>(insertAt1Based) > kids.items.size())
            ? kids.items.size()
            : static_cast<std::size_t>(insertAt1Based - 1);
    foundation::objects::Value new_ref;
    new_ref.v = foundation::objects::Ref{new_id, 0};
    kids.items.insert(kids.items.begin() + static_cast<std::ptrdiff_t>(pos),
                      std::move(new_ref));

    foundation::objects::Dict updated_root = *root_dict;
    for (auto it = updated_root.entries.begin();
         it != updated_root.entries.end();) {
        if (it->first == "Kids" || it->first == "Count")
            it = updated_root.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value kv;
        kv.v = std::move(kids);
        updated_root.entries.emplace_back("Kids", std::move(kv));
        foundation::objects::Value cv;
        cv.v = static_cast<std::int64_t>(kids_in->items.size() + 1);
        updated_root.entries.emplace_back("Count", std::move(cv));
    }

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = new_id;
        d.generation = 0;
        d.value.v = std::move(page);
        dirty.push_back(std::move(d));
    }
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = root_id;
        d.generation = root_obj->generation;
        d.value.v = std::move(updated_root);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));

    ShiftStagedPageState(pos, 1);
    return pos;
}

void Document::ShiftStagedPageState(std::size_t pos, std::size_t count) {
    // Re-index the staged, per-leaf write state after `count` pages were
    // inserted at leaf `pos`. The leaves at index >= pos shift up by
    // `count`; the new pages' own slots start empty. For an append (pos ==
    // old leaf count) nothing shifts, so previously staged annotations /
    // geometry / paragraphs on earlier pages survive the insertion.
    if (count == 0) return;
    auto shift_slots = [pos, count](auto& vec) {
        if (pos >= vec.size()) return;
        // Slots hold move-only unique_ptrs: grow by `count` empty slots
        // via move iterators (insert(pos, n, value) needs a copy).
        std::decay_t<decltype(vec)> empty(count);
        vec.insert(vec.begin() + static_cast<std::ptrdiff_t>(pos),
                   std::make_move_iterator(empty.begin()),
                   std::make_move_iterator(empty.end()));
    };
    shift_slots(page_annotations_);
    shift_slots(page_paragraphs_);
    shift_slots(page_backgrounds_);
    shift_slots(page_resources_);
    shift_slots(page_artifacts_);

    auto shift_keys = [pos, count](auto& m) {
        std::decay_t<decltype(m)> shifted;
        for (auto& [leaf, value] : m)
            shifted.emplace(leaf >= pos ? leaf + count : leaf,
                            std::move(value));
        m = std::move(shifted);
    };
    shift_keys(pending_mediabox_);
    shift_keys(pending_cropbox_);
    shift_keys(pending_trimbox_);
    shift_keys(pending_bleedbox_);
    shift_keys(pending_artbox_);
    shift_keys(pending_rotation_);
    page_geom_dirty_ =
        !(pending_mediabox_.empty() && pending_cropbox_.empty() &&
          pending_trimbox_.empty() && pending_bleedbox_.empty() &&
          pending_artbox_.empty() && pending_rotation_.empty());
}

void Document::DeletePagesInternal(std::vector<int> pageNumbers1Based) {
    FlattenPageTreeInternal();
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);
    const std::uint32_t root_id =
        FindPagesRootId(dump, trailer_bundle.root_id);
    const auto* root_obj = root_id ? FindPageObj(dump, root_id) : nullptr;
    const auto* root_dict =
        root_obj ? std::get_if<foundation::objects::Dict>(&root_obj->value.v)
                 : nullptr;
    if (root_dict == nullptr)
        throw std::runtime_error(
            "Aspose::Pdf::PageCollection: no /Pages tree root");
    const foundation::objects::Array* kids_in = nullptr;
    for (const auto& kv : root_dict->entries)
        if (kv.first == "Kids")
            kids_in = std::get_if<foundation::objects::Array>(&kv.second.v);
    if (kids_in == nullptr ||
        kids_in->items.size() != tree_->leaves.size())
        throw std::runtime_error(
            "Aspose::Pdf::PageCollection: nested /Pages tree mutation "
            "not supported in v1 (flat tree required)");

    std::vector<bool> drop(kids_in->items.size(), false);
    for (int n : pageNumbers1Based) {
        if (n >= 1 && static_cast<std::size_t>(n) <= drop.size())
            drop[static_cast<std::size_t>(n - 1)] = true;
    }
    foundation::objects::Array kids;
    for (std::size_t i = 0; i < kids_in->items.size(); ++i)
        if (!drop[i]) kids.items.push_back(kids_in->items[i]);

    const std::size_t new_count = kids.items.size();
    foundation::objects::Dict updated_root = *root_dict;
    for (auto it = updated_root.entries.begin();
         it != updated_root.entries.end();) {
        if (it->first == "Kids" || it->first == "Count")
            it = updated_root.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value kv;
        kv.v = std::move(kids);
        updated_root.entries.emplace_back("Kids", std::move(kv));
        foundation::objects::Value cv;
        cv.v = static_cast<std::int64_t>(new_count);
        updated_root.entries.emplace_back("Count", std::move(cv));
    }

    foundation::pdf_writer_incremental::DirtyObject d;
    d.id = root_id;
    d.generation = root_obj->generation;
    d.value.v = std::move(updated_root);
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            &d, 1));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    pending_mediabox_.clear();
    pending_cropbox_.clear();
    pending_rotation_.clear();
    page_geom_dirty_ = false;
}

void Document::DeleteAllPagesInternal() {
    std::vector<int> all;
    for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
        all.push_back(static_cast<int>(i + 1));
    if (!all.empty()) DeletePagesInternal(std::move(all));
}

namespace {

// Gather every indirect-object id referenced (one level) within a Value.
void CollectRefs(const foundation::objects::Value& v,
                 std::vector<std::uint32_t>& out) {
    if (auto* r = std::get_if<foundation::objects::Ref>(&v.v)) {
        out.push_back(r->id);
    } else if (auto* a = std::get_if<foundation::objects::Array>(&v.v)) {
        for (const auto& item : a->items) CollectRefs(item, out);
    } else if (auto* d = std::get_if<foundation::objects::Dict>(&v.v)) {
        for (const auto& kv : d->entries) CollectRefs(kv.second, out);
    } else if (auto* s = std::get_if<foundation::objects::Stream>(&v.v)) {
        for (const auto& kv : s->header.entries) CollectRefs(kv.second, out);
    }
}

// Deep-copy a Value, rewriting each Ref id through `remap` (refs absent
// from the map are left as-is). Stream bodies are shared by span.
foundation::objects::Value RemapValue(
        const foundation::objects::Value& in,
        const std::map<std::uint32_t, std::uint32_t>& remap) {
    foundation::objects::Value out;
    if (auto* r = std::get_if<foundation::objects::Ref>(&in.v)) {
        auto it = remap.find(r->id);
        out.v = foundation::objects::Ref{
            it != remap.end() ? it->second : r->id, 0};
    } else if (auto* a = std::get_if<foundation::objects::Array>(&in.v)) {
        foundation::objects::Array arr;
        arr.items.reserve(a->items.size());
        for (const auto& item : a->items)
            arr.items.push_back(RemapValue(item, remap));
        out.v = std::move(arr);
    } else if (auto* d = std::get_if<foundation::objects::Dict>(&in.v)) {
        foundation::objects::Dict dict;
        dict.entries.reserve(d->entries.size());
        for (const auto& kv : d->entries)
            dict.entries.emplace_back(kv.first, RemapValue(kv.second, remap));
        out.v = std::move(dict);
    } else if (auto* s = std::get_if<foundation::objects::Stream>(&in.v)) {
        foundation::objects::Stream st;
        for (const auto& kv : s->header.entries)
            st.header.entries.emplace_back(kv.first,
                                           RemapValue(kv.second, remap));
        st.body = s->body;  // shared span into the source buffer
        out.v = std::move(st);
    } else {
        out = in;
    }
    return out;
}

}  // namespace

std::size_t Document::ImportPagesFrom(const Document& src,
                                      const std::vector<int>& srcPages1Based,
                                      int insertAt1Based) {
    const std::size_t none = tree_ ? tree_->leaves.size() : 0;
    if (!tree_ || !src.tree_) return none;
    FlattenPageTreeInternal();

    auto dspan = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto dtrailer = foundation::trailer::Parse(dspan);
    auto ddump = foundation::objects::Parse(dspan);
    const std::uint32_t droot_id =
        FindPagesRootId(ddump, dtrailer.root_id);
    const auto* droot_obj = droot_id ? FindPageObj(ddump, droot_id) : nullptr;
    const auto* droot_dict =
        droot_obj
            ? std::get_if<foundation::objects::Dict>(&droot_obj->value.v)
            : nullptr;
    if (droot_dict == nullptr)
        throw std::runtime_error(
            "Aspose::Pdf::PdfFileEditor: destination has no /Pages root");
    const foundation::objects::Array* dkids_in = nullptr;
    for (const auto& kv : droot_dict->entries)
        if (kv.first == "Kids")
            dkids_in = std::get_if<foundation::objects::Array>(&kv.second.v);
    if (dkids_in == nullptr ||
        dkids_in->items.size() != tree_->leaves.size())
        throw std::runtime_error(
            "Aspose::Pdf::PdfFileEditor: nested /Pages tree merge not "
            "supported in v1 (flat tree required)");

    auto sspan =
        std::span<const std::byte>(src.bytes_.data(), src.bytes_.size());
    auto sdump = foundation::objects::Parse(sspan);

    std::vector<std::uint32_t> src_page_ids;
    std::set<std::uint32_t> is_page;
    for (int n : srcPages1Based) {
        if (n >= 1 && static_cast<std::size_t>(n) <= src.tree_->leaves.size()) {
            const std::uint32_t id = src.tree_->leaves[n - 1].id;
            src_page_ids.push_back(id);
            is_page.insert(id);
        }
    }
    if (src_page_ids.empty()) return none;

    // BFS the reachable object graph (index-grown worklist).
    std::vector<std::uint32_t> order;
    std::set<std::uint32_t> seen;
    auto add = [&](std::uint32_t id) {
        if (seen.insert(id).second) order.push_back(id);
    };
    for (std::uint32_t id : src_page_ids) add(id);
    for (std::size_t i = 0; i < order.size(); ++i) {
        const std::uint32_t id = order[i];
        const auto* obj = FindPageObj(sdump, id);
        if (obj == nullptr) continue;
        std::vector<std::uint32_t> refs;
        const auto* pd =
            std::get_if<foundation::objects::Dict>(&obj->value.v);
        if (is_page.count(id) && pd != nullptr) {
            for (const auto& kv : pd->entries) {
                if (kv.first == "Parent" || kv.first == "Annots") continue;
                CollectRefs(kv.second, refs);
            }
        } else {
            CollectRefs(obj->value, refs);
        }
        for (std::uint32_t r : refs) add(r);
    }

    // Next free id = max(trailer /Size, highest existing id + 1). The
    // /Size guard guards against a stale trailer size across stacked
    // incremental updates (the writer leaves /Size unbumped in some
    // xref-stream cases, which is harmless for reading but would cause
    // an id collision here).
    std::uint32_t maxid = 0;
    for (const auto& o : ddump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(dtrailer.size, maxid + 1);
    std::map<std::uint32_t, std::uint32_t> remap;
    for (std::uint32_t id : order) remap[id] = next++;

    const foundation::objects::Ref droot_ref{droot_id, 0};
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    for (std::uint32_t id : order) {
        const auto* obj = FindPageObj(sdump, id);
        if (obj == nullptr) continue;
        foundation::objects::Value remapped = RemapValue(obj->value, remap);
        if (is_page.count(id)) {
            auto* pd = std::get_if<foundation::objects::Dict>(&remapped.v);
            if (pd != nullptr) {
                for (auto it = pd->entries.begin();
                     it != pd->entries.end();) {
                    if (it->first == "Parent" || it->first == "Annots")
                        it = pd->entries.erase(it);
                    else
                        ++it;
                }
                foundation::objects::Value pv;
                pv.v = droot_ref;
                pd->entries.emplace_back("Parent", std::move(pv));
            }
        }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = remap[id];
        d.generation = 0;
        d.value = std::move(remapped);
        dirty.push_back(std::move(d));
    }

    foundation::objects::Array dkids = *dkids_in;
    std::size_t pos =
        (insertAt1Based <= 0 ||
         static_cast<std::size_t>(insertAt1Based) > dkids.items.size())
            ? dkids.items.size()
            : static_cast<std::size_t>(insertAt1Based - 1);
    std::vector<foundation::objects::Value> new_refs;
    for (std::uint32_t pid : src_page_ids) {
        foundation::objects::Value v;
        v.v = foundation::objects::Ref{remap[pid], 0};
        new_refs.push_back(std::move(v));
    }
    dkids.items.insert(
        dkids.items.begin() + static_cast<std::ptrdiff_t>(pos),
        std::make_move_iterator(new_refs.begin()),
        std::make_move_iterator(new_refs.end()));

    foundation::objects::Dict updated_root = *droot_dict;
    for (auto it = updated_root.entries.begin();
         it != updated_root.entries.end();) {
        if (it->first == "Kids" || it->first == "Count")
            it = updated_root.entries.erase(it);
        else
            ++it;
    }
    const std::size_t new_count = dkids.items.size();
    {
        foundation::objects::Value kv;
        kv.v = std::move(dkids);
        updated_root.entries.emplace_back("Kids", std::move(kv));
        foundation::objects::Value cv;
        cv.v = static_cast<std::int64_t>(new_count);
        updated_root.entries.emplace_back("Count", std::move(cv));
    }
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = droot_id;
        d.generation = droot_obj->generation;
        d.value.v = std::move(updated_root);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        dspan,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    ShiftStagedPageState(pos, src_page_ids.size());
    return pos;
}

// ===== Document outline (/Outlines) ==========================================

void Document::SetStagedOutlines(std::vector<OutlineNode> nodes) {
    staged_outlines_ = std::move(nodes);
    outlines_dirty_ = true;
}

void Document::ClearStagedOutlines() {
    staged_outlines_.clear();
    outlines_dirty_ = true;
}

std::vector<std::pair<int, std::string>> Document::ParseOutlineItems() const {
    std::vector<std::pair<int, std::string>> out;
    try {
        auto parsed = foundation::outlines::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size()));
        for (const auto& it : parsed.items)
            out.emplace_back(static_cast<int>(it.depth), it.title);
    } catch (const std::exception&) {
        // forgiving: no outline → empty
    }
    return out;
}

namespace {

int CountOutlineTotal(const std::vector<Document::OutlineNode>& nodes) {
    int n = 0;
    for (const auto& node : nodes)
        n += 1 + CountOutlineTotal(node.children);
    return n;
}

struct OutlineLevel {
    std::uint32_t first = 0;
    std::uint32_t last = 0;
    int count = 0;
};

OutlineLevel BuildOutlineLevel(
        const std::vector<Document::OutlineNode>& nodes,
        foundation::objects::Ref parent, std::uint32_t& next_id,
        std::vector<foundation::pdf_writer_incremental::DirtyObject>& dirty,
        const std::vector<foundation::pages_tree::LeafPage>& leaves) {
    OutlineLevel result;
    if (nodes.empty()) return result;
    std::vector<std::uint32_t> ids;
    ids.reserve(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) ids.push_back(next_id++);
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const auto& node = nodes[i];
        foundation::objects::Dict item;
        {
            foundation::objects::String t;
            t.bytes = EncodePdfString(node.title);
            t.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value tv;
            tv.v = std::move(t);
            item.entries.emplace_back("Title", std::move(tv));
        }
        {
            foundation::objects::Value pv;
            pv.v = parent;
            item.entries.emplace_back("Parent", std::move(pv));
        }
        if (i > 0) {
            foundation::objects::Value v;
            v.v = foundation::objects::Ref{ids[i - 1], 0};
            item.entries.emplace_back("Prev", std::move(v));
        }
        if (i + 1 < nodes.size()) {
            foundation::objects::Value v;
            v.v = foundation::objects::Ref{ids[i + 1], 0};
            item.entries.emplace_back("Next", std::move(v));
        }
        // /F text-style flags (PDF §12.3.3: bit 1 Italic, bit 2 Bold).
        if (node.italic || node.bold) {
            std::int64_t flags = (node.italic ? 1 : 0) | (node.bold ? 2 : 0);
            foundation::objects::Value fv;
            fv.v = flags;
            item.entries.emplace_back("F", std::move(fv));
        }
        // Navigation target — priority: URI action, then named destination,
        // then explicit destination (typed verb), else a plain /Fit on `page`.
        if (!node.uri.empty()) {
            foundation::objects::Dict a;
            foundation::objects::Value sv;
            sv.v = std::string("URI");
            a.entries.emplace_back("S", std::move(sv));
            foundation::objects::String us;
            us.bytes = EncodePdfString(node.uri);
            us.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value uv;
            uv.v = std::move(us);
            a.entries.emplace_back("URI", std::move(uv));
            foundation::objects::Value av;
            av.v = std::move(a);
            item.entries.emplace_back("A", std::move(av));
        } else if (!node.named_dest.empty()) {
            foundation::objects::String ns;
            ns.bytes = EncodePdfString(node.named_dest);
            ns.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value dv;
            dv.v = std::move(ns);
            item.entries.emplace_back("Dest", std::move(dv));
        } else if (node.page >= 1 &&
                   static_cast<std::size_t>(node.page) <= leaves.size()) {
            foundation::objects::Array dest;
            foundation::objects::Value pr;
            pr.v = foundation::objects::Ref{leaves[node.page - 1].id, 0};
            dest.items.push_back(std::move(pr));
            foundation::objects::Value verb;
            verb.v = node.dest_verb.empty() ? std::string("Fit")
                                            : node.dest_verb;
            dest.items.push_back(std::move(verb));
            for (double op : node.dest_ops) {
                foundation::objects::Value ov;
                ov.v = op;
                dest.items.push_back(std::move(ov));
            }
            foundation::objects::Value dv;
            dv.v = std::move(dest);
            item.entries.emplace_back("Dest", std::move(dv));
        }
        if (!node.children.empty()) {
            OutlineLevel child = BuildOutlineLevel(
                node.children, foundation::objects::Ref{ids[i], 0}, next_id,
                dirty, leaves);
            foundation::objects::Value fv;
            fv.v = foundation::objects::Ref{child.first, 0};
            item.entries.emplace_back("First", std::move(fv));
            foundation::objects::Value lv;
            lv.v = foundation::objects::Ref{child.last, 0};
            item.entries.emplace_back("Last", std::move(lv));
            // /Count — negative when the node is collapsed (closed).
            foundation::objects::Value cv;
            cv.v = static_cast<std::int64_t>(node.open ? child.count
                                                       : -child.count);
            item.entries.emplace_back("Count", std::move(cv));
        }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = ids[i];
        d.generation = 0;
        d.value.v = std::move(item);
        dirty.push_back(std::move(d));
    }
    result.first = ids.front();
    result.last = ids.back();
    result.count = static_cast<int>(nodes.size());
    return result;
}

}  // namespace

std::vector<std::byte> Document::AppendOutlinesUpdate(
        const std::vector<std::byte>& working) const {
    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0) return working;
    const auto* catalog = FindPageObj(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return working;

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    foundation::objects::Dict updated_catalog = *catalog_dict;
    for (auto it = updated_catalog.entries.begin();
         it != updated_catalog.entries.end();) {
        if (it->first == "Outlines")
            it = updated_catalog.entries.erase(it);
        else
            ++it;
    }

    if (!staged_outlines_.empty()) {
        std::uint32_t maxid = 0;
        for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
        std::uint32_t next_id = std::max(trailer_bundle.size, maxid + 1);
        const std::uint32_t root_outline_id = next_id++;
        const std::vector<foundation::pages_tree::LeafPage> empty_leaves;
        const auto& leaves = tree_ ? tree_->leaves : empty_leaves;
        OutlineLevel top = BuildOutlineLevel(
            staged_outlines_, foundation::objects::Ref{root_outline_id, 0},
            next_id, dirty, leaves);

        foundation::objects::Dict root;
        {
            foundation::objects::Value tv;
            tv.v = std::string("Outlines");
            root.entries.emplace_back("Type", std::move(tv));
        }
        {
            foundation::objects::Value v;
            v.v = foundation::objects::Ref{top.first, 0};
            root.entries.emplace_back("First", std::move(v));
        }
        {
            foundation::objects::Value v;
            v.v = foundation::objects::Ref{top.last, 0};
            root.entries.emplace_back("Last", std::move(v));
        }
        {
            foundation::objects::Value v;
            v.v = static_cast<std::int64_t>(
                CountOutlineTotal(staged_outlines_));
            root.entries.emplace_back("Count", std::move(v));
        }
        foundation::pdf_writer_incremental::DirtyObject rd;
        rd.id = root_outline_id;
        rd.generation = 0;
        rd.value.v = std::move(root);
        dirty.push_back(std::move(rd));

        foundation::objects::Value ov;
        ov.v = foundation::objects::Ref{root_outline_id, 0};
        updated_catalog.entries.emplace_back("Outlines", std::move(ov));
    }

    foundation::pdf_writer_incremental::DirtyObject cd;
    cd.id = trailer_bundle.root_id;
    cd.generation = catalog->generation;
    cd.value.v = std::move(updated_catalog);
    dirty.push_back(std::move(cd));

    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

// ===== Text stamps (content-stream writer) ===================================

int Document::PageCountInternal() const {
    return tree_ ? static_cast<int>(tree_->leaves.size()) : 0;
}
double Document::PageHeightInternal(std::size_t leaf) const {
    return (tree_ && leaf < tree_->leaves.size())
               ? tree_->leaves[leaf].height
               : 0.0;
}
double Document::PageWidthInternal(std::size_t leaf) const {
    return (tree_ && leaf < tree_->leaves.size())
               ? tree_->leaves[leaf].width
               : 0.0;
}

namespace {

std::string FmtNum(double v) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.2f", v);
    return buf;
}

// Escape a string for a PDF content-stream literal: ( ) \ get
// backslash-escaped; non-ASCII bytes are dropped (v1 ASCII text).
std::string EscapeContentLiteral(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        const unsigned char u = static_cast<unsigned char>(c);
        if (c == '\\' || c == '(' || c == ')') {
            out.push_back('\\');
            out.push_back(c);
        } else if (u >= 0x20 && u < 0x7F) {
            out.push_back(c);
        }
    }
    return out;
}

// Resolve a Value that is a Dict or a Ref-to-Dict into a copy of the
// dict (empty if neither).
foundation::objects::Dict ResolveDictCopy(
        const foundation::objects::Value& v,
        const foundation::objects::Dump& dump) {
    if (auto* d = std::get_if<foundation::objects::Dict>(&v.v)) return *d;
    if (auto* r = std::get_if<foundation::objects::Ref>(&v.v)) {
        if (const auto* obj = FindPageObj(dump, r->id)) {
            if (auto* d =
                    std::get_if<foundation::objects::Dict>(&obj->value.v))
                return *d;
        }
    }
    return {};
}

// The name of a check box / radio widget's "on" appearance state: the first
// /AP /N key other than /Off. Falls back to "Yes" (what this library writes)
// when the widget has no state dictionary.
std::string WidgetOnState(const foundation::objects::Dict& widget,
                          const foundation::objects::Dump& dump) {
    const auto* apv = DictGet(widget, "AP");
    if (apv == nullptr) return "Yes";
    const foundation::objects::Dict ap = ResolveDictCopy(*apv, dump);
    const auto* nv = DictGet(ap, "N");
    if (nv == nullptr) return "Yes";
    const foundation::objects::Dict n = ResolveDictCopy(*nv, dump);
    for (const auto& kv : n.entries)
        if (kv.first != "Off") return kv.first;
    return "Yes";
}

// Header of a /Type /XObject /Subtype /Form appearance stream with a /BBox of
// [0 0 w h] and a single Type1 font resource `font_key` -> `base_font`.
foundation::objects::Dict MakeAppearanceHeader(double w, double h,
                                               const char* font_key,
                                               const char* base_font) {
    namespace fo = foundation::objects;
    auto dict_v = [](fo::Dict dd) { fo::Value v; v.v = std::move(dd); return v; };
    fo::Dict font_inner;
    font_inner.entries.emplace_back("Type", PageNameValue("Font"));
    font_inner.entries.emplace_back("Subtype", PageNameValue("Type1"));
    font_inner.entries.emplace_back("BaseFont", PageNameValue(base_font));
    fo::Dict fonts;
    fonts.entries.emplace_back(font_key, dict_v(std::move(font_inner)));
    fo::Dict resources;
    resources.entries.emplace_back("Font", dict_v(std::move(fonts)));
    fo::Array bbox;
    for (double dv : {0.0, 0.0, w, h}) {
        fo::Value v; v.v = dv; bbox.items.push_back(std::move(v));
    }
    fo::Dict header;
    header.entries.emplace_back("Type", PageNameValue("XObject"));
    header.entries.emplace_back("Subtype", PageNameValue("Form"));
    { fo::Value v; v.v = std::int64_t{1};
      header.entries.emplace_back("FormType", std::move(v)); }
    { fo::Value v; v.v = std::move(bbox);
      header.entries.emplace_back("BBox", std::move(v)); }
    header.entries.emplace_back("Resources", dict_v(std::move(resources)));
    return header;
}


}  // namespace

void Document::ApplyTextStamps(const std::vector<TextStampReq>& stamps) {
    if (stamps.empty() || !tree_) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);

    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(trailer_bundle.size, maxid + 1);

    // Shared Helvetica font object (/AspHelv in each page's /Font).
    const std::uint32_t font_id = next++;
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    {
        foundation::objects::Dict font;
        font.entries.emplace_back("Type", PageNameValue("Font"));
        font.entries.emplace_back("Subtype", PageNameValue("Type1"));
        font.entries.emplace_back("BaseFont", PageNameValue("Helvetica"));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(font);
        dirty.push_back(std::move(d));
    }

    // Group stamps by leaf, in leaf order.
    std::vector<std::size_t> leaves_order;
    for (const auto& s : stamps) {
        if (std::find(leaves_order.begin(), leaves_order.end(), s.leaf) ==
            leaves_order.end())
            leaves_order.push_back(s.leaf);
    }

    // Content-stream bodies must outlive the AppendIncremental call
    // (Stream.body is a non-owning span).
    std::vector<std::vector<std::byte>> bodies;
    bodies.reserve(leaves_order.size());

    for (std::size_t leaf : leaves_order) {
        if (leaf >= tree_->leaves.size()) continue;
        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj
                ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                : nullptr;
        if (page_dict == nullptr) continue;

        // Each stamp is a marked-content block PdfContentEditor can find,
        // move (cm), hide (empty clip) or delete:
        //   /AspStamp <</StampId n /X x /Y y /Dx 0 /Dy 0 /Hidden false>> BDC
        //   q 1 0 0 1 0 0 cm
        //   BT ... ET
        //   Q EMC
        std::string body;
        for (const auto& s : stamps) {
            if (s.leaf != leaf) continue;
            body += "/AspStamp <</StampId " + std::to_string(s.stamp_id) +
                    " /X " + FmtNum(s.x) + " /Y " + FmtNum(s.y) +
                    " /Dx 0 /Dy 0 /Hidden false>> BDC q 1 0 0 1 0 0 cm\n";
            body += "BT /AspHelv " + FmtNum(s.size) + " Tf " +
                    FmtNum(s.x) + " " + FmtNum(s.y) + " Td (" +
                    EscapeContentLiteral(s.text) + ") Tj ET\n";
            body += "Q EMC\n";
        }
        std::vector<std::byte> body_bytes;
        body_bytes.reserve(body.size());
        for (char c : body)
            body_bytes.push_back(static_cast<std::byte>(c));
        bodies.push_back(std::move(body_bytes));

        const std::uint32_t stream_id = next++;
        {
            foundation::objects::Stream sv;
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = stream_id;
            d.generation = 0;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
        }

        foundation::objects::Dict updated = *page_dict;

        // --- /Contents: append the new stream ref ---
        foundation::objects::Array contents;
        const foundation::objects::Value* existing_contents = nullptr;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Contents") existing_contents = &kv.second;
        if (existing_contents != nullptr) {
            if (auto* arr = std::get_if<foundation::objects::Array>(
                    &existing_contents->v)) {
                contents = *arr;
            } else if (std::get_if<foundation::objects::Ref>(
                           &existing_contents->v)) {
                contents.items.push_back(*existing_contents);
            }
        }
        {
            foundation::objects::Value sref;
            sref.v = foundation::objects::Ref{stream_id, 0};
            contents.items.push_back(std::move(sref));
        }
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Contents")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value cv;
            cv.v = std::move(contents);
            updated.entries.emplace_back("Contents", std::move(cv));
        }

        // --- /Resources /Font /AspHelv → font ref (inline merge) ---
        foundation::objects::Dict resources;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Resources")
                resources = ResolveDictCopy(kv.second, dump);
        foundation::objects::Dict fonts;
        for (const auto& kv : resources.entries)
            if (kv.first == "Font") fonts = ResolveDictCopy(kv.second, dump);
        for (auto it = fonts.entries.begin(); it != fonts.entries.end();) {
            if (it->first == "AspHelv")
                it = fonts.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value fref;
            fref.v = foundation::objects::Ref{font_id, 0};
            fonts.entries.emplace_back("AspHelv", std::move(fref));
        }
        for (auto it = resources.entries.begin();
             it != resources.entries.end();) {
            if (it->first == "Font")
                it = resources.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value fv;
            fv.v = std::move(fonts);
            resources.entries.emplace_back("Font", std::move(fv));
        }
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Resources")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value rv;
            rv.v = std::move(resources);
            updated.entries.emplace_back("Resources", std::move(rv));
        }

        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    pending_mediabox_.clear();
    pending_cropbox_.clear();
    pending_rotation_.clear();
    page_geom_dirty_ = false;
}

// ===== Table paragraph rendering (Page.Paragraphs) ===========================

namespace {

// ---- Paint: flat colours, constant alpha and gradient patterns -------------

// Resources one generated content stream needs for its paints: shading
// patterns (indirect objects allocated from `next`) and ExtGState alphas.
struct PaintCtx {
    std::uint32_t* next = nullptr;
    std::vector<foundation::pdf_writer_incremental::DirtyObject>* dirty = nullptr;
    std::vector<std::pair<std::string, std::uint32_t>> patterns;
    std::vector<std::pair<std::string, double>> fill_alpha;    // name -> /ca
    std::vector<std::pair<std::string, double>> stroke_alpha;  // name -> /CA
};

struct Rgba {
    double r = 0.0, g = 0.0, b = 0.0, a = 0.0;
};

}  // namespace

// Component reads for the paint helpers (Color keeps them private).
struct ColorAccess {
    static Rgba Of(const Color& c) { return {c.r_, c.g_, c.b_, c.a_}; }
};

namespace {

// Whether `c` paints anything as a fill: a gradient, or a non-transparent
// flat colour. An empty Color (the default of every BackgroundColor /
// FillColor) paints nothing.
bool HasPaint(const Color& c) {
    return c.PatternColorSpace() != nullptr || ColorAccess::Of(c).a > 0.0;
}

// A stroke colour explicitly made transparent (Color::Transparent(), or any
// alpha-0 colour other than the default empty black) suppresses the stroke.
bool IsExplicitlyTransparent(const Color& c) {
    const Rgba v = ColorAccess::Of(c);
    return c.PatternColorSpace() == nullptr && v.a <= 0.0 &&
           (v.r != 0.0 || v.g != 0.0 || v.b != 0.0);
}

// Colour component with up to 4 decimals (FmtNum's 2 would shift a 0..255
// channel by up to 1.3 levels).
std::string ColorNum(double v) {
    char buf[32];
    std::snprintf(buf, sizeof buf, "%.4f", std::clamp(v, 0.0, 1.0));
    std::string s = buf;
    while (!s.empty() && s.back() == '0') s.pop_back();
    if (!s.empty() && s.back() == '.') s.pop_back();
    return s;
}

std::string RgbTriple(const Rgba& v) {
    return ColorNum(v.r) + " " + ColorNum(v.g) + " " + ColorNum(v.b);
}

std::string AlphaGs(PaintCtx& ctx, double alpha, bool stroke) {
    if (alpha >= 1.0 || alpha < 0.0) return {};
    auto& list = stroke ? ctx.stroke_alpha : ctx.fill_alpha;
    const int pct = static_cast<int>(alpha * 1000.0 + 0.5);
    const std::string name =
        std::string(stroke ? "AspSA" : "AspFA") + std::to_string(pct);
    bool have = false;
    for (const auto& kv : list) have = have || kv.first == name;
    if (!have) list.emplace_back(name, pct / 1000.0);
    return "/" + name + " gs ";
}

foundation::objects::Value NumV(double d) {
    foundation::objects::Value v;
    v.v = d;
    return v;
}

// Integer-valued entries (/PatternType, /ShadingType, /FunctionType, /N)
// must be written as integers: poppler rejects "2.0" there.
foundation::objects::Value IntV(std::int64_t i) {
    foundation::objects::Value v;
    v.v = i;
    return v;
}

foundation::objects::Value NumArrayV(std::initializer_list<double> nums) {
    foundation::objects::Array a;
    for (double d : nums) a.items.push_back(NumV(d));
    foundation::objects::Value v;
    v.v = std::move(a);
    return v;
}

// Register a shading pattern for `pcs` filling the box (x0,y0)-(x1,y1) in
// page space; returns its resource name, or "" for an unknown pattern kind.
std::string AddGradientPattern(PaintCtx& ctx,
                               const Aspose::Pdf::Drawing::PatternColorSpace& pcs,
                               double x0, double y0, double x1, double y1) {
    namespace dr = Aspose::Pdf::Drawing;
    foundation::objects::Dict sh;
    Rgba c0, c1;
    if (const auto* ax = dynamic_cast<const dr::GradientAxialShading*>(&pcs)) {
        c0 = ColorAccess::Of(ax->StartColor());
        c1 = ColorAccess::Of(ax->EndColor());
        double sx = ax->Start().X(), sy = ax->Start().Y();
        double ex = ax->End().X(), ey = ax->End().Y();
        if (sx == ex && sy == ey) {  // unset: left to right across the area
            sx = 0.0; sy = (y1 - y0) / 2.0;
            ex = x1 - x0; ey = sy;
        }
        sh.entries.emplace_back("ShadingType", IntV(2));
        sh.entries.emplace_back(
            "Coords", NumArrayV({x0 + sx, y0 + sy, x0 + ex, y0 + ey}));
    } else if (const auto* ra =
                   dynamic_cast<const dr::GradientRadialShading*>(&pcs)) {
        c0 = ColorAccess::Of(ra->StartColor());
        c1 = ColorAccess::Of(ra->EndColor());
        double sx = ra->Start().X(), sy = ra->Start().Y();
        double ex = ra->End().X(), ey = ra->End().Y();
        double r0 = ra->StartingRadius(), r1 = ra->EndingRadius();
        if (r0 == 0.0 && r1 == 0.0) {  // unset: centre out to the corners
            sx = ex = (x1 - x0) / 2.0;
            sy = ey = (y1 - y0) / 2.0;
            r1 = std::sqrt(sx * sx + sy * sy);
        }
        sh.entries.emplace_back("ShadingType", IntV(3));
        sh.entries.emplace_back(
            "Coords",
            NumArrayV({x0 + sx, y0 + sy, r0, x0 + ex, y0 + ey, r1}));
    } else {
        return {};
    }
    sh.entries.emplace_back("ColorSpace", PageNameValue("DeviceRGB"));
    {
        foundation::objects::Dict fn;
        fn.entries.emplace_back("FunctionType", IntV(2));
        fn.entries.emplace_back("Domain", NumArrayV({0.0, 1.0}));
        fn.entries.emplace_back("C0", NumArrayV({c0.r, c0.g, c0.b}));
        fn.entries.emplace_back("C1", NumArrayV({c1.r, c1.g, c1.b}));
        fn.entries.emplace_back("N", IntV(1));
        foundation::objects::Value fv;
        fv.v = std::move(fn);
        sh.entries.emplace_back("Function", std::move(fv));
    }
    {
        foundation::objects::Array ext;
        foundation::objects::Value t;
        t.v = true;
        ext.items.push_back(t);
        ext.items.push_back(t);
        foundation::objects::Value ev;
        ev.v = std::move(ext);
        sh.entries.emplace_back("Extend", std::move(ev));
    }
    foundation::objects::Dict pat;
    pat.entries.emplace_back("Type", PageNameValue("Pattern"));
    pat.entries.emplace_back("PatternType", IntV(2));
    foundation::objects::Value shv;
    shv.v = std::move(sh);
    pat.entries.emplace_back("Shading", std::move(shv));

    const std::uint32_t id = (*ctx.next)++;
    foundation::pdf_writer_incremental::DirtyObject d;
    d.id = id;
    d.generation = 0;
    d.value.v = std::move(pat);
    ctx.dirty->push_back(std::move(d));
    const std::string name = "AspGrad" + std::to_string(id);
    ctx.patterns.emplace_back(name, id);
    return name;
}

// Operators selecting `c` as the fill paint for an area spanning the page-
// space box (x0,y0)-(x1,y1) (the box positions a gradient).
std::string FillPaintOps(const Color& c, double x0, double y0, double x1,
                         double y1, PaintCtx& ctx) {
    const Rgba v = ColorAccess::Of(c);
    if (const auto& pcs = c.PatternColorSpace()) {
        const std::string name = AddGradientPattern(ctx, *pcs, x0, y0, x1, y1);
        if (!name.empty()) {
            // An alpha set on the carrier Color fades the whole gradient;
            // the default empty Color (alpha 0) means opaque.
            const std::string gs = v.a > 0.0 ? AlphaGs(ctx, v.a, false) : "";
            return gs + "/Pattern cs /" + name + " scn ";
        }
    }
    return AlphaGs(ctx, v.a, false) + RgbTriple(v) + " rg ";
}

// Stroke colour operators; the default empty Color strokes black. A
// gradient stroke uses its start colour (patterns are fills only here).
std::string StrokePaintOps(const Color& c, PaintCtx* ctx) {
    namespace dr = Aspose::Pdf::Drawing;
    Rgba v = ColorAccess::Of(c);
    if (const auto& pcs = c.PatternColorSpace()) {
        if (const auto* ax = dynamic_cast<const dr::GradientAxialShading*>(pcs.get()))
            v = ColorAccess::Of(ax->StartColor());
        else if (const auto* ra =
                     dynamic_cast<const dr::GradientRadialShading*>(pcs.get()))
            v = ColorAccess::Of(ra->StartColor());
        v.a = 1.0;
    }
    if (v.a <= 0.0) return "0 0 0 RG ";
    const std::string gs = ctx != nullptr ? AlphaGs(*ctx, v.a, true) : "";
    return gs + RgbTriple(v) + " RG ";
}

std::string DashOps(const Aspose::Pdf::GraphInfo& g) {
    if (g.DashArray().empty()) return {};
    std::string s = "[";
    for (std::size_t i = 0; i < g.DashArray().size(); ++i)
        s += (i ? " " : "") + std::to_string(g.DashArray()[i]);
    return s + "] " + std::to_string(g.DashPhase()) + " d ";
}

// Merge the patterns / alphas collected in `ctx` into `resources`.
void MergePaintResources(foundation::objects::Dict& resources,
                         const PaintCtx& ctx,
                         const foundation::objects::Dump& dump) {
    auto take = [&](const char* key) {
        foundation::objects::Dict d;
        for (auto it = resources.entries.begin(); it != resources.entries.end();) {
            if (it->first == key) {
                d = ResolveDictCopy(it->second, dump);
                it = resources.entries.erase(it);
            } else {
                ++it;
            }
        }
        return d;
    };
    if (!ctx.patterns.empty()) {
        foundation::objects::Dict pats = take("Pattern");
        for (const auto& [name, id] : ctx.patterns)
            pats.entries.emplace_back(
                name, foundation::objects::Value{foundation::objects::Ref{id, 0}});
        resources.entries.emplace_back("Pattern",
                                       foundation::objects::Value{std::move(pats)});
    }
    if (!ctx.fill_alpha.empty() || !ctx.stroke_alpha.empty()) {
        foundation::objects::Dict gss = take("ExtGState");
        auto add = [&](const std::string& name, const char* key, double a) {
            for (const auto& kv : gss.entries)
                if (kv.first == name) return;
            foundation::objects::Dict g;
            g.entries.emplace_back("Type", PageNameValue("ExtGState"));
            g.entries.emplace_back(key, NumV(a));
            gss.entries.emplace_back(name, foundation::objects::Value{std::move(g)});
        };
        for (const auto& [n, a] : ctx.fill_alpha) add(n, "ca", a);
        for (const auto& [n, a] : ctx.stroke_alpha) add(n, "CA", a);
        resources.entries.emplace_back("ExtGState",
                                       foundation::objects::Value{std::move(gss)});
    }
}

// Append a single stroked edge when its GraphInfo has a width, in the
// edge's colour (black by default) and dash pattern.
void DrawEdge(std::string& body, const Aspose::Pdf::GraphInfo& g, double x1,
              double y1, double x2, double y2) {
    if (g.LineWidth() <= 0.0f || IsExplicitlyTransparent(g.Color())) return;
    body += "q " + FmtNum(g.LineWidth()) + " w " + StrokePaintOps(g.Color(), nullptr) +
            DashOps(g) + FmtNum(x1) + " " + FmtNum(y1) + " m " + FmtNum(x2) +
            " " + FmtNum(y2) + " l S Q\n";
}

// Emit an ellipse outline (4 cubic Béziers) into the content body.
void EmitEllipse(std::string& body, double cx, double cy, double rx,
                 double ry) {
    const double k = 0.5522847498307936;
    auto pt = [](double a, double b) {
        return FmtNum(a) + " " + FmtNum(b) + " ";
    };
    body += pt(cx + rx, cy) + "m ";
    body += pt(cx + rx, cy + k * ry) + pt(cx + k * rx, cy + ry) +
            pt(cx, cy + ry) + "c ";
    body += pt(cx - k * rx, cy + ry) + pt(cx - rx, cy + k * ry) +
            pt(cx - rx, cy) + "c ";
    body += pt(cx - rx, cy - k * ry) + pt(cx - k * rx, cy - ry) +
            pt(cx, cy - ry) + "c ";
    body += pt(cx + k * rx, cy - ry) + pt(cx + rx, cy - k * ry) +
            pt(cx + rx, cy) + "c ";
}

// Emit a rectangle path, with rounded corners when `r` > 0.
void EmitRect(std::string& body, double x, double y, double w, double h,
              double r) {
    r = std::min(r, std::min(w, h) / 2.0);
    if (r <= 0.0) {
        body += FmtNum(x) + " " + FmtNum(y) + " " + FmtNum(w) + " " +
                FmtNum(h) + " re ";
        return;
    }
    const double k = 0.5522847498307936 * r;
    auto pt = [](double a, double b) {
        return FmtNum(a) + " " + FmtNum(b) + " ";
    };
    const double x1 = x + w, y1 = y + h;
    body += pt(x + r, y) + "m " + pt(x1 - r, y) + "l ";
    body += pt(x1 - r + k, y) + pt(x1, y + r - k) + pt(x1, y + r) + "c ";
    body += pt(x1, y1 - r) + "l ";
    body += pt(x1, y1 - r + k) + pt(x1 - r + k, y1) + pt(x1 - r, y1) + "c ";
    body += pt(x + r, y1) + "l ";
    body += pt(x + r - k, y1) + pt(x, y1 - r + k) + pt(x, y1 - r) + "c ";
    body += pt(x, y + r) + "l ";
    body += pt(x, y + r - k) + pt(x + r - k, y) + pt(x + r, y) + "c h ";
}

// Render a graph's shapes (Line / Rectangle / Circle / Ellipse), offset by
// the graph's placement. Each shape's GraphInfo gives the stroke (colour,
// width, dash; black 1 pt by default) and an optional fill — a flat colour,
// a translucent one, or a gradient. A shape with a fill and LineWidth 0 is
// filled without an outline.
void DrawGraphShapes(std::string& body,
                     const Aspose::Pdf::Drawing::Graph& graph, PaintCtx& ctx) {
    namespace dr = Aspose::Pdf::Drawing;
    const double gx = graph.Left();
    const double gy = graph.Top();
    for (const auto& sp : graph.Shapes()) {
        if (sp == nullptr) continue;
        const Aspose::Pdf::GraphInfo& gi = sp->GraphInfo();
        std::string path;
        double bx0 = 0, by0 = 0, bx1 = 0, by1 = 0;
        bool closed = true;
        if (const auto* ln = dynamic_cast<const dr::Line*>(sp.get())) {
            const auto& p = ln->PositionArray();
            for (std::size_t i = 0; i + 1 < p.size(); i += 2)
                path += FmtNum(gx + p[i]) + " " + FmtNum(gy + p[i + 1]) +
                        (i == 0 ? " m " : " l ");
            closed = false;
        } else if (const auto* rc = dynamic_cast<const dr::Rectangle*>(sp.get())) {
            bx0 = gx + rc->Left();
            by0 = gy + rc->Bottom();
            bx1 = bx0 + rc->Width();
            by1 = by0 + rc->Height();
            EmitRect(path, bx0, by0, rc->Width(), rc->Height(),
                     rc->RoundedCornerRadius());
        } else if (const auto* ci = dynamic_cast<const dr::Circle*>(sp.get())) {
            const double cx = gx + ci->PosX(), cy = gy + ci->PosY();
            const double r = ci->Radius();
            bx0 = cx - r; by0 = cy - r; bx1 = cx + r; by1 = cy + r;
            EmitEllipse(path, cx, cy, r, r);
        } else if (const auto* el = dynamic_cast<const dr::Ellipse*>(sp.get())) {
            bx0 = gx + el->Left();
            by0 = gy + el->Bottom();
            bx1 = bx0 + el->Width();
            by1 = by0 + el->Height();
            EmitEllipse(path, (bx0 + bx1) / 2.0, (by0 + by1) / 2.0,
                        el->Width() / 2.0, el->Height() / 2.0);
        } else {
            continue;
        }
        if (path.empty()) continue;
        const bool fill = closed && HasPaint(gi.FillColor());
        const bool stroke = !IsExplicitlyTransparent(gi.Color()) &&
                            !(fill && gi.LineWidth() <= 0.0f);
        if (!fill && !stroke) continue;
        std::string ops = "q ";
        if (stroke) {
            const double w = gi.LineWidth() > 0 ? gi.LineWidth() : 1.0;
            ops += FmtNum(w) + " w " + StrokePaintOps(gi.Color(), &ctx) + DashOps(gi);
        }
        if (fill) ops += FillPaintOps(gi.FillColor(), bx0, by0, bx1, by1, ctx);
        ops += path + (fill && stroke ? "B" : fill ? "f" : "S") + " Q\n";
        body += ops;
    }
}

double PageMediaHeight(const foundation::objects::Dict& page_dict) {
    for (const auto& kv : page_dict.entries) {
        if (kv.first != "MediaBox") continue;
        if (const auto* a =
                std::get_if<foundation::objects::Array>(&kv.second.v)) {
            if (a->items.size() >= 4) {
                const auto& v = a->items[3].v;
                if (const auto* d = std::get_if<double>(&v)) return *d;
                if (const auto* n = std::get_if<std::int64_t>(&v))
                    return static_cast<double>(*n);
            }
        }
    }
    return 792.0;
}

// Draw a FloatingBox: its background (flat colour or gradient) and border
// frame — rounded when Border().RoundedBorderRadius() is set. Placement: the
// box's Margin offsets it from the top-left (defaulting to a 72-pt inset when
// unset); its child paragraphs are not laid out.
void DrawFloatingBox(std::string& body, const Aspose::Pdf::FloatingBox& fb,
                     double page_h, PaintCtx& ctx) {
    const double w = fb.Width();
    const double h = fb.Height();
    if (w <= 0.0 || h <= 0.0) return;
    const auto& m = fb.Margin();
    const double x = m.Left() > 0.0 ? m.Left() : 72.0;
    const double top = page_h - (m.Top() > 0.0 ? m.Top() : 72.0);
    const double bottom = top - h;
    const double right = x + w;
    const Aspose::Pdf::BorderInfo& b = fb.Border();
    const double radius = b.RoundedBorderRadius();
    if (HasPaint(fb.BackgroundColor())) {
        body += "q " + FillPaintOps(fb.BackgroundColor(), x, bottom, right, top, ctx);
        EmitRect(body, x, bottom, w, h, radius);
        body += "f Q\n";
    }
    if (radius > 0.0) {
        // A rounded frame is one path, stroked with the top edge's style.
        const Aspose::Pdf::GraphInfo& g = b.Top();
        if (g.LineWidth() > 0.0f && !IsExplicitlyTransparent(g.Color())) {
            body += "q " + FmtNum(g.LineWidth()) + " w " +
                    StrokePaintOps(g.Color(), &ctx) + DashOps(g);
            EmitRect(body, x, bottom, w, h, radius);
            body += "S Q\n";
        }
        return;
    }
    DrawEdge(body, b.Left(), x, bottom, x, top);
    DrawEdge(body, b.Right(), right, bottom, right, top);
    DrawEdge(body, b.Top(), x, top, right, top);
    DrawEdge(body, b.Bottom(), x, bottom, right, bottom);
}

// Forward declaration — defined with the image-embed helpers further down;
// used by the table renderer for cell background images (C-6).
bool DecodeImageForXObject(const std::vector<std::byte>& file_bytes, int& w,
                           int& h, std::vector<std::byte>& body,
                           const char*& filter, const char*& colorspace);

}  // namespace

std::vector<std::byte> Document::AppendParagraphsUpdate(
        const std::vector<std::byte>& working) const {
    bool any = false;
    for (const auto& slot : page_paragraphs_)
        if (slot && slot->Count() > 0) any = true;
    for (const auto& bg : page_backgrounds_)
        if (bg && HasPaint(*bg)) any = true;
    if (!any || !tree_) return working;

    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tb;
    foundation::objects::Dump dump;
    try {
        tb = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }

    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(tb.size, maxid + 1);
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    // Shared Helvetica font (/AspHelv).
    const std::uint32_t font_id = next++;
    {
        foundation::objects::Dict font;
        font.entries.emplace_back("Type", PageNameValue("Font"));
        font.entries.emplace_back("Subtype", PageNameValue("Type1"));
        font.entries.emplace_back("BaseFont", PageNameValue("Helvetica"));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(font);
        dirty.push_back(std::move(d));
    }

    // Continuation pages created for broken tables: their refs accumulate
    // here and are appended to the /Pages root /Kids in one update below.
    const std::uint32_t paras_root_id = FindPagesRootId(dump, tb.root_id);
    std::vector<foundation::objects::Value> continuation_kids;

    // Further Standard-14 fonts for table cell text (base name -> object),
    // created on first use; /AspHelv above stays the default.
    std::map<std::string, std::uint32_t> std_fonts;
    auto fontRes = [&](const std::string& base,
                       std::vector<std::pair<std::string, std::uint32_t>>& used)
        -> std::string {
        if (base == "Helvetica") return "AspHelv";
        auto it = std_fonts.find(base);
        if (it == std_fonts.end()) {
            const std::uint32_t id = next++;
            foundation::objects::Dict font;
            font.entries.emplace_back("Type", PageNameValue("Font"));
            font.entries.emplace_back("Subtype", PageNameValue("Type1"));
            font.entries.emplace_back("BaseFont", PageNameValue(base.c_str()));
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = id;
            d.generation = 0;
            d.value.v = std::move(font);
            dirty.push_back(std::move(d));
            it = std_fonts.emplace(base, id).first;
        }
        std::string name = "AspF";
        for (char c : base)
            if (std::isalnum(static_cast<unsigned char>(c))) name += c;
        bool have = false;
        for (const auto& u : used) have = have || u.first == name;
        if (!have) used.emplace_back(name, it->second);
        return name;
    };
    auto mergeFonts = [&](foundation::objects::Dict& fonts,
                          const std::vector<std::pair<std::string, std::uint32_t>>& used) {
        for (const auto& [name, id] : used) {
            for (auto it = fonts.entries.begin(); it != fonts.entries.end();)
                it = it->first == name ? fonts.entries.erase(it) : it + 1;
            fonts.entries.emplace_back(
                name, foundation::objects::Value{foundation::objects::Ref{id, 0}});
        }
    };

    std::vector<std::vector<std::byte>> bodies;
    const std::size_t leaf_count =
        std::max(page_paragraphs_.size(), page_backgrounds_.size());
    static const Aspose::Pdf::Paragraphs kNoParagraphs;
    for (std::size_t leaf = 0; leaf < leaf_count; ++leaf) {
        const Aspose::Pdf::Color* background =
            leaf < page_backgrounds_.size() && page_backgrounds_[leaf] &&
                    HasPaint(*page_backgrounds_[leaf])
                ? page_backgrounds_[leaf].get()
                : nullptr;
        const Aspose::Pdf::Paragraphs* slot =
            leaf < page_paragraphs_.size() && page_paragraphs_[leaf]
                ? page_paragraphs_[leaf].get()
                : &kNoParagraphs;
        if (slot->Count() == 0 && background == nullptr) continue;
        if (leaf >= tree_->leaves.size()) continue;
        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                     : nullptr;
        if (page_dict == nullptr) continue;
        // The page box: a SetPageSize / MediaBox staged in this session
        // (applied by a later pass) wins over the saved one.
        double mb[4] = {0.0, 0.0, 612.0, PageMediaHeight(*page_dict)};
        for (const auto& kv : page_dict->entries) {
            if (kv.first != "MediaBox") continue;
            if (const auto* a = std::get_if<foundation::objects::Array>(&kv.second.v)) {
                for (std::size_t i = 0; i < 4 && i < a->items.size(); ++i) {
                    if (const auto* d = std::get_if<double>(&a->items[i].v)) mb[i] = *d;
                    else if (const auto* n = std::get_if<std::int64_t>(&a->items[i].v))
                        mb[i] = static_cast<double>(*n);
                }
            }
        }
        if (auto it = pending_mediabox_.find(leaf); it != pending_mediabox_.end())
            for (int i = 0; i < 4; ++i) mb[i] = it->second[static_cast<std::size_t>(i)];
        const double page_h = mb[3];

        // `body` is drawn over the page's existing content; `under` (the
        // page background, then graphs / boxes with a negative ZIndex) is
        // drawn beneath it.
        std::string body;
        std::string under;
        std::string page_bg;  // own stream: stays the bottom layer
        PaintCtx pctx;
        pctx.next = &next;
        pctx.dirty = &dirty;
        std::vector<std::pair<std::string, std::uint32_t>> page_fonts;
        if (background != nullptr) {
            page_bg += "q " + FillPaintOps(*background, mb[0], mb[1], mb[2], mb[3], pctx) +
                     FmtNum(mb[0]) + " " + FmtNum(mb[1]) + " " + FmtNum(mb[2] - mb[0]) +
                     " " + FmtNum(mb[3] - mb[1]) + " re f Q\n";
        }
        // Image XObjects created for cell backgrounds on this page (name→id),
        // merged into the page's /Resources /XObject below.
        std::vector<std::pair<std::string, std::uint32_t>> page_xobjs;
        for (int pi = 1; pi <= slot->Count(); ++pi) {
            if (const auto* graph =
                    dynamic_cast<const Aspose::Pdf::Drawing::Graph*>(
                        &(*slot)[pi])) {
                DrawGraphShapes(graph->ZIndex() < 0 ? under : body, *graph, pctx);
                continue;
            }
            if (const auto* fb = dynamic_cast<const Aspose::Pdf::FloatingBox*>(
                    &(*slot)[pi])) {
                DrawFloatingBox(fb->ZIndex() < 0 ? under : body, *fb, page_h, pctx);
                continue;
            }
            const auto* table = dynamic_cast<const Table*>(&(*slot)[pi]);
            if (table == nullptr) continue;

            const double x = table->Left() != 0.0f ? table->Left() : 72.0;
            const double y_top =
                table->Top() != 0.0f ? table->Top() : page_h - 72.0;
            std::vector<double> cols;
            {
                std::istringstream iss(table->ColumnWidths());
                double w;
                while (iss >> w) cols.push_back(w);
            }
            const double pad = 2.0;
            double fs = table->DefaultCellTextState().FontSize();
            if (fs <= 0.0f) fs = 10.0;
            const double bottom_margin = 72.0;

            const Rows& rows = table->Rows();
            const int row_count = rows.Count();
            const int rep = std::max(
                0, std::min(table->RepeatingRowsCount(), row_count));

            auto rowHeight = [&](int ri) {
                const Row& row = rows[ri];
                return row.FixedRowHeight() > 0.0
                           ? row.FixedRowHeight()
                           : std::max(row.MinRowHeight(), fs * 1.4 + 2.0 * pad);
            };
            // Resolve a cell's background-image bytes: the in-memory bytes
            // (BackgroundImage) take precedence over a file path
            // (BackgroundImageFile).
            auto cellImageBytes =
                [&](const Cell& cell) -> std::vector<std::byte> {
                if (!cell.background_image_.empty())
                    return cell.background_image_;
                if (cell.background_image_file_.empty())
                    return {};
                std::ifstream f(cell.background_image_file_, std::ios::binary);
                if (!f) return {};
                const std::string raw(
                    (std::istreambuf_iterator<char>(f)),
                    std::istreambuf_iterator<char>());
                std::vector<std::byte> b(raw.size());
                for (std::size_t i = 0; i < raw.size(); ++i)
                    b[i] = static_cast<std::byte>(
                        static_cast<unsigned char>(raw[i]));
                return b;
            };

            // Draw row `ri` with its top edge at `rowTop` into `target`;
            // widen `maxRight`; return the row height. When `xobjs` is
            // non-null, cell background images are embedded as XObjects and
            // their (name, id) recorded for the page-resource merge.
            double table_w = 0.0;
            for (double w : cols) table_w += w;
            auto drawRow =
                [&](std::string& target, int ri, double rowTop,
                    double& maxRight,
                    std::vector<std::pair<std::string, std::uint32_t>>* xobjs,
                    PaintCtx& rctx,
                    std::vector<std::pair<std::string, std::uint32_t>>& fonts_used)
                -> double {
                const Row& row = rows[ri];
                const Cells& cs = row.Cells();
                const double row_h = rowHeight(ri);
                double cl = x;
                int col = 0;
                for (int ci = 1; ci <= cs.Count(); ++ci) {
                    const Cell& cell = cs[ci];
                    const int span_n = std::max(1, cell.ColSpan());
                    double cw = 0.0;
                    for (int k = 0; k < span_n; ++k) {
                        cw += (col + k < static_cast<int>(cols.size()))
                                  ? cols[static_cast<std::size_t>(col + k)]
                                  : 80.0;
                    }
                    const double cb = rowTop - row_h;
                    // Background colour / gradient: the cell's, else the
                    // row's, else the table's. Row and table gradients span
                    // the row, not each cell.
                    {
                        const Aspose::Pdf::Color* bg = nullptr;
                        double gx0 = cl, gx1 = cl + cw;
                        if (HasPaint(cell.BackgroundColor())) {
                            bg = &cell.BackgroundColor();
                        } else if (HasPaint(row.BackgroundColor())) {
                            bg = &row.BackgroundColor();
                            gx0 = x; gx1 = x + std::max(table_w, cw);
                        } else if (HasPaint(table->BackgroundColor())) {
                            bg = &table->BackgroundColor();
                            gx0 = x; gx1 = x + std::max(table_w, cw);
                        }
                        if (bg != nullptr)
                            target += "q " + FillPaintOps(*bg, gx0, cb, gx1, cb + row_h, rctx) +
                                      FmtNum(cl) + " " + FmtNum(cb) + " " + FmtNum(cw) +
                                      " " + FmtNum(row_h) + " re f Q\n";
                    }
                    // Background image (behind border + text).
                    if (xobjs != nullptr) {
                        const std::vector<std::byte> img = cellImageBytes(cell);
                        int iw = 0, ih = 0;
                        std::vector<std::byte> ibody;
                        const char* ifilter = nullptr;
                        const char* icolor = "DeviceRGB";
                        if (!img.empty() &&
                            DecodeImageForXObject(img, iw, ih, ibody, ifilter,
                                                  icolor)) {
                            const std::string iname =
                                "CellImg" + std::to_string(xobjs->size());
                            const std::uint32_t img_id = next++;
                            foundation::objects::Stream sv;
                            sv.header.entries.emplace_back(
                                "Type", PageNameValue("XObject"));
                            sv.header.entries.emplace_back(
                                "Subtype", PageNameValue("Image"));
                            auto numE = [&](const char* k, int v) {
                                foundation::objects::Value vv;
                                vv.v = static_cast<std::int64_t>(v);
                                sv.header.entries.emplace_back(k,
                                                               std::move(vv));
                            };
                            numE("Width", iw);
                            numE("Height", ih);
                            sv.header.entries.emplace_back(
                                "ColorSpace", PageNameValue(icolor));
                            numE("BitsPerComponent", 8);
                            sv.header.entries.emplace_back(
                                "Filter", PageNameValue(ifilter));
                            bodies.push_back(std::move(ibody));
                            sv.body = std::span<const std::byte>(
                                bodies.back().data(), bodies.back().size());
                            foundation::pdf_writer_incremental::DirtyObject d;
                            d.id = img_id;
                            d.generation = 0;
                            d.value.v = std::move(sv);
                            dirty.push_back(std::move(d));
                            xobjs->emplace_back(iname, img_id);
                            target += "q " + FmtNum(cw) + " 0 0 " +
                                      FmtNum(row_h) + " " + FmtNum(cl) + " " +
                                      FmtNum(cb) + " cm /" + iname + " Do Q\n";
                        }
                    }
                    if (!cell.IsNoBorder()) {
                        const BorderInfo& cbrd = cell.Border();
                        const bool cell_has =
                            cbrd.Left().LineWidth() > 0 ||
                            cbrd.Right().LineWidth() > 0 ||
                            cbrd.Top().LineWidth() > 0 ||
                            cbrd.Bottom().LineWidth() > 0;
                        const BorderInfo& bi =
                            cell_has ? cbrd : table->DefaultCellBorder();
                        DrawEdge(target, bi.Left(), cl, cb, cl, cb + row_h);
                        DrawEdge(target, bi.Right(), cl + cw, cb, cl + cw,
                                 cb + row_h);
                        DrawEdge(target, bi.Top(), cl, cb + row_h, cl + cw,
                                 cb + row_h);
                        DrawEdge(target, bi.Bottom(), cl, cb, cl + cw, cb);
                    }
                    if (!cell.text_.empty()) {
                        // Text state: the cell's, else the row's, else the
                        // table's — per property (font, size, colour).
                        const Aspose::Pdf::Text::TextState* st[3] = {
                            &cell.DefaultCellTextState(), &row.DefaultCellTextState(),
                            &table->DefaultCellTextState()};
                        double cfs = fs;
                        for (const auto* t : st)
                            if (t->FontSize() > 0.0f) { cfs = t->FontSize(); break; }
                        std::string base = "Helvetica";
                        for (const auto* t : st) {
                            std::string n = t->Font().FontName();
                            if (n.empty()) n = t->Font().BaseFont();
                            if (!n.empty() &&
                                foundation::standard14_metrics::GetDescriptor(n) != nullptr) {
                                base = n;
                                break;
                            }
                        }
                        const Aspose::Pdf::Color* fg = nullptr;
                        for (const auto* t : st)
                            if (HasPaint(t->ForegroundColor())) { fg = &t->ForegroundColor(); break; }
                        double text_w = 0.0;
                        for (char ch : cell.text_)
                            text_w += foundation::standard14_metrics::GetCharWidth(
                                          base, std::string_view(&ch, 1)) * cfs / 1000.0;
                        const auto& padding = table->DefaultCellPadding();
                        const double padl = std::max(pad, padding.Left());
                        const double padr = std::max(pad, padding.Right());
                        double tx = cl + padl;
                        if (cell.Alignment() == Aspose::Pdf::HorizontalAlignment::Center)
                            tx = cl + (cw - text_w) / 2.0;
                        else if (cell.Alignment() == Aspose::Pdf::HorizontalAlignment::Right)
                            tx = cl + cw - padr - text_w;
                        auto va = cell.VerticalAlignment();
                        // A cell left at its default (Top) follows its row.
                        if (va == Aspose::Pdf::VerticalAlignment::None ||
                            va == Aspose::Pdf::VerticalAlignment::Top)
                            va = row.VerticalAlignment();
                        double ty = cb + row_h - pad - cfs * 0.8;
                        if (va == Aspose::Pdf::VerticalAlignment::Center)
                            ty = cb + row_h / 2.0 - cfs * 0.35;
                        else if (va == Aspose::Pdf::VerticalAlignment::Bottom)
                            ty = cb + pad + cfs * 0.25;
                        const std::string fres = fontRes(base, fonts_used);
                        target += "q " + (fg != nullptr ? FillPaintOps(*fg, cl, cb, cl + cw, cb + row_h, rctx)
                                                       : std::string("0 g ")) +
                                  "BT /" + fres + " " + FmtNum(cfs) + " Tf " + FmtNum(tx) + " " +
                                  FmtNum(ty) + " Td (" + EscapeContentLiteral(cell.text_) +
                                  ") Tj ET Q\n";
                    }
                    cl += cw;
                    col += span_n;
                }
                maxRight = std::max(maxRight, cl);
                return row_h;
            };
            auto drawOuterBorder = [&](std::string& target, double segTop,
                                       double segBottom, double maxRight) {
                if (!table->IsBordersIncluded()) return;
                const BorderInfo& tbo = table->Border();
                DrawEdge(target, tbo.Left(), x, segBottom, x, segTop);
                DrawEdge(target, tbo.Right(), maxRight, segBottom, maxRight,
                         segTop);
                DrawEdge(target, tbo.Top(), x, segTop, maxRight, segTop);
                DrawEdge(target, tbo.Bottom(), x, segBottom, maxRight,
                         segBottom);
            };

            // First segment renders into the page's shared body.
            double y = y_top;
            double max_right = x;
            int ri = 1;
            for (; ri <= row_count; ++ri) {
                const double row_h = rowHeight(ri);
                if (table->IsBroken() && ri > 1 &&
                    (y - row_h) < bottom_margin)
                    break;  // overflow → continue on a new page
                drawRow(body, ri, y, max_right, &page_xobjs, pctx, page_fonts);
                y -= row_h;
            }
            drawOuterBorder(body, y_top, y, max_right);

            // Continuation pages for the remaining rows (broken tables only).
            const foundation::objects::Value* mediabox = nullptr;
            for (const auto& kv : page_dict->entries)
                if (kv.first == "MediaBox") mediabox = &kv.second;
            while (table->IsBroken() && ri <= row_count &&
                   paras_root_id != 0) {
                std::string cbody;
                PaintCtx cctx;
                cctx.next = &next;
                cctx.dirty = &dirty;
                std::vector<std::pair<std::string, std::uint32_t>> cfonts;
                double cmax_right = x;
                const double cseg_top = page_h - 72.0;
                double cy = cseg_top;
                for (int h = 1; h <= rep; ++h)
                    cy -= drawRow(cbody, h, cy, cmax_right, nullptr, cctx, cfonts);
                int rows_this_seg = 0;
                for (; ri <= row_count; ++ri) {
                    const double row_h = rowHeight(ri);
                    if (rows_this_seg > 0 && (cy - row_h) < bottom_margin)
                        break;
                    drawRow(cbody, ri, cy, cmax_right, nullptr, cctx, cfonts);
                    cy -= row_h;
                    ++rows_this_seg;
                }
                drawOuterBorder(cbody, cseg_top, cy, cmax_right);

                std::vector<std::byte> cbytes;
                cbytes.reserve(cbody.size());
                for (char ch : cbody)
                    cbytes.push_back(static_cast<std::byte>(ch));
                bodies.push_back(std::move(cbytes));
                const std::uint32_t cstream_id = next++;
                {
                    foundation::objects::Stream sv;
                    sv.body = std::span<const std::byte>(bodies.back().data(),
                                                         bodies.back().size());
                    foundation::pdf_writer_incremental::DirtyObject d;
                    d.id = cstream_id;
                    d.generation = 0;
                    d.value.v = std::move(sv);
                    dirty.push_back(std::move(d));
                }
                const std::uint32_t cpage_id = next++;
                {
                    foundation::objects::Dict pg;
                    pg.entries.emplace_back("Type", PageNameValue("Page"));
                    pg.entries.emplace_back(
                        "Parent", foundation::objects::Value{
                                      foundation::objects::Ref{paras_root_id,
                                                               0}});
                    if (mediabox != nullptr)
                        pg.entries.emplace_back("MediaBox", *mediabox);
                    pg.entries.emplace_back(
                        "Contents", foundation::objects::Value{
                                        foundation::objects::Ref{cstream_id,
                                                                 0}});
                    foundation::objects::Dict fnt;
                    fnt.entries.emplace_back(
                        "AspHelv", foundation::objects::Value{
                                       foundation::objects::Ref{font_id, 0}});
                    mergeFonts(fnt, cfonts);
                    foundation::objects::Dict res;
                    res.entries.emplace_back(
                        "Font", foundation::objects::Value{std::move(fnt)});
                    MergePaintResources(res, cctx, dump);
                    pg.entries.emplace_back(
                        "Resources", foundation::objects::Value{std::move(res)});
                    foundation::pdf_writer_incremental::DirtyObject d;
                    d.id = cpage_id;
                    d.generation = 0;
                    d.value.v = std::move(pg);
                    dirty.push_back(std::move(d));
                }
                continuation_kids.push_back(foundation::objects::Value{
                    foundation::objects::Ref{cpage_id, 0}});
            }
        }
        if (body.empty() && under.empty() && page_bg.empty()) continue;

        auto addStream = [&](const std::string& text) -> std::uint32_t {
            std::vector<std::byte> bytes;
            bytes.reserve(text.size());
            for (char c : text) bytes.push_back(static_cast<std::byte>(c));
            bodies.push_back(std::move(bytes));
            const std::uint32_t id = next++;
            foundation::objects::Stream sv;
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = id;
            d.generation = 0;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
            return id;
        };
        // The page's existing content runs between `under` (prepended) and
        // `body` (appended); every generated shape is its own q ... Q.
        const std::uint32_t bg_id = page_bg.empty() ? 0 : addStream(page_bg);
        if (bg_id != 0) page_background_streams_.insert(bg_id);
        const std::uint32_t under_id = under.empty() ? 0 : addStream(under);
        const std::uint32_t stream_id = body.empty() ? 0 : addStream(body);

        foundation::objects::Dict updated = *page_dict;
        foundation::objects::Array contents;
        const foundation::objects::Value* existing = nullptr;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Contents") existing = &kv.second;
        if (existing != nullptr) {
            if (auto* arr =
                    std::get_if<foundation::objects::Array>(&existing->v))
                contents = *arr;
            else if (std::get_if<foundation::objects::Ref>(&existing->v))
                contents.items.push_back(*existing);
        }
        if (under_id != 0)
            contents.items.insert(
                contents.items.begin(),
                foundation::objects::Value{foundation::objects::Ref{under_id, 0}});
        if (bg_id != 0)
            contents.items.insert(
                contents.items.begin(),
                foundation::objects::Value{foundation::objects::Ref{bg_id, 0}});
        if (stream_id != 0)
            contents.items.push_back(
                foundation::objects::Value{foundation::objects::Ref{stream_id, 0}});
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Contents")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        updated.entries.emplace_back(
            "Contents", foundation::objects::Value{std::move(contents)});

        foundation::objects::Dict resources;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Resources")
                resources = ResolveDictCopy(kv.second, dump);
        foundation::objects::Dict fonts;
        for (const auto& kv : resources.entries)
            if (kv.first == "Font") fonts = ResolveDictCopy(kv.second, dump);
        for (auto it = fonts.entries.begin(); it != fonts.entries.end();) {
            if (it->first == "AspHelv")
                it = fonts.entries.erase(it);
            else
                ++it;
        }
        fonts.entries.emplace_back(
            "AspHelv", foundation::objects::Value{
                           foundation::objects::Ref{font_id, 0}});
        mergeFonts(fonts, page_fonts);
        for (auto it = resources.entries.begin();
             it != resources.entries.end();) {
            if (it->first == "Font")
                it = resources.entries.erase(it);
            else
                ++it;
        }
        resources.entries.emplace_back(
            "Font", foundation::objects::Value{std::move(fonts)});

        MergePaintResources(resources, pctx, dump);

        // Merge cell-background image XObjects into /Resources /XObject.
        if (!page_xobjs.empty()) {
            foundation::objects::Dict xobjects;
            for (const auto& kv : resources.entries)
                if (kv.first == "XObject")
                    xobjects = ResolveDictCopy(kv.second, dump);
            for (const auto& [name, id] : page_xobjs)
                xobjects.entries.emplace_back(
                    name, foundation::objects::Value{
                              foundation::objects::Ref{id, 0}});
            for (auto it = resources.entries.begin();
                 it != resources.entries.end();) {
                if (it->first == "XObject")
                    it = resources.entries.erase(it);
                else
                    ++it;
            }
            resources.entries.emplace_back(
                "XObject", foundation::objects::Value{std::move(xobjects)});
        }

        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Resources")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        updated.entries.emplace_back(
            "Resources", foundation::objects::Value{std::move(resources)});

        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    // Link the broken-table continuation pages into the /Pages root.
    if (!continuation_kids.empty() && paras_root_id != 0) {
        const auto* root_obj = FindPageObj(dump, paras_root_id);
        const auto* root_dict =
            root_obj
                ? std::get_if<foundation::objects::Dict>(&root_obj->value.v)
                : nullptr;
        if (root_dict != nullptr) {
            foundation::objects::Array kids;
            std::int64_t count = 0;
            for (const auto& kv : root_dict->entries) {
                if (kv.first == "Kids") {
                    if (auto* a =
                            std::get_if<foundation::objects::Array>(&kv.second.v))
                        kids = *a;
                } else if (kv.first == "Count") {
                    if (auto* n = std::get_if<std::int64_t>(&kv.second.v))
                        count = *n;
                }
            }
            for (auto& ref : continuation_kids)
                kids.items.push_back(std::move(ref));
            count += static_cast<std::int64_t>(continuation_kids.size());

            foundation::objects::Dict updated_root = *root_dict;
            for (auto it = updated_root.entries.begin();
                 it != updated_root.entries.end();) {
                if (it->first == "Kids" || it->first == "Count")
                    it = updated_root.entries.erase(it);
                else
                    ++it;
            }
            updated_root.entries.emplace_back(
                "Kids", foundation::objects::Value{std::move(kids)});
            {
                foundation::objects::Value cv;
                cv.v = count;
                updated_root.entries.emplace_back("Count", std::move(cv));
            }
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = paras_root_id;
            d.generation = root_obj->generation;
            d.value.v = std::move(updated_root);
            dirty.push_back(std::move(d));
        }
    }

    if (dirty.size() <= 1) return working;  // only the font — no tables drawn
    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

// ===== Content-stream text replace ===========================================

namespace {

bool StreamIsFlate(const foundation::objects::Dict& header) {
    for (const auto& kv : header.entries) {
        if (kv.first != "Filter") continue;
        if (auto* n = std::get_if<std::string>(&kv.second.v))
            return *n == "FlateDecode";
        if (auto* a = std::get_if<foundation::objects::Array>(&kv.second.v)) {
            for (const auto& it : a->items)
                if (auto* nn = std::get_if<std::string>(&it.v))
                    if (*nn == "FlateDecode") return true;
        }
    }
    return false;
}

// Replace every occurrence of `needle` with `repl` in `data`; returns
// the count.
int ReplaceAllBytes(std::vector<std::byte>& data, const std::string& needle,
                    const std::string& repl) {
    if (needle.empty()) return 0;
    std::string s(reinterpret_cast<const char*>(data.data()), data.size());
    int count = 0;
    std::string::size_type pos = 0;
    while ((pos = s.find(needle, pos)) != std::string::npos) {
        s.replace(pos, needle.size(), repl);
        pos += repl.size();
        ++count;
    }
    if (count > 0) {
        data.assign(reinterpret_cast<const std::byte*>(s.data()),
                    reinterpret_cast<const std::byte*>(s.data()) + s.size());
    }
    return count;
}

}  // namespace

int Document::ReplaceTextInContent(const std::string& src,
                                   const std::string& dest,
                                   int pageNumber1BasedOr0) {
    if (!tree_) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return 0;
    }

    // Target leaves.
    std::vector<std::size_t> leaves;
    if (pageNumber1BasedOr0 > 0) {
        if (static_cast<std::size_t>(pageNumber1BasedOr0) <=
            tree_->leaves.size())
            leaves.push_back(
                static_cast<std::size_t>(pageNumber1BasedOr0 - 1));
    } else {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
            leaves.push_back(i);
    }

    // Collect content-stream object ids from the target pages.
    std::vector<std::uint32_t> stream_ids;
    for (std::size_t leaf : leaves) {
        const auto* page_obj = FindPageObj(dump, tree_->leaves[leaf].id);
        const auto* page_dict =
            page_obj
                ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                : nullptr;
        if (page_dict == nullptr) continue;
        for (const auto& kv : page_dict->entries) {
            if (kv.first != "Contents") continue;
            if (auto* r = std::get_if<foundation::objects::Ref>(&kv.second.v))
                stream_ids.push_back(r->id);
            else if (auto* a = std::get_if<foundation::objects::Array>(
                         &kv.second.v))
                for (const auto& it : a->items)
                    if (auto* rr =
                            std::get_if<foundation::objects::Ref>(&it.v))
                        stream_ids.push_back(rr->id);
        }
    }

    const std::string needle = "(" + src + ")";
    const std::string repl = "(" + dest + ")";
    int total = 0;
    std::vector<std::vector<std::byte>> bodies;
    bodies.reserve(stream_ids.size());
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    for (std::uint32_t sid : stream_ids) {
        const auto* obj = FindPageObj(dump, sid);
        const auto* stream =
            obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                : nullptr;
        if (stream == nullptr) continue;

        std::vector<std::byte> decoded;
        const bool flate = StreamIsFlate(stream->header);
        if (flate) {
            try {
                decoded = foundation::flate::Decode(stream->body);
            } catch (const std::exception&) {
                continue;
            }
        } else {
            decoded.assign(stream->body.begin(), stream->body.end());
        }

        const int n = ReplaceAllBytes(decoded, needle, repl);
        if (n == 0) continue;
        total += n;

        // Re-emit uncompressed: strip /Filter + /DecodeParms + /Length.
        foundation::objects::Dict header = stream->header;
        for (auto it = header.entries.begin(); it != header.entries.end();) {
            if (it->first == "Filter" || it->first == "DecodeParms" ||
                it->first == "Length")
                it = header.entries.erase(it);
            else
                ++it;
        }
        bodies.push_back(std::move(decoded));
        foundation::objects::Stream sv;
        sv.header = std::move(header);
        sv.body = std::span<const std::byte>(bodies.back().data(),
                                             bodies.back().size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = sid;
        d.generation = obj->generation;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return 0;
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    pending_mediabox_.clear();
    pending_cropbox_.clear();
    pending_rotation_.clear();
    page_geom_dirty_ = false;
    return total;
}

namespace {

// 3x2 affine text matrix [a b c d e f].
struct Mat { double a = 1, b = 0, c = 0, d = 1, e = 0, f = 0; };

// PDF matrix product M = A . B (row-vector convention).
Mat MatMul(const Mat& A, const Mat& B) {
    return Mat{A.a * B.a + A.b * B.c,
               A.a * B.b + A.b * B.d,
               A.c * B.a + A.d * B.c,
               A.c * B.b + A.d * B.d,
               A.e * B.a + A.f * B.c + B.e,
               A.e * B.b + A.f * B.d + B.f};
}

double NumOperand(const foundation::objects::Value& v) {
    if (const auto* d = std::get_if<double>(&v.v)) return *d;
    if (const auto* i = std::get_if<std::int64_t>(&v.v))
        return static_cast<double>(*i);
    return 0.0;
}

// Latin-1 decode a String operand's bytes.
std::string LatinDecode(const foundation::objects::String& s) {
    std::string out;
    out.reserve(s.bytes.size());
    for (auto b : s.bytes) out.push_back(static_cast<char>(b));
    return out;
}

}  // namespace

std::string Document::MarkedTextInternal(
        std::size_t leaf, const std::vector<std::array<double, 4>>& boxes) const {
    std::string out;
    bool have_prev = false;
    double prev_y = 0, prev_end = 0, prev_size = 0;
    for (const auto& show : ScanTextShowsInternal(leaf, false)) {
        const auto cps = foundation::xml::DecodeUtf8(show.text);
        const double size = show.font_size > 0 ? show.font_size : 12.0;
        const double cw = 0.5 * size;  // the extractor's per-character estimate
        const double cy = show.y + 0.3 * size;
        std::string run;
        double run_start = 0, run_end = 0;
        auto flush = [&] {
            if (run.empty()) return;
            if (have_prev) {
                if (std::abs(prev_y - show.y) > prev_size / 2) out += '\n';
                else if (run_start - prev_end > 0.2 * size) out += ' ';
            }
            out += run;
            have_prev = true;
            prev_y = show.y;
            prev_end = run_end;
            prev_size = size;
            run.clear();
        };
        for (std::size_t i = 0; i < cps.size(); ++i) {
            const double cx = show.x + (static_cast<double>(i) + 0.5) * cw;
            bool in = false;
            for (const auto& b : boxes)
                if (cx >= b[0] && cx <= b[2] && cy >= b[1] && cy <= b[3]) in = true;
            if (in) {
                if (run.empty()) run_start = show.x + static_cast<double>(i) * cw;
                foundation::xml::AppendUtf8(run, cps[i]);
                run_end = show.x + static_cast<double>(i + 1) * cw;
            } else {
                flush();
            }
        }
        flush();
    }
    // Trim the spaces a selection edge may pick up.
    while (!out.empty() && out.back() == ' ') out.pop_back();
    std::size_t lead = 0;
    while (lead < out.size() && out[lead] == ' ') ++lead;
    return out.substr(lead);
}

std::vector<Document::TextShow> Document::ScanTextShowsInternal(
        std::size_t leaf, bool allPages) const {
    std::vector<TextShow> out;
    if (!tree_) return out;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return out;
    }

    std::vector<std::size_t> leaves;
    if (allPages) {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
            leaves.push_back(i);
    } else if (leaf < tree_->leaves.size()) {
        leaves.push_back(leaf);
    }

    for (std::size_t lf : leaves) {
        const auto* page_obj = FindPageObj(dump, tree_->leaves[lf].id);
        const auto* page_dict =
            page_obj
                ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                : nullptr;
        if (page_dict == nullptr) continue;

        // Resolve a value to a dictionary (direct or through a reference).
        auto as_dict = [&](const foundation::objects::Value* v)
                -> const foundation::objects::Dict* {
            if (v == nullptr) return nullptr;
            if (const auto* d = std::get_if<foundation::objects::Dict>(&v->v)) return d;
            if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v)) {
                const auto* o = FindPageObj(dump, r->id);
                if (o == nullptr) return nullptr;
                if (const auto* d = std::get_if<foundation::objects::Dict>(&o->value.v)) return d;
                if (const auto* st = std::get_if<foundation::objects::Stream>(&o->value.v)) return &st->header;
            }
            return nullptr;
        };
        // The page's /Resources, inherited from an ancestor /Pages node
        // when the page has none (§7.7.3.4).
        const foundation::objects::Dict* page_resources = nullptr;
        {
            const foundation::objects::Dict* node = page_dict;
            for (int hops = 0; node != nullptr && hops < 32; ++hops) {
                if (const auto* rd = as_dict(DictGet(*node, "Resources"))) {
                    page_resources = rd;
                    break;
                }
                node = as_dict(DictGet(*node, "Parent"));
            }
        }

        // Walk one content stream: track the CTM (q/Q/cm), the text matrix,
        // leading and font size, and emit a TextShow per string show. A
        // `/name Do` of a Form XObject (§8.10) walks the form's stream with
        // its /Matrix and /Resources (the caller's when it has none);
        // `active` stops cycles. Occurrences of identical literals are
        // counted per stream for write-back targeting.
        std::set<std::uint32_t> active;
        std::function<void(std::uint32_t, const foundation::objects::Stream&,
                           const foundation::objects::Dict*, Mat, double, double, int)>
            scan = [&](std::uint32_t sid, const foundation::objects::Stream& stream,
                       const foundation::objects::Dict* resources, Mat ctm, double font_size,
                       double leading, int depth) {
            std::vector<std::byte> decoded;
            if (StreamIsFlate(stream.header)) {
                try {
                    decoded = foundation::flate::Decode(stream.body);
                } catch (const std::exception&) {
                    return;
                }
            } else {
                decoded.assign(stream.body.begin(), stream.body.end());
            }
            foundation::content_stream::Stream cs;
            try {
                cs = foundation::content_stream::Parse(
                    std::span<const std::byte>(decoded.data(), decoded.size()));
            } catch (const std::exception&) {
                return;
            }
            Mat tm, tlm;
            std::vector<Mat> ctm_stack;
            std::map<std::string, std::size_t> literal_seen;
            for (const auto& op : cs.operations) {
                if (op.op == "q") {
                    ctm_stack.push_back(ctm);
                } else if (op.op == "Q") {
                    if (!ctm_stack.empty()) {
                        ctm = ctm_stack.back();
                        ctm_stack.pop_back();
                    }
                } else if (op.op == "cm" && op.operands.size() >= 6) {
                    ctm = MatMul(Mat{NumOperand(op.operands[0]), NumOperand(op.operands[1]),
                                     NumOperand(op.operands[2]), NumOperand(op.operands[3]),
                                     NumOperand(op.operands[4]), NumOperand(op.operands[5])},
                                 ctm);
                } else if (op.op == "BT") {
                    tm = Mat{};
                    tlm = Mat{};
                } else if (op.op == "Tf" && op.operands.size() >= 2) {
                    font_size = NumOperand(op.operands[1]);
                } else if (op.op == "TL" && !op.operands.empty()) {
                    leading = NumOperand(op.operands[0]);
                } else if (op.op == "Td" && op.operands.size() >= 2) {
                    tlm = MatMul(Mat{1, 0, 0, 1, NumOperand(op.operands[0]),
                                     NumOperand(op.operands[1])},
                                 tlm);
                    tm = tlm;
                } else if (op.op == "TD" && op.operands.size() >= 2) {
                    leading = -NumOperand(op.operands[1]);
                    tlm = MatMul(Mat{1, 0, 0, 1, NumOperand(op.operands[0]),
                                     NumOperand(op.operands[1])},
                                 tlm);
                    tm = tlm;
                } else if (op.op == "Tm" && op.operands.size() >= 6) {
                    tlm = Mat{NumOperand(op.operands[0]), NumOperand(op.operands[1]),
                              NumOperand(op.operands[2]), NumOperand(op.operands[3]),
                              NumOperand(op.operands[4]), NumOperand(op.operands[5])};
                    tm = tlm;
                } else if (op.op == "T*") {
                    tlm = MatMul(Mat{1, 0, 0, 1, 0, -leading}, tlm);
                    tm = tlm;
                } else if ((op.op == "Tj" || op.op == "'" || op.op == "\"") &&
                           !op.operands.empty()) {
                    if (op.op != "Tj") {  // ' and " move to next line first
                        tlm = MatMul(Mat{1, 0, 0, 1, 0, -leading}, tlm);
                        tm = tlm;
                    }
                    const auto* str = std::get_if<foundation::objects::String>(
                        op.op == "\"" && op.operands.size() >= 3
                            ? &op.operands[2].v
                            : &op.operands[0].v);
                    if (str == nullptr) continue;
                    // Page-space origin of the text: Tm then the CTM. The
                    // size is scaled by any CTM scaling (forms drawn
                    // smaller or larger); Tm scaling stays out, as before.
                    const Mat trm = MatMul(tm, ctm);
                    const double scale = std::sqrt(ctm.c * ctm.c + ctm.d * ctm.d);
                    TextShow show;
                    show.text = LatinDecode(*str);
                    show.x = trm.e;
                    show.y = trm.f;
                    show.font_size = font_size * (scale > 0 ? scale : 1.0);
                    show.leaf = lf;
                    show.stream_id = sid;
                    show.occurrence = literal_seen[show.text]++;
                    out.push_back(std::move(show));
                } else if (op.op == "Do" && !op.operands.empty() && depth < 16 && resources != nullptr) {
                    const auto* name = std::get_if<std::string>(&op.operands[0].v);
                    const auto* xobjects = name ? as_dict(DictGet(*resources, "XObject")) : nullptr;
                    const auto* xv = xobjects ? DictGet(*xobjects, *name) : nullptr;
                    const auto* xr = xv ? std::get_if<foundation::objects::Ref>(&xv->v) : nullptr;
                    if (xr == nullptr || active.count(xr->id)) continue;
                    const auto* xo = FindPageObj(dump, xr->id);
                    const auto* xs = xo ? std::get_if<foundation::objects::Stream>(&xo->value.v) : nullptr;
                    if (xs == nullptr) continue;
                    const auto* sub = DictGet(xs->header, "Subtype");
                    const auto* subn = sub ? std::get_if<std::string>(&sub->v) : nullptr;
                    if (subn == nullptr || *subn != "Form") continue;
                    Mat m;
                    if (const auto* mv = DictGet(xs->header, "Matrix")) {
                        if (const auto* ma = std::get_if<foundation::objects::Array>(&mv->v);
                                ma != nullptr && ma->items.size() == 6)
                            m = Mat{NumOperand(ma->items[0]), NumOperand(ma->items[1]),
                                    NumOperand(ma->items[2]), NumOperand(ma->items[3]),
                                    NumOperand(ma->items[4]), NumOperand(ma->items[5])};
                    }
                    const auto* form_res = as_dict(DictGet(xs->header, "Resources"));
                    active.insert(xr->id);
                    scan(xr->id, *xs, form_res ? form_res : resources, MatMul(m, ctm), font_size,
                         leading, depth + 1);
                    active.erase(xr->id);
                }
            }
        };

        std::vector<std::uint32_t> stream_ids;
        for (const auto& kv : page_dict->entries) {
            if (kv.first != "Contents") continue;
            if (auto* r = std::get_if<foundation::objects::Ref>(&kv.second.v))
                stream_ids.push_back(r->id);
            else if (auto* a = std::get_if<foundation::objects::Array>(
                         &kv.second.v))
                for (const auto& it : a->items)
                    if (auto* rr =
                            std::get_if<foundation::objects::Ref>(&it.v))
                        stream_ids.push_back(rr->id);
        }
        // The page's content streams form one stream (§7.8.2): the CTM and
        // text state carry from one to the next only through q/Q balance,
        // which well-formed files keep, so each starts from identity.
        for (std::uint32_t sid : stream_ids) {
            const auto* obj = FindPageObj(dump, sid);
            const auto* stream =
                obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                    : nullptr;
            if (stream == nullptr) continue;
            scan(sid, *stream, page_resources, Mat{}, 0.0, 0.0, 0);
        }
    }
    return out;
}

void Document::RegisterTextEditInternal(const TextEdit& edit) {
    pending_text_edits_.push_back(edit);
}

void Document::ApplyRedactionInternal(std::size_t leaf,
                                      const Aspose::Pdf::Rectangle& region,
                                      const std::string& overlayText,
                                      double fontSize, int alignment) {
    const double rllx = region.LLX();
    const double rlly = region.LLY();
    const double rurx = region.URX();
    const double rury = region.URY();

    // Remove every text show whose box intersects the region so the text is
    // gone from the saved content stream — not merely painted over.
    const auto shows = ScanTextShowsInternal(leaf, false);
    for (const auto& s : shows) {
        if (s.text.empty()) continue;
        const double w = static_cast<double>(s.text.size()) * 0.5 * s.font_size;
        const double sx0 = s.x, sy0 = s.y;
        const double sx1 = s.x + w, sy1 = s.y + s.font_size;
        if (sx1 <= rllx || sx0 >= rurx || sy1 <= rlly || sy0 >= rury)
            continue;  // no overlap with the redaction region
        TextEdit e;
        e.stream_id = s.stream_id;
        e.occurrence = s.occurrence;
        e.old_literal = s.text;
        e.new_literal = "";
        RegisterTextEditInternal(e);
    }

    PendingRedaction pr;
    pr.leaf = leaf;
    pr.llx = rllx;
    pr.lly = rlly;
    pr.urx = rurx;
    pr.ury = rury;
    pr.overlay_text = overlayText;
    pr.font_size = fontSize;
    pr.alignment = alignment;
    pending_redactions_.push_back(std::move(pr));
}

std::vector<std::byte> Document::AppendRedactionsUpdate(
        const std::vector<std::byte>& working) const {
    if (pending_redactions_.empty() || !tree_) return working;

    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tb;
    foundation::objects::Dump dump;
    try {
        tb = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(tb.size, maxid + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::vector<std::byte>> bodies;
    bool uses_font = false;

    // Shared Helvetica for overlay text (/AspHelv).
    const std::uint32_t font_id = next++;
    {
        foundation::objects::Dict font;
        font.entries.emplace_back("Type", PageNameValue("Font"));
        font.entries.emplace_back("Subtype", PageNameValue("Type1"));
        font.entries.emplace_back("BaseFont", PageNameValue("Helvetica"));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(font);
        dirty.push_back(std::move(d));
    }

    // Group redactions by leaf so each page gets a single content append.
    std::set<std::size_t> leaves;
    for (const auto& pr : pending_redactions_) leaves.insert(pr.leaf);

    for (std::size_t leaf : leaves) {
        if (leaf >= tree_->leaves.size()) continue;
        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                     : nullptr;
        if (page_dict == nullptr) continue;

        std::string body;
        char buf[256];
        for (const auto& pr : pending_redactions_) {
            if (pr.leaf != leaf) continue;
            const double w = pr.urx - pr.llx;
            const double h = pr.ury - pr.lly;
            if (w <= 0.0 || h <= 0.0) continue;
            // Opaque black cover box.
            std::snprintf(buf, sizeof(buf), "q 0 0 0 rg %.2f %.2f %.2f %.2f re f Q\n",
                          pr.llx, pr.lly, w, h);
            body += buf;
            if (!pr.overlay_text.empty()) {
                double fs = pr.font_size > 0.0 ? pr.font_size
                                               : std::min(12.0, h * 0.6);
                if (fs <= 0.0) fs = 8.0;
                const double tw =
                    static_cast<double>(pr.overlay_text.size()) * 0.5 * fs;
                double tx = pr.llx + 2.0;
                if (pr.alignment == 2)  // Center
                    tx = pr.llx + (w - tw) / 2.0;
                else if (pr.alignment == 3)  // Right
                    tx = pr.urx - tw - 2.0;
                const double ty = pr.lly + (h - fs) / 2.0;
                // White text on the black box.
                std::snprintf(buf, sizeof(buf),
                              "q 1 1 1 rg BT /AspHelv %.2f Tf %.2f %.2f Td\n",
                              fs, tx, ty);
                body += buf;
                body += "(" + EscapeContentLiteral(pr.overlay_text) +
                        ") Tj ET Q\n";
                uses_font = true;
            }
        }
        if (body.empty()) continue;

        std::vector<std::byte> bb;
        bb.reserve(body.size());
        for (char c : body) bb.push_back(static_cast<std::byte>(c));
        bodies.push_back(std::move(bb));
        const std::uint32_t stream_id = next++;
        {
            foundation::objects::Stream sv;
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = stream_id;
            d.generation = 0;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
        }

        foundation::objects::Dict updated = *page_dict;
        foundation::objects::Array contents;
        const foundation::objects::Value* existing = nullptr;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Contents") existing = &kv.second;
        if (existing != nullptr) {
            if (auto* arr =
                    std::get_if<foundation::objects::Array>(&existing->v))
                contents = *arr;
            else if (std::get_if<foundation::objects::Ref>(&existing->v))
                contents.items.push_back(*existing);
        }
        contents.items.push_back(foundation::objects::Value{
            foundation::objects::Ref{stream_id, 0}});  // cover drawn last (top)
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Contents")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        updated.entries.emplace_back(
            "Contents", foundation::objects::Value{std::move(contents)});

        if (uses_font) {
            foundation::objects::Dict resources;
            for (const auto& kv : page_dict->entries)
                if (kv.first == "Resources")
                    resources = ResolveDictCopy(kv.second, dump);
            foundation::objects::Dict fonts;
            for (const auto& kv : resources.entries)
                if (kv.first == "Font")
                    fonts = ResolveDictCopy(kv.second, dump);
            for (auto it = fonts.entries.begin(); it != fonts.entries.end();) {
                if (it->first == "AspHelv")
                    it = fonts.entries.erase(it);
                else
                    ++it;
            }
            fonts.entries.emplace_back(
                "AspHelv", foundation::objects::Value{
                               foundation::objects::Ref{font_id, 0}});
            for (auto it = resources.entries.begin();
                 it != resources.entries.end();) {
                if (it->first == "Font")
                    it = resources.entries.erase(it);
                else
                    ++it;
            }
            resources.entries.emplace_back(
                "Font", foundation::objects::Value{std::move(fonts)});
            for (auto it = updated.entries.begin();
                 it != updated.entries.end();) {
                if (it->first == "Resources")
                    it = updated.entries.erase(it);
                else
                    ++it;
            }
            updated.entries.emplace_back(
                "Resources", foundation::objects::Value{std::move(resources)});
        }

        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    if (dirty.size() <= 1) return working;  // only the font
    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

std::vector<std::byte> Document::AppendTextEditsUpdate(
        const std::vector<std::byte>& working) const {
    if (pending_text_edits_.empty()) return working;
    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }

    // Group edits by stream.
    // A Form XObject drawn more than once yields one fragment per drawing
    // for the same literal; edits naming the same literal collapse into
    // the latest, so each stream literal is replaced once.
    std::map<std::uint32_t, std::vector<const TextEdit*>> by_stream;
    for (const auto& e : pending_text_edits_) {
        auto& list = by_stream[e.stream_id];
        bool replaced = false;
        for (auto& prev : list)
            if (prev->occurrence == e.occurrence && prev->old_literal == e.old_literal) {
                prev = &e;
                replaced = true;
            }
        if (!replaced) list.push_back(&e);
    }

    std::vector<std::vector<std::byte>> bodies;
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    for (auto& [sid, edits] : by_stream) {
        const auto* obj = FindPageObj(dump, sid);
        const auto* stream =
            obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                : nullptr;
        if (stream == nullptr) continue;
        std::vector<std::byte> decoded;
        if (StreamIsFlate(stream->header)) {
            try {
                decoded = foundation::flate::Decode(stream->body);
            } catch (const std::exception&) {
                continue;
            }
        } else {
            decoded.assign(stream->body.begin(), stream->body.end());
        }

        // Apply each edit: replace the occurrence-th `(old_literal)` with
        // `(new_literal)`. Later occurrences go first so a replacement does
        // not shift the count for the edits after it.
        std::stable_sort(edits.begin(), edits.end(), [](const TextEdit* x, const TextEdit* y) {
            return x->occurrence > y->occurrence;
        });
        bool changed = false;
        for (const TextEdit* e : edits) {
            const std::string needle = "(" + e->old_literal + ")";
            const std::string repl = "(" + e->new_literal + ")";
            std::string text(reinterpret_cast<const char*>(decoded.data()),
                             decoded.size());
            std::size_t pos = 0;
            std::size_t found = std::string::npos;
            for (std::size_t k = 0; k <= e->occurrence; ++k) {
                found = text.find(needle, pos);
                if (found == std::string::npos) break;
                pos = found + needle.size();
            }
            if (found == std::string::npos) continue;
            text.replace(found, needle.size(), repl);
            decoded.assign(reinterpret_cast<const std::byte*>(text.data()),
                           reinterpret_cast<const std::byte*>(text.data()) +
                               text.size());
            changed = true;
        }
        if (!changed) continue;

        foundation::objects::Dict header = stream->header;
        for (auto it = header.entries.begin(); it != header.entries.end();) {
            if (it->first == "Filter" || it->first == "DecodeParms" ||
                it->first == "Length")
                it = header.entries.erase(it);
            else
                ++it;
        }
        bodies.push_back(std::move(decoded));
        foundation::objects::Stream sv;
        sv.header = std::move(header);
        sv.body = std::span<const std::byte>(bodies.back().data(),
                                             bodies.back().size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = sid;
        d.generation = obj->generation;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return working;
    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

// ===== Images (XObject embed / extract) ======================================

namespace {

// Parse a JPEG's SOF marker → (width, height, components). Returns
// false if not a JPEG / no SOF found.
bool JpegInfo(const std::vector<std::byte>& b, int& w, int& h, int& comps) {
    if (b.size() < 4) return false;
    auto u8 = [&](std::size_t i) { return static_cast<unsigned>(b[i]); };
    if (u8(0) != 0xFF || u8(1) != 0xD8) return false;
    std::size_t i = 2;
    while (i + 4 <= b.size()) {
        if (u8(i) != 0xFF) { ++i; continue; }
        unsigned marker = u8(i + 1);
        if (marker == 0xD9 || marker == 0x01 ||
            (marker >= 0xD0 && marker <= 0xD7)) {
            i += 2;
            continue;
        }
        const std::size_t len = (u8(i + 2) << 8) | u8(i + 3);
        const bool sof =
            (marker >= 0xC0 && marker <= 0xCF) && marker != 0xC4 &&
            marker != 0xC8 && marker != 0xCC;
        if (sof && i + 9 < b.size()) {
            h = static_cast<int>((u8(i + 5) << 8) | u8(i + 6));
            w = static_cast<int>((u8(i + 7) << 8) | u8(i + 8));
            comps = static_cast<int>(u8(i + 9));
            return w > 0 && h > 0;
        }
        i += 2 + len;
    }
    return false;
}

// Collect (xobjectName, streamId) image XObjects on a page.
std::vector<std::pair<std::string, std::uint32_t>> PageImageXObjects(
        const foundation::objects::Dump& dump,
        const foundation::objects::Dict& page_dict) {
    std::vector<std::pair<std::string, std::uint32_t>> out;
    for (const auto& kv : page_dict.entries) {
        if (kv.first != "Resources") continue;
        foundation::objects::Dict res = ResolveDictCopy(kv.second, dump);
        for (const auto& rkv : res.entries) {
            if (rkv.first != "XObject") continue;
            foundation::objects::Dict xo = ResolveDictCopy(rkv.second, dump);
            for (const auto& xkv : xo.entries) {
                const auto* r =
                    std::get_if<foundation::objects::Ref>(&xkv.second.v);
                if (r == nullptr) continue;
                const auto* obj = FindPageObj(dump, r->id);
                const auto* st =
                    obj ? std::get_if<foundation::objects::Stream>(
                              &obj->value.v)
                        : nullptr;
                if (st == nullptr) continue;
                for (const auto& h : st->header.entries) {
                    if (h.first == "Subtype") {
                        if (auto* n =
                                std::get_if<std::string>(&h.second.v))
                            if (*n == "Image")
                                out.emplace_back(xkv.first, r->id);
                    }
                }
            }
        }
    }
    return out;
}

// Decode raw PNG / JPEG image-file bytes into an image-XObject stream body,
// pixel dimensions, filter name and colour space. JPEG passes through as
// DCTDecode; PNG is composited over white to RGB and FlateDecode-encoded.
// Returns false on unsupported / malformed input.
bool DecodeImageForXObject(const std::vector<std::byte>& file_bytes, int& w,
                           int& h, std::vector<std::byte>& body,
                           const char*& filter, const char*& colorspace) {
    if (file_bytes.size() < 8) return false;
    auto u8 = [&](std::size_t i) {
        return static_cast<unsigned>(file_bytes[i]);
    };
    int comps = 3;
    if (u8(0) == 0xFF && u8(1) == 0xD8) {
        if (!JpegInfo(file_bytes, w, h, comps)) return false;
        body = file_bytes;  // DCTDecode passthrough
        filter = "DCTDecode";
        colorspace = comps == 1 ? "DeviceGray"
                                : (comps == 4 ? "DeviceCMYK" : "DeviceRGB");
        return true;
    }
    if (u8(0) == 0x89 && u8(1) == 0x50 && u8(2) == 0x4E && u8(3) == 0x47) {
        foundation::png_decoder::DecodedImage img;
        try {
            img = foundation::png_decoder::Decode(
                std::span<const std::byte>(file_bytes.data(),
                                           file_bytes.size()));
        } catch (const std::exception&) {
            return false;
        }
        w = static_cast<int>(img.width);
        h = static_cast<int>(img.height);
        // Composite RGBA over white → RGB.
        std::vector<std::byte> rgb;
        rgb.reserve(static_cast<std::size_t>(w) * h * 3);
        for (std::size_t p = 0; p + 3 < img.pixels.size(); p += 4) {
            const double a = static_cast<unsigned>(img.pixels[p + 3]) / 255.0;
            for (int c = 0; c < 3; ++c) {
                const double v = static_cast<unsigned>(img.pixels[p + c]);
                const double out = v * a + 255.0 * (1.0 - a);
                rgb.push_back(static_cast<std::byte>(
                    static_cast<unsigned char>(out + 0.5)));
            }
        }
        body = foundation::flate::Encode(
            std::span<const std::byte>(rgb.data(), rgb.size()));
        filter = "FlateDecode";
        colorspace = "DeviceRGB";
        return true;
    }
    return false;
}

}  // namespace

bool Document::AddImageToPage(std::size_t leaf, const std::string& imagePath,
                              double llx, double lly, double urx, double ury) {
    std::ifstream f(imagePath, std::ios::binary);
    if (!f) return false;
    const std::string raw((std::istreambuf_iterator<char>(f)),
                          std::istreambuf_iterator<char>());
    std::vector<std::byte> file_bytes(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i)
        file_bytes[i] = static_cast<std::byte>(
            static_cast<unsigned char>(raw[i]));
    return AddImageBytesToPage(leaf, file_bytes, llx, lly, urx, ury);
}

bool Document::AddImageBytesToPage(std::size_t leaf,
                                   const std::vector<std::byte>& file_bytes,
                                   double llx, double lly, double urx,
                                   double ury, bool autoAdjust,
                                   const Aspose::Pdf::Rectangle* clipBbox) {
    if (!tree_ || leaf >= tree_->leaves.size()) return false;

    int w = 0, h = 0;
    std::vector<std::byte> body;
    const char* filter = nullptr;
    const char* colorspace = "DeviceRGB";
    if (!DecodeImageForXObject(file_bytes, w, h, body, filter, colorspace))
        return false;

    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(trailer_bundle.size, maxid + 1);

    const std::uint32_t img_id = next++;
    const std::string img_name = "ImgEmb" + std::to_string(img_id);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    // Image XObject stream.
    {
        foundation::objects::Stream sv;
        sv.header.entries.emplace_back("Type", PageNameValue("XObject"));
        sv.header.entries.emplace_back("Subtype", PageNameValue("Image"));
        auto numEntry = [&](const char* k, int v) {
            foundation::objects::Value vv;
            vv.v = static_cast<std::int64_t>(v);
            sv.header.entries.emplace_back(k, std::move(vv));
        };
        numEntry("Width", w);
        numEntry("Height", h);
        sv.header.entries.emplace_back("ColorSpace",
                                       PageNameValue(colorspace));
        numEntry("BitsPerComponent", 8);
        sv.header.entries.emplace_back("Filter", PageNameValue(filter));
        sv.body = std::span<const std::byte>(body.data(), body.size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = img_id;
        d.generation = 0;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    // Draw rectangle: by default the full (llx,lly)-(urx,ury) box; when
    // autoAdjust is set, shrink to the image aspect ratio and centre.
    double dx = llx, dy = lly, dw = urx - llx, dh = ury - lly;
    if (autoAdjust && w > 0 && h > 0 && dw > 0.0 && dh > 0.0) {
        const double scale =
            std::min(dw / static_cast<double>(w), dh / static_cast<double>(h));
        const double sw = static_cast<double>(w) * scale;
        const double sh = static_cast<double>(h) * scale;
        dx = llx + (dw - sw) / 2.0;
        dy = lly + (dh - sh) / 2.0;
        dw = sw;
        dh = sh;
    }

    // Content stream: [bbox clip] q [W X Y re W n] W 0 0 H X Y cm /Img Do Q.
    const std::uint32_t content_id = next++;
    char op[320];
    if (clipBbox != nullptr && !clipBbox->IsEmpty()) {
        std::snprintf(
            op, sizeof(op),
            "q %.2f %.2f %.2f %.2f re W n %.2f 0 0 %.2f %.2f %.2f cm /%s Do Q\n",
            clipBbox->LLX(), clipBbox->LLY(), clipBbox->Width(),
            clipBbox->Height(), dw, dh, dx, dy, img_name.c_str());
    } else {
        std::snprintf(op, sizeof(op),
                      "q %.2f 0 0 %.2f %.2f %.2f cm /%s Do Q\n", dw, dh, dx,
                      dy, img_name.c_str());
    }
    std::vector<std::byte> content_bytes;
    for (const char* p = op; *p; ++p)
        content_bytes.push_back(static_cast<std::byte>(*p));
    {
        foundation::objects::Stream sv;
        sv.body = std::span<const std::byte>(content_bytes.data(),
                                             content_bytes.size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = content_id;
        d.generation = 0;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    // Update the page: /Contents append + /Resources /XObject merge.
    const std::uint32_t page_id = tree_->leaves[leaf].id;
    const auto* page_obj = FindPageObj(dump, page_id);
    const auto* page_dict =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;
    if (page_dict == nullptr) return false;
    foundation::objects::Dict updated = *page_dict;

    foundation::objects::Array contents;
    for (const auto& kv : page_dict->entries) {
        if (kv.first != "Contents") continue;
        if (auto* arr =
                std::get_if<foundation::objects::Array>(&kv.second.v))
            contents = *arr;
        else if (std::get_if<foundation::objects::Ref>(&kv.second.v))
            contents.items.push_back(kv.second);
    }
    {
        foundation::objects::Value cref;
        cref.v = foundation::objects::Ref{content_id, 0};
        contents.items.push_back(std::move(cref));
    }
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Contents")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value cv;
        cv.v = std::move(contents);
        updated.entries.emplace_back("Contents", std::move(cv));
    }

    foundation::objects::Dict resources;
    for (const auto& kv : page_dict->entries)
        if (kv.first == "Resources")
            resources = ResolveDictCopy(kv.second, dump);
    foundation::objects::Dict xobjects;
    for (const auto& kv : resources.entries)
        if (kv.first == "XObject")
            xobjects = ResolveDictCopy(kv.second, dump);
    {
        foundation::objects::Value iref;
        iref.v = foundation::objects::Ref{img_id, 0};
        xobjects.entries.emplace_back(img_name, std::move(iref));
    }
    for (auto it = resources.entries.begin();
         it != resources.entries.end();) {
        if (it->first == "XObject")
            it = resources.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value xv;
        xv.v = std::move(xobjects);
        resources.entries.emplace_back("XObject", std::move(xv));
    }
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Resources")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value rv;
        rv.v = std::move(resources);
        updated.entries.emplace_back("Resources", std::move(rv));
    }
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    // A content edit (text / image XObject) keeps the page-tree structure
    // unchanged — same leaf count, ids and order — so the staged, per-leaf
    // write state stays correctly indexed. Do NOT clear it here: clearing
    // would silently discard annotations or a SetPageSize staged on this or
    // any other page before this edit (e.g. drawing a footer after an
    // annotation was added drops the annotation).
    return true;
}

bool Document::AddTextToPage(std::size_t leaf, const std::string& text,
                             double x, double y, const std::string& fontName,
                             double fontSize,
                             const Aspose::Pdf::Color* color) {
    if (!tree_ || leaf >= tree_->leaves.size()) return false;

    const std::string base_font = fontName.empty() ? "Helvetica" : fontName;
    const double size = fontSize > 0.0 ? fontSize : 12.0;

    // Escape the show-string literal per PDF §7.3.4.2.
    std::string lit;
    lit.reserve(text.size() + 2);
    for (char c : text) {
        if (c == '(' || c == ')' || c == '\\') lit.push_back('\\');
        lit.push_back(c);
    }

    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(trailer_bundle.size, maxid + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    // Standard-14 Type1 font object.
    const std::uint32_t font_id = next++;
    const std::string font_name = "FEmb" + std::to_string(font_id);
    {
        foundation::objects::Dict fd;
        fd.entries.emplace_back("Type", PageNameValue("Font"));
        fd.entries.emplace_back("Subtype", PageNameValue("Type1"));
        fd.entries.emplace_back("BaseFont", PageNameValue(base_font.c_str()));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(fd);
        dirty.push_back(std::move(d));
    }

    // Content stream: BT [r g b rg] /F size Tf x y Td (text) Tj ET. An opaque
    // authored colour (alpha > 0) is emitted as a non-stroking RGB fill.
    const std::uint32_t content_id = next++;
    std::string fill;
    if (color != nullptr && color->A() > 0.0) {
        char cop[64];
        std::snprintf(cop, sizeof(cop), "%.4f %.4f %.4f rg ", color->r_,
                      color->g_, color->b_);
        fill = cop;
    }
    char op[256];
    std::snprintf(op, sizeof(op), "\nBT %s/%s %.2f Tf %.2f %.2f Td (",
                  fill.c_str(), font_name.c_str(), size, x, y);
    std::string content(op);
    content += lit;
    content += ") Tj ET\n";
    std::vector<std::byte> content_bytes(content.size());
    for (std::size_t i = 0; i < content.size(); ++i)
        content_bytes[i] =
            static_cast<std::byte>(static_cast<unsigned char>(content[i]));
    {
        foundation::objects::Stream sv;
        sv.body = std::span<const std::byte>(content_bytes.data(),
                                             content_bytes.size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = content_id;
        d.generation = 0;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    // Update the page: /Contents append + /Resources /Font merge.
    const std::uint32_t page_id = tree_->leaves[leaf].id;
    const auto* page_obj = FindPageObj(dump, page_id);
    const auto* page_dict =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;
    if (page_dict == nullptr) return false;
    foundation::objects::Dict updated = *page_dict;

    foundation::objects::Array contents;
    for (const auto& kv : page_dict->entries) {
        if (kv.first != "Contents") continue;
        if (auto* arr = std::get_if<foundation::objects::Array>(&kv.second.v))
            contents = *arr;
        else if (std::get_if<foundation::objects::Ref>(&kv.second.v))
            contents.items.push_back(kv.second);
    }
    {
        foundation::objects::Value cref;
        cref.v = foundation::objects::Ref{content_id, 0};
        contents.items.push_back(std::move(cref));
    }
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Contents")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value cv;
        cv.v = std::move(contents);
        updated.entries.emplace_back("Contents", std::move(cv));
    }

    foundation::objects::Dict resources;
    for (const auto& kv : page_dict->entries)
        if (kv.first == "Resources")
            resources = ResolveDictCopy(kv.second, dump);
    foundation::objects::Dict fonts;
    for (const auto& kv : resources.entries)
        if (kv.first == "Font") fonts = ResolveDictCopy(kv.second, dump);
    {
        foundation::objects::Value fref;
        fref.v = foundation::objects::Ref{font_id, 0};
        fonts.entries.emplace_back(font_name, std::move(fref));
    }
    for (auto it = resources.entries.begin();
         it != resources.entries.end();) {
        if (it->first == "Font")
            it = resources.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value fv;
        fv.v = std::move(fonts);
        resources.entries.emplace_back("Font", std::move(fv));
    }
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Resources")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value rv;
        rv.v = std::move(resources);
        updated.entries.emplace_back("Resources", std::move(rv));
    }
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    // A content edit (text / image XObject) keeps the page-tree structure
    // unchanged — same leaf count, ids and order — so the staged, per-leaf
    // write state stays correctly indexed. Do NOT clear it here: clearing
    // would silently discard annotations or a SetPageSize staged on this or
    // any other page before this edit (e.g. drawing a footer after an
    // annotation was added drops the annotation).
    return true;
}

namespace {

// Subset a TrueType font program to the glyphs needed for `usedChars`,
// rewriting only the glyf/loca tables (used glyph outlines kept, all others
// emptied) and preserving every other table verbatim. Returns the original
// program unchanged if the font cannot be safely subset (graceful fallback —
// a full but valid embed beats a broken subset).
std::vector<std::byte> SubsetTrueTypeProgram(
        const std::vector<std::byte>& program,
        const std::set<std::uint32_t>& usedChars) {
    const auto* p = reinterpret_cast<const unsigned char*>(program.data());
    const std::size_t n = program.size();
    auto u16 = [&](std::size_t o) -> std::uint32_t {
        return o + 1 < n ? (static_cast<std::uint32_t>(p[o]) << 8) | p[o + 1]
                         : 0;
    };
    auto u32 = [&](std::size_t o) -> std::uint32_t {
        return o + 3 < n ? (static_cast<std::uint32_t>(p[o]) << 24) |
                               (static_cast<std::uint32_t>(p[o + 1]) << 16) |
                               (static_cast<std::uint32_t>(p[o + 2]) << 8) |
                               p[o + 3]
                         : 0;
    };
    if (n < 12) return program;
    const std::uint32_t num_tables = u16(4);
    struct Tab {
        std::uint32_t offset, length;
    };
    std::map<std::string, Tab> tabs;
    std::vector<std::string> order;
    for (std::uint32_t i = 0; i < num_tables; ++i) {
        const std::size_t rec = 12 + i * 16;
        if (rec + 16 > n) return program;
        std::string tag(reinterpret_cast<const char*>(p + rec), 4);
        tabs[tag] = {u32(rec + 8), u32(rec + 12)};
        order.push_back(tag);
    }
    if (!tabs.count("glyf") || !tabs.count("loca") || !tabs.count("head") ||
        !tabs.count("maxp"))
        return program;  // not a glyf-based TrueType (e.g. CFF/OTF)

    const std::uint32_t num_glyphs = u16(tabs["maxp"].offset + 4);
    const int loc_fmt = static_cast<std::int16_t>(u16(tabs["head"].offset + 50));
    const std::uint32_t loca_off = tabs["loca"].offset;
    const std::uint32_t glyf_off = tabs["glyf"].offset;
    if (num_glyphs == 0) return program;

    // Original loca → per-glyph [start,end) byte ranges in glyf.
    std::vector<std::uint32_t> loca(num_glyphs + 1);
    for (std::uint32_t i = 0; i <= num_glyphs; ++i)
        loca[i] = loc_fmt == 0 ? u16(loca_off + i * 2) * 2
                               : u32(loca_off + i * 4);

    // Used glyph ids: .notdef + the glyphs the used chars map to (via the
    // parsed cmap), expanded to include composite components.
    foundation::truetype::TrueType tt;
    try {
        tt = foundation::truetype::Parse(
            std::span<const std::byte>(program.data(), program.size()));
    } catch (const std::exception&) {
        return program;
    }
    std::set<std::uint32_t> used{0};
    for (const auto& e : tt.cmap)
        if (usedChars.count(e.char_code)) used.insert(e.glyph_id);

    auto glyphIsComposite = [&](std::uint32_t gid) {
        if (gid + 1 >= loca.size() || loca[gid + 1] <= loca[gid]) return false;
        return static_cast<std::int16_t>(u16(glyf_off + loca[gid])) < 0;
    };
    // Pull in composite component glyphs (one bounded pass is enough for the
    // fonts we embed; nested composites are rare).
    for (int pass = 0; pass < 4; ++pass) {
        std::set<std::uint32_t> add;
        for (std::uint32_t gid : used) {
            if (gid + 1 >= loca.size() || !glyphIsComposite(gid)) continue;
            std::size_t o = glyf_off + loca[gid] + 10;  // skip hdr + bbox
            for (int guard = 0; guard < 64; ++guard) {
                if (o + 4 > n) break;
                const std::uint32_t flags = u16(o);
                const std::uint32_t comp = u16(o + 2);
                if (comp < num_glyphs) add.insert(comp);
                o += 4;
                o += (flags & 0x0001) ? 4 : 2;        // ARG_1_AND_2_ARE_WORDS
                if (flags & 0x0008) o += 2;            // WE_HAVE_A_SCALE
                else if (flags & 0x0040) o += 4;       // X_AND_Y_SCALE
                else if (flags & 0x0080) o += 8;       // TWO_BY_TWO
                if (!(flags & 0x0020)) break;          // MORE_COMPONENTS
            }
        }
        const std::size_t before = used.size();
        used.insert(add.begin(), add.end());
        if (used.size() == before) break;
    }

    // New glyf (used outlines kept, unused emptied) + matching loca.
    std::vector<unsigned char> new_glyf;
    std::vector<std::uint32_t> new_loca(num_glyphs + 1);
    for (std::uint32_t gid = 0; gid < num_glyphs; ++gid) {
        new_loca[gid] = static_cast<std::uint32_t>(new_glyf.size());
        if (used.count(gid) && gid + 1 < loca.size() &&
            loca[gid + 1] > loca[gid] && glyf_off + loca[gid + 1] <= n) {
            new_glyf.insert(new_glyf.end(), p + glyf_off + loca[gid],
                            p + glyf_off + loca[gid + 1]);
            if (new_glyf.size() & 1) new_glyf.push_back(0);  // 2-byte align
        }
    }
    new_loca[num_glyphs] = static_cast<std::uint32_t>(new_glyf.size());

    // Encode the new loca per the original indexToLocFormat.
    std::vector<unsigned char> new_loca_bytes;
    auto pushU16 = [&](std::vector<unsigned char>& v, std::uint32_t x) {
        v.push_back(static_cast<unsigned char>(x >> 8));
        v.push_back(static_cast<unsigned char>(x));
    };
    auto pushU32 = [&](std::vector<unsigned char>& v, std::uint32_t x) {
        v.push_back(static_cast<unsigned char>(x >> 24));
        v.push_back(static_cast<unsigned char>(x >> 16));
        v.push_back(static_cast<unsigned char>(x >> 8));
        v.push_back(static_cast<unsigned char>(x));
    };
    for (std::uint32_t i = 0; i <= num_glyphs; ++i) {
        if (loc_fmt == 0)
            pushU16(new_loca_bytes, new_loca[i] / 2);
        else
            pushU32(new_loca_bytes, new_loca[i]);
    }

    // Re-lay-out all tables (original order), substituting glyf/loca.
    auto tableBytes = [&](const std::string& tag) -> std::vector<unsigned char> {
        if (tag == "glyf") return new_glyf;
        if (tag == "loca") return new_loca_bytes;
        const Tab& t = tabs[tag];
        if (t.offset + t.length > n) return {};
        return std::vector<unsigned char>(p + t.offset, p + t.offset + t.length);
    };
    auto checksum = [](const std::vector<unsigned char>& b) -> std::uint32_t {
        std::uint32_t sum = 0;
        for (std::size_t i = 0; i < b.size(); i += 4) {
            std::uint32_t w = 0;
            for (int k = 0; k < 4; ++k)
                w = (w << 8) | (i + k < b.size() ? b[i + k] : 0);
            sum += w;
        }
        return sum;
    };

    const std::size_t dir_size = 12 + num_tables * 16;
    std::vector<std::vector<unsigned char>> bodies;
    std::vector<std::uint32_t> offs(num_tables), lens(num_tables),
        sums(num_tables);
    std::size_t running = dir_size;
    std::size_t head_idx = 0;
    for (std::uint32_t i = 0; i < num_tables; ++i) {
        std::vector<unsigned char> b = tableBytes(order[i]);
        lens[i] = static_cast<std::uint32_t>(b.size());
        sums[i] = checksum(b);
        offs[i] = static_cast<std::uint32_t>(running);
        while (b.size() & 3) b.push_back(0);  // 4-byte align
        running += b.size();
        if (order[i] == "head") head_idx = i;
        bodies.push_back(std::move(b));
    }

    std::vector<unsigned char> out;
    out.reserve(running);
    // Header (copy sfnt version + table-count search fields from original).
    out.insert(out.end(), p, p + 12);
    for (std::uint32_t i = 0; i < num_tables; ++i) {
        const std::size_t rec = 12 + i * 16;
        out.insert(out.end(), p + rec, p + rec + 4);  // tag
        std::vector<unsigned char> tmp;
        pushU32(tmp, sums[i]);
        pushU32(tmp, offs[i]);
        pushU32(tmp, lens[i]);
        out.insert(out.end(), tmp.begin(), tmp.end());
    }
    for (auto& b : bodies) out.insert(out.end(), b.begin(), b.end());

    // head.checkSumAdjustment = 0xB1B0AFBA - checksum(whole file).
    const std::size_t cka = offs[head_idx] + 8;
    if (cka + 4 <= out.size()) {
        out[cka] = out[cka + 1] = out[cka + 2] = out[cka + 3] = 0;
        std::uint32_t file_sum = 0;
        for (std::size_t i = 0; i < out.size(); i += 4) {
            std::uint32_t w = 0;
            for (int k = 0; k < 4; ++k)
                w = (w << 8) | (i + k < out.size() ? out[i + k] : 0);
            file_sum += w;
        }
        const std::uint32_t adj = 0xB1B0AFBAu - file_sum;
        out[cka] = static_cast<unsigned char>(adj >> 24);
        out[cka + 1] = static_cast<unsigned char>(adj >> 16);
        out[cka + 2] = static_cast<unsigned char>(adj >> 8);
        out[cka + 3] = static_cast<unsigned char>(adj);
    }

    // Safety net: only return the subset if it still parses + actually shrank.
    if (out.size() >= program.size()) return program;
    std::vector<std::byte> result(out.size());
    for (std::size_t i = 0; i < out.size(); ++i)
        result[i] = static_cast<std::byte>(out[i]);
    try {
        foundation::truetype::Parse(
            std::span<const std::byte>(result.data(), result.size()));
    } catch (const std::exception&) {
        return program;  // subset somehow invalid — fall back to full embed
    }
    return result;
}

}  // namespace

bool Document::AddEmbeddedTextToPage(std::size_t leaf, const std::string& text,
                                     double x, double y,
                                     const std::vector<std::byte>& fontProgram,
                                     const std::string& baseFont,
                                     double fontSize, bool subset,
                                     const Aspose::Pdf::Color* color) {
    if (!tree_ || leaf >= tree_->leaves.size()) return false;
    if (fontProgram.empty())
        return AddTextToPage(leaf, text, x, y, baseFont, fontSize, color);

    // Subset the program to the glyphs this text needs (Font.IsSubset).
    std::vector<std::byte> program = fontProgram;
    std::string base = baseFont.empty() ? "EmbeddedFont" : baseFont;
    if (subset) {
        std::set<std::uint32_t> used;
        for (unsigned char c : text) used.insert(c);
        const std::vector<std::byte> sub = SubsetTrueTypeProgram(program, used);
        if (sub.size() < program.size()) {
            program = sub;
            // Canonical subset BaseFont tag: 6 uppercase letters + '+'.
            std::string tag;
            std::uint32_t h = 0x811c9dc5u;
            for (unsigned char c : text) h = (h ^ c) * 16777619u;
            for (int i = 0; i < 6; ++i) {
                tag.push_back(static_cast<char>('A' + (h % 26)));
                h /= 26;
            }
            base = tag + "+" + base;
        }
    }

    foundation::truetype::TrueType tt;
    try {
        tt = foundation::truetype::Parse(
            std::span<const std::byte>(program.data(), program.size()));
    } catch (const std::exception&) {
        return AddTextToPage(leaf, text, x, y, baseFont, fontSize, color);
    }
    const double size = fontSize > 0.0 ? fontSize : 12.0;
    const double upm = tt.units_per_em > 0 ? tt.units_per_em : 1000.0;
    const double scale = 1000.0 / upm;

    const int first_char = 32, last_char = 126;
    auto widthOf = [&](int code) -> int {
        for (const auto& e : tt.cmap) {
            if (static_cast<int>(e.char_code) == code &&
                e.glyph_id < tt.glyph_widths.size())
                return static_cast<int>(tt.glyph_widths[e.glyph_id] * scale +
                                        0.5);
        }
        return 500;
    };

    std::string lit;
    lit.reserve(text.size() + 2);
    for (char c : text) {
        if (c == '(' || c == ')' || c == '\\') lit.push_back('\\');
        lit.push_back(c);
    }

    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    auto trailer_bundle = foundation::trailer::Parse(span);
    auto dump = foundation::objects::Parse(span);
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(trailer_bundle.size, maxid + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::vector<std::byte>> bodies;

    auto numEntry = [](foundation::objects::Dict& d, const char* k, double v) {
        foundation::objects::Value vv;
        vv.v = static_cast<std::int64_t>(v + (v < 0 ? -0.5 : 0.5));
        d.entries.emplace_back(k, std::move(vv));
    };

    // FontFile2 — the raw TrueType program, FlateDecode-compressed.
    const std::uint32_t fontfile_id = next++;
    {
        bodies.push_back(foundation::flate::Encode(std::span<const std::byte>(
            program.data(), program.size())));
        foundation::objects::Stream sv;
        numEntry(sv.header, "Length1", static_cast<double>(program.size()));
        sv.header.entries.emplace_back("Filter", PageNameValue("FlateDecode"));
        sv.body = std::span<const std::byte>(bodies.back().data(),
                                             bodies.back().size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = fontfile_id;
        d.generation = 0;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    // FontDescriptor.
    const std::uint32_t desc_id = next++;
    {
        foundation::objects::Dict fd;
        fd.entries.emplace_back("Type", PageNameValue("FontDescriptor"));
        fd.entries.emplace_back("FontName", PageNameValue(base.c_str()));
        numEntry(fd, "Flags", 32);  // nonsymbolic
        {
            foundation::objects::Array bbox;
            for (double v : {0.0, tt.descent * scale, 1000.0,
                             tt.ascent * scale}) {
                foundation::objects::Value vv;
                vv.v = static_cast<std::int64_t>(v + (v < 0 ? -0.5 : 0.5));
                bbox.items.push_back(std::move(vv));
            }
            foundation::objects::Value bv;
            bv.v = std::move(bbox);
            fd.entries.emplace_back("FontBBox", std::move(bv));
        }
        numEntry(fd, "ItalicAngle", 0);
        numEntry(fd, "Ascent", tt.ascent * scale);
        numEntry(fd, "Descent", tt.descent * scale);
        numEntry(fd, "CapHeight", tt.ascent * scale);
        numEntry(fd, "StemV", 80);
        {
            foundation::objects::Value ff;
            ff.v = foundation::objects::Ref{fontfile_id, 0};
            fd.entries.emplace_back("FontFile2", std::move(ff));
        }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = desc_id;
        d.generation = 0;
        d.value.v = std::move(fd);
        dirty.push_back(std::move(d));
    }

    // TrueType font dict.
    const std::uint32_t font_id = next++;
    const std::string font_name = "FEmb" + std::to_string(font_id);
    {
        foundation::objects::Dict fdict;
        fdict.entries.emplace_back("Type", PageNameValue("Font"));
        fdict.entries.emplace_back("Subtype", PageNameValue("TrueType"));
        fdict.entries.emplace_back("BaseFont", PageNameValue(base.c_str()));
        fdict.entries.emplace_back("Encoding",
                                   PageNameValue("WinAnsiEncoding"));
        numEntry(fdict, "FirstChar", first_char);
        numEntry(fdict, "LastChar", last_char);
        {
            foundation::objects::Array widths;
            for (int c = first_char; c <= last_char; ++c) {
                foundation::objects::Value vv;
                vv.v = static_cast<std::int64_t>(widthOf(c));
                widths.items.push_back(std::move(vv));
            }
            foundation::objects::Value wv;
            wv.v = std::move(widths);
            fdict.entries.emplace_back("Widths", std::move(wv));
        }
        {
            foundation::objects::Value dr;
            dr.v = foundation::objects::Ref{desc_id, 0};
            fdict.entries.emplace_back("FontDescriptor", std::move(dr));
        }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(fdict);
        dirty.push_back(std::move(d));
    }

    // Content stream (with an optional non-stroking RGB fill for the text).
    const std::uint32_t content_id = next++;
    std::string fill;
    if (color != nullptr && color->A() > 0.0) {
        char cop[64];
        std::snprintf(cop, sizeof(cop), "%.4f %.4f %.4f rg ", color->r_,
                      color->g_, color->b_);
        fill = cop;
    }
    char op[256];
    std::snprintf(op, sizeof(op), "\nBT %s/%s %.2f Tf %.2f %.2f Td (",
                  fill.c_str(), font_name.c_str(), size, x, y);
    std::string content(op);
    content += lit;
    content += ") Tj ET\n";
    {
        bodies.emplace_back(content.size());
        for (std::size_t i = 0; i < content.size(); ++i)
            bodies.back()[i] =
                static_cast<std::byte>(static_cast<unsigned char>(content[i]));
        foundation::objects::Stream sv;
        sv.body = std::span<const std::byte>(bodies.back().data(),
                                             bodies.back().size());
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = content_id;
        d.generation = 0;
        d.value.v = std::move(sv);
        dirty.push_back(std::move(d));
    }

    const std::uint32_t page_id = tree_->leaves[leaf].id;
    const auto* page_obj = FindPageObj(dump, page_id);
    const auto* page_dict =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;
    if (page_dict == nullptr) return false;
    foundation::objects::Dict updated = *page_dict;

    foundation::objects::Array contents;
    for (const auto& kv : page_dict->entries) {
        if (kv.first != "Contents") continue;
        if (auto* arr = std::get_if<foundation::objects::Array>(&kv.second.v))
            contents = *arr;
        else if (std::get_if<foundation::objects::Ref>(&kv.second.v))
            contents.items.push_back(kv.second);
    }
    contents.items.push_back(
        foundation::objects::Value{foundation::objects::Ref{content_id, 0}});
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Contents")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    updated.entries.emplace_back(
        "Contents", foundation::objects::Value{std::move(contents)});

    foundation::objects::Dict resources;
    for (const auto& kv : page_dict->entries)
        if (kv.first == "Resources")
            resources = ResolveDictCopy(kv.second, dump);
    foundation::objects::Dict fonts;
    for (const auto& kv : resources.entries)
        if (kv.first == "Font") fonts = ResolveDictCopy(kv.second, dump);
    fonts.entries.emplace_back(
        font_name,
        foundation::objects::Value{foundation::objects::Ref{font_id, 0}});
    for (auto it = resources.entries.begin(); it != resources.entries.end();) {
        if (it->first == "Font")
            it = resources.entries.erase(it);
        else
            ++it;
    }
    resources.entries.emplace_back(
        "Font", foundation::objects::Value{std::move(fonts)});
    for (auto it = updated.entries.begin(); it != updated.entries.end();) {
        if (it->first == "Resources")
            it = updated.entries.erase(it);
        else
            ++it;
    }
    updated.entries.emplace_back(
        "Resources", foundation::objects::Value{std::move(resources)});
    {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    // A content edit (text / image XObject) keeps the page-tree structure
    // unchanged — same leaf count, ids and order — so the staged, per-leaf
    // write state stays correctly indexed. Do NOT clear it here: clearing
    // would silently discard annotations or a SetPageSize staged on this or
    // any other page before this edit (e.g. drawing a footer after an
    // annotation was added drops the annotation).
    return true;
}

int Document::CountImages(int pageNumber1BasedOr0) const {
    if (!tree_) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return 0;
    }
    std::vector<std::size_t> leaves;
    if (pageNumber1BasedOr0 > 0) {
        if (static_cast<std::size_t>(pageNumber1BasedOr0) <=
            tree_->leaves.size())
            leaves.push_back(
                static_cast<std::size_t>(pageNumber1BasedOr0 - 1));
    } else {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
            leaves.push_back(i);
    }
    int n = 0;
    for (std::size_t leaf : leaves) {
        const auto* po = FindPageObj(dump, tree_->leaves[leaf].id);
        const auto* pd =
            po ? std::get_if<foundation::objects::Dict>(&po->value.v)
               : nullptr;
        if (pd) n += static_cast<int>(PageImageXObjects(dump, *pd).size());
    }
    return n;
}

void Document::LoadPageImages(std::size_t leaf, XImageCollection& coll) const {
    if (!tree_ || leaf >= tree_->leaves.size()) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    const std::uint32_t page_id = tree_->leaves[leaf].id;
    const auto* page_obj = FindPageObj(dump, page_id);
    const auto* page_dict =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;
    if (page_dict == nullptr) return;

    for (const auto& [name, sid] : PageImageXObjects(dump, *page_dict)) {
        const auto* obj = FindPageObj(dump, sid);
        const auto* st =
            obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                : nullptr;
        if (st == nullptr) continue;
        auto img = std::make_unique<XImage>();
        img->name_ = name;
        for (const auto& kv : st->header.entries) {
            if (kv.first == "Width") {
                if (const auto* v = std::get_if<std::int64_t>(&kv.second.v))
                    img->width_ = static_cast<int>(*v);
            } else if (kv.first == "Height") {
                if (const auto* v = std::get_if<std::int64_t>(&kv.second.v))
                    img->height_ = static_cast<int>(*v);
            } else if (kv.first == "ImageMask") {
                if (const auto* b = std::get_if<bool>(&kv.second.v))
                    img->image_mask_ = *b;
            } else if (kv.first == "SMask") {
                img->contains_transparency_ = true;
            }
        }
        img->data_.assign(st->body.begin(), st->body.end());
        coll.images_.push_back(std::move(img));
    }
    coll.loaded_names_.clear();
    coll.loaded_names_.reserve(coll.images_.size());
    for (const auto& im : coll.images_) coll.loaded_names_.push_back(im->Name());
}

int Document::DeleteImagesFromPage(
        int pageNumber1BasedOr0,
        const std::vector<int>& imageNumbers1Based) {
    if (!tree_) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return 0;
    }

    std::vector<std::size_t> leaves;
    if (pageNumber1BasedOr0 > 0) {
        if (static_cast<std::size_t>(pageNumber1BasedOr0) <=
            tree_->leaves.size())
            leaves.push_back(
                static_cast<std::size_t>(pageNumber1BasedOr0 - 1));
    } else {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
            leaves.push_back(i);
    }

    int removed = 0;
    std::vector<std::vector<std::byte>> bodies;  // keep stream bodies alive
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    for (std::size_t leaf : leaves) {
        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj
                ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                : nullptr;
        if (page_dict == nullptr) continue;

        const auto imgs = PageImageXObjects(dump, *page_dict);
        if (imgs.empty()) continue;

        // Resolve the per-page 1-based selection to XObject names.
        std::set<std::string> names;
        if (imageNumbers1Based.empty()) {
            for (const auto& [name, sid] : imgs) {
                (void)sid;
                names.insert(name);
            }
        } else {
            for (int idx : imageNumbers1Based) {
                if (idx >= 1 && static_cast<std::size_t>(idx) <= imgs.size())
                    names.insert(imgs[static_cast<std::size_t>(idx - 1)].first);
            }
        }
        if (names.empty()) continue;

        foundation::objects::Dict updated = *page_dict;

        // Remove the named entries from /Resources /XObject (re-emit inline).
        foundation::objects::Dict resources;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Resources")
                resources = ResolveDictCopy(kv.second, dump);
        foundation::objects::Dict xobjects;
        for (const auto& kv : resources.entries)
            if (kv.first == "XObject")
                xobjects = ResolveDictCopy(kv.second, dump);
        for (auto it = xobjects.entries.begin();
             it != xobjects.entries.end();) {
            if (names.count(it->first)) {
                it = xobjects.entries.erase(it);
                ++removed;
            } else {
                ++it;
            }
        }
        for (auto it = resources.entries.begin();
             it != resources.entries.end();) {
            if (it->first == "XObject")
                it = resources.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value xv;
            xv.v = std::move(xobjects);
            resources.entries.emplace_back("XObject", std::move(xv));
        }
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Resources")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value rv;
            rv.v = std::move(resources);
            updated.entries.emplace_back("Resources", std::move(rv));
        }

        // Strip each `/<name> Do` draw operator from the page content
        // streams so nothing references the removed XObject.
        std::vector<std::uint32_t> stream_ids;
        for (const auto& kv : page_dict->entries) {
            if (kv.first != "Contents") continue;
            if (auto* r = std::get_if<foundation::objects::Ref>(&kv.second.v))
                stream_ids.push_back(r->id);
            else if (auto* a = std::get_if<foundation::objects::Array>(
                         &kv.second.v))
                for (const auto& it : a->items)
                    if (auto* rr =
                            std::get_if<foundation::objects::Ref>(&it.v))
                        stream_ids.push_back(rr->id);
        }
        for (std::uint32_t sid : stream_ids) {
            const auto* obj = FindPageObj(dump, sid);
            const auto* stream =
                obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                    : nullptr;
            if (stream == nullptr) continue;
            std::vector<std::byte> decoded;
            const bool flate = StreamIsFlate(stream->header);
            if (flate) {
                try {
                    decoded = foundation::flate::Decode(stream->body);
                } catch (const std::exception&) {
                    continue;
                }
            } else {
                decoded.assign(stream->body.begin(), stream->body.end());
            }
            int edits = 0;
            for (const auto& name : names)
                edits += ReplaceAllBytes(decoded, "/" + name + " Do", "");
            if (edits == 0) continue;
            foundation::objects::Dict header = stream->header;
            for (auto it = header.entries.begin();
                 it != header.entries.end();) {
                if (it->first == "Filter" || it->first == "DecodeParms" ||
                    it->first == "Length")
                    it = header.entries.erase(it);
                else
                    ++it;
            }
            bodies.push_back(std::move(decoded));
            foundation::objects::Stream sv;
            sv.header = std::move(header);
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = sid;
            d.generation = obj->generation;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
        }

        foundation::pdf_writer_incremental::DirtyObject pd_dirty;
        pd_dirty.id = page_id;
        pd_dirty.generation = page_obj->generation;
        pd_dirty.value.v = std::move(updated);
        dirty.push_back(std::move(pd_dirty));
    }

    if (dirty.empty()) return 0;
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    pending_mediabox_.clear();
    pending_cropbox_.clear();
    pending_rotation_.clear();
    page_geom_dirty_ = false;
    return removed;
}

std::vector<std::byte> Document::AppendImagesUpdate(
        const std::vector<std::byte>& working) const {
    if (!tree_) return working;

    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tb;
    foundation::objects::Dump dump;
    try {
        tb = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(tb.size, maxid + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::vector<std::byte>> bodies;  // keep stream bodies alive

    for (std::size_t leaf = 0; leaf < page_resources_.size(); ++leaf) {
        const auto& slot = page_resources_[leaf];
        if (!slot || leaf >= tree_->leaves.size()) continue;
        const XImageCollection& coll = slot->images_;

        // Partition the live collection into surviving loaded images, newly
        // staged ones and replaced ones, then derive deletions from the load
        // set.
        std::set<std::string> surviving;
        std::vector<const XImage*> new_images;
        std::vector<const XImage*> replaced_images;
        for (const auto& im : coll.images_) {
            if (im->is_new_) {
                new_images.push_back(im.get());
            } else {
                surviving.insert(im->Name());
                if (im->is_replaced_) replaced_images.push_back(im.get());
            }
        }
        std::set<std::string> deleted;
        for (const auto& nm : coll.loaded_names_)
            if (!surviving.count(nm)) deleted.insert(nm);
        if (deleted.empty() && new_images.empty() && replaced_images.empty())
            continue;

        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj
                ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                : nullptr;
        if (page_dict == nullptr) continue;
        foundation::objects::Dict updated = *page_dict;

        // Build the page's /Resources /XObject dict: start from the existing
        // entries, drop the deleted names, append the new image XObjects.
        foundation::objects::Dict resources;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Resources")
                resources = ResolveDictCopy(kv.second, dump);
        foundation::objects::Dict xobjects;
        for (const auto& kv : resources.entries)
            if (kv.first == "XObject")
                xobjects = ResolveDictCopy(kv.second, dump);

        for (auto it = xobjects.entries.begin();
             it != xobjects.entries.end();) {
            if (deleted.count(it->first))
                it = xobjects.entries.erase(it);
            else
                ++it;
        }

        // Embed `bytes` as an image XObject; returns its object id, or 0 on
        // an undecodable image.
        auto embedImage = [&](const std::vector<std::byte>& bytes)
            -> std::uint32_t {
            int w = 0, h = 0;
            std::vector<std::byte> body;
            const char* filter = nullptr;
            const char* colorspace = "DeviceRGB";
            if (!DecodeImageForXObject(bytes, w, h, body, filter, colorspace))
                return 0;
            const std::uint32_t img_id = next++;
            bodies.push_back(std::move(body));
            foundation::objects::Stream sv;
            sv.header.entries.emplace_back("Type", PageNameValue("XObject"));
            sv.header.entries.emplace_back("Subtype", PageNameValue("Image"));
            auto numEntry = [&](const char* k, int v) {
                foundation::objects::Value vv;
                vv.v = static_cast<std::int64_t>(v);
                sv.header.entries.emplace_back(k, std::move(vv));
            };
            numEntry("Width", w);
            numEntry("Height", h);
            sv.header.entries.emplace_back("ColorSpace",
                                           PageNameValue(colorspace));
            numEntry("BitsPerComponent", 8);
            sv.header.entries.emplace_back("Filter", PageNameValue(filter));
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = img_id;
            d.generation = 0;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
            return img_id;
        };

        for (const XImage* im : new_images) {
            const std::uint32_t img_id = embedImage(im->data_);
            if (img_id == 0) continue;
            foundation::objects::Value iref;
            iref.v = foundation::objects::Ref{img_id, 0};
            xobjects.entries.emplace_back(im->Name(), std::move(iref));
        }

        // Replaced images: re-embed under the same resource name so existing
        // `/<name> Do` references render the new content.
        for (const XImage* im : replaced_images) {
            const std::uint32_t img_id = embedImage(im->data_);
            if (img_id == 0) continue;
            for (auto it = xobjects.entries.begin();
                 it != xobjects.entries.end();) {
                if (it->first == im->Name())
                    it = xobjects.entries.erase(it);
                else
                    ++it;
            }
            foundation::objects::Value iref;
            iref.v = foundation::objects::Ref{img_id, 0};
            xobjects.entries.emplace_back(im->Name(), std::move(iref));
        }

        for (auto it = resources.entries.begin();
             it != resources.entries.end();) {
            if (it->first == "XObject")
                it = resources.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value xv;
            xv.v = std::move(xobjects);
            resources.entries.emplace_back("XObject", std::move(xv));
        }
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Resources")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        {
            foundation::objects::Value rv;
            rv.v = std::move(resources);
            updated.entries.emplace_back("Resources", std::move(rv));
        }

        // For deletions, strip each `/<name> Do` draw operator from the page
        // content streams so nothing references the removed XObject.
        if (!deleted.empty()) {
            std::vector<std::uint32_t> stream_ids;
            for (const auto& kv : page_dict->entries) {
                if (kv.first != "Contents") continue;
                if (auto* r =
                        std::get_if<foundation::objects::Ref>(&kv.second.v))
                    stream_ids.push_back(r->id);
                else if (auto* a = std::get_if<foundation::objects::Array>(
                             &kv.second.v))
                    for (const auto& it : a->items)
                        if (auto* rr =
                                std::get_if<foundation::objects::Ref>(&it.v))
                            stream_ids.push_back(rr->id);
            }
            for (std::uint32_t sid : stream_ids) {
                const auto* obj = FindPageObj(dump, sid);
                const auto* stream =
                    obj ? std::get_if<foundation::objects::Stream>(
                              &obj->value.v)
                        : nullptr;
                if (stream == nullptr) continue;
                std::vector<std::byte> decoded;
                if (StreamIsFlate(stream->header)) {
                    try {
                        decoded = foundation::flate::Decode(stream->body);
                    } catch (const std::exception&) {
                        continue;
                    }
                } else {
                    decoded.assign(stream->body.begin(), stream->body.end());
                }
                int edits = 0;
                for (const auto& name : deleted)
                    edits += ReplaceAllBytes(decoded, "/" + name + " Do", "");
                if (edits == 0) continue;
                foundation::objects::Dict header = stream->header;
                for (auto it = header.entries.begin();
                     it != header.entries.end();) {
                    if (it->first == "Filter" || it->first == "DecodeParms" ||
                        it->first == "Length")
                        it = header.entries.erase(it);
                    else
                        ++it;
                }
                bodies.push_back(std::move(decoded));
                foundation::objects::Stream sv;
                sv.header = std::move(header);
                sv.body = std::span<const std::byte>(bodies.back().data(),
                                                     bodies.back().size());
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = sid;
                d.generation = obj->generation;
                d.value.v = std::move(sv);
                dirty.push_back(std::move(d));
            }
        }

        foundation::pdf_writer_incremental::DirtyObject pd_dirty;
        pd_dirty.id = page_id;
        pd_dirty.generation = page_obj->generation;
        pd_dirty.value.v = std::move(updated);
        dirty.push_back(std::move(pd_dirty));
    }

    if (dirty.empty()) return working;
    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

namespace {

// Escape a PDF literal-string body per §7.3.4.2.
std::string EscapePdfLiteral(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 2);
    for (char c : s) {
        if (c == '(' || c == ')' || c == '\\') out.push_back('\\');
        out.push_back(c);
    }
    return out;
}

}  // namespace

std::vector<std::byte> Document::AppendArtifactsUpdate(
        const std::vector<std::byte>& working) const {
    bool any = false;
    for (const auto& slot : page_artifacts_)
        if (slot && slot->Count() > 0) any = true;
    if (!any || !tree_) return working;

    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tb;
    foundation::objects::Dump dump;
    try {
        tb = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    std::uint32_t maxid = 0;
    for (const auto& o : dump.objects) maxid = std::max(maxid, o.id);
    std::uint32_t next = std::max(tb.size, maxid + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::vector<std::byte>> bodies;  // keep stream bodies alive

    // Shared Helvetica font for text watermarks (/AspHelv).
    const std::uint32_t font_id = next++;
    {
        foundation::objects::Dict font;
        font.entries.emplace_back("Type", PageNameValue("Font"));
        font.entries.emplace_back("Subtype", PageNameValue("Type1"));
        font.entries.emplace_back("BaseFont", PageNameValue("Helvetica"));
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = font_id;
        d.generation = 0;
        d.value.v = std::move(font);
        dirty.push_back(std::move(d));
    }

    for (std::size_t leaf = 0; leaf < page_artifacts_.size(); ++leaf) {
        const auto& slot = page_artifacts_[leaf];
        if (!slot || slot->Count() == 0) continue;
        if (leaf >= tree_->leaves.size()) continue;
        const std::uint32_t page_id = tree_->leaves[leaf].id;
        const auto* page_obj = FindPageObj(dump, page_id);
        const auto* page_dict =
            page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                     : nullptr;
        if (page_dict == nullptr) continue;

        const Rectangle page_rect = GetPageRectInternal(leaf);
        const double pw = page_rect.Width();
        const double ph = page_rect.Height();

        std::string fg, bg;  // foreground / background content operators
        std::vector<std::pair<std::string, std::uint32_t>> gs_refs;
        std::vector<std::pair<std::string, std::uint32_t>> xobj_refs;
        bool uses_font = false;
        int counter = 0;

        for (int i = 1; i <= slot->Count(); ++i) {
            const Artifact& a = (*slot)[i];

            // Decode an image artifact up front (skip on failure).
            int iw = 0, ih = 0;
            std::vector<std::byte> ibody;
            const char* ifilter = nullptr;
            const char* icolor = "DeviceRGB";
            std::string img_name;
            if (a.has_image_) {
                if (!DecodeImageForXObject(a.image_, iw, ih, ibody, ifilter,
                                           icolor))
                    continue;
            } else if (a.text_.empty()) {
                continue;  // nothing to draw
            }

            std::string& target = a.is_background_ ? bg : fg;

            std::string gs_name;
            if (a.opacity_ < 1.0) {
                gs_name = "GSwm" + std::to_string(counter);
                const std::uint32_t gs_id = next++;
                foundation::objects::Dict gs;
                gs.entries.emplace_back("Type", PageNameValue("ExtGState"));
                auto alpha = [&](const char* k) {
                    foundation::objects::Value vv;
                    vv.v = a.opacity_;
                    gs.entries.emplace_back(k, std::move(vv));
                };
                alpha("ca");
                alpha("CA");
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = gs_id;
                d.generation = 0;
                d.value.v = std::move(gs);
                dirty.push_back(std::move(d));
                gs_refs.emplace_back(gs_name, gs_id);
            }

            // Placement: honour Position, defaulting an unset (0,0) to centre.
            double px = a.position_.X();
            double py = a.position_.Y();
            if (px == 0.0 && py == 0.0) {
                px = pw * 0.5;
                py = ph * 0.5;
            }
            const double th = a.rotation_ * 3.14159265358979323846 / 180.0;
            const double c = std::cos(th);
            const double s = std::sin(th);

            char buf[256];
            target += "q\n";
            if (!gs_name.empty()) target += "/" + gs_name + " gs\n";
            std::snprintf(buf, sizeof(buf), "%.4f %.4f %.4f %.4f %.2f %.2f cm\n",
                          c, s, -s, c, px, py);
            target += buf;

            if (a.has_image_) {
                img_name = "XImgWm" + std::to_string(counter);
                const std::uint32_t img_id = next++;
                foundation::objects::Stream sv;
                sv.header.entries.emplace_back("Type",
                                               PageNameValue("XObject"));
                sv.header.entries.emplace_back("Subtype",
                                               PageNameValue("Image"));
                auto numEntry = [&](const char* k, int v) {
                    foundation::objects::Value vv;
                    vv.v = static_cast<std::int64_t>(v);
                    sv.header.entries.emplace_back(k, std::move(vv));
                };
                numEntry("Width", iw);
                numEntry("Height", ih);
                sv.header.entries.emplace_back("ColorSpace",
                                               PageNameValue(icolor));
                numEntry("BitsPerComponent", 8);
                sv.header.entries.emplace_back("Filter", PageNameValue(ifilter));
                bodies.push_back(std::move(ibody));
                sv.body = std::span<const std::byte>(bodies.back().data(),
                                                     bodies.back().size());
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = img_id;
                d.generation = 0;
                d.value.v = std::move(sv);
                dirty.push_back(std::move(d));
                xobj_refs.emplace_back(img_name, img_id);
                std::snprintf(buf, sizeof(buf), "%d 0 0 %d 0 0 cm\n", iw, ih);
                target += buf;
                target += "/" + img_name + " Do\n";
            } else {
                double size = a.text_state_.FontSize();
                if (size <= 0.0) size = 24.0;
                std::snprintf(buf, sizeof(buf), "BT /AspHelv %.2f Tf 0 0 Td\n",
                              size);
                // Text colour from the text state (black when unset).
                const Color& fg = a.text_state_.ForegroundColor();
                if (HasPaint(fg) && fg.PatternColorSpace() == nullptr)
                    target += RgbTriple(ColorAccess::Of(fg)) + " rg\n";
                target += buf;
                target += "(" + EscapePdfLiteral(a.text_) + ") Tj ET\n";
                uses_font = true;
            }
            target += "Q\n";
            ++counter;
        }

        if (fg.empty() && bg.empty()) continue;

        // Emit the background and foreground content streams.
        std::uint32_t bg_id = 0, fg_id = 0;
        auto emit_stream = [&](const std::string& ops) -> std::uint32_t {
            std::vector<std::byte> b;
            b.reserve(ops.size());
            for (char ch : ops) b.push_back(static_cast<std::byte>(ch));
            bodies.push_back(std::move(b));
            const std::uint32_t id = next++;
            foundation::objects::Stream sv;
            sv.body = std::span<const std::byte>(bodies.back().data(),
                                                 bodies.back().size());
            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = id;
            d.generation = 0;
            d.value.v = std::move(sv);
            dirty.push_back(std::move(d));
            return id;
        };
        if (!bg.empty()) bg_id = emit_stream(bg);
        if (!fg.empty()) fg_id = emit_stream(fg);

        // Rebuild /Contents: background stream first, existing content, then
        // foreground stream.
        foundation::objects::Dict updated = *page_dict;
        foundation::objects::Array contents;
        const foundation::objects::Value* existing = nullptr;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Contents") existing = &kv.second;
        if (existing != nullptr) {
            if (auto* arr =
                    std::get_if<foundation::objects::Array>(&existing->v))
                for (const auto& it : arr->items) contents.items.push_back(it);
            else if (std::get_if<foundation::objects::Ref>(&existing->v))
                contents.items.push_back(*existing);
        }
        if (bg_id != 0) {
            // Behind the existing content, but above a Page::Background
            // painted earlier in this Save.
            std::size_t at = 0;
            while (at < contents.items.size()) {
                const auto* r = std::get_if<foundation::objects::Ref>(&contents.items[at].v);
                if (r == nullptr || !page_background_streams_.count(r->id)) break;
                ++at;
            }
            contents.items.insert(
                contents.items.begin() + static_cast<std::ptrdiff_t>(at),
                foundation::objects::Value{foundation::objects::Ref{bg_id, 0}});
        }
        if (fg_id != 0)
            contents.items.push_back(foundation::objects::Value{
                foundation::objects::Ref{fg_id, 0}});
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Contents")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        updated.entries.emplace_back(
            "Contents", foundation::objects::Value{std::move(contents)});

        // Merge /Font, /ExtGState and /XObject into the page resources.
        foundation::objects::Dict resources;
        for (const auto& kv : page_dict->entries)
            if (kv.first == "Resources")
                resources = ResolveDictCopy(kv.second, dump);

        auto merge_sub = [&](const char* key,
                             const std::vector<std::pair<std::string,
                                                         std::uint32_t>>& refs) {
            if (refs.empty()) return;
            foundation::objects::Dict sub;
            for (const auto& kv : resources.entries)
                if (kv.first == key) sub = ResolveDictCopy(kv.second, dump);
            for (const auto& [name, id] : refs) {
                for (auto it = sub.entries.begin(); it != sub.entries.end();) {
                    if (it->first == name)
                        it = sub.entries.erase(it);
                    else
                        ++it;
                }
                sub.entries.emplace_back(
                    name, foundation::objects::Value{
                              foundation::objects::Ref{id, 0}});
            }
            for (auto it = resources.entries.begin();
                 it != resources.entries.end();) {
                if (it->first == key)
                    it = resources.entries.erase(it);
                else
                    ++it;
            }
            resources.entries.emplace_back(
                key, foundation::objects::Value{std::move(sub)});
        };

        if (uses_font)
            merge_sub("Font", {{"AspHelv", font_id}});
        merge_sub("ExtGState", gs_refs);
        merge_sub("XObject", xobj_refs);

        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Resources")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        updated.entries.emplace_back(
            "Resources", foundation::objects::Value{std::move(resources)});

        foundation::pdf_writer_incremental::DirtyObject pd_dirty;
        pd_dirty.id = page_id;
        pd_dirty.generation = page_obj->generation;
        pd_dirty.value.v = std::move(updated);
        dirty.push_back(std::move(pd_dirty));
    }

    if (dirty.size() <= 1) return working;  // only the shared font → no-op
    return foundation::pdf_writer_incremental::AppendIncremental(
        span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

bool Document::ExtractImageToFile(int globalIndex,
                                  const std::string& path) const {
    if (!tree_ || globalIndex < 0) return false;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return false;
    }
    int idx = 0;
    for (std::size_t leaf = 0; leaf < tree_->leaves.size(); ++leaf) {
        const auto* po = FindPageObj(dump, tree_->leaves[leaf].id);
        const auto* pd =
            po ? std::get_if<foundation::objects::Dict>(&po->value.v)
               : nullptr;
        if (pd == nullptr) continue;
        for (const auto& [name, sid] : PageImageXObjects(dump, *pd)) {
            (void)name;
            if (idx == globalIndex) {
                const auto* obj = FindPageObj(dump, sid);
                const auto* st =
                    obj ? std::get_if<foundation::objects::Stream>(
                              &obj->value.v)
                        : nullptr;
                if (st == nullptr) return false;
                std::ofstream of(path, std::ios::binary | std::ios::trunc);
                of.write(reinterpret_cast<const char*>(st->body.data()),
                         static_cast<std::streamsize>(st->body.size()));
                return true;
            }
            ++idx;
        }
    }
    return false;
}

int Document::ExtractImagesToFiles(int pageNumber1BasedOr0,
                                   const std::string& basePath) const {
    if (!tree_) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return 0;
    }
    std::vector<std::size_t> leaves;
    if (pageNumber1BasedOr0 > 0) {
        if (static_cast<std::size_t>(pageNumber1BasedOr0) <=
            tree_->leaves.size())
            leaves.push_back(
                static_cast<std::size_t>(pageNumber1BasedOr0 - 1));
    } else {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i)
            leaves.push_back(i);
    }
    std::string stem = basePath, ext;
    if (auto dot = basePath.find_last_of('.');
        dot != std::string::npos && dot > basePath.find_last_of("/\\") + 0) {
        stem = basePath.substr(0, dot);
        ext = basePath.substr(dot);
    }
    int written = 0;
    for (std::size_t leaf : leaves) {
        const auto* po = FindPageObj(dump, tree_->leaves[leaf].id);
        const auto* pd =
            po ? std::get_if<foundation::objects::Dict>(&po->value.v)
               : nullptr;
        if (pd == nullptr) continue;
        for (const auto& [name, sid] : PageImageXObjects(dump, *pd)) {
            (void)name;
            const auto* obj = FindPageObj(dump, sid);
            const auto* st =
                obj ? std::get_if<foundation::objects::Stream>(&obj->value.v)
                    : nullptr;
            if (st == nullptr) continue;
            const std::string path =
                written == 0 ? basePath
                             : stem + "_" + std::to_string(written) + ext;
            std::ofstream of(path, std::ios::binary | std::ios::trunc);
            of.write(reinterpret_cast<const char*>(st->body.data()),
                     static_cast<std::streamsize>(st->body.size()));
            ++written;
        }
    }
    return written;
}

namespace {

// PDF string literal escaping for use in a name-tree Names array
// key. Returns the literal bytes (no surrounding parens — the
// String value will be wrapped by the writer). For v1, embedded
// file keys are restricted to ASCII paths.
std::vector<std::byte> EncodeNameTreeKey(const std::string& s) {
    std::vector<std::byte> out;
    out.reserve(s.size());
    for (char c : s) out.push_back(static_cast<std::byte>(c));
    return out;
}

std::vector<std::byte> ReadFileBytes(const std::string& path) {
    std::ifstream f(path, std::ios::binary | std::ios::ate);
    if (!f) return {};
    const auto end = f.tellg();
    if (end < 0) return {};
    std::vector<std::byte> out(static_cast<std::size_t>(end));
    f.seekg(0, std::ios::beg);
    f.read(reinterpret_cast<char*>(out.data()),
           static_cast<std::streamsize>(out.size()));
    return out;
}

}  // namespace

std::vector<std::byte> Document::AppendEmbeddedFilesUpdate(
        const std::vector<std::byte>& working) const {
    // Proceed when there are entries to (re)write, OR when loaded
    // attachments were all removed (Count 0 while loaded_count_ > 0 — the
    // name tree must be cleared).
    if (!embedded_files_ ||
        (embedded_files_->Count() == 0 &&
         embedded_files_->loaded_count_ == 0)) {
        return working;
    }

    auto working_span = std::span<const std::byte>(
        working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0 || trailer_bundle.size == 0) {
        return working;
    }

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    // Find the Catalog object.
    const foundation::objects::IndirectObject* catalog = nullptr;
    for (const auto& obj : dump.objects) {
        if (obj.id == trailer_bundle.root_id) {
            catalog = &obj;
            break;
        }
    }
    if (catalog == nullptr) return working;
    const auto* catalog_dict =
        std::get_if<foundation::objects::Dict>(&catalog->value.v);
    if (catalog_dict == nullptr) return working;

    // Next free id: /Size can be stale on a multi-revision file.
    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    // For each FileSpec entry: read bytes from disk, emit
    // /EmbeddedFile stream + /Filespec dict.
    // Track (key → Filespec ref) for the name-tree leaf.
    struct NameEntry {
        std::string key;
        foundation::objects::Ref filespec_ref;
    };
    std::vector<NameEntry> name_entries;
    // Keep the loaded file bodies alive for the duration of
    // AppendIncremental — the Stream value holds a span pointing
    // into these buffers.
    std::vector<std::vector<std::byte>> file_buffers;
    file_buffers.reserve(
        static_cast<std::size_t>(embedded_files_->Count()));

    const auto keys = embedded_files_->Keys();
    for (std::size_t i = 0; i < keys.size(); ++i) {
        const auto& key = keys[i];
        const auto& fs = (*embedded_files_)[static_cast<int>(i)];
        if (!fs.IncludeContents()) continue;

        // Bytes come from the in-memory carrier (loaded attachments /
        // future in-memory attach) when present; otherwise read Name() as a
        // filesystem path. Empty / unreadable files are skipped.
        const auto bytes =
            !fs.content_.empty() ? fs.content_ : ReadFileBytes(fs.Name());
        if (bytes.empty()) continue;
        file_buffers.push_back(bytes);
        const auto& stable = file_buffers.back();

        // Emit /EmbeddedFile stream.
        const std::uint32_t stream_id = next_id++;
        {
            foundation::objects::Stream stream_value;
            foundation::objects::Value type_val;
            type_val.v = std::string("EmbeddedFile");
            stream_value.header.entries.emplace_back("Type",
                std::move(type_val));
            foundation::objects::Value length_val;
            length_val.v = static_cast<std::int64_t>(stable.size());
            stream_value.header.entries.emplace_back("Length",
                std::move(length_val));
            stream_value.body = std::span<const std::byte>(
                stable.data(), stable.size());

            foundation::pdf_writer_incremental::DirtyObject d;
            d.id = stream_id;
            d.generation = 0;
            d.value.v = std::move(stream_value);
            dirty.push_back(std::move(d));
        }

        // Emit /Filespec dict.
        const std::uint32_t filespec_id = next_id++;
        {
            foundation::objects::Dict d;
            {
                foundation::objects::Value v;
                v.v = std::string("Filespec");
                d.entries.emplace_back("Type", std::move(v));
            }
            {
                foundation::objects::String pdf_str;
                pdf_str.bytes = EncodePdfString(fs.Name());
                pdf_str.kind = foundation::objects::StringKind::Literal;
                foundation::objects::Value v;
                v.v = std::move(pdf_str);
                d.entries.emplace_back("F", std::move(v));
            }
            if (!fs.UnicodeName().empty()) {
                foundation::objects::String pdf_str;
                pdf_str.bytes = EncodePdfString(fs.UnicodeName());
                pdf_str.kind = foundation::objects::StringKind::Literal;
                foundation::objects::Value v;
                v.v = std::move(pdf_str);
                d.entries.emplace_back("UF", std::move(v));
            }
            if (!fs.Description().empty()) {
                foundation::objects::String pdf_str;
                pdf_str.bytes = EncodePdfString(fs.Description());
                pdf_str.kind = foundation::objects::StringKind::Literal;
                foundation::objects::Value v;
                v.v = std::move(pdf_str);
                d.entries.emplace_back("Desc", std::move(v));
            }
            // /EF << /F <stream-ref> >>
            {
                foundation::objects::Dict ef_dict;
                foundation::objects::Value ef_ref_val;
                ef_ref_val.v = foundation::objects::Ref{stream_id, 0};
                ef_dict.entries.emplace_back("F",
                    std::move(ef_ref_val));
                foundation::objects::Value ef_val;
                ef_val.v = std::move(ef_dict);
                d.entries.emplace_back("EF", std::move(ef_val));
            }

            foundation::pdf_writer_incremental::DirtyObject obj;
            obj.id = filespec_id;
            obj.generation = 0;
            obj.value.v = std::move(d);
            dirty.push_back(std::move(obj));
        }

        name_entries.push_back({
            key,
            foundation::objects::Ref{filespec_id, 0}});
    }

    // No entries AND nothing was loaded — genuinely nothing to write. When
    // entries were loaded but all removed (delete-all), fall through to
    // write an empty /EmbeddedFiles name tree (clears it on disk).
    if (name_entries.empty() && embedded_files_->loaded_count_ == 0) {
        return working;
    }

    // Build the /EmbeddedFiles flat-leaf name tree:
    //   << /Names [(key1) <ref1> (key2) <ref2> ...] >>
    foundation::objects::Dict embedded_files_dict;
    {
        foundation::objects::Array names_arr;
        names_arr.items.reserve(name_entries.size() * 2);
        for (const auto& ne : name_entries) {
            foundation::objects::String key_str;
            key_str.bytes = EncodeNameTreeKey(ne.key);
            key_str.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value key_val;
            key_val.v = std::move(key_str);
            names_arr.items.push_back(std::move(key_val));

            foundation::objects::Value ref_val;
            ref_val.v = ne.filespec_ref;
            names_arr.items.push_back(std::move(ref_val));
        }
        foundation::objects::Value names_val;
        names_val.v = std::move(names_arr);
        embedded_files_dict.entries.emplace_back("Names",
            std::move(names_val));
    }

    // Look at Catalog's existing /Names entry. Two layouts:
    //   (a) inline Dict — we update it in place.
    //   (b) Ref to a Names dict object — we update that object
    //       (load + rewrite).
    //   (c) absent — we create a new Names dict object and add
    //       a /Names Ref to the Catalog.
    foundation::objects::Dict updated_catalog = *catalog_dict;
    bool catalog_dirty = false;

    // Locate existing /Names entry index, if any.
    std::ptrdiff_t names_slot = -1;
    for (std::size_t i = 0; i < updated_catalog.entries.size(); ++i) {
        if (updated_catalog.entries[i].first == "Names") {
            names_slot = static_cast<std::ptrdiff_t>(i);
            break;
        }
    }

    if (names_slot == -1) {
        // No /Names entry — create a fresh inline Names dict on
        // the Catalog, embedding our /EmbeddedFiles directly.
        foundation::objects::Dict names_dict;
        foundation::objects::Value embedded_val;
        embedded_val.v = std::move(embedded_files_dict);
        names_dict.entries.emplace_back("EmbeddedFiles",
            std::move(embedded_val));
        foundation::objects::Value names_val;
        names_val.v = std::move(names_dict);
        updated_catalog.entries.emplace_back("Names",
            std::move(names_val));
        catalog_dirty = true;
    } else {
        // /Names already present. Two sub-cases: inline or Ref.
        auto& names_value = updated_catalog.entries[
            static_cast<std::size_t>(names_slot)].second;
        if (auto* names_dict =
                std::get_if<foundation::objects::Dict>(&names_value.v)) {
            // Replace any existing /EmbeddedFiles entry on this
            // inline dict. v1 doesn't merge — full replace.
            for (auto it = names_dict->entries.begin();
                 it != names_dict->entries.end(); ) {
                if (it->first == "EmbeddedFiles") {
                    it = names_dict->entries.erase(it);
                } else {
                    ++it;
                }
            }
            foundation::objects::Value embedded_val;
            embedded_val.v = std::move(embedded_files_dict);
            names_dict->entries.emplace_back("EmbeddedFiles",
                std::move(embedded_val));
            catalog_dirty = true;
        } else if (auto* names_ref =
                       std::get_if<foundation::objects::Ref>(
                           &names_value.v)) {
            // /Names points to a separate object — rewrite that
            // object with the new /EmbeddedFiles entry.
            const foundation::objects::IndirectObject* names_obj
                = nullptr;
            for (const auto& obj : dump.objects) {
                if (obj.id == names_ref->id) {
                    names_obj = &obj;
                    break;
                }
            }
            if (names_obj == nullptr) {
                // Referenced /Names object missing — fall back to
                // overwriting the Catalog slot with an inline
                // dict containing only /EmbeddedFiles.
                foundation::objects::Dict fresh;
                foundation::objects::Value embedded_val;
                embedded_val.v = std::move(embedded_files_dict);
                fresh.entries.emplace_back("EmbeddedFiles",
                    std::move(embedded_val));
                foundation::objects::Value v;
                v.v = std::move(fresh);
                names_value = std::move(v);
                catalog_dirty = true;
            } else if (const auto* names_obj_dict =
                           std::get_if<foundation::objects::Dict>(
                               &names_obj->value.v)) {
                foundation::objects::Dict updated_names
                    = *names_obj_dict;
                for (auto it = updated_names.entries.begin();
                     it != updated_names.entries.end(); ) {
                    if (it->first == "EmbeddedFiles") {
                        it = updated_names.entries.erase(it);
                    } else {
                        ++it;
                    }
                }
                foundation::objects::Value embedded_val;
                embedded_val.v = std::move(embedded_files_dict);
                updated_names.entries.emplace_back("EmbeddedFiles",
                    std::move(embedded_val));

                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = names_obj->id;
                d.generation = names_obj->generation;
                d.value.v = std::move(updated_names);
                dirty.push_back(std::move(d));
            }
        }
    }

    if (catalog_dirty) {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = catalog->id;
        d.generation = catalog->generation;
        d.value.v = std::move(updated_catalog);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return working;

    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

namespace {

// Decompose an explicit destination into its PDF /D-array pieces: the 1-based
// target page number, the fit verb (the /XYZ /Fit /FitH … name), and its
// numeric operands. The verb + operands come from the destination's textual
// form ("<page> <VERB> <ops…>", produced by the *ExplicitDestination ToString
// overrides); the page comes from PageNumber(). Returns false for IAppointment
// targets that are not explicit destinations (those are not persisted as /D
// arrays in v1).
bool DecomposeExplicitDest(const Aspose::Pdf::Annotations::IAppointment* app,
                           int& page_number, std::string& verb,
                           std::vector<double>& operands) {
    const auto* ed =
        dynamic_cast<const Aspose::Pdf::Annotations::ExplicitDestination*>(app);
    if (ed == nullptr) return false;
    page_number = ed->PageNumber();
    std::istringstream iss(ed->ToString());
    std::string page_tok;
    iss >> page_tok >> verb;
    operands.clear();
    double d;
    while (iss >> d) operands.push_back(d);
    if (verb.empty()) verb = "Fit";
    return true;
}

}  // namespace

std::vector<std::byte> Document::AppendNamedDestinationsUpdate(
        const std::vector<std::byte>& working) const {
    if (!named_destinations_ ||
        (named_destinations_->Count() == 0 &&
         named_destinations_->loaded_count_ == 0)) {
        return working;
    }

    auto working_span =
        std::span<const std::byte>(working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0 || trailer_bundle.size == 0) {
        return working;
    }

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return working;

    // Build the /Dests flat-leaf name tree:
    //   << /Names [(name1) [<page-ref> /verb ops…] (name2) [...] …] >>
    foundation::objects::Array names_arr;
    for (const auto& name : named_destinations_->Names()) {
        const auto* app = (*named_destinations_)[name];
        int page_number = 0;
        std::string verb;
        std::vector<double> operands;
        if (!DecomposeExplicitDest(app, page_number, verb, operands)) continue;
        if (page_number < 1 ||
            static_cast<std::size_t>(page_number) > tree_->leaves.size()) {
            continue;  // unresolvable target page — skip
        }
        const std::uint32_t page_id =
            tree_->leaves[static_cast<std::size_t>(page_number) - 1].id;

        foundation::objects::Array dest;
        dest.items.push_back(foundation::objects::Value{
            foundation::objects::Ref{page_id, 0}});
        dest.items.push_back(foundation::objects::Value{verb});  // /Name
        for (double op : operands) {
            dest.items.push_back(foundation::objects::Value{op});  // Real
        }

        foundation::objects::String key_str;
        key_str.bytes = EncodeNameTreeKey(name);
        key_str.kind = foundation::objects::StringKind::Literal;
        names_arr.items.push_back(foundation::objects::Value{std::move(key_str)});
        names_arr.items.push_back(
            foundation::objects::Value{std::move(dest)});
    }

    // Nothing resolvable AND nothing was loaded — leave the file untouched.
    if (names_arr.items.empty() && named_destinations_->loaded_count_ == 0) {
        return working;
    }

    foundation::objects::Dict dests_dict;
    dests_dict.entries.emplace_back(
        "Names", foundation::objects::Value{std::move(names_arr)});

    // Insert /Dests under the Catalog's /Names (mirrors the /EmbeddedFiles
    // slot logic: absent → create; inline dict → replace /Dests; Ref →
    // rewrite the referenced Names object).
    foundation::objects::Dict updated_catalog = *catalog_dict;
    bool catalog_dirty = false;
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

    std::ptrdiff_t names_slot = -1;
    for (std::size_t i = 0; i < updated_catalog.entries.size(); ++i) {
        if (updated_catalog.entries[i].first == "Names") {
            names_slot = static_cast<std::ptrdiff_t>(i);
            break;
        }
    }

    auto set_dests = [&](foundation::objects::Dict& names_dict) {
        for (auto it = names_dict.entries.begin();
             it != names_dict.entries.end();) {
            if (it->first == "Dests")
                it = names_dict.entries.erase(it);
            else
                ++it;
        }
        names_dict.entries.emplace_back(
            "Dests", foundation::objects::Value{std::move(dests_dict)});
    };

    if (names_slot == -1) {
        foundation::objects::Dict names_dict;
        set_dests(names_dict);
        updated_catalog.entries.emplace_back(
            "Names", foundation::objects::Value{std::move(names_dict)});
        catalog_dirty = true;
    } else {
        auto& names_value =
            updated_catalog.entries[static_cast<std::size_t>(names_slot)]
                .second;
        if (auto* names_dict =
                std::get_if<foundation::objects::Dict>(&names_value.v)) {
            set_dests(*names_dict);
            catalog_dirty = true;
        } else if (auto* names_ref =
                       std::get_if<foundation::objects::Ref>(&names_value.v)) {
            const auto* names_obj = FindObject(dump, names_ref->id);
            const auto* names_obj_dict =
                names_obj ? std::get_if<foundation::objects::Dict>(
                                &names_obj->value.v)
                          : nullptr;
            if (names_obj_dict == nullptr) {
                foundation::objects::Dict fresh;
                set_dests(fresh);
                names_value = foundation::objects::Value{std::move(fresh)};
                catalog_dirty = true;
            } else {
                foundation::objects::Dict updated_names = *names_obj_dict;
                set_dests(updated_names);
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = names_obj->id;
                d.generation = names_obj->generation;
                d.value.v = std::move(updated_names);
                dirty.push_back(std::move(d));
            }
        }
    }

    if (catalog_dirty) {
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = catalog->id;
        d.generation = catalog->generation;
        d.value.v = std::move(updated_catalog);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return working;

    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

namespace {

// Field-subtype dispatch. Returns the PDF /FT name + an /Ff
// flag-bitmask contribution for the field-subtype's specific
// canonical flags (PDF §12.7.4 — variable text / button / choice
// flags). The base /Ff bits (ReadOnly / Required / NoExport) are
// added by the caller.
struct FieldKind {
    std::string ft;
    std::int64_t ff = 0;
};

FieldKind FieldKindOf(const Aspose::Pdf::Forms::Field& field) {
    namespace F = Aspose::Pdf::Forms;
    if (const auto* sig = dynamic_cast<const F::SignatureField*>(&field)) {
        (void)sig; return {"Sig", 0};
    }
    if (const auto* btn = dynamic_cast<const F::ButtonField*>(&field)) {
        (void)btn; return {"Btn", 1LL << 16};  // /Pushbutton
    }
    if (const auto* radio = dynamic_cast<const F::RadioButtonField*>(&field)) {
        (void)radio; return {"Btn", 1LL << 15};  // /Radio
    }
    if (const auto* cb = dynamic_cast<const F::CheckboxField*>(&field)) {
        (void)cb; return {"Btn", 0};
    }
    if (const auto* combo = dynamic_cast<const F::ComboBoxField*>(&field)) {
        (void)combo; return {"Ch", 1LL << 17};  // /Combo
    }
    if (const auto* lb = dynamic_cast<const F::ListBoxField*>(&field)) {
        (void)lb; return {"Ch", 0};
    }
    if (const auto* rich = dynamic_cast<const F::RichTextBoxField*>(&field)) {
        (void)rich; return {"Tx", 1LL << 25};  // /RichText
    }
    if (const auto* file = dynamic_cast<const F::FileSelectBoxField*>(&field)) {
        (void)file; return {"Tx", 1LL << 20};  // /FileSelect
    }
    if (const auto* pwd = dynamic_cast<const F::PasswordBoxField*>(&field)) {
        (void)pwd; return {"Tx", 1LL << 13};  // /Password
    }
    if (const auto* tx = dynamic_cast<const F::TextBoxField*>(&field)) {
        std::int64_t ff = 0;
        if (tx->Multiline()) ff |= 1LL << 12;  // /Multiline
        if (tx->ForceCombs()) ff |= 1LL << 24;  // /Comb
        return {"Tx", ff};
    }
    // ChoiceField / ChoiceField subtree fallback / unknown Field
    // subclass — default to /Tx so the entry is still parseable.
    return {"Tx", 0};
}

// Resolve an /AcroForm Value (Ref or inline Dict) to its dict, recording the
// indirect id (0 when inline / absent).
const foundation::objects::Dict* ResolveAcroForm(
        const foundation::objects::Dump& dump,
        const foundation::objects::Value* entry, std::uint32_t& acroform_id) {
    acroform_id = 0;
    if (entry == nullptr) return nullptr;
    if (const auto* ref = std::get_if<foundation::objects::Ref>(&entry->v)) {
        acroform_id = ref->id;
        const auto* obj = FindObject(dump, ref->id);
        return obj ? std::get_if<foundation::objects::Dict>(&obj->value.v)
                   : nullptr;
    }
    return std::get_if<foundation::objects::Dict>(&entry->v);
}

// A form field's effective value as the string that gets written to /V:
// checkboxes report an on/off name, choices their shadowed value, everything
// else the base Field value. Used to snapshot loaded fields at load and to
// detect edits at Save.
std::string FieldEffectiveValue(const Aspose::Pdf::Forms::Field* fp) {
    namespace F = Aspose::Pdf::Forms;
    if (const auto* cb = dynamic_cast<const F::CheckboxField*>(fp))
        return cb->Checked() ? "Yes" : "Off";
    if (const auto* ch = dynamic_cast<const F::ChoiceField*>(fp))
        return ch->Value();
    return fp->Value();
}

// Single-line vertical alignment of a text box for the layout engine:
// 0 middle (default), 1 top, 2 bottom.
int VAlignOf(const Aspose::Pdf::Forms::TextBoxField& tx) {
    switch (tx.TextVerticalAlignment()) {
        case Aspose::Pdf::VerticalAlignment::Top: return 1;
        case Aspose::Pdf::VerticalAlignment::Bottom: return 2;
        default: return 0;
    }
}

// A loaded field's editable attributes as one comparable string: name,
// field flags, text-box options, quadding, rectangle, annotation flags and
// choice options. Snapshotted at load; a difference at Save means the field
// was edited (beyond its value).
std::string DecorKey(const Aspose::Pdf::Forms::Field* fp);

std::string FieldAttrsKey(const Aspose::Pdf::Forms::Field* fp) {
    namespace F = Aspose::Pdf::Forms;
    std::ostringstream k;
    k << fp->PartialName() << '\x1f' << fp->ReadOnly() << fp->Required()
      << fp->Exportable() << '\x1f'
      << static_cast<int>(fp->TextHorizontalAlignment()) << '\x1f'
      << static_cast<int>(fp->Flags()) << '\x1f';
    const auto& r = fp->Rect();
    k << r.LLX() << ' ' << r.LLY() << ' ' << r.URX() << ' ' << r.URY() << '\x1f';
    if (const auto* tx = dynamic_cast<const F::TextBoxField*>(fp))
        k << tx->Multiline() << tx->ForceCombs() << ' ' << tx->MaxLen() << ' '
          << VAlignOf(*tx);
    k << '\x1f' << fp->DefaultAppearance().FontName() << ' '
      << fp->DefaultAppearance().FontSize() << '\x1f' << DecorKey(fp) << '\x1f';
    if (auto* ch = dynamic_cast<F::ChoiceField*>(const_cast<F::Field*>(fp))) {
        auto& opts = ch->Options();
        for (int i = 0; i < opts.Count(); ++i) k << opts[i].Value() << '\x1e';
    }
    return k.str();
}

void SetDictKey(foundation::objects::Dict& d, const char* key,
                foundation::objects::Value v) {
    for (auto& e : d.entries)
        if (e.first == key) { e.second = std::move(v); return; }
    d.entries.emplace_back(key, std::move(v));
}

void EraseDictKey(foundation::objects::Dict& d, const char* key) {
    for (auto it = d.entries.begin(); it != d.entries.end();) {
        if (it->first == key) it = d.entries.erase(it);
        else ++it;
    }
}

std::vector<std::string> ReadOptNames(const foundation::objects::Dict& d);
std::string ReadStrOrName(const foundation::objects::Value* v);

// Write a loaded field's field-level attributes into its object: /T, the
// managed /Ff bits (read-only, required, no-export; multi-line and comb for
// text boxes — other bits kept), /MaxLen, /Q, and /Opt when the option list
// changed.
void ApplyFieldAttrs(foundation::objects::Dict& d,
                     Aspose::Pdf::Forms::Field* fp,
                     std::map<std::string, std::string>* dr_faces) {
    namespace F = Aspose::Pdf::Forms;
    {
        foundation::objects::String t;
        t.bytes = EncodePdfString(fp->PartialName());
        t.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v; v.v = std::move(t);
        SetDictKey(d, "T", std::move(v));
    }
    std::int64_t ff = 0;
    if (const auto* fv = DictGet(d, "Ff"))
        if (const auto* i = std::get_if<std::int64_t>(&fv->v)) ff = *i;
    auto set_bit = [&](int bit, bool on) {
        if (on) ff |= (1LL << bit); else ff &= ~(1LL << bit);
    };
    set_bit(0, fp->ReadOnly());
    set_bit(1, fp->Required());
    set_bit(2, !fp->Exportable());
    auto* tx = dynamic_cast<F::TextBoxField*>(fp);
    if (tx != nullptr) {
        set_bit(12, tx->Multiline());
        set_bit(24, tx->ForceCombs());
    }
    if (ff != 0) { foundation::objects::Value v; v.v = ff; SetDictKey(d, "Ff", v); }
    else EraseDictKey(d, "Ff");
    if (tx != nullptr) {
        if (tx->MaxLen() > 0) {
            foundation::objects::Value v;
            v.v = static_cast<std::int64_t>(tx->MaxLen());
            SetDictKey(d, "MaxLen", std::move(v));
        } else {
            EraseDictKey(d, "MaxLen");
        }
    }
    const auto ha = fp->TextHorizontalAlignment();
    if (ha == Aspose::Pdf::HorizontalAlignment::Center ||
        ha == Aspose::Pdf::HorizontalAlignment::Right) {
        foundation::objects::Value v;
        v.v = static_cast<std::int64_t>(
            ha == Aspose::Pdf::HorizontalAlignment::Center ? 1 : 2);
        SetDictKey(d, "Q", std::move(v));
    } else if (ha == Aspose::Pdf::HorizontalAlignment::Left) {
        EraseDictKey(d, "Q");
    }
    if (const auto& da = fp->DefaultAppearance(); !da.FontName().empty() &&
                                                   !dynamic_cast<F::CheckboxField*>(fp)) {
        // Keep the original colour; font and size from DefaultAppearance.
        const auto face = foundation::field_appearance::MapFontName(da.FontName());
        const auto old = foundation::field_appearance::ParseDa(
            ReadStrOrName(DictGet(d, "DA")));
        std::ostringstream o;
        o << '/' << face.key << ' ' << da.FontSize() << " Tf " << old.color;
        foundation::objects::String sv;
        sv.bytes = EncodePdfString(o.str());
        sv.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v; v.v = std::move(sv);
        SetDictKey(d, "DA", std::move(v));
        if (dr_faces != nullptr) (*dr_faces)[face.key] = face.base_font;
    }
    if (auto* ch = dynamic_cast<F::ChoiceField*>(fp)) {
        std::vector<std::string> names;
        auto& opts = ch->Options();
        for (int i = 0; i < opts.Count(); ++i) names.push_back(opts[i].Value());
        if (names != ReadOptNames(d)) {
            foundation::objects::Array arr;
            for (const auto& n : names) {
                foundation::objects::String s;
                s.bytes = EncodePdfString(n);
                s.kind = foundation::objects::StringKind::Literal;
                foundation::objects::Value v; v.v = std::move(s);
                arr.items.push_back(std::move(v));
            }
            foundation::objects::Value v; v.v = std::move(arr);
            SetDictKey(d, "Opt", std::move(v));
        }
    }
}

// Apply FormEditor action edits to widget `w`'s /A: drop existing
// actions, set / append JavaScript (appends follow the existing /A
// JavaScript), and make /A a SubmitForm action to a URL (the script, if
// any, chained as its /Next).
// A copy of Form's (private) ActionEdit, built by Document.
struct ActionEditView {
    bool clear;
    bool has_script;
    std::string script;
    std::vector<std::string> appends;
    std::string submit_url;
    int submit_flags;
};

template <class Edit>
ActionEditView ViewOf(const Edit& e) {
    return {e.clear, e.has_script, e.script, e.appends, e.submit_url,
            e.submit_flags};
}

void ApplyActionEdit(foundation::objects::Dict& w, const ActionEditView& e,
                     const foundation::objects::Dump* dump) {
    namespace fo = foundation::objects;
    auto str_value = [](const std::string& s) {
        fo::String ps; ps.bytes = EncodePdfString(s);
        ps.kind = fo::StringKind::Literal;
        fo::Value v; v.v = std::move(ps); return v;
    };
    fo::Dict old_a;
    if (const auto* av = DictGet(w, "A")) {
        if (const auto* d = std::get_if<fo::Dict>(&av->v)) old_a = *d;
        else if (dump != nullptr) old_a = ResolveDictCopy(*av, *dump);
    }
    const std::string old_kind = ReadStrOrName(DictGet(old_a, "S"));
    std::string script;
    if (!e.clear && old_kind == "JavaScript")
        script = ReadStrOrName(DictGet(old_a, "JS"));
    if (e.has_script) script = e.script;
    for (const auto& a : e.appends)
        script = script.empty() ? a : script + "\n" + a;
    if (e.clear) {
        EraseDictKey(w, "A");
        EraseDictKey(w, "AA");
    }
    fo::Dict js;
    if (!script.empty()) {
        js.entries.emplace_back("S", PageNameValue("JavaScript"));
        js.entries.emplace_back("JS", str_value(script));
    }
    std::string url = e.submit_url;
    int flags = e.submit_flags;
    if (url.empty() && old_kind == "SubmitForm" && !e.clear) {
        // Keep the existing submit target; update its flags if asked.
        fo::Dict sub = old_a;
        if (flags >= 0) {
            fo::Value fv; fv.v = static_cast<std::int64_t>(flags);
            SetDictKey(sub, "Flags", std::move(fv));
        }
        fo::Value v; v.v = std::move(sub);
        SetDictKey(w, "A", std::move(v));
        return;
    }
    if (!url.empty()) {
        fo::Dict fs;
        fs.entries.emplace_back("FS", PageNameValue("URL"));
        fs.entries.emplace_back("F", str_value(url));
        fo::Dict sub;
        sub.entries.emplace_back("S", PageNameValue("SubmitForm"));
        { fo::Value v; v.v = std::move(fs); sub.entries.emplace_back("F", std::move(v)); }
        { fo::Value v; v.v = static_cast<std::int64_t>(flags < 0 ? 0 : flags);
          sub.entries.emplace_back("Flags", std::move(v)); }
        if (!js.entries.empty()) {
            fo::Value v; v.v = std::move(js);
            sub.entries.emplace_back("Next", std::move(v));
        }
        fo::Value v; v.v = std::move(sub);
        SetDictKey(w, "A", std::move(v));
    } else if (!js.entries.empty()) {
        fo::Value v; v.v = std::move(js);
        SetDictKey(w, "A", std::move(v));
    } else if (e.has_script) {
        EraseDictKey(w, "A");
    }
}

// Write a loaded field's widget-level attributes into widget `w`: /F, and
// /Rect when `with_rect` (and the field's rectangle is not empty).
// ---- widget chrome (/MK colours, /BS border) ---------------------------------

// A /MK colour array (gray, RGB or CMYK, §12.5.6.19) as RGB; false when
// absent or empty (transparent).
bool MkColour(const foundation::objects::Value* v, double out[3]) {
    const auto* a = v ? std::get_if<foundation::objects::Array>(&v->v) : nullptr;
    if (a == nullptr || a->items.empty()) return false;
    std::vector<double> c;
    for (const auto& it : a->items) {
        if (const auto* d = std::get_if<double>(&it.v)) c.push_back(*d);
        else if (const auto* i = std::get_if<std::int64_t>(&it.v)) c.push_back(static_cast<double>(*i));
    }
    if (c.size() == 1) { out[0] = out[1] = out[2] = c[0]; return true; }
    if (c.size() == 3) { for (int k = 0; k < 3; ++k) out[k] = c[static_cast<std::size_t>(k)]; return true; }
    if (c.size() == 4) {
        for (int k = 0; k < 3; ++k) out[k] = (1 - c[static_cast<std::size_t>(k)]) * (1 - c[3]);
        return true;
    }
    return false;
}

// The chrome a widget dictionary asks for: /MK /BG and /BC (none when
// absent), /BS /W /S /D, else the /Border array's width.
foundation::field_appearance::Chrome ChromeOfWidget(const foundation::objects::Dict& w,
                                                    const foundation::objects::Dump& dump) {
    foundation::field_appearance::Chrome c;
    c.has_background = false;
    c.has_border = false;
    if (const auto* mkv = DictGet(w, "MK")) {
        const auto mk = ResolveDictCopy(*mkv, dump);
        c.has_background = MkColour(DictGet(mk, "BG"), c.background);
        c.has_border = MkColour(DictGet(mk, "BC"), c.border);
    }
    auto number = [](const foundation::objects::Value& v, double dflt) {
        if (const auto* d = std::get_if<double>(&v.v)) return *d;
        if (const auto* i = std::get_if<std::int64_t>(&v.v)) return static_cast<double>(*i);
        return dflt;
    };
    if (const auto* bsv = DictGet(w, "BS")) {
        const auto bs = ResolveDictCopy(*bsv, dump);
        if (const auto* wv = DictGet(bs, "W")) c.width = number(*wv, 1.0);
        if (const auto* sv = DictGet(bs, "S"))
            if (const auto* n = std::get_if<std::string>(&sv->v); n && !n->empty()) c.style = (*n)[0];
        if (const auto* dv = DictGet(bs, "D"))
            if (const auto* da = std::get_if<foundation::objects::Array>(&dv->v); da && !da->items.empty()) {
                c.dash.clear();
                for (const auto& it : da->items) c.dash.push_back(number(it, 3.0));
            }
    } else if (const auto* bv = DictGet(w, "Border")) {
        if (const auto* ba = std::get_if<foundation::objects::Array>(&bv->v); ba && ba->items.size() >= 3)
            c.width = number(ba->items[2], 1.0);
    }
    return c;
}

char BorderStyleLetter(Aspose::Pdf::Annotations::BorderStyle s) {
    using B = Aspose::Pdf::Annotations::BorderStyle;
    switch (s) {
        case B::Dashed: return 'D';
        case B::Beveled: return 'B';
        case B::Inset: return 'I';
        case B::Underline: return 'U';
        default: return 'S';
    }
}

// The chrome of a field's own settings (Characteristics colours, Border
// width and style). `standard` = a new field: empty colours mean the
// standard white background and black border rather than none.
foundation::field_appearance::Chrome ChromeOfField(const Aspose::Pdf::Forms::Field* fp, bool standard) {
    foundation::field_appearance::Chrome c;
    const auto& ch = fp->Characteristics();
    auto take = [](const Aspose::Pdf::Color& col, double out[3]) {
        const Rgba rgba = ColorAccess::Of(col);
        if (rgba.a <= 0.0) return false;
        out[0] = rgba.r; out[1] = rgba.g; out[2] = rgba.b;
        return true;
    };
    if (!take(ch.Background(), c.background)) c.has_background = standard;
    if (!take(ch.Border(), c.border)) c.has_border = standard;
    c.width = fp->Border().Width();
    c.style = BorderStyleLetter(fp->Border().Style());
    return c;
}

// Write a field's chrome into a widget: /BS << /W /S [/D] >> and /MK /BG,
// /BC (other /MK entries, e.g. captions, kept).
void WriteChrome(foundation::objects::Dict& w, const foundation::field_appearance::Chrome& c,
                 const foundation::objects::Dump* dump) {
    auto rgb_array = [](const double* v) {
        foundation::objects::Array a;
        for (int k = 0; k < 3; ++k) { foundation::objects::Value x; x.v = v[k]; a.items.push_back(std::move(x)); }
        foundation::objects::Value out; out.v = std::move(a);
        return out;
    };
    foundation::objects::Dict mk;
    if (const auto* mkv = DictGet(w, "MK"))
        mk = dump ? ResolveDictCopy(*mkv, *dump)
                  : (std::get_if<foundation::objects::Dict>(&mkv->v) ? *std::get_if<foundation::objects::Dict>(&mkv->v)
                                                                     : foundation::objects::Dict{});
    if (c.has_background) SetDictKey(mk, "BG", rgb_array(c.background)); else EraseDictKey(mk, "BG");
    if (c.has_border) SetDictKey(mk, "BC", rgb_array(c.border)); else EraseDictKey(mk, "BC");
    { foundation::objects::Value v; v.v = std::move(mk); SetDictKey(w, "MK", std::move(v)); }
    foundation::objects::Dict bs;
    { foundation::objects::Value v; v.v = c.width; bs.entries.emplace_back("W", std::move(v)); }
    bs.entries.emplace_back("S", PageNameValue(std::string(1, c.style).c_str()));
    if (c.style == 'D') {
        foundation::objects::Array d;
        for (double x : c.dash) { foundation::objects::Value v; v.v = x; d.items.push_back(std::move(v)); }
        foundation::objects::Value v; v.v = std::move(d);
        bs.entries.emplace_back("D", std::move(v));
    }
    foundation::objects::Value v; v.v = std::move(bs);
    SetDictKey(w, "BS", std::move(v));
    EraseDictKey(w, "Border");
}

// A field's calculation script as /AA << /C << /S /JavaScript /JS (...) >> >>,
// merged into an existing /AA.
void AddCalculateAction(foundation::objects::Dict& d, const Aspose::Pdf::Forms::Field* fp) {
    if (fp->CalculationScript().empty()) return;
    foundation::objects::Dict js;
    js.entries.emplace_back("S", PageNameValue("JavaScript"));
    foundation::objects::String code;
    code.bytes = EncodePdfString(fp->CalculationScript());
    code.kind = foundation::objects::StringKind::Literal;
    { foundation::objects::Value v; v.v = std::move(code); js.entries.emplace_back("JS", std::move(v)); }
    foundation::objects::Dict aa;
    if (const auto* av = DictGet(d, "AA"))
        if (const auto* ad = std::get_if<foundation::objects::Dict>(&av->v)) aa = *ad;
    { foundation::objects::Value v; v.v = std::move(js); SetDictKey(aa, "C", std::move(v)); }
    foundation::objects::Value v; v.v = std::move(aa);
    SetDictKey(d, "AA", std::move(v));
}

// The decoration part of a field, to tell whether it changed since load.
std::string DecorKey(const Aspose::Pdf::Forms::Field* fp) {
    const auto c = ChromeOfField(fp, false);
    std::ostringstream k;
    k << c.has_background << c.background[0] << ' ' << c.background[1] << ' ' << c.background[2] << '|'
      << c.has_border << c.border[0] << ' ' << c.border[1] << ' ' << c.border[2] << '|' << c.width << c.style;
    return k.str();
}

void ApplyWidgetAttrs(foundation::objects::Dict& w,
                      const Aspose::Pdf::Forms::Field* fp, bool with_rect) {
    const auto f = static_cast<std::int64_t>(fp->Flags());
    if (f != 0) { foundation::objects::Value v; v.v = f; SetDictKey(w, "F", v); }
    else EraseDictKey(w, "F");
    if (!with_rect) return;
    const auto& r = fp->Rect();
    if (r.URX() - r.LLX() == 0.0 && r.URY() - r.LLY() == 0.0) return;
    foundation::objects::Array arr;
    for (double x : {r.LLX(), r.LLY(), r.URX(), r.URY()}) {
        foundation::objects::Value v; v.v = x; arr.items.push_back(std::move(v));
    }
    foundation::objects::Value v; v.v = std::move(arr);
    SetDictKey(w, "Rect", std::move(v));
}


// Strip any existing /V + /AS on a field dict and write the current value:
// checkboxes write an on/off NAME (+ matching /AS; `on_state` names the
// checked appearance state); everything else a literal string (omitted when
// empty).
void ApplyFieldValue(foundation::objects::Dict& d,
                     Aspose::Pdf::Forms::Field* fp,
                     const std::string& on_state = "Yes") {
    for (auto it = d.entries.begin(); it != d.entries.end();) {
        if (it->first == "V" || it->first == "AS")
            it = d.entries.erase(it);
        else
            ++it;
    }
    if (auto* cb = dynamic_cast<Aspose::Pdf::Forms::CheckboxField*>(fp)) {
        const char* on = cb->Checked() ? on_state.c_str() : "Off";
        d.entries.emplace_back("V", PageNameValue(on));
        d.entries.emplace_back("AS", PageNameValue(on));
        return;
    }
    std::string val = fp->Value();
    if (auto* ch = dynamic_cast<Aspose::Pdf::Forms::ChoiceField*>(fp))
        val = ch->Value();
    if (!val.empty()) {
        foundation::objects::String s;
        s.bytes = EncodePdfString(val);
        s.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v;
        v.v = std::move(s);
        d.entries.emplace_back("V", std::move(v));
    }
}

// Read a PDF string/name Value into a std::string (literal/hex bytes, or a
// name's text). Returns "" for anything else.
std::string ReadStrOrName(const foundation::objects::Value* v) {
    if (v == nullptr) return {};
    if (const auto* s = std::get_if<foundation::objects::String>(&v->v)) {
        std::string out;
        out.reserve(s->bytes.size());
        for (auto b : s->bytes) out.push_back(static_cast<char>(b));
        return out;
    }
    if (const auto* n = std::get_if<std::string>(&v->v)) return *n;
    return {};
}

// The display names of a choice field's /Opt (the second of an
// [export display] pair).
std::vector<std::string> ReadOptNames(const foundation::objects::Dict& d) {
    std::vector<std::string> names;
    const auto* opt = DictGet(d, "Opt");
    const auto* arr =
        opt ? std::get_if<foundation::objects::Array>(&opt->v) : nullptr;
    if (arr == nullptr) return names;
    for (const auto& oi : arr->items) {
        if (const auto* pair = std::get_if<foundation::objects::Array>(&oi.v)) {
            if (pair->items.size() == 2) names.push_back(ReadStrOrName(&pair->items[1]));
            else if (!pair->items.empty()) names.push_back(ReadStrOrName(&pair->items[0]));
        } else {
            names.push_back(ReadStrOrName(&oi));
        }
    }
    return names;
}

std::int64_t ReadInt(const foundation::objects::Value* v,
                     std::int64_t fallback) {
    if (v == nullptr) return fallback;
    if (const auto* i = std::get_if<std::int64_t>(&v->v)) return *i;
    return fallback;
}

}  // namespace

void Document::LoadAcroFormFields(Aspose::Pdf::Forms::Form& form) {
    namespace F = Aspose::Pdf::Forms;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());

    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    if (trailer_bundle.root_id == 0) return;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return;

    // Resolve /AcroForm (ref or inline) → its dict.
    std::uint32_t acroform_id = 0;
    const auto* acro =
        ResolveAcroForm(dump, DictGet(*catalog_dict, "AcroForm"), acroform_id);
    if (acro == nullptr) return;

    // /SigFlags → SignaturesExist / AppendOnly.
    if (const std::int64_t sf = ReadInt(DictGet(*acro, "SigFlags"), 0)) {
        if (sf & 1) form.SignaturesExist(true);
        if (sf & 2) form.SignaturesAppendOnly(true);
    }

    const auto* fields = DictGet(*acro, "Fields");
    const auto* fields_arr =
        fields ? std::get_if<foundation::objects::Array>(&fields->v) : nullptr;
    if (fields_arr == nullptr) return;

    for (const auto& item : fields_arr->items) {
        const auto* ref = std::get_if<foundation::objects::Ref>(&item.v);
        if (ref == nullptr) continue;
        const auto* fobj = FindObject(dump, ref->id);
        const auto* fdict =
            fobj ? std::get_if<foundation::objects::Dict>(&fobj->value.v)
                 : nullptr;
        if (fdict == nullptr) continue;

        const std::string ft = ReadStrOrName(DictGet(*fdict, "FT"));
        const std::int64_t ff = ReadInt(DictGet(*fdict, "Ff"), 0);
        const std::string t = ReadStrOrName(DictGet(*fdict, "T"));
        const std::string vstr = ReadStrOrName(DictGet(*fdict, "V"));

        // Field has no /FT and no /T — not a terminal field we model.
        if (ft.empty() && t.empty()) continue;

        // Concrete subclass per /FT + /Ff (inverse of FieldKindOf).
        const Aspose::Pdf::Rectangle rect0(0.0, 0.0, 0.0, 0.0, false);
        std::unique_ptr<F::Field> field;
        if (ft == "Sig") {
            auto sf = std::make_unique<F::SignatureField>(*this, rect0);
            const auto* vv = DictGet(*fdict, "V");
            const auto* vr =
                vv ? std::get_if<foundation::objects::Ref>(&vv->v) : nullptr;
            const auto* so = vr ? FindObject(dump, vr->id) : nullptr;
            const auto* sd =
                so ? std::get_if<foundation::objects::Dict>(&so->value.v)
                   : nullptr;
            if (sd != nullptr) {
                auto s = std::make_shared<F::Signature>();
                s->document_ = this;
                s->field_name_ = t;
                s->Reason(ReadStrOrName(DictGet(*sd, "Reason")));
                s->Location(ReadStrOrName(DictGet(*sd, "Location")));
                s->ContactInfo(ReadStrOrName(DictGet(*sd, "ContactInfo")));
                if (const auto* br = DictGet(*sd, "ByteRange"))
                    if (const auto* arr =
                            std::get_if<foundation::objects::Array>(&br->v))
                        for (const auto& e : arr->items)
                            if (const auto* n = std::get_if<std::int64_t>(&e.v))
                                s->byte_range_.push_back(static_cast<int>(*n));
                sf->signature_ = s.get();
                sf->loaded_signature_ = std::move(s);
            }
            field = std::move(sf);
        } else if (ft == "Btn") {
            if (ff & (1LL << 16))
                field = std::make_unique<F::ButtonField>(*this, rect0);
            else if (ff & (1LL << 15))
                field = std::make_unique<F::RadioButtonField>(*this);
            else
                field = std::make_unique<F::CheckboxField>(*this);
        } else if (ft == "Ch") {
            if (ff & (1LL << 17))
                field = std::make_unique<F::ComboBoxField>(*this);
            else
                field = std::make_unique<F::ListBoxField>(*this, rect0);
        } else if (ff & (1LL << 25)) {
            field = std::make_unique<F::RichTextBoxField>();
        } else if (ff & (1LL << 20)) {
            field = std::make_unique<F::FileSelectBoxField>();
        } else if (ff & (1LL << 13)) {
            field = std::make_unique<F::PasswordBoxField>();
        } else {
            field = std::make_unique<F::TextBoxField>(*this);
        }

        F::Field* raw = field.get();
        raw->PartialName(t);
        // Check box / radio button: the on-state of the field's widget
        // (its own /AP when merged, else the first kid's).
        if (ft == "Btn" && (ff & (1LL << 16)) == 0) {
            foundation::objects::Dict w = *fdict;
            if (const auto* kv = DictGet(*fdict, "Kids"))
                if (const auto* ka = std::get_if<foundation::objects::Array>(&kv->v); ka && !ka->items.empty())
                    w = ResolveDictCopy(ka->items.front(), dump);
            if (DictGet(w, "AP") != nullptr) {
                raw->loaded_checked_state_ = WidgetOnState(w, dump);
                if (auto* cb = dynamic_cast<F::CheckboxField*>(raw)) cb->ActiveState(raw->loaded_checked_state_);
            }
        }
        raw->ReadOnly((ff & (1LL << 0)) != 0);
        raw->Required((ff & (1LL << 1)) != 0);
        raw->Exportable((ff & (1LL << 2)) == 0);

        // /Rect → Rectangle.
        if (const auto* r = DictGet(*fdict, "Rect")) {
            if (const auto* arr =
                    std::get_if<foundation::objects::Array>(&r->v)) {
                if (arr->items.size() == 4) {
                    auto num = [](const foundation::objects::Value& v) {
                        if (const auto* d = std::get_if<double>(&v.v))
                            return *d;
                        if (const auto* i = std::get_if<std::int64_t>(&v.v))
                            return static_cast<double>(*i);
                        return 0.0;
                    };
                    raw->Rect(Aspose::Pdf::Rectangle(
                        num(arr->items[0]), num(arr->items[1]),
                        num(arr->items[2]), num(arr->items[3]), false));
                }
            }
        }

        // Type-specific state.
        if (auto* tx = dynamic_cast<F::TextBoxField*>(raw)) {
            tx->Multiline((ff & (1LL << 12)) != 0);
            tx->ForceCombs((ff & (1LL << 24)) != 0);
            tx->MaxLen(static_cast<int>(ReadInt(DictGet(*fdict, "MaxLen"), 0)));
            tx->Value(vstr);
        } else if (auto* cb = dynamic_cast<F::CheckboxField*>(raw)) {
            cb->Value(vstr);
            cb->Checked(!vstr.empty() && vstr != "Off");
        } else if (auto* ch = dynamic_cast<F::ChoiceField*>(raw)) {
            if (const auto* opt = DictGet(*fdict, "Opt")) {
                if (const auto* oarr =
                        std::get_if<foundation::objects::Array>(&opt->v)) {
                    int idx = 0, sel = -1;
                    for (const auto& oi : oarr->items) {
                        std::string name;
                        if (const auto* pair =
                                std::get_if<foundation::objects::Array>(
                                    &oi.v)) {
                            // [export display] — use the display name.
                            if (pair->items.size() == 2)
                                name = ReadStrOrName(&pair->items[1]);
                            else if (!pair->items.empty())
                                name = ReadStrOrName(&pair->items[0]);
                        } else {
                            name = ReadStrOrName(&oi);
                        }
                        ch->AddOption(name);
                        if (!vstr.empty() && name == vstr) sel = idx;
                        ++idx;
                    }
                    if (sel >= 0) ch->Selected(sel);
                }
            }
            ch->Value(vstr);
        } else {
            raw->Value(vstr);
        }

        form.loaded_ids_[raw] = ref->id;
        // Its widgets: the field itself when merged, else its widget /Kids.
        std::vector<std::uint32_t> widget_ids;
        if (const auto* kv = DictGet(*fdict, "Kids")) {
            if (const auto* ka =
                    std::get_if<foundation::objects::Array>(&kv->v)) {
                for (const auto& k : ka->items)
                    if (const auto* kr =
                            std::get_if<foundation::objects::Ref>(&k.v))
                        widget_ids.push_back(kr->id);
            }
        } else {
            widget_ids.push_back(ref->id);
        }
        form.loaded_widget_ids_[raw] = std::move(widget_ids);
        if (const auto* qv = DictGet(*fdict, "Q")) {
            const auto q = ReadInt(qv, 0);
            raw->TextHorizontalAlignment(
                q == 1 ? Aspose::Pdf::HorizontalAlignment::Center
                : q == 2 ? Aspose::Pdf::HorizontalAlignment::Right
                         : Aspose::Pdf::HorizontalAlignment::Left);
        }
        if (const auto* fv = DictGet(*fdict, "F"))
            raw->Flags(static_cast<Aspose::Pdf::Annotations::AnnotationFlags>(
                ReadInt(fv, 0)));
        {
            // Decoration (/MK colours, /BS border) of the first widget.
            foundation::objects::Dict w0 = *fdict;
            if (const auto* kv = DictGet(*fdict, "Kids"))
                if (const auto* ka = std::get_if<foundation::objects::Array>(&kv->v); ka && !ka->items.empty())
                    w0 = ResolveDictCopy(ka->items.front(), dump);
            const auto c = ChromeOfWidget(w0, dump);
            if (c.has_background)
                raw->Characteristics().Background(
                    Aspose::Pdf::Color::FromRgb(c.background[0], c.background[1], c.background[2]));
            if (c.has_border)
                raw->Characteristics().Border(Aspose::Pdf::Color::FromRgb(c.border[0], c.border[1], c.border[2]));
            raw->Border().Width(static_cast<int>(c.width + 0.5));
            using BS = Aspose::Pdf::Annotations::BorderStyle;
            raw->Border().Style(c.style == 'D' ? BS::Dashed : c.style == 'B' ? BS::Beveled
                                : c.style == 'I' ? BS::Inset : c.style == 'U' ? BS::Underline : BS::Solid);
            form.loaded_decor_[raw] = DecorKey(raw);
        }
        // Calculation script: /AA /C, a JavaScript action whose /JS is a
        // string or a stream.
        if (const auto* aav = DictGet(*fdict, "AA")) {
            const auto aa = ResolveDictCopy(*aav, dump);
            if (const auto* cv = DictGet(aa, "C")) {
                const auto c = ResolveDictCopy(*cv, dump);
                if (const auto* js = DictGet(c, "JS")) {
                    const foundation::objects::Value* jv = js;
                    if (const auto* jr = std::get_if<foundation::objects::Ref>(&js->v))
                        if (const auto* jo = FindObject(dump, jr->id)) jv = &jo->value;
                    if (const auto* st = std::get_if<foundation::objects::Stream>(&jv->v)) {
                        std::vector<std::byte> body(st->body.begin(), st->body.end());
                        if (StreamIsFlate(st->header)) {
                            try { body = foundation::flate::Decode(body); } catch (const std::exception&) { body.clear(); }
                        }
                        raw->CalculationScript(std::string(reinterpret_cast<const char*>(body.data()), body.size()));
                    } else {
                        raw->CalculationScript(ReadStrOrName(jv));
                    }
                }
            }
        }
        form.loaded_values_[raw] = FieldEffectiveValue(raw);
        form.loaded_attrs_[raw] = FieldAttrsKey(raw);
        form.fields_.push_back(raw);
        raw->owner_form_ = &form;
        form.owned_fields_.push_back(std::move(field));
    }
    form.loaded_count_ = form.owned_fields_.size();
    // Calculation order (/CO): references to fields.
    if (const auto* co = DictGet(*acro, "CO")) {
        if (const auto* ca = std::get_if<foundation::objects::Array>(&co->v)) {
            std::vector<F::Field*> order;
            for (const auto& it : ca->items) {
                const auto* r = std::get_if<foundation::objects::Ref>(&it.v);
                if (r == nullptr) continue;
                for (const auto& [f, id] : form.loaded_ids_)
                    if (id == r->id) order.push_back(const_cast<F::Field*>(f));
            }
            form.calculated_fields_ = std::move(order);
        }
    }
}

namespace {

// The numbers of an array value (empty when not an array).
std::vector<double> AnnotNumbers(const foundation::objects::Value* v) {
    std::vector<double> out;
    const auto* a = v ? std::get_if<foundation::objects::Array>(&v->v) : nullptr;
    if (a == nullptr) return out;
    for (const auto& it : a->items) {
        if (const auto* d = std::get_if<double>(&it.v)) out.push_back(*d);
        else if (const auto* i = std::get_if<std::int64_t>(&it.v)) out.push_back(static_cast<double>(*i));
    }
    return out;
}

}  // namespace

void Document::LoadPageAnnotations(
        std::size_t leaf,
        Aspose::Pdf::Annotations::AnnotationCollection& coll,
        Aspose::Pdf::Page& page) {
    namespace A = Aspose::Pdf::Annotations;
    if (tree_ == nullptr || leaf >= tree_->leaves.size()) return;

    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }

    const std::uint32_t page_id = tree_->leaves[leaf].id;
    const auto* page_obj = FindObject(dump, page_id);
    const auto* page_dict =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;
    if (page_dict == nullptr) return;
    const foundation::objects::Array annots_arr =
        PageAnnotsArray(*page_dict, dump);

    for (const auto& item : annots_arr.items) {
        const auto* ref = std::get_if<foundation::objects::Ref>(&item.v);
        if (ref == nullptr) continue;
        const auto* aobj = FindObject(dump, ref->id);
        const auto* adict =
            aobj ? std::get_if<foundation::objects::Dict>(&aobj->value.v)
                 : nullptr;
        if (adict == nullptr) continue;

        const std::string subtype = ReadStrOrName(DictGet(*adict, "Subtype"));
        const std::string contents = ReadStrOrName(DictGet(*adict, "Contents"));

        Aspose::Pdf::Rectangle rect(0.0, 0.0, 0.0, 0.0, false);
        if (const auto* r = DictGet(*adict, "Rect")) {
            if (const auto* arr =
                    std::get_if<foundation::objects::Array>(&r->v)) {
                if (arr->items.size() == 4) {
                    auto num = [](const foundation::objects::Value& v) {
                        if (const auto* d = std::get_if<double>(&v.v))
                            return *d;
                        if (const auto* i = std::get_if<std::int64_t>(&v.v))
                            return static_cast<double>(*i);
                        return 0.0;
                    };
                    rect = Aspose::Pdf::Rectangle(
                        num(arr->items[0]), num(arr->items[1]),
                        num(arr->items[2]), num(arr->items[3]), false);
                }
            }
        }

        // Concrete subclass per /Subtype (clean (Page&, Rect) ctors only;
        // subtypes needing extra construction args — FreeText, Line, Ink,
        // Polygon, FileAttachment — are left in place, preserved losslessly).
        std::unique_ptr<A::Annotation> annot;
        if (subtype == "Text")
            annot = std::make_unique<A::TextAnnotation>(page, rect);
        else if (subtype == "Link")
            annot = std::make_unique<A::LinkAnnotation>(page, rect);
        else if (subtype == "Square")
            annot = std::make_unique<A::SquareAnnotation>(page, rect);
        else if (subtype == "Circle")
            annot = std::make_unique<A::CircleAnnotation>(page, rect);
        else if (subtype == "Highlight")
            annot = std::make_unique<A::HighlightAnnotation>(page, rect);
        else if (subtype == "Underline")
            annot = std::make_unique<A::UnderlineAnnotation>(page, rect);
        else if (subtype == "Squiggly")
            annot = std::make_unique<A::SquigglyAnnotation>(page, rect);
        else if (subtype == "StrikeOut")
            annot = std::make_unique<A::StrikeOutAnnotation>(page, rect);
        else if (subtype == "Stamp")
            annot = std::make_unique<A::StampAnnotation>(page, rect);
        else if (subtype == "Caret")
            annot = std::make_unique<A::CaretAnnotation>(page, rect);
        else if (subtype == "Watermark")
            annot = std::make_unique<A::WatermarkAnnotation>(page, rect);
        else if (subtype == "Redact")
            annot = std::make_unique<A::RedactionAnnotation>(page, rect);
        else if (subtype == "Line") {
            const auto l = AnnotNumbers(DictGet(*adict, "L"));
            annot = std::make_unique<A::LineAnnotation>(
                page, rect,
                Aspose::Pdf::Point(l.size() == 4 ? l[0] : rect.LLX(), l.size() == 4 ? l[1] : rect.LLY()),
                Aspose::Pdf::Point(l.size() == 4 ? l[2] : rect.URX(), l.size() == 4 ? l[3] : rect.URY()));
        } else if (subtype == "Ink") {
            A::InkAnnotation::StrokeList strokes;
            if (const auto* iv = DictGet(*adict, "InkList"))
                if (const auto* ia = std::get_if<foundation::objects::Array>(&iv->v))
                    for (const auto& stroke : ia->items) {
                        const auto pts = AnnotNumbers(&stroke);
                        A::InkAnnotation::Stroke st;
                        for (std::size_t k = 0; k + 1 < pts.size(); k += 2)
                            st.emplace_back(pts[k], pts[k + 1]);
                        strokes.push_back(std::move(st));
                    }
            annot = std::make_unique<A::InkAnnotation>(page, rect, std::move(strokes));
        } else if (subtype == "Polygon" || subtype == "PolyLine") {
            const auto v = AnnotNumbers(DictGet(*adict, "Vertices"));
            std::vector<Aspose::Pdf::Point> pts;
            for (std::size_t k = 0; k + 1 < v.size(); k += 2) pts.emplace_back(v[k], v[k + 1]);
            if (subtype == "Polygon")
                annot = std::make_unique<A::PolygonAnnotation>(page, rect, std::move(pts));
            else
                annot = std::make_unique<A::PolylineAnnotation>(page, rect, std::move(pts));
        } else if (subtype == "FreeText") {
            annot = std::make_unique<A::FreeTextAnnotation>(page, rect, A::DefaultAppearance());
        } else if (subtype == "FileAttachment") {
            std::string name;
            if (const auto* fs = DictGet(*adict, "FS")) {
                const foundation::objects::Value* fsv = fs;
                if (const auto* r = std::get_if<foundation::objects::Ref>(&fs->v))
                    if (const auto* o = FindObject(dump, r->id)) fsv = &o->value;
                if (const auto* fd = std::get_if<foundation::objects::Dict>(&fsv->v)) {
                    name = ReadStrOrName(DictGet(*fd, "UF"));
                    if (name.empty()) name = ReadStrOrName(DictGet(*fd, "F"));
                } else {
                    name = ReadStrOrName(fs);
                }
            }
            annot = std::make_unique<A::FileAttachmentAnnotation>(
                page, rect, Aspose::Pdf::FileSpecification(name));
        } else
            continue;  // out-of-scope subtype — preserved on disk

        A::Annotation* raw = annot.get();
        if (!contents.empty()) raw->Contents(contents);
        Aspose::Pdf::Annotations::AnnotationCollection::LoadedProps props;
        props.contents = raw->Contents();
        if (auto* m = dynamic_cast<A::MarkupAnnotation*>(raw)) {
            m->Title(ReadStrOrName(DictGet(*adict, "T")));
            m->Subject(ReadStrOrName(DictGet(*adict, "Subj")));
            props.title = m->Title();
            props.subject = m->Subject();
        }
        if (const auto* cv = DictGet(*adict, "C"))
            if (const auto* ca = std::get_if<foundation::objects::Array>(&cv->v);
                ca && ca->items.size() == 3) {
                auto comp = [](const foundation::objects::Value& v) {
                    if (const auto* d = std::get_if<double>(&v.v)) return *d;
                    if (const auto* i = std::get_if<std::int64_t>(&v.v)) return static_cast<double>(*i);
                    return 0.0;
                };
                props.has_color = true;
                props.r = comp(ca->items[0]);
                props.g = comp(ca->items[1]);
                props.b = comp(ca->items[2]);
                raw->Color(Aspose::Pdf::Color::FromRgb(props.r, props.g, props.b));
            }
        if (auto* t = dynamic_cast<A::TextAnnotation*>(raw)) {
            const auto* ov = DictGet(*adict, "Open");
            const auto* ob = ov ? std::get_if<bool>(&ov->v) : nullptr;
            t->Open(ob != nullptr && *ob);
            props.open = t->Open();
        }
        if (auto* tm = dynamic_cast<A::TextMarkupAnnotation*>(raw)) {
            if (const auto* qv = DictGet(*adict, "QuadPoints"))
                if (const auto* qa = std::get_if<foundation::objects::Array>(&qv->v)) {
                    auto comp = [](const foundation::objects::Value& v) {
                        if (const auto* d = std::get_if<double>(&v.v)) return *d;
                        if (const auto* i = std::get_if<std::int64_t>(&v.v)) return static_cast<double>(*i);
                        return 0.0;
                    };
                    for (std::size_t q = 0; q + 1 < qa->items.size(); q += 2)
                        tm->quad_points_.emplace_back(comp(qa->items[q]), comp(qa->items[q + 1]));
                }
        }
        coll.loaded_props_[raw] = props;
        coll.loaded_ids_[raw] = ref->id;
        coll.owned_.push_back(std::move(annot));
        coll.Add(*raw);
    }
    coll.loaded_count_ = coll.owned_.size();
}

namespace {

// Decode an /EmbeddedFile stream body per its /Filter (FlateDecode or none;
// other filters fall through as raw bytes).
std::vector<std::byte> DecodeStreamBody(const foundation::objects::Stream& s) {
    bool flate = false;
    if (const auto* f = DictGet(s.header, "Filter")) {
        if (const auto* n = std::get_if<std::string>(&f->v))
            flate = (*n == "FlateDecode");
        else if (const auto* arr =
                     std::get_if<foundation::objects::Array>(&f->v)) {
            for (const auto& it : arr->items)
                if (const auto* n = std::get_if<std::string>(&it.v))
                    if (*n == "FlateDecode") flate = true;
        }
    }
    std::vector<std::byte> body(s.body.begin(), s.body.end());
    if (flate) {
        try {
            return foundation::flate::Decode(
                std::span<const std::byte>(body.data(), body.size()));
        } catch (const std::exception&) {
            return {};
        }
    }
    return body;
}

// Resolve a Value (Ref or inline) to the indirect object dict it denotes.
const foundation::objects::Dict* DerefDict(
        const foundation::objects::Dump& dump,
        const foundation::objects::Value* v) {
    if (v == nullptr) return nullptr;
    if (const auto* d = std::get_if<foundation::objects::Dict>(&v->v))
        return d;
    if (const auto* ref = std::get_if<foundation::objects::Ref>(&v->v)) {
        const auto* obj = FindObject(dump, ref->id);
        return obj ? std::get_if<foundation::objects::Dict>(&obj->value.v)
                   : nullptr;
    }
    return nullptr;
}

// Walk an /EmbeddedFiles name-tree node (flat /Names array or /Kids
// subtrees), appending (key, filespec-dict) pairs.
void CollectNameTree(
        const foundation::objects::Dump& dump,
        const foundation::objects::Dict* node,
        std::vector<std::pair<std::string,
                              const foundation::objects::Dict*>>& out,
        int depth) {
    if (node == nullptr || depth > 50) return;
    if (const auto* names = DictGet(*node, "Names")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&names->v)) {
            for (std::size_t i = 0; i + 1 < arr->items.size(); i += 2) {
                std::string key;
                if (const auto* s = std::get_if<foundation::objects::String>(
                        &arr->items[i].v)) {
                    for (auto b : s->bytes)
                        key.push_back(static_cast<char>(b));
                }
                const auto* fsd = DerefDict(dump, &arr->items[i + 1]);
                if (fsd) out.emplace_back(std::move(key), fsd);
            }
        }
    }
    if (const auto* kids = DictGet(*node, "Kids")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&kids->v)) {
            for (const auto& it : arr->items)
                CollectNameTree(dump, DerefDict(dump, &it), out, depth + 1);
        }
    }
}

}  // namespace

void Document::LoadEmbeddedFiles(EmbeddedFileCollection& coll) {
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    if (trailer_bundle.root_id == 0) return;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return;

    const auto* names = DerefDict(dump, DictGet(*catalog_dict, "Names"));
    if (names == nullptr) return;
    const auto* ef = DerefDict(dump, DictGet(*names, "EmbeddedFiles"));
    if (ef == nullptr) return;

    std::vector<std::pair<std::string, const foundation::objects::Dict*>>
        leaves;
    CollectNameTree(dump, ef, leaves, 0);

    for (const auto& [key, fsd] : leaves) {
        FileSpecification fs;
        const std::string name = ReadStrOrName(DictGet(*fsd, "UF")).empty()
                                     ? ReadStrOrName(DictGet(*fsd, "F"))
                                     : ReadStrOrName(DictGet(*fsd, "UF"));
        fs.Name(name);
        const std::string desc = ReadStrOrName(DictGet(*fsd, "Desc"));
        if (!desc.empty()) fs.Description(desc);

        // /EF << /F <stream-ref> >> → the embedded-file stream bytes.
        if (const auto* efd = DerefDict(dump, DictGet(*fsd, "EF"))) {
            const foundation::objects::Value* sref = DictGet(*efd, "F");
            if (sref == nullptr) sref = DictGet(*efd, "UF");
            if (const auto* r =
                    sref ? std::get_if<foundation::objects::Ref>(&sref->v)
                         : nullptr) {
                const auto* sobj = FindObject(dump, r->id);
                if (sobj) {
                    if (const auto* st = std::get_if<foundation::objects::Stream>(
                            &sobj->value.v)) {
                        fs.content_ = DecodeStreamBody(*st);
                    }
                }
            }
        }
        coll.Add(key.empty() ? name : key, std::move(fs));
    }
    coll.loaded_count_ = static_cast<std::size_t>(coll.Count());
}

namespace {

// Walk a /Dests name-tree node (flat /Names array or /Kids subtrees),
// collecting (key, destination-value) pairs. Unlike CollectNameTree this keeps
// the raw Value so array-form and dict-form (/D) destinations both survive.
void CollectDestLeaves(
        const foundation::objects::Dump& dump,
        const foundation::objects::Dict* node,
        std::vector<std::pair<std::string,
                              const foundation::objects::Value*>>& out,
        int depth) {
    if (node == nullptr || depth > 50) return;
    if (const auto* names = DictGet(*node, "Names")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&names->v)) {
            for (std::size_t i = 0; i + 1 < arr->items.size(); i += 2) {
                std::string key;
                if (const auto* s = std::get_if<foundation::objects::String>(
                        &arr->items[i].v)) {
                    for (auto b : s->bytes)
                        key.push_back(static_cast<char>(b));
                }
                out.emplace_back(std::move(key), &arr->items[i + 1]);
            }
        }
    }
    if (const auto* kids = DictGet(*node, "Kids")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&kids->v)) {
            for (const auto& it : arr->items)
                CollectDestLeaves(dump, DerefDict(dump, &it), out, depth + 1);
        }
    }
}

// Resolve a /Dests leaf value to its destination array — direct array, a
// dict with a /D array, or an indirect reference to either.
const foundation::objects::Array* ResolveDestArray(
        const foundation::objects::Dump& dump,
        const foundation::objects::Value* v) {
    if (v == nullptr) return nullptr;
    if (const auto* a = std::get_if<foundation::objects::Array>(&v->v))
        return a;
    if (const auto* d = std::get_if<foundation::objects::Dict>(&v->v)) {
        if (const auto* dd = DictGet(*d, "D"))
            return std::get_if<foundation::objects::Array>(&dd->v);
    }
    if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v)) {
        const auto* o = FindObject(dump, r->id);
        if (o == nullptr) return nullptr;
        if (const auto* a =
                std::get_if<foundation::objects::Array>(&o->value.v))
            return a;
        if (const auto* d =
                std::get_if<foundation::objects::Dict>(&o->value.v)) {
            if (const auto* dd = DictGet(*d, "D"))
                return std::get_if<foundation::objects::Array>(&dd->v);
        }
    }
    return nullptr;
}

double DestOperand(const foundation::objects::Array& arr, std::size_t i) {
    if (i >= arr.items.size()) return 0.0;
    const auto& v = arr.items[i].v;
    if (const auto* d = std::get_if<double>(&v)) return *d;
    if (const auto* n = std::get_if<std::int64_t>(&v))
        return static_cast<double>(*n);
    return 0.0;  // null ("unchanged") or non-numeric → 0
}

}  // namespace

void Document::LoadNamedDestinations(NamedDestinationCollection& coll) {
    if (tree_ == nullptr) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    if (trailer_bundle.root_id == 0) return;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return;

    const auto* names = DerefDict(dump, DictGet(*catalog_dict, "Names"));
    if (names == nullptr) return;
    const auto* dests = DerefDict(dump, DictGet(*names, "Dests"));
    if (dests == nullptr) return;

    std::vector<std::pair<std::string, const foundation::objects::Value*>>
        leaves;
    CollectDestLeaves(dump, dests, leaves, 0);

    for (const auto& [name, value] : leaves) {
        const auto* arr = ResolveDestArray(dump, value);
        if (arr == nullptr || arr->items.empty()) continue;

        // First element: the target page (indirect ref → page index, or a
        // 0-based integer page index for remote-style destinations).
        int page_number = 0;
        const auto& page_v = arr->items[0].v;
        if (const auto* r = std::get_if<foundation::objects::Ref>(&page_v)) {
            for (std::size_t i = 0; i < tree_->leaves.size(); ++i) {
                if (tree_->leaves[i].id == r->id) {
                    page_number = static_cast<int>(i) + 1;
                    break;
                }
            }
        } else if (const auto* n = std::get_if<std::int64_t>(&page_v)) {
            page_number = static_cast<int>(*n) + 1;
        }
        if (page_number < 1) continue;

        std::string verb;
        if (arr->items.size() >= 2) {
            if (const auto* s =
                    std::get_if<std::string>(&arr->items[1].v)) {
                verb = *s;
            }
        }

        // Operands start at array index 2.
        const double o0 = DestOperand(*arr, 2);
        const double o1 = DestOperand(*arr, 3);
        const double o2 = DestOperand(*arr, 4);
        const double o3 = DestOperand(*arr, 5);
        using namespace Aspose::Pdf::Annotations;
        if (verb == "XYZ") {
            coll.Add(name, XYZExplicitDestination{page_number, o0, o1, o2});
        } else if (verb == "FitH") {
            coll.Add(name, FitHExplicitDestination{page_number, o0});
        } else if (verb == "FitV") {
            coll.Add(name, FitVExplicitDestination{page_number, o0});
        } else if (verb == "FitR") {
            coll.Add(name,
                     FitRExplicitDestination{page_number, o0, o1, o2, o3});
        } else if (verb == "FitB") {
            coll.Add(name, FitBExplicitDestination{page_number});
        } else if (verb == "FitBH") {
            coll.Add(name, FitBHExplicitDestination{page_number, o0});
        } else if (verb == "FitBV") {
            coll.Add(name, FitBVExplicitDestination{page_number, o0});
        } else {  // "Fit" and any unrecognised verb → whole-page fit
            coll.Add(name, FitExplicitDestination{page_number});
        }
    }
    coll.loaded_count_ = static_cast<std::size_t>(coll.Count());
}

namespace {

// Resolve the leading element of a /D-style destination array to a 1-based
// page number (indirect page ref → tree index, or integer page index + 1).
int DestPageNumber(const foundation::pages_tree::Tree& tree,
                   const foundation::objects::Value& page_v) {
    if (const auto* r = std::get_if<foundation::objects::Ref>(&page_v.v)) {
        for (std::size_t i = 0; i < tree.leaves.size(); ++i) {
            if (tree.leaves[i].id == r->id) return static_cast<int>(i) + 1;
        }
    } else if (const auto* n = std::get_if<std::int64_t>(&page_v.v)) {
        return static_cast<int>(*n) + 1;
    }
    return 0;
}

// Build the typed ExplicitDestination for a destination array
// ([page /verb ops…]). Returns null when the page is unresolvable.
std::unique_ptr<Aspose::Pdf::Annotations::IAppointment> BuildExplicitDest(
        const foundation::pages_tree::Tree& tree,
        const foundation::objects::Array& arr) {
    using namespace Aspose::Pdf::Annotations;
    if (arr.items.empty()) return nullptr;
    const int page = DestPageNumber(tree, arr.items[0]);
    if (page < 1) return nullptr;
    std::string verb;
    if (arr.items.size() >= 2) {
        if (const auto* s = std::get_if<std::string>(&arr.items[1].v))
            verb = *s;
    }
    const double o0 = DestOperand(arr, 2);
    const double o1 = DestOperand(arr, 3);
    const double o2 = DestOperand(arr, 4);
    const double o3 = DestOperand(arr, 5);
    if (verb == "XYZ")
        return std::make_unique<XYZExplicitDestination>(page, o0, o1, o2);
    if (verb == "FitH")
        return std::make_unique<FitHExplicitDestination>(page, o0);
    if (verb == "FitV")
        return std::make_unique<FitVExplicitDestination>(page, o0);
    if (verb == "FitR")
        return std::make_unique<FitRExplicitDestination>(page, o0, o1, o2, o3);
    if (verb == "FitB")
        return std::make_unique<FitBExplicitDestination>(page);
    if (verb == "FitBH")
        return std::make_unique<FitBHExplicitDestination>(page, o0);
    if (verb == "FitBV")
        return std::make_unique<FitBVExplicitDestination>(page, o0);
    return std::make_unique<FitExplicitDestination>(page);
}

// A parsed outline node (no foundation types) — converted into the public
// OutlineItemCollection tree via the public API afterwards.
struct RawOutline {
    std::string title;
    bool bold = false;
    bool italic = false;
    bool open = true;
    std::unique_ptr<Aspose::Pdf::Annotations::IAppointment> destination;
    std::unique_ptr<Aspose::Pdf::Annotations::PdfAction> action;
    std::vector<RawOutline> children;
};

// Parse one /Outlines item dict into a RawOutline, recursing /First / /Next.
RawOutline ParseOutlineItem(Document& doc,
                            const foundation::pages_tree::Tree& tree,
                            const foundation::objects::Dump& dump,
                            const foundation::objects::Dict& item) {
    RawOutline r;
    r.title = ReadStrOrName(DictGet(item, "Title"));

    if (const auto* f = DictGet(item, "F")) {
        std::int64_t flags = 0;
        if (const auto* n = std::get_if<std::int64_t>(&f->v)) flags = *n;
        r.italic = (flags & 1) != 0;  // PDF §12.3.3: bit 1 Italic, bit 2 Bold
        r.bold = (flags & 2) != 0;
    }
    if (const auto* c = DictGet(item, "Count")) {
        if (const auto* n = std::get_if<std::int64_t>(&c->v)) r.open = *n >= 0;
    }

    // Navigation target: /Dest (array → explicit, name/string → named) or
    // /A /URI → GoToURIAction.
    if (const auto* dst = DictGet(item, "Dest")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&dst->v)) {
            r.destination = BuildExplicitDest(tree, *arr);
        } else if (const auto* nm = std::get_if<std::string>(&dst->v)) {
            r.destination =
                std::make_unique<Aspose::Pdf::Annotations::NamedDestination>(
                    doc, *nm);
        } else if (const auto* s =
                       std::get_if<foundation::objects::String>(&dst->v)) {
            std::string name;
            for (auto b : s->bytes) name.push_back(static_cast<char>(b));
            r.destination =
                std::make_unique<Aspose::Pdf::Annotations::NamedDestination>(
                    doc, name);
        }
    }
    if (!r.destination) {
        if (const auto* ad = DerefDict(dump, DictGet(item, "A"))) {
            const std::string s = ReadStrOrName(DictGet(*ad, "S"));
            if (s == "URI") {
                r.action =
                    std::make_unique<Aspose::Pdf::Annotations::GoToURIAction>(
                        ReadStrOrName(DictGet(*ad, "URI")));
            }
        }
    }

    const auto* child = DerefDict(dump, DictGet(item, "First"));
    int guard = 0;
    while (child != nullptr && guard++ < 100000) {
        r.children.push_back(ParseOutlineItem(doc, tree, dump, *child));
        child = DerefDict(dump, DictGet(*child, "Next"));
    }
    return r;
}

// Convert a RawOutline into a node added under `parent`, using only the
// public OutlineItemCollection API (Add deep-copies into the tree).
void AttachOutline(const RawOutline& r, Aspose::Pdf::Outlines& parent,
                   Aspose::Pdf::OutlineCollection& root) {
    Aspose::Pdf::OutlineItemCollection node{root};
    node.Title(r.title);
    node.Bold(r.bold);
    node.Italic(r.italic);
    node.Open(r.open);
    if (r.destination)
        node.Destination(*r.destination);
    else if (r.action)
        node.Action(*r.action);
    parent.Add(node);
    Aspose::Pdf::OutlineItemCollection& added = parent[parent.Count()];
    for (const auto& c : r.children) AttachOutline(c, added, root);
}

}  // namespace

void Document::LoadOutlines(OutlineCollection& root) {
    if (tree_ == nullptr) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    if (trailer_bundle.root_id == 0) return;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return;

    const auto* outlines = DerefDict(dump, DictGet(*catalog_dict, "Outlines"));
    if (outlines == nullptr) return;

    const auto* item = DerefDict(dump, DictGet(*outlines, "First"));
    int guard = 0;
    while (item != nullptr && guard++ < 100000) {
        RawOutline r = ParseOutlineItem(*this, *tree_, dump, *item);
        AttachOutline(r, root, root);
        item = DerefDict(dump, DictGet(*item, "Next"));
    }
}

Document::OutlineNode Document::OutlineNodeFromItem(
        const OutlineItemCollection& item) const {
    OutlineNode n;
    n.title = item.Title();
    n.bold = item.Bold();
    n.italic = item.Italic();
    n.open = item.Open();

    if (const auto* dest = item.Destination()) {
        if (const auto* ed = dynamic_cast<
                const Aspose::Pdf::Annotations::ExplicitDestination*>(dest)) {
            n.page = ed->PageNumber();
            std::istringstream iss(ed->ToString());  // "<page> <verb> <ops…>"
            std::string page_tok;
            iss >> page_tok >> n.dest_verb;
            double op;
            while (iss >> op) n.dest_ops.push_back(op);
        } else if (const auto* nd = dynamic_cast<
                       const Aspose::Pdf::Annotations::NamedDestination*>(
                       dest)) {
            n.named_dest = nd->Name();
        }
    } else if (const auto* act = item.Action()) {
        if (const auto* uri = dynamic_cast<
                const Aspose::Pdf::Annotations::GoToURIAction*>(act)) {
            n.uri = uri->URI();
        }
    }

    for (int i = 1; i <= item.Count(); ++i)
        n.children.push_back(OutlineNodeFromItem(item[i]));
    return n;
}

namespace {

// NumberingStyle ↔ PDF /S name (PDF §12.4.2). NumberingStyle::None has no /S.
const char* NumberingStyleToName(Aspose::Pdf::NumberingStyle s) {
    switch (s) {
        case Aspose::Pdf::NumberingStyle::NumeralsArabic: return "D";
        case Aspose::Pdf::NumberingStyle::NumeralsRomanUppercase: return "R";
        case Aspose::Pdf::NumberingStyle::NumeralsRomanLowercase: return "r";
        case Aspose::Pdf::NumberingStyle::LettersUppercase: return "A";
        case Aspose::Pdf::NumberingStyle::LettersLowercase: return "a";
        case Aspose::Pdf::NumberingStyle::None: return "";
    }
    return "";
}

Aspose::Pdf::NumberingStyle NumberingStyleFromName(const std::string& s) {
    if (s == "D") return Aspose::Pdf::NumberingStyle::NumeralsArabic;
    if (s == "R") return Aspose::Pdf::NumberingStyle::NumeralsRomanUppercase;
    if (s == "r") return Aspose::Pdf::NumberingStyle::NumeralsRomanLowercase;
    if (s == "A") return Aspose::Pdf::NumberingStyle::LettersUppercase;
    if (s == "a") return Aspose::Pdf::NumberingStyle::LettersLowercase;
    return Aspose::Pdf::NumberingStyle::None;
}

// Walk a /PageLabels number-tree node (flat /Nums array or /Kids subtrees),
// collecting (page-index, label-dict) pairs.
void CollectNumberTree(
        const foundation::objects::Dump& dump,
        const foundation::objects::Dict* node,
        std::vector<std::pair<int, const foundation::objects::Dict*>>& out,
        int depth) {
    if (node == nullptr || depth > 50) return;
    if (const auto* nums = DictGet(*node, "Nums")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&nums->v)) {
            for (std::size_t i = 0; i + 1 < arr->items.size(); i += 2) {
                const auto* k =
                    std::get_if<std::int64_t>(&arr->items[i].v);
                const auto* d = DerefDict(dump, &arr->items[i + 1]);
                if (k != nullptr && d != nullptr)
                    out.emplace_back(static_cast<int>(*k), d);
            }
        }
    }
    if (const auto* kids = DictGet(*node, "Kids")) {
        if (const auto* arr =
                std::get_if<foundation::objects::Array>(&kids->v)) {
            for (const auto& it : arr->items)
                CollectNumberTree(dump, DerefDict(dump, &it), out, depth + 1);
        }
    }
}

}  // namespace

std::vector<std::byte> Document::AppendPageLabelsUpdate(
        const std::vector<std::byte>& working) const {
    if (!page_labels_ || (page_labels_->ranges_.empty() &&
                          page_labels_->loaded_count_ == 0)) {
        return working;
    }

    auto working_span =
        std::span<const std::byte>(working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0 || trailer_bundle.size == 0) {
        return working;
    }

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return working;

    // Build /PageLabels << /Nums [idx0 <<dict0>> idx1 <<dict1>> …] >>.
    foundation::objects::Array nums;
    for (const auto& [start, label] : page_labels_->ranges_) {
        nums.items.push_back(
            foundation::objects::Value{static_cast<std::int64_t>(start)});

        foundation::objects::Dict d;
        const char* style = NumberingStyleToName(label.NumberingStyle());
        if (style[0] != '\0') {
            d.entries.emplace_back(
                "S", foundation::objects::Value{std::string(style)});
        }
        if (label.StartingValue() != 1) {
            d.entries.emplace_back(
                "St", foundation::objects::Value{
                          static_cast<std::int64_t>(label.StartingValue())});
        }
        if (!label.Prefix().empty()) {
            foundation::objects::String p;
            p.bytes = EncodePdfString(label.Prefix());
            p.kind = foundation::objects::StringKind::Literal;
            d.entries.emplace_back("P", foundation::objects::Value{std::move(p)});
        }
        nums.items.push_back(foundation::objects::Value{std::move(d)});
    }

    foundation::objects::Dict page_labels_dict;
    page_labels_dict.entries.emplace_back(
        "Nums", foundation::objects::Value{std::move(nums)});

    foundation::objects::Dict updated_catalog = *catalog_dict;
    for (auto it = updated_catalog.entries.begin();
         it != updated_catalog.entries.end();) {
        if (it->first == "PageLabels")
            it = updated_catalog.entries.erase(it);
        else
            ++it;
    }
    updated_catalog.entries.emplace_back(
        "PageLabels", foundation::objects::Value{std::move(page_labels_dict)});

    foundation::pdf_writer_incremental::DirtyObject d;
    d.id = catalog->id;
    d.generation = catalog->generation;
    d.value.v = std::move(updated_catalog);

    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(&d, 1));
}

void Document::LoadPageLabels(PageLabelCollection& coll) {
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return;
    }
    if (trailer_bundle.root_id == 0) return;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return;

    const auto* tree = DerefDict(dump, DictGet(*catalog_dict, "PageLabels"));
    if (tree == nullptr) return;

    std::vector<std::pair<int, const foundation::objects::Dict*>> entries;
    CollectNumberTree(dump, tree, entries, 0);

    for (const auto& [start, d] : entries) {
        PageLabel label;
        const std::string s = ReadStrOrName(DictGet(*d, "S"));
        if (!s.empty()) label.NumberingStyle(NumberingStyleFromName(s));
        if (const auto* st = DictGet(*d, "St")) {
            if (const auto* n = std::get_if<std::int64_t>(&st->v))
                label.StartingValue(static_cast<int>(*n));
        }
        const std::string prefix = ReadStrOrName(DictGet(*d, "P"));
        if (!prefix.empty()) label.Prefix(prefix);
        coll.ranges_[start] = label;
    }
    coll.loaded_count_ = coll.ranges_.size();
}

std::vector<std::string> Document::AttachmentNamesInternal() {
    std::vector<std::string> out;
    auto& coll = EmbeddedFiles();
    for (int i = 0; i < coll.Count(); ++i) out.push_back(coll[i].Name());
    return out;
}

bool Document::ExtractAttachmentInternal(const std::string& name,
                                         const std::string& outPath) {
    auto& coll = EmbeddedFiles();
    if (coll.Count() == 0) return false;
    const FileSpecification* fs = nullptr;
    if (name.empty()) {
        fs = &coll[0];
    } else {
        for (int i = 0; i < coll.Count(); ++i) {
            if (coll[i].Name() == name) {
                fs = &coll[i];
                break;
            }
        }
    }
    if (fs == nullptr) return false;
    const std::vector<std::byte>& bytes = fs->content_;
    std::ofstream os(outPath, std::ios::binary);
    if (!os) return false;
    os.write(reinterpret_cast<const char*>(bytes.data()),
             static_cast<std::streamsize>(bytes.size()));
    return static_cast<bool>(os);
}

std::vector<std::byte> Document::AppendAcroFormUpdate(
        const std::vector<std::byte>& working) const {
    if (!form_) return working;
    const auto& single = form_->flatten_single_;
    if (!form_->flatten_requested_ && single.empty())
        return AppendAcroFormFieldsUpdate(working, form_->fields_);
    if (!form_->flatten_requested_) {
        // Field::Flatten: write every field, burn the flattened ones' widgets
        // and drop those fields from /AcroForm /Fields.
        std::vector<Aspose::Pdf::Forms::Field*> fields = form_->fields_;
        fields.insert(fields.end(), single.begin(), single.end());
        std::map<const Aspose::Pdf::Forms::Field*, std::uint32_t> emitted;
        std::vector<std::byte> w =
            AppendAcroFormFieldsUpdate(working, fields, &emitted);
        FlattenRequest req;
        for (const auto* f : single) {
            if (auto e = emitted.find(f); e != emitted.end())
                req.ids.insert(e->second);
            else if (auto it = form_->loaded_ids_.find(f);
                     it != form_->loaded_ids_.end())
                req.ids.insert(it->second);
        }
        std::set<std::uint32_t> removed = req.ids;
        w = AppendFlattenUpdate(w, req, &removed);
        return RemoveFieldsFromAcroForm(w, removed);
    }
    std::vector<Aspose::Pdf::Forms::Field*> fields = form_->flatten_fields_;
    fields.insert(fields.end(), form_->fields_.begin(), form_->fields_.end());
    fields.insert(fields.end(), single.begin(), single.end());
    FlattenRequest all_widgets;
    all_widgets.all_widgets = true;
    all_widgets.hide_buttons = form_->flatten_hide_buttons_;
    return RemoveCatalogAcroForm(AppendFlattenUpdate(
        AppendAcroFormFieldsUpdate(working, fields), all_widgets));
}

std::vector<std::byte> Document::RemoveCatalogAcroForm(
        const std::vector<std::byte>& working) const {
    auto working_span = std::span<const std::byte>(
        working.data(), working.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0) return working;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr ||
        DictGet(*catalog_dict, "AcroForm") == nullptr)
        return working;
    foundation::objects::Dict updated_catalog = *catalog_dict;
    for (auto it = updated_catalog.entries.begin();
         it != updated_catalog.entries.end();) {
        if (it->first == "AcroForm")
            it = updated_catalog.entries.erase(it);
        else
            ++it;
    }
    foundation::pdf_writer_incremental::DirtyObject cat_dirty;
    cat_dirty.id = catalog->id;
    cat_dirty.generation = catalog->generation;
    cat_dirty.value.v = std::move(updated_catalog);
    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            &cat_dirty, 1));
}

namespace {

// A number (integer or real) PDF value; `fallback` otherwise.
double NumberOr(const foundation::objects::Value* v, double fallback) {
    if (v == nullptr) return fallback;
    if (const auto* d = std::get_if<double>(&v->v)) return *d;
    if (const auto* i = std::get_if<std::int64_t>(&v->v))
        return static_cast<double>(*i);
    return fallback;
}

// Appearance-stream header ([0 0 w h]) whose only font resource is
// `font_key` -> `font` (a reference to an existing font, or a dict).
foundation::objects::Dict MakeAppearanceHeaderWithFont(
        double w, double h, const std::string& font_key,
        foundation::objects::Value font) {
    foundation::objects::Dict header =
        MakeAppearanceHeader(w, h, font_key.c_str(), "Helvetica");
    for (auto& e : header.entries) {
        if (e.first != "Resources") continue;
        foundation::objects::Dict fonts;
        fonts.entries.emplace_back(font_key, std::move(font));
        foundation::objects::Dict res;
        { foundation::objects::Value v; v.v = std::move(fonts);
          res.entries.emplace_back("Font", std::move(v)); }
        e.second.v = std::move(res);
    }
    return header;
}

// How a text field loaded from a file lays out its value, and the font
// resource its appearance uses.
struct FileTextStyle {
    foundation::field_appearance::TextLayoutStyle style;
    foundation::objects::Value font;  // ref to the /DR font, or a dict
    bool password = false;
};

// Read the layout of the text field whose widget is `widget`: /DA (font,
// size, colour), /Q, /Ff (multi-line, comb, password) and /MaxLen, each
// inherited through /Parent and, for /DA and /Q, from `acroform`. The font
// is the /DR font the /DA names when it is a simple font (its /Widths, or
// its Standard-14 /BaseFont, give the metrics); otherwise the /DA name is
// mapped to a Standard-14 face.
FileTextStyle FileFieldTextStyle(const foundation::objects::Dict& widget,
                                 const foundation::objects::Dump& dump,
                                 const foundation::objects::Dict* acroform) {
    namespace fo = foundation::objects;
    namespace fa = foundation::field_appearance;
    auto resolve = [&](const fo::Value* v) -> const fo::Value* {
        if (v == nullptr) return nullptr;
        if (const auto* r = std::get_if<fo::Ref>(&v->v)) {
            const auto* o = FindPageObj(dump, r->id);
            return o ? &o->value : nullptr;
        }
        return v;
    };
    auto inherited = [&](const char* key) -> const fo::Value* {
        const fo::Dict* cur = &widget;
        for (int depth = 0; cur != nullptr && depth < 32; ++depth) {
            if (const auto* v = DictGet(*cur, key)) return resolve(v);
            const auto* pv = resolve(DictGet(*cur, "Parent"));
            cur = pv ? std::get_if<fo::Dict>(&pv->v) : nullptr;
        }
        if (acroform != nullptr &&
            (std::string(key) == "DA" || std::string(key) == "Q"))
            return resolve(DictGet(*acroform, key));
        return nullptr;
    };

    FileTextStyle out;
    fa::TextLayoutStyle& st = out.style;
    const fa::ParsedDa da = fa::ParseDa(ReadStrOrName(inherited("DA")));
    st.font_key = da.font_key.empty() ? "Helv" : da.font_key;
    st.size = da.font_key.empty() ? 12.0 : da.size;
    st.color = da.color;
    st.quadding = static_cast<int>(NumberOr(inherited("Q"), 0));
    const auto ff = static_cast<std::int64_t>(NumberOr(inherited("Ff"), 0));
    st.multiline = (ff & (1LL << 12)) != 0;
    st.comb = (ff & (1LL << 24)) != 0;
    out.password = (ff & (1LL << 13)) != 0;
    st.max_len = static_cast<int>(NumberOr(inherited("MaxLen"), 0));

    bool found = false;
    if (acroform != nullptr) {
        const fo::Dict dr = DictGet(*acroform, "DR")
            ? ResolveDictCopy(*DictGet(*acroform, "DR"), dump) : fo::Dict{};
        const fo::Dict fonts = DictGet(dr, "Font")
            ? ResolveDictCopy(*DictGet(dr, "Font"), dump) : fo::Dict{};
        if (const fo::Value* fv = DictGet(fonts, st.font_key)) {
            const fo::Dict fd = ResolveDictCopy(*fv, dump);
            const std::string sub = ReadStrOrName(DictGet(fd, "Subtype"));
            if (sub == "Type1" || sub == "TrueType" || sub == "MMType1") {
                out.font = *fv;
                st.metrics.base_font =
                    fa::MapFontName(ReadStrOrName(DictGet(fd, "BaseFont")))
                        .base_font;
                const auto* wv = resolve(DictGet(fd, "Widths"));
                const auto* wa = wv ? std::get_if<fo::Array>(&wv->v) : nullptr;
                if (wa != nullptr && !wa->items.empty()) {
                    st.metrics.first_char = static_cast<int>(
                        NumberOr(resolve(DictGet(fd, "FirstChar")), 0));
                    for (const auto& x : wa->items)
                        st.metrics.widths.push_back(NumberOr(resolve(&x), 0));
                }
                found = true;
            }
        }
    }
    if (!found) {
        const fa::Standard14Face face = fa::MapFontName(st.font_key);
        st.metrics.base_font = face.base_font;
        fo::Dict fd;
        fd.entries.emplace_back("Type", PageNameValue("Font"));
        fd.entries.emplace_back("Subtype", PageNameValue("Type1"));
        fd.entries.emplace_back("BaseFont", PageNameValue(face.base_font.c_str()));
        out.font.v = std::move(fd);
    }
    return out;
}

}  // namespace

std::vector<std::byte> Document::RemoveFieldsFromAcroForm(
        const std::vector<std::byte>& working,
        const std::set<std::uint32_t>& removed_widgets) const {
    namespace fo = foundation::objects;
    if (removed_widgets.empty()) return working;
    auto working_span =
        std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer trailer_bundle;
    fo::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
        dump = fo::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<fo::Dict>(&catalog->value.v) : nullptr;
    if (catalog_dict == nullptr) return working;
    std::uint32_t acroform_id = 0;
    const auto* acro = ResolveAcroForm(
        dump, DictGet(*catalog_dict, "AcroForm"), acroform_id);
    if (acro == nullptr) return working;
    const auto* fv = DictGet(*acro, "Fields");
    const auto* fields = fv ? std::get_if<fo::Array>(&fv->v) : nullptr;
    if (fields == nullptr) return working;

    // A field goes when it is a removed widget itself, or every one of its
    // /Kids is.
    auto gone = [&](std::uint32_t id) {
        if (removed_widgets.count(id)) return true;
        const auto* obj = FindObject(dump, id);
        const auto* d = obj ? std::get_if<fo::Dict>(&obj->value.v) : nullptr;
        const auto* kv = d ? DictGet(*d, "Kids") : nullptr;
        const auto* kids = kv ? std::get_if<fo::Array>(&kv->v) : nullptr;
        if (kids == nullptr || kids->items.empty()) return false;
        for (const auto& k : kids->items) {
            const auto* kr = std::get_if<fo::Ref>(&k.v);
            if (kr == nullptr || !removed_widgets.count(kr->id)) return false;
        }
        return true;
    };
    fo::Array kept;
    for (const auto& it : fields->items) {
        const auto* r = std::get_if<fo::Ref>(&it.v);
        if (r != nullptr && gone(r->id)) continue;
        kept.items.push_back(it);
    }
    if (kept.items.size() == fields->items.size()) return working;

    fo::Dict updated_acro = *acro;
    for (auto it = updated_acro.entries.begin();
         it != updated_acro.entries.end();) {
        if (it->first == "Fields") it = updated_acro.entries.erase(it);
        else ++it;
    }
    { fo::Value v; v.v = std::move(kept);
      updated_acro.entries.emplace_back("Fields", std::move(v)); }

    foundation::pdf_writer_incremental::DirtyObject d;
    if (acroform_id != 0) {
        const auto* ao = FindObject(dump, acroform_id);
        d.id = acroform_id;
        d.generation = ao ? ao->generation : 0;
        d.value.v = std::move(updated_acro);
    } else {  // /AcroForm inline in the catalog
        fo::Dict updated_catalog = *catalog_dict;
        for (auto it = updated_catalog.entries.begin();
             it != updated_catalog.entries.end();) {
            if (it->first == "AcroForm") it = updated_catalog.entries.erase(it);
            else ++it;
        }
        { fo::Value v; v.v = std::move(updated_acro);
          updated_catalog.entries.emplace_back("AcroForm", std::move(v)); }
        d.id = catalog->id;
        d.generation = catalog->generation;
        d.value.v = std::move(updated_catalog);
    }
    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            &d, 1));
}

std::vector<std::byte> Document::AppendFlattenUpdate(
        const std::vector<std::byte>& working, const FlattenRequest& req,
        std::set<std::uint32_t>* removed) const {
    namespace fa = foundation::field_appearance;
    namespace fo = foundation::objects;
    auto working_span =
        std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer trailer_bundle;
    fo::Dump dump;
    foundation::pages_tree::Tree tree;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
        dump = fo::Parse(working_span);
        tree = foundation::pages_tree::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::unique_ptr<std::vector<std::byte>>> bodies;
    // The /AcroForm (for inherited /DA, /Q and /DR fonts), when present.
    const fo::Dict* acroform = nullptr;
    if (const auto* cat = FindObject(dump, trailer_bundle.root_id)) {
        if (const auto* cd = std::get_if<fo::Dict>(&cat->value.v)) {
            std::uint32_t acro_id = 0;
            acroform = ResolveAcroForm(dump, DictGet(*cd, "AcroForm"), acro_id);
        }
    }

    auto num = [](const fo::Value& v) {
        if (const auto* d = std::get_if<double>(&v.v)) return *d;
        if (const auto* i = std::get_if<std::int64_t>(&v.v))
            return static_cast<double>(*i);
        return 0.0;
    };
    auto resolve = [&](const fo::Value* v) -> const fo::Value* {
        if (v == nullptr) return nullptr;
        if (const auto* r = std::get_if<fo::Ref>(&v->v)) {
            const auto* o = FindObject(dump, r->id);
            return o ? &o->value : nullptr;
        }
        return v;
    };
    // A field attribute, inherited through the /Parent chain (§12.7.3.1).
    auto inherited = [&](const fo::Dict& d,
                         const char* key) -> const fo::Value* {
        const fo::Dict* cur = &d;
        for (int depth = 0; cur != nullptr && depth < 32; ++depth) {
            if (const auto* v = DictGet(*cur, key)) return resolve(v);
            const auto* pv = resolve(DictGet(*cur, "Parent"));
            cur = pv ? std::get_if<fo::Dict>(&pv->v) : nullptr;
        }
        return nullptr;
    };
    auto add_stream = [&](fo::Dict header,
                          const std::string& content) -> std::uint32_t {
        bodies.push_back(std::make_unique<std::vector<std::byte>>(
            reinterpret_cast<const std::byte*>(content.data()),
            reinterpret_cast<const std::byte*>(content.data()) +
                content.size()));
        fo::Stream st;
        st.header = std::move(header);
        st.body = std::span<const std::byte>(bodies.back()->data(),
                                             bodies.back()->size());
        const std::uint32_t id = next_id++;
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = id; d.generation = 0; d.value.v = std::move(st);
        dirty.push_back(std::move(d));
        return id;
    };

    // The normal-appearance stream id to burn for `widget`: its /AP /N
    // stream (or the /AS entry of a state dictionary); for a widget with no
    // /AP, one generated from the field's value when `generate`. 0 = nothing
    // to draw.
    auto appearance_for = [&](const fo::Dict& widget, double w, double h,
                              bool generate) -> std::uint32_t {
        if (const auto* apv = resolve(DictGet(widget, "AP"))) {
            const auto* ap = std::get_if<fo::Dict>(&apv->v);
            const fo::Value* nv = ap ? DictGet(*ap, "N") : nullptr;
            if (nv == nullptr) return 0;
            if (const auto* r = std::get_if<fo::Ref>(&nv->v)) {
                const auto* o = FindObject(dump, r->id);
                if (o == nullptr) return 0;
                if (std::get_if<fo::Stream>(&o->value.v)) return r->id;
                nv = &o->value;  // a state dictionary held indirectly
            }
            const auto* states = std::get_if<fo::Dict>(&nv->v);
            if (states == nullptr) return 0;
            const std::string as = ReadStrOrName(DictGet(widget, "AS"));
            const auto* sv = as.empty() ? nullptr : DictGet(*states, as);
            const auto* sr = sv ? std::get_if<fo::Ref>(&sv->v) : nullptr;
            if (sr == nullptr) return 0;
            const auto* so = FindObject(dump, sr->id);
            return (so && std::get_if<fo::Stream>(&so->value.v)) ? sr->id : 0;
        }
        if (!generate) return 0;
        // No /AP (e.g. a NeedAppearances file): generate from the value.
        const std::string ft = ReadStrOrName(inherited(widget, "FT"));
        const fo::Value* ffv = inherited(widget, "Ff");
        const std::int64_t ff = ffv ? static_cast<std::int64_t>(num(*ffv)) : 0;
        std::string content;
        const char* font_key = fa::kTextFontKey;
        const char* base_font = fa::kTextBaseFont;
        const fa::Chrome chrome = ChromeOfWidget(widget, dump);
        if (ft == "Tx" || ft == "Ch") {
            FileTextStyle fs = FileFieldTextStyle(widget, dump, acroform);
            std::string val = ReadStrOrName(inherited(widget, "V"));
            if (fs.password) val = std::string(val.size(), '*');
            return add_stream(
                MakeAppearanceHeaderWithFont(w, h, fs.style.font_key,
                                             std::move(fs.font)),
                fa::TextField(w, h, val, fs.style, chrome));
        } else if (ft == "Btn") {
            const std::string as = ReadStrOrName(DictGet(widget, "AS"));
            const bool on = !as.empty() && as != "Off";
            if (ff & (1LL << 16)) {
                content = fa::PushButton(w, h, "", &chrome);
            } else if (ff & (1LL << 15)) {
                content = fa::RadioButton(w, h, on, &chrome);
            } else {
                content = fa::CheckBox(w, h, on, chrome);
                font_key = fa::kCheckFontKey;
                base_font = fa::kCheckBaseFont;
            }
        } else {
            return 0;  // signature or unknown field type: nothing to draw
        }
        return add_stream(
            MakeAppearanceHeader(w, h, font_key, base_font), content);
    };

    const int page_count = static_cast<int>(tree.leaves.size());
    for (int page_no = 1; page_no <= page_count; ++page_no) {
        const auto& leaf = tree.leaves[page_no - 1];
        const auto* page_obj = FindObject(dump, leaf.id);
        const auto* page_dict =
            page_obj ? std::get_if<fo::Dict>(&page_obj->value.v) : nullptr;
        if (page_dict == nullptr) continue;
        const auto* annots_v = resolve(DictGet(*page_dict, "Annots"));
        const auto* annots =
            annots_v ? std::get_if<fo::Array>(&annots_v->v) : nullptr;
        if (annots == nullptr) continue;

        fo::Array kept;
        std::string burn;  // "q <cm> cm /AspFlN Do Q" per burned annotation
        std::vector<std::pair<std::string, std::uint32_t>> xobjects;
        bool changed = false;
        std::set<std::uint32_t> popups;  // /Popup of removed annotations

        // Existing /XObject names, to pick non-conflicting AspFl<N> keys.
        // /Resources may be inherited from an ancestor /Pages node.
        fo::Dict resources;
        {
            const fo::Dict* cur = page_dict;
            for (int depth = 0; cur != nullptr && depth < 32; ++depth) {
                if (const auto* rv = DictGet(*cur, "Resources")) {
                    resources = ResolveDictCopy(*rv, dump);
                    break;
                }
                const auto* pv = resolve(DictGet(*cur, "Parent"));
                cur = pv ? std::get_if<fo::Dict>(&pv->v) : nullptr;
            }
        }
        fo::Dict xobject_dict;
        if (const auto* xv = DictGet(resources, "XObject"))
            xobject_dict = ResolveDictCopy(*xv, dump);
        int name_counter = 0;
        auto fresh_name = [&]() {
            std::string n;
            do {
                n = "AspFl" + std::to_string(++name_counter);
            } while (DictGet(xobject_dict, n) != nullptr);
            return n;
        };

        for (const auto& item : annots->items) {
            const auto* av = resolve(&item);
            const auto* ad = av ? std::get_if<fo::Dict>(&av->v) : nullptr;
            if (ad == nullptr) {
                kept.items.push_back(item);
                continue;
            }
            const std::string subtype = ReadStrOrName(DictGet(*ad, "Subtype"));
            const bool is_widget = subtype == "Widget";
            const auto* item_ref = std::get_if<fo::Ref>(&item.v);
            const std::uint32_t item_id = item_ref ? item_ref->id : 0;
            std::uint32_t parent_id = 0;
            if (const auto* pv = DictGet(*ad, "Parent"))
                if (const auto* pr = std::get_if<fo::Ref>(&pv->v))
                    parent_id = pr->id;

            // Selected explicitly (all widgets / by object id) or by a page +
            // subtype rule. Explicit selections without an appearance are
            // removed; rule selections without one are left in place.
            enum class Sel { None, Explicit, Rule };
            Sel sel = Sel::None;
            bool hide_buttons = false;
            if ((is_widget && req.all_widgets) ||
                (item_id != 0 && req.ids.count(item_id)) ||
                (parent_id != 0 && req.ids.count(parent_id))) {
                sel = Sel::Explicit;
                hide_buttons = is_widget && req.all_widgets && req.hide_buttons;
            } else {
                for (const auto& rule : req.rules) {
                    const int last =
                        rule.last_page <= 0 ? page_count : rule.last_page;
                    if (page_no < rule.first_page || page_no > last) continue;
                    if (!rule.subtypes.empty() && !rule.subtypes.count(subtype))
                        continue;
                    sel = Sel::Rule;
                    hide_buttons = hide_buttons || rule.hide_buttons;
                }
            }
            if (sel == Sel::None) {
                kept.items.push_back(item);
                continue;
            }
            // Remove it from /Annots (with its popup); drawn below when it
            // has an appearance.
            auto drop = [&]() {
                changed = true;
                if (removed != nullptr && item_id != 0) removed->insert(item_id);
                if (const auto* pp = DictGet(*ad, "Popup"))
                    if (const auto* pr = std::get_if<fo::Ref>(&pp->v))
                        popups.insert(pr->id);
            };
            const fo::Value* fv = DictGet(*ad, "F");
            const std::int64_t flags =
                fv ? static_cast<std::int64_t>(num(*fv)) : 0;
            if (flags & (2 | 32)) { drop(); continue; }  // Hidden / NoView
            if (hide_buttons && is_widget) {
                const fo::Value* ffv = inherited(*ad, "Ff");
                const auto ff = ffv ? static_cast<std::int64_t>(num(*ffv)) : 0;
                if (ff & (1LL << 16)) { drop(); continue; }  // push button
            }
            const auto* rv = resolve(DictGet(*ad, "Rect"));
            const auto* ra = rv ? std::get_if<fo::Array>(&rv->v) : nullptr;
            if (ra == nullptr || ra->items.size() != 4) { drop(); continue; }
            const double x0 = std::min(num(ra->items[0]), num(ra->items[2]));
            const double x1 = std::max(num(ra->items[0]), num(ra->items[2]));
            const double y0 = std::min(num(ra->items[1]), num(ra->items[3]));
            const double y1 = std::max(num(ra->items[1]), num(ra->items[3]));
            const double w = x1 - x0, h = y1 - y0;
            if (w <= 0.0 || h <= 0.0) { drop(); continue; }
            const std::uint32_t ap_id = appearance_for(*ad, w, h, is_widget);
            if (ap_id == 0) {
                if (sel == Sel::Rule && !is_widget)
                    kept.items.push_back(item);
                else
                    drop();
                continue;
            }
            drop();

            // §12.5.5: map the form's /BBox, transformed by its /Matrix, onto
            // the widget /Rect. Do applies /Matrix itself; cm supplies the
            // scale + offset to the rect.
            const auto* ap_obj = FindObject(dump, ap_id);
            const fo::Dict* hdr = nullptr;
            if (ap_obj != nullptr) {
                if (const auto* st = std::get_if<fo::Stream>(&ap_obj->value.v))
                    hdr = &st->header;
            }
            // A stream generated above is not in `dump`: its BBox is [0 0 w h].
            double bx0 = 0, by0 = 0, bx1 = w, by1 = h;
            double m[6] = {1, 0, 0, 1, 0, 0};
            if (hdr != nullptr) {
                const auto* bv = resolve(DictGet(*hdr, "BBox"));
                const auto* ba = bv ? std::get_if<fo::Array>(&bv->v) : nullptr;
                if (ba == nullptr || ba->items.size() != 4) continue;
                bx0 = num(ba->items[0]); by0 = num(ba->items[1]);
                bx1 = num(ba->items[2]); by1 = num(ba->items[3]);
                const auto* mv = resolve(DictGet(*hdr, "Matrix"));
                const auto* ma = mv ? std::get_if<fo::Array>(&mv->v) : nullptr;
                if (ma != nullptr && ma->items.size() == 6)
                    for (int i = 0; i < 6; ++i) m[i] = num(ma->items[i]);
            }
            double tx0 = 0, ty0 = 0, tx1 = 0, ty1 = 0;
            bool first = true;
            for (double cx : {bx0, bx1}) {
                for (double cy : {by0, by1}) {
                    const double px = m[0] * cx + m[2] * cy + m[4];
                    const double py = m[1] * cx + m[3] * cy + m[5];
                    if (first) { tx0 = tx1 = px; ty0 = ty1 = py; first = false; }
                    tx0 = std::min(tx0, px); tx1 = std::max(tx1, px);
                    ty0 = std::min(ty0, py); ty1 = std::max(ty1, py);
                }
            }
            if (tx1 - tx0 <= 0.0 || ty1 - ty0 <= 0.0) continue;
            const double sx = w / (tx1 - tx0), sy = h / (ty1 - ty0);
            const double ox = x0 - sx * tx0, oy = y0 - sy * ty0;
            const std::string name = fresh_name();
            burn += "q " + FmtNum(sx) + " 0 0 " + FmtNum(sy) + " " +
                    FmtNum(ox) + " " + FmtNum(oy) + " cm /" + name +
                    " Do Q\n";
            xobjects.emplace_back(name, ap_id);
        }
        if (!changed) continue;
        if (!popups.empty()) {
            fo::Array filtered;
            for (const auto& it : kept.items) {
                const auto* r = std::get_if<fo::Ref>(&it.v);
                if (r != nullptr && popups.count(r->id)) {
                    if (removed != nullptr) removed->insert(r->id);
                    continue;
                }
                filtered.items.push_back(it);
            }
            kept = std::move(filtered);
        }

        fo::Dict updated = *page_dict;
        auto erase_key = [&](const char* key) {
            for (auto it = updated.entries.begin();
                 it != updated.entries.end();) {
                if (it->first == key) it = updated.entries.erase(it);
                else ++it;
            }
        };
        erase_key("Annots");
        if (!kept.items.empty()) {
            fo::Value v; v.v = std::move(kept);
            updated.entries.emplace_back("Annots", std::move(v));
        }
        if (!burn.empty()) {
            // Isolate the existing content (an unbalanced q / cm in it must
            // not move the burned widgets): [q, ...old..., Q + widgets].
            fo::Array contents;
            auto push_ref = [&](std::uint32_t id) {
                fo::Value v; v.v = fo::Ref{id, 0};
                contents.items.push_back(std::move(v));
            };
            push_ref(add_stream(fo::Dict{}, "q\n"));
            if (const auto* cv = DictGet(*page_dict, "Contents")) {
                if (const auto* arr = std::get_if<fo::Array>(&cv->v)) {
                    for (const auto& c : arr->items) contents.items.push_back(c);
                } else if (std::get_if<fo::Ref>(&cv->v)) {
                    // A ref to a content stream, or to an array of them.
                    const auto* rv2 = resolve(cv);
                    if (rv2 != nullptr) {
                        if (const auto* arr2 = std::get_if<fo::Array>(&rv2->v))
                            for (const auto& c : arr2->items)
                                contents.items.push_back(c);
                        else
                            contents.items.push_back(*cv);
                    }
                }
            }
            push_ref(add_stream(fo::Dict{}, "Q\n" + burn));
            erase_key("Contents");
            { fo::Value v; v.v = std::move(contents);
              updated.entries.emplace_back("Contents", std::move(v)); }

            for (const auto& [name, id] : xobjects) {
                fo::Value v; v.v = fo::Ref{id, 0};
                xobject_dict.entries.emplace_back(name, std::move(v));
            }
            for (auto it = resources.entries.begin();
                 it != resources.entries.end();) {
                if (it->first == "XObject") it = resources.entries.erase(it);
                else ++it;
            }
            { fo::Value v; v.v = std::move(xobject_dict);
              resources.entries.emplace_back("XObject", std::move(v)); }
            erase_key("Resources");
            { fo::Value v; v.v = std::move(resources);
              updated.entries.emplace_back("Resources", std::move(v)); }
        }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = page_obj->id;
        d.generation = page_obj->generation;
        d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    if (dirty.empty()) return working;
    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

std::vector<std::byte> Document::AppendAcroFormFieldsUpdate(
        const std::vector<std::byte>& working,
        const std::vector<Aspose::Pdf::Forms::Field*>& fields,
        std::map<const Aspose::Pdf::Forms::Field*, std::uint32_t>* emitted)
        const {
    namespace fa = foundation::field_appearance;
    if (!form_) return working;
    if (fields.empty() && form_->loaded_count_ == 0) return working;

    auto working_span = std::span<const std::byte>(
        working.data(), working.size());

    foundation::trailer::Trailer trailer_bundle;
    try {
        trailer_bundle = foundation::trailer::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }
    if (trailer_bundle.root_id == 0 || trailer_bundle.size == 0) {
        return working;
    }

    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(working_span);
    } catch (const std::exception&) {
        return working;
    }

    const foundation::objects::IndirectObject* catalog = nullptr;
    for (const auto& obj : dump.objects) {
        if (obj.id == trailer_bundle.root_id) {
            catalog = &obj;
            break;
        }
    }
    if (catalog == nullptr) return working;
    const auto* catalog_dict =
        std::get_if<foundation::objects::Dict>(&catalog->value.v);
    if (catalog_dict == nullptr) return working;


    // Resolve any existing /AcroForm (ref or inline) + its current
    // /Fields refs. Loaded fields are preserved by reusing those refs;
    // only newly-added fields are emitted, removed loaded fields are
    // dropped from /Fields, and value-edited loaded fields are re-emitted
    // in place (original object id, patched /V).
    std::uint32_t acroform_id = 0;
    const auto* existing_acro =
        ResolveAcroForm(dump, DictGet(*catalog_dict, "AcroForm"),
                        acroform_id);

    // The set of loaded-field object ids still present in `fields`.
    std::set<std::uint32_t> present_loaded;
    for (const auto* fp : fields) {
        auto it = form_->loaded_ids_.find(fp);
        if (it != form_->loaded_ids_.end())
            present_loaded.insert(it->second);
    }
    const bool removed_loaded =
        present_loaded.size() < form_->loaded_count_;

    // Newly-added (non-loaded) fields, and value-edited loaded fields.
    std::vector<Aspose::Pdf::Forms::Field*> new_fields;
    std::vector<Aspose::Pdf::Forms::Field*> modified_loaded;
    // Loaded fields whose places were added or removed.
    std::vector<Aspose::Pdf::Forms::Field*> structural_loaded;
    for (auto* fp : fields) {
        if (fp == nullptr) continue;
        auto lit = form_->loaded_ids_.find(fp);
        if (lit == form_->loaded_ids_.end()) {
            new_fields.push_back(fp);
            continue;
        }
        auto ait = form_->added_renditions_.find(fp);
        auto rit = form_->removed_widget_ids_.find(fp);
        if ((ait != form_->added_renditions_.end() && !ait->second.empty()) ||
            (rit != form_->removed_widget_ids_.end() && !rit->second.empty())) {
            structural_loaded.push_back(fp);
            continue;
        }
        auto vit = form_->loaded_values_.find(fp);
        auto atit = form_->loaded_attrs_.find(fp);
        if (vit == form_->loaded_values_.end() ||
            vit->second != FieldEffectiveValue(fp) ||
            (atit != form_->loaded_attrs_.end() &&
             atit->second != FieldAttrsKey(fp)) ||
            form_->action_edits_.count(fp)) {
            modified_loaded.push_back(fp);
        }
    }

    const bool fields_changed =
        !new_fields.empty() || removed_loaded || !structural_loaded.empty();

    // Nothing changed — leave the existing /AcroForm untouched (lossless).
    if (!fields_changed && modified_loaded.empty()) return working;

    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    // Fonts the /DA of edited loaded fields now name, added to /DR.
    std::map<std::string, std::string> loaded_dr_faces;

    // ---- Widget appearance-stream support -----------------------------------
    // Acrobat does not regenerate field appearances (NeedAppearances=false), so
    // each widget carries a pre-rendered /AP Form XObject. Bodies are parked in
    // unique_ptrs for stable addresses (Stream.body is a non-owning span).
    std::vector<std::unique_ptr<std::vector<std::byte>>> ap_bodies;
    auto int_v = [](std::int64_t n) {
        foundation::objects::Value v; v.v = n; return v; };
    auto real_v = [](double x) {
        foundation::objects::Value v; v.v = x; return v; };
    auto ref_v = [](std::uint32_t id) {
        foundation::objects::Value v;
        v.v = foundation::objects::Ref{id, 0}; return v; };
    auto dict_v = [](foundation::objects::Dict dd) {
        foundation::objects::Value v; v.v = std::move(dd); return v; };
    auto str_v = [](const std::string& s) {
        foundation::objects::String ps; ps.bytes = EncodePdfString(s);
        ps.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v; v.v = std::move(ps); return v; };
    // Emit a /Type /XObject /Subtype /Form appearance stream with a single
    // Type1 font resource; returns its new object id.
    auto emit_ap = [&](double w, double h, const std::string& content,
                       const char* font_key,
                       const char* base_font) -> std::uint32_t {
        foundation::objects::Dict header =
            MakeAppearanceHeader(w, h, font_key, base_font);
        ap_bodies.push_back(std::make_unique<std::vector<std::byte>>(
            reinterpret_cast<const std::byte*>(content.data()),
            reinterpret_cast<const std::byte*>(content.data()) +
                content.size()));
        foundation::objects::Stream st;
        st.header = std::move(header);
        st.body = std::span<const std::byte>(ap_bodies.back()->data(),
                                             ap_bodies.back()->size());
        const std::uint32_t id = next_id++;
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = id; d.generation = 0; d.value.v = std::move(st);
        dirty.push_back(std::move(d));
        return id;
    };

    // Replace a widget dict's /AP with a freshly generated appearance for
    // the field's current value. `state` names the widget's on-state for a
    // check box / radio button (`on` selects it). No-op for a widget without
    // a usable /Rect.
    auto refresh_widget_ap = [&](foundation::objects::Dict& wd,
                                 Aspose::Pdf::Forms::Field* fp,
                                 const std::string& state, bool on) {
        const auto* rv = DictGet(wd, "Rect");
        const auto* ra =
            rv ? std::get_if<foundation::objects::Array>(&rv->v) : nullptr;
        if (ra == nullptr || ra->items.size() != 4) return;
        auto num = [](const foundation::objects::Value& v) {
            if (const auto* d = std::get_if<double>(&v.v)) return *d;
            if (const auto* i = std::get_if<std::int64_t>(&v.v))
                return static_cast<double>(*i);
            return 0.0;
        };
        const double w = std::abs(num(ra->items[2]) - num(ra->items[0]));
        const double h = std::abs(num(ra->items[3]) - num(ra->items[1]));
        if (w <= 0.0 || h <= 0.0) return;
        namespace F = Aspose::Pdf::Forms;
        foundation::objects::Dict ap;
        const fa::Chrome chrome = ChromeOfWidget(wd, dump);
        const bool radio = dynamic_cast<F::RadioButtonField*>(fp) != nullptr;
        if (radio || dynamic_cast<F::CheckboxField*>(fp) != nullptr) {
            const std::uint32_t on_id =
                radio ? emit_ap(w, h, fa::RadioButton(w, h, true, &chrome),
                                fa::kTextFontKey, fa::kTextBaseFont)
                      : emit_ap(w, h, fa::CheckBox(w, h, true, chrome),
                                fa::kCheckFontKey, fa::kCheckBaseFont);
            const std::uint32_t off_id =
                radio ? emit_ap(w, h, fa::RadioButton(w, h, false, &chrome),
                                fa::kTextFontKey, fa::kTextBaseFont)
                      : emit_ap(w, h, fa::CheckBox(w, h, false, chrome),
                                fa::kCheckFontKey, fa::kCheckBaseFont);
            foundation::objects::Dict n;
            n.entries.emplace_back(state, ref_v(on_id));
            n.entries.emplace_back("Off", ref_v(off_id));
            ap.entries.emplace_back("N", dict_v(std::move(n)));
            for (auto it = wd.entries.begin(); it != wd.entries.end();) {
                if (it->first == "AS") it = wd.entries.erase(it);
                else ++it;
            }
            wd.entries.emplace_back(
                "AS", PageNameValue(on ? state.c_str() : "Off"));
        } else {
            std::string content;
            if (auto* lb = dynamic_cast<F::ListBoxField*>(fp)) {
                std::vector<std::string> names;
                auto& opts = lb->Options();
                for (int oi = 0; oi < opts.Count(); ++oi)
                    names.push_back(opts[oi].Value());
                content = fa::ListBox(w, h, names, lb->Selected(), chrome);
            } else if (auto* btn = dynamic_cast<F::ButtonField*>(fp)) {
                content = fa::PushButton(w, h, btn->NormalCaption(), &chrome);
            } else {
                // Text: laid out per the field's own /DA, /Q and flags.
                std::string val = fp->Value();
                if (auto* ch = dynamic_cast<F::ChoiceField*>(fp))
                    val = ch->Value();
                FileTextStyle fs = FileFieldTextStyle(wd, dump, existing_acro);
                if (auto* tx = dynamic_cast<F::TextBoxField*>(fp))
                    fs.style.valign = VAlignOf(*tx);
                if (fs.password ||
                    dynamic_cast<F::PasswordBoxField*>(fp) != nullptr)
                    val = std::string(val.size(), '*');
                const std::uint32_t id = next_id++;
                foundation::pdf_writer_incremental::DirtyObject d;
                ap_bodies.push_back(std::make_unique<std::vector<std::byte>>());
                const std::string body = fa::TextField(w, h, val, fs.style, chrome);
                ap_bodies.back()->assign(
                    reinterpret_cast<const std::byte*>(body.data()),
                    reinterpret_cast<const std::byte*>(body.data()) +
                        body.size());
                foundation::objects::Stream st;
                st.header = MakeAppearanceHeaderWithFont(
                    w, h, fs.style.font_key, std::move(fs.font));
                st.body = std::span<const std::byte>(ap_bodies.back()->data(),
                                                     ap_bodies.back()->size());
                d.id = id; d.generation = 0; d.value.v = std::move(st);
                dirty.push_back(std::move(d));
                ap.entries.emplace_back("N", ref_v(id));
            }
            if (!content.empty())
                ap.entries.emplace_back(
                    "N", ref_v(emit_ap(w, h, content, fa::kTextFontKey,
                                       fa::kTextBaseFont)));
        }
        for (auto it = wd.entries.begin(); it != wd.entries.end();) {
            if (it->first == "AP") it = wd.entries.erase(it);
            else ++it;
        }
        wd.entries.emplace_back("AP", dict_v(std::move(ap)));
    };

    // Re-emit each value-edited loaded field in place: copy its original
    // object dict, patch /V (+ /AS), and regenerate the widget appearance
    // (/AP) so viewers show the new value: on the field itself when it is
    // merged with its widget (/Rect), else on each /Kids widget.
    for (auto* fp : modified_loaded) {
        namespace F = Aspose::Pdf::Forms;
        const std::uint32_t id = form_->loaded_ids_.at(fp);
        const auto* obj = FindObject(dump, id);
        const auto* od =
            obj ? std::get_if<foundation::objects::Dict>(&obj->value.v)
                : nullptr;
        if (od == nullptr) continue;
        foundation::objects::Dict d = *od;
        auto* check = dynamic_cast<F::CheckboxField*>(fp);
        const bool is_radio =
            dynamic_cast<F::RadioButtonField*>(fp) != nullptr;
        // A check box whose widgets carry different on-states (options):
        // only the one named by Value() is on.
        bool value_names_widget = false;
        if (check != nullptr) {
            if (const auto* kv = DictGet(d, "Kids")) {
                if (const auto* ka = std::get_if<foundation::objects::Array>(&kv->v))
                    for (const auto& kid : ka->items)
                        if (WidgetOnState(ResolveDictCopy(kid, dump), dump) == check->Value())
                            value_names_widget = true;
            }
        }
        const std::string on_state = WidgetOnState(d, dump);
        ApplyFieldValue(d, fp, value_names_widget ? check->Value() : on_state);
        ApplyFieldAttrs(d, fp, &loaded_dr_faces);
        const bool merged_widget = DictGet(d, "Kids") == nullptr;
        if (merged_widget) ApplyWidgetAttrs(d, fp, true);
        const bool decor_changed = DecorKey(fp) != form_->loaded_decor_[fp];
        if (merged_widget && decor_changed) WriteChrome(d, ChromeOfField(fp, false), &dump);
        const auto action_edit = form_->action_edits_.find(fp);
        if (merged_widget && action_edit != form_->action_edits_.end())
            ApplyActionEdit(d, ViewOf(action_edit->second), &dump);
        bool first_kid = true;
        auto widget_on = [&](const std::string& state) {
            if (check != nullptr)
                return check->Checked() && (!value_names_widget || state == check->Value());
            if (is_radio) return !fp->Value().empty() && fp->Value() == state;
            return false;
        };
        if (DictGet(d, "Rect") != nullptr)
            refresh_widget_ap(d, fp, on_state, widget_on(on_state));
        if (const auto* kv = DictGet(d, "Kids")) {
            if (const auto* ka =
                    std::get_if<foundation::objects::Array>(&kv->v)) {
                for (const auto& kid : ka->items) {
                    const auto* kr =
                        std::get_if<foundation::objects::Ref>(&kid.v);
                    const auto* kobj = kr ? FindObject(dump, kr->id) : nullptr;
                    const auto* kd =
                        kobj ? std::get_if<foundation::objects::Dict>(
                                   &kobj->value.v)
                             : nullptr;
                    if (kd == nullptr) continue;
                    foundation::objects::Dict kw = *kd;
                    ApplyWidgetAttrs(kw, fp, first_kid);
                    if (decor_changed) WriteChrome(kw, ChromeOfField(fp, false), &dump);
                    first_kid = false;
                    if (action_edit != form_->action_edits_.end())
                        ApplyActionEdit(kw, ViewOf(action_edit->second), &dump);
                    const std::string kstate = WidgetOnState(kw, dump);
                    refresh_widget_ap(kw, fp, kstate, widget_on(kstate));
                    foundation::pdf_writer_incremental::DirtyObject kdirty;
                    kdirty.id = kr->id;
                    kdirty.generation = kobj->generation;
                    kdirty.value.v = std::move(kw);
                    dirty.push_back(std::move(kdirty));
                }
            }
        }
        foundation::pdf_writer_incremental::DirtyObject dirty_obj;
        dirty_obj.id = id;
        dirty_obj.generation = obj->generation;
        dirty_obj.value.v = std::move(d);
        dirty.push_back(std::move(dirty_obj));
    }

    // When /Fields itself didn't change (only values edited), the AcroForm
    // dict stays untouched — the patched field objects above suffice.
    if (!fields_changed && loaded_dr_faces.empty()) {
        return foundation::pdf_writer_incremental::AppendIncremental(
            working_span,
            std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                dirty.data(), dirty.size()));
    }

    // Surviving loaded-field refs, in their original order.
    foundation::objects::Array fields_arr;
    if (existing_acro != nullptr) {
        if (const auto* f = DictGet(*existing_acro, "Fields")) {
            if (const auto* arr =
                    std::get_if<foundation::objects::Array>(&f->v)) {
                for (const auto& it : arr->items) {
                    const auto* ref =
                        std::get_if<foundation::objects::Ref>(&it.v);
                    if (ref && present_loaded.count(ref->id))
                        fields_arr.items.push_back(it);
                }
            }
        }
    }

    // Widgets bound to a page via Add(field, pageNumber): page object id →
    // the field ids to splice into that page's /Annots after the emit loop.
    std::map<std::uint32_t, std::vector<std::uint32_t>> page_widget_refs;

    // Resolve a field's 1-based page → page object id (from the page-aware
    // Add overload). Returns 0 when unbound.
    auto field_page_id = [&](Aspose::Pdf::Forms::Field* f) -> std::uint32_t {
        if (!tree_) return 0;
        auto pit = form_->field_pages_.find(f);
        if (pit == form_->field_pages_.end()) return 0;
        const int pn = pit->second;
        if (pn < 1 || static_cast<std::size_t>(pn) > tree_->leaves.size())
            return 0;
        return tree_->leaves[pn - 1].id;
    };

    // Widget keys for one rendition of `fp` at `r` on page `page_id`
    // (0 = unbound): /Rect, /P, /DA, Print flag, border + background,
    // and a pre-rendered /AP so viewers (e.g. Acrobat) draw it.
    // Fonts the new fields' /DA use, added to /AcroForm /DR below.
    std::map<std::string, std::string> dr_faces;
    // Text layout of a new field: font and size from its
    // DefaultAppearance (unset -> Helv 12; size 0 = auto), quadding from
    // TextHorizontalAlignment, multi-line / comb / MaxLen for text boxes.
    auto new_text_style = [&](Aspose::Pdf::Forms::Field* fp) {
        namespace F = Aspose::Pdf::Forms;
        fa::TextLayoutStyle st;
        const auto& da = fp->DefaultAppearance();
        const fa::Standard14Face face = da.FontName().empty()
            ? fa::Standard14Face{"Helv", "Helvetica"}
            : fa::MapFontName(da.FontName());
        st.font_key = face.key;
        st.metrics.base_font = face.base_font;
        st.size = da.FontSize();
        switch (fp->TextHorizontalAlignment()) {
            case Aspose::Pdf::HorizontalAlignment::Center: st.quadding = 1; break;
            case Aspose::Pdf::HorizontalAlignment::Right:  st.quadding = 2; break;
            default: break;
        }
        if (auto* tx = dynamic_cast<F::TextBoxField*>(fp)) {
            st.multiline = tx->Multiline();
            st.comb = tx->ForceCombs();
            st.max_len = tx->MaxLen();
            st.valign = VAlignOf(*tx);
        }
        return st;
    };
    auto da_of = [](const fa::TextLayoutStyle& st) {
        std::ostringstream o;
        o << '/' << st.font_key << ' ' << st.size << " Tf " << st.color;
        return o.str();
    };
    // The text a field's appearance shows: a password as asterisks.
    auto shown_value = [](Aspose::Pdf::Forms::Field* fp, std::string val) {
        if (dynamic_cast<Aspose::Pdf::Forms::PasswordBoxField*>(fp) != nullptr)
            return std::string(val.size(), '*');
        return val;
    };
    auto append_widget = [&](foundation::objects::Dict& wd,
                             Aspose::Pdf::Forms::Field* fp,
                             const Aspose::Pdf::Rectangle& r,
                             std::uint32_t page_id,
                             const std::string& on_state = "Yes") {
        {
            foundation::objects::Array arr;
            for (double d_val : {r.LLX(), r.LLY(), r.URX(), r.URY()}) {
                foundation::objects::Value v;
                v.v = d_val;
                arr.items.push_back(std::move(v));
            }
            foundation::objects::Value v;
            v.v = std::move(arr);
            wd.entries.emplace_back("Rect", std::move(v));
        }
        if (page_id != 0) wd.entries.emplace_back("P", ref_v(page_id));
        const bool is_checkbox =
            dynamic_cast<Aspose::Pdf::Forms::CheckboxField*>(fp) != nullptr;
        const double w = r.URX() - r.LLX();
        const double h = r.URY() - r.LLY();
        wd.entries.emplace_back(
            "DA", str_v(is_checkbox ? std::string("/ZaDb 0 Tf 0 g")
                                        : da_of(new_text_style(fp))));
        wd.entries.emplace_back("F", int_v(4));  // Print
        const fa::Chrome chrome = ChromeOfField(fp, true);
        if (w <= 0.0 || h <= 0.0) { WriteChrome(wd, chrome, nullptr); return; }
        foundation::objects::Dict ap;
        if (is_checkbox) {
            const std::uint32_t yes =
                emit_ap(w, h, fa::CheckBox(w, h, true, chrome), "ZaDb",
                        "ZapfDingbats");
            const std::uint32_t off =
                emit_ap(w, h, fa::CheckBox(w, h, false, chrome), "ZaDb",
                        "ZapfDingbats");
            foundation::objects::Dict n;
            n.entries.emplace_back(on_state, ref_v(yes));
            n.entries.emplace_back("Off", ref_v(off));
            ap.entries.emplace_back("N", dict_v(std::move(n)));
        } else if (auto* lb =
                       dynamic_cast<Aspose::Pdf::Forms::ListBoxField*>(fp)) {
            // List box: render the options, highlighting the selection.
            auto& opts = lb->Options();
            std::vector<std::string> names;
            for (int oi = 0; oi < opts.Count(); ++oi)
                names.push_back(opts[oi].Value());
            ap.entries.emplace_back(
                "N", ref_v(emit_ap(w, h,
                                   fa::ListBox(w, h, names, lb->Selected(), chrome),
                                   "Helv", "Helvetica")));
        } else if (auto* btn =
                       dynamic_cast<Aspose::Pdf::Forms::ButtonField*>(fp)) {
            // Push button: filled box + centred white caption, or the
            // field's own colours when it has any.
            const fa::Chrome own = ChromeOfField(fp, false);
            const bool styled = own.has_background || own.has_border;
            ap.entries.emplace_back(
                "N", ref_v(emit_ap(w, h,
                                   fa::PushButton(w, h, btn->NormalCaption(), styled ? &own : nullptr),
                                   "Helv", "Helvetica")));
        } else {
            std::string val = fp->Value();
            if (auto* ch = dynamic_cast<Aspose::Pdf::Forms::ChoiceField*>(fp))
                val = ch->Value();
            const fa::TextLayoutStyle st = new_text_style(fp);
            dr_faces[st.font_key] = st.metrics.base_font;
            ap.entries.emplace_back(
                "N", ref_v(emit_ap(w, h,
                                   fa::TextField(w, h, shown_value(fp, val), st, chrome),
                                   st.font_key.c_str(),
                                   st.metrics.base_font.c_str())));
        }
        wd.entries.emplace_back("AP", dict_v(std::move(ap)));
        WriteChrome(wd, chrome, nullptr);
        if (auto ae = form_->action_edits_.find(fp);
                ae != form_->action_edits_.end())
            ApplyActionEdit(wd, ViewOf(ae->second), nullptr);
    };
    // 1-based page number -> page object id (0 when out of range).
    auto page_id_of = [&](int page_num) -> std::uint32_t {
        if (!tree_ || page_num < 1 ||
            static_cast<std::size_t>(page_num) > tree_->leaves.size())
            return 0;
        return tree_->leaves[page_num - 1].id;
    };

    // Loaded fields whose places changed (AddFieldAppearance /
    // RemoveFieldAppearance): the field becomes (or stays) a parent with
    // one /Kids widget per place. A field merged with its widget is split:
    // the old object stays as the first widget, a new parent takes the
    // field keys and replaces it in /Fields. Removed widgets leave /Kids and
    // their page /Annots; every widget's /AP shows the current value.
    std::set<std::uint32_t> drop_annots;
    for (auto* fp : structural_loaded) {
        namespace F = Aspose::Pdf::Forms;
        const std::uint32_t id = form_->loaded_ids_.at(fp);
        const auto* obj = FindObject(dump, id);
        const auto* od =
            obj ? std::get_if<foundation::objects::Dict>(&obj->value.v)
                : nullptr;
        if (od == nullptr) continue;
        std::set<std::uint32_t> removed;
        if (auto rit = form_->removed_widget_ids_.find(fp);
                rit != form_->removed_widget_ids_.end())
            removed = rit->second;
        auto* check = dynamic_cast<F::CheckboxField*>(fp);
        // On-state names of the widgets the field keeps, then the added ones.
        std::vector<std::string> states;
        auto collect = [&](const foundation::objects::Value& kid) {
            const auto* kr = std::get_if<foundation::objects::Ref>(&kid.v);
            if (kr == nullptr || removed.count(kr->id)) return;
            const auto* ko = FindObject(dump, kr->id);
            if (const auto* kd = ko ? std::get_if<foundation::objects::Dict>(&ko->value.v) : nullptr)
                states.push_back(WidgetOnState(*kd, dump));
        };
        if (const auto* kv = DictGet(*od, "Kids")) {
            if (const auto* ka = std::get_if<foundation::objects::Array>(&kv->v))
                for (const auto& kid : ka->items) collect(kid);
        } else if (!removed.count(id)) {
            states.push_back(WidgetOnState(*od, dump));
        }
        const std::string field_on = states.empty() ? std::string("Yes") : states.front();
        if (auto ait = form_->added_renditions_.find(fp); ait != form_->added_renditions_.end())
            for (const auto& rend : ait->second) states.push_back(rend.state.empty() ? field_on : rend.state);
        // The selected state: Value() when it names a widget, else the first.
        std::string selected = field_on;
        if (check != nullptr &&
            std::find(states.begin(), states.end(), check->Value()) != states.end())
            selected = check->Value();
        auto widget_on = [&](const std::string& state) {
            return check != nullptr && check->Checked() && state == selected;
        };
        // Page of the field's first widget: where options added without
        // a page go.
        std::uint32_t loaded_page = 0;
        {
            const foundation::objects::Dict* first = od;
            foundation::objects::Dict kid_copy;
            if (const auto* kv = DictGet(*od, "Kids")) {
                const auto* ka = std::get_if<foundation::objects::Array>(&kv->v);
                if (ka != nullptr && !ka->items.empty()) {
                    kid_copy = ResolveDictCopy(ka->items.front(), dump);
                    first = &kid_copy;
                }
            }
            if (const auto* pv = DictGet(*first, "P"))
                if (const auto* pr = std::get_if<foundation::objects::Ref>(&pv->v)) loaded_page = pr->id;
        }
        // Keys of the field itself (PDF §12.7.3.1, §12.7.4); the rest of a
        // merged field+widget dict belongs to the widget.
        static const std::set<std::string> kFieldKeys = {
            "FT", "T", "TU", "TM", "Ff", "V", "DV", "Opt", "TI", "I",
            "MaxLen", "DS", "RV", "Kids", "Parent"};
        const bool merged = DictGet(*od, "Kids") == nullptr;
        foundation::objects::Array kids;
        std::uint32_t parent_id = id;
        foundation::objects::Dict parent;
        if (merged) {
            parent_id = next_id++;
            for (const auto& kv : od->entries)
                if (kFieldKeys.count(kv.first) || kv.first == "DA" ||
                    kv.first == "Q")
                    parent.entries.push_back(kv);
            const std::string on_state = WidgetOnState(*od, dump);
            if (!removed.count(id)) {
                foundation::objects::Dict w;
                for (const auto& kv : od->entries)
                    if (!kFieldKeys.count(kv.first)) w.entries.push_back(kv);
                w.entries.emplace_back("Parent", ref_v(parent_id));
                refresh_widget_ap(w, fp, on_state, widget_on(on_state));
                foundation::pdf_writer_incremental::DirtyObject wd;
                wd.id = id; wd.generation = obj->generation;
                wd.value.v = std::move(w);
                dirty.push_back(std::move(wd));
                kids.items.push_back(ref_v(id));
            } else {
                drop_annots.insert(id);
            }
            ApplyFieldValue(parent, fp, check != nullptr ? selected : on_state);
            for (auto& item : fields_arr.items)
                if (auto* r = std::get_if<foundation::objects::Ref>(&item.v);
                        r != nullptr && r->id == id)
                    *r = foundation::objects::Ref{parent_id, 0};
        } else {
            for (const auto& kv : od->entries)
                if (kv.first != "Kids") parent.entries.push_back(kv);
            const auto* ka =
                std::get_if<foundation::objects::Array>(&DictGet(*od, "Kids")->v);
            std::string first_state;
            for (const auto& kid : ka ? ka->items
                                      : std::vector<foundation::objects::Value>{}) {
                const auto* kr = std::get_if<foundation::objects::Ref>(&kid.v);
                if (kr == nullptr) { kids.items.push_back(kid); continue; }
                if (removed.count(kr->id)) {
                    drop_annots.insert(kr->id);
                    continue;
                }
                kids.items.push_back(kid);
                const auto* kobj = FindObject(dump, kr->id);
                const auto* kd =
                    kobj ? std::get_if<foundation::objects::Dict>(&kobj->value.v)
                         : nullptr;
                if (kd == nullptr) continue;
                foundation::objects::Dict kw = *kd;
                const std::string kstate = WidgetOnState(kw, dump);
                if (first_state.empty()) first_state = kstate;
                refresh_widget_ap(kw, fp, kstate, widget_on(kstate));
                foundation::pdf_writer_incremental::DirtyObject kdirty;
                kdirty.id = kr->id; kdirty.generation = kobj->generation;
                kdirty.value.v = std::move(kw);
                dirty.push_back(std::move(kdirty));
            }
            ApplyFieldValue(parent, fp,
                            check != nullptr ? selected
                            : first_state.empty() ? "Yes" : first_state);
            for (auto it = parent.entries.begin(); it != parent.entries.end();) {
                if (it->first == "AS") it = parent.entries.erase(it);
                else ++it;
            }
        }
        if (auto ait = form_->added_renditions_.find(fp);
                ait != form_->added_renditions_.end()) {
            for (const auto& rend : ait->second) {
                foundation::objects::Dict kd;
                kd.entries.emplace_back("Type", PageNameValue("Annot"));
                kd.entries.emplace_back("Subtype", PageNameValue("Widget"));
                kd.entries.emplace_back("Parent", ref_v(parent_id));
                std::uint32_t kpage = page_id_of(rend.page);
                if (kpage == 0 && !rend.state.empty()) kpage = loaded_page;
                const std::string kstate = rend.state.empty() ? field_on : rend.state;
                append_widget(kd, fp, rend.rect, kpage, kstate);
                if (check != nullptr)
                    kd.entries.emplace_back(
                        "AS", PageNameValue(widget_on(kstate) ? kstate.c_str() : "Off"));
                const std::uint32_t kid_id = next_id++;
                foundation::pdf_writer_incremental::DirtyObject ko;
                ko.id = kid_id; ko.generation = 0; ko.value.v = std::move(kd);
                dirty.push_back(std::move(ko));
                if (kpage != 0) page_widget_refs[kpage].push_back(kid_id);
                kids.items.push_back(ref_v(kid_id));
            }
        }
        { foundation::objects::Value v; v.v = std::move(kids);
          parent.entries.emplace_back("Kids", std::move(v)); }
        foundation::pdf_writer_incremental::DirtyObject pd;
        pd.id = parent_id;
        pd.generation = merged ? 0 : obj->generation;
        pd.value.v = std::move(parent);
        dirty.push_back(std::move(pd));
        if (emitted != nullptr) (*emitted)[fp] = parent_id;
    }
    // Pages holding a removed widget get their /Annots rewritten too.
    for (std::uint32_t wid : drop_annots) {
        std::uint32_t page_id = 0;
        if (const auto* wo = FindObject(dump, wid)) {
            if (const auto* wd = std::get_if<foundation::objects::Dict>(&wo->value.v))
                if (const auto* pv = DictGet(*wd, "P"))
                    if (const auto* pr = std::get_if<foundation::objects::Ref>(&pv->v))
                        page_id = pr->id;
        }
        if (page_id == 0 && tree_) {
            for (const auto& leaf : tree_->leaves) {
                const auto* po = FindObject(dump, leaf.id);
                const auto* pd =
                    po ? std::get_if<foundation::objects::Dict>(&po->value.v)
                       : nullptr;
                if (pd == nullptr) continue;
                for (const auto& a : PageAnnotsArray(*pd, dump).items)
                    if (const auto* r = std::get_if<foundation::objects::Ref>(&a.v);
                            r != nullptr && r->id == wid)
                        page_id = leaf.id;
                if (page_id != 0) break;
            }
        }
        if (page_id != 0) page_widget_refs[page_id];  // ensure a rewrite
    }

    // Emit each newly-added field as a combined field+widget object.
    for (auto* fp : new_fields) {
        // Check box with options: a parent /Btn field and one widget per
        // option (the field's own rectangle first), each with its own
        // on-state name.
        if (auto* cbo = dynamic_cast<Aspose::Pdf::Forms::CheckboxField*>(fp);
            cbo != nullptr && !cbo->options_.empty()) {
            const std::uint32_t field_page = field_page_id(fp);
            std::string sel_value = cbo->Value();
            if (sel_value == "Off") sel_value.clear();
            if (sel_value.empty() && cbo->Checked()) sel_value = cbo->ExportValue();
            const std::uint32_t parent_id = next_id++;
            if (emitted != nullptr) (*emitted)[fp] = parent_id;
            struct Kid { std::string state; Aspose::Pdf::Rectangle rect; std::uint32_t page; };
            std::vector<Kid> kid_list{{cbo->ExportValue(), cbo->Rect(), field_page}};
            for (const auto& o : cbo->options_) {
                std::uint32_t pid = field_page;
                if (o.page >= 1 && static_cast<std::size_t>(o.page) <= tree_->leaves.size())
                    pid = tree_->leaves[static_cast<std::size_t>(o.page - 1)].id;
                kid_list.push_back(Kid{o.name, o.rect, pid});
            }
            foundation::objects::Array kids;
            for (const auto& kid : kid_list) {
                const auto& r = kid.rect;
                const double w = r.URX() - r.LLX(), h = r.URY() - r.LLY();
                const bool on = !sel_value.empty() && kid.state == sel_value;
                foundation::objects::Dict kd;
                kd.entries.emplace_back("Type", PageNameValue("Annot"));
                kd.entries.emplace_back("Subtype", PageNameValue("Widget"));
                kd.entries.emplace_back("Parent", ref_v(parent_id));
                foundation::objects::Array ra;
                for (double dv : {r.LLX(), r.LLY(), r.URX(), r.URY()}) ra.items.push_back(real_v(dv));
                { foundation::objects::Value v; v.v = std::move(ra);
                  kd.entries.emplace_back("Rect", std::move(v)); }
                if (kid.page != 0) kd.entries.emplace_back("P", ref_v(kid.page));
                kd.entries.emplace_back("AS", PageNameValue((on ? kid.state : std::string("Off")).c_str()));
                if (w > 0.0 && h > 0.0) {
                    const std::uint32_t on_id = emit_ap(w, h, fa::CheckBox(w, h, true),
                                                        fa::kCheckFontKey, fa::kCheckBaseFont);
                    const std::uint32_t off_id = emit_ap(w, h, fa::CheckBox(w, h, false),
                                                         fa::kCheckFontKey, fa::kCheckBaseFont);
                    foundation::objects::Dict n;
                    n.entries.emplace_back(kid.state, ref_v(on_id));
                    n.entries.emplace_back("Off", ref_v(off_id));
                    foundation::objects::Dict ap;
                    ap.entries.emplace_back("N", dict_v(std::move(n)));
                    kd.entries.emplace_back("AP", dict_v(std::move(ap)));
                }
                kd.entries.emplace_back("F", int_v(4));
                const std::uint32_t kid_id = next_id++;
                foundation::pdf_writer_incremental::DirtyObject ko;
                ko.id = kid_id; ko.generation = 0; ko.value.v = std::move(kd);
                dirty.push_back(std::move(ko));
                kids.items.push_back(ref_v(kid_id));
                if (kid.page != 0) page_widget_refs[kid.page].push_back(kid_id);
            }
            foundation::objects::Dict pd;
            pd.entries.emplace_back("FT", PageNameValue("Btn"));
            if (!cbo->PartialName().empty()) pd.entries.emplace_back("T", str_v(cbo->PartialName()));
            pd.entries.emplace_back("V", PageNameValue(sel_value.empty() ? "Off" : sel_value.c_str()));
            { foundation::objects::Value v; v.v = std::move(kids);
              pd.entries.emplace_back("Kids", std::move(v)); }
            foundation::pdf_writer_incremental::DirtyObject po;
            po.id = parent_id; po.generation = 0; po.value.v = std::move(pd);
            dirty.push_back(std::move(po));
            fields_arr.items.push_back(ref_v(parent_id));
            continue;
        }
        // Radio group: a parent /Btn field with one Kid widget per option,
        // each carrying on/off appearance states. (A single combined widget
        // cannot represent the per-option buttons.)
        if (auto* radio =
                dynamic_cast<Aspose::Pdf::Forms::RadioButtonField*>(fp);
            radio != nullptr && !radio->option_kids_.empty()) {
            const std::uint32_t page_id = field_page_id(fp);
            // Selected on-state: explicit Value() wins, else Selected() index.
            std::string sel_value = radio->Value();
            if (sel_value.empty()) {
                const int si = radio->Selected();
                if (si >= 0 &&
                    si < static_cast<int>(radio->option_kids_.size()))
                    sel_value = radio->option_kids_[si].OptionName();
            }
            const std::uint32_t parent_id = next_id++;
            if (emitted != nullptr) (*emitted)[fp] = parent_id;
            foundation::objects::Array kids;
            for (const auto& kid : radio->option_kids_) {
                const std::string state = kid.OptionName();
                const auto& r = kid.Rect();
                const double w = r.URX() - r.LLX(), h = r.URY() - r.LLY();
                const bool is_sel = !sel_value.empty() && state == sel_value;
                foundation::objects::Dict kd;
                kd.entries.emplace_back("Type", PageNameValue("Annot"));
                kd.entries.emplace_back("Subtype", PageNameValue("Widget"));
                kd.entries.emplace_back("Parent", ref_v(parent_id));
                foundation::objects::Array ra;
                for (double dv : {r.LLX(), r.LLY(), r.URX(), r.URY()})
                    ra.items.push_back(real_v(dv));
                { foundation::objects::Value v; v.v = std::move(ra);
                  kd.entries.emplace_back("Rect", std::move(v)); }
                if (page_id != 0)
                    kd.entries.emplace_back("P", ref_v(page_id));
                kd.entries.emplace_back(
                    "AS", PageNameValue((is_sel ? state : std::string("Off"))
                                            .c_str()));
                if (w > 0.0 && h > 0.0) {  // on/off appearance per option
                    const std::uint32_t on_id = emit_ap(
                        w, h, fa::RadioButton(w, h, true), "Helv", "Helvetica");
                    const std::uint32_t off_id = emit_ap(
                        w, h, fa::RadioButton(w, h, false), "Helv", "Helvetica");
                    foundation::objects::Dict n;
                    n.entries.emplace_back(state, ref_v(on_id));
                    n.entries.emplace_back("Off", ref_v(off_id));
                    foundation::objects::Dict ap;
                    ap.entries.emplace_back("N", dict_v(std::move(n)));
                    kd.entries.emplace_back("AP", dict_v(std::move(ap)));
                }
                kd.entries.emplace_back("F", int_v(4));
                foundation::objects::Dict bs;
                bs.entries.emplace_back("W", real_v(1.0));
                bs.entries.emplace_back("S", PageNameValue("S"));
                kd.entries.emplace_back("BS", dict_v(std::move(bs)));
                const std::uint32_t kid_id = next_id++;
                foundation::pdf_writer_incremental::DirtyObject ko;
                ko.id = kid_id; ko.generation = 0; ko.value.v = std::move(kd);
                dirty.push_back(std::move(ko));
                kids.items.push_back(ref_v(kid_id));
                if (page_id != 0) page_widget_refs[page_id].push_back(kid_id);
            }
            foundation::objects::Dict pd;
            pd.entries.emplace_back("FT", PageNameValue("Btn"));
            pd.entries.emplace_back("Ff", int_v(static_cast<std::int64_t>(1)
                                                << 15));  // Radio
            if (!radio->PartialName().empty())
                pd.entries.emplace_back("T", str_v(radio->PartialName()));
            pd.entries.emplace_back(
                "V", PageNameValue(sel_value.empty() ? "Off"
                                                     : sel_value.c_str()));
            pd.entries.emplace_back("DV", PageNameValue("Off"));
            // /Opt — option export values, so load-on-open reconstructs the
            // RadioButtonField's ChoiceField Options collection.
            {
                auto& opts = radio->Options();
                if (opts.Count() > 0) {
                    foundation::objects::Array oarr;
                    for (int oi = 0; oi < opts.Count(); ++oi)
                        oarr.items.push_back(str_v(opts[oi].Value()));
                    foundation::objects::Value v; v.v = std::move(oarr);
                    pd.entries.emplace_back("Opt", std::move(v));
                }
            }
            { foundation::objects::Value v; v.v = std::move(kids);
              pd.entries.emplace_back("Kids", std::move(v)); }
            foundation::pdf_writer_incremental::DirtyObject po;
            po.id = parent_id; po.generation = 0; po.value.v = std::move(pd);
            dirty.push_back(std::move(po));
            fields_arr.items.push_back(ref_v(parent_id));
            continue;
        }

        auto& field = *fp;
        const auto kind = FieldKindOf(field);

        std::int64_t ff = kind.ff;
        if (field.ReadOnly())   ff |= 1LL << 0;
        if (field.Required())   ff |= 1LL << 1;
        if (!field.Exportable()) ff |= 1LL << 2;

        foundation::objects::Dict d;
        d.entries.emplace_back("Type", PageNameValue("Annot"));
        d.entries.emplace_back("Subtype", PageNameValue("Widget"));
        {
            foundation::objects::Value v;
            v.v = kind.ft;
            d.entries.emplace_back("FT", std::move(v));
        }
        if (!field.PartialName().empty()) {
            foundation::objects::String pdf_str;
            pdf_str.bytes = EncodePdfString(field.PartialName());
            pdf_str.kind = foundation::objects::StringKind::Literal;
            foundation::objects::Value v;
            v.v = std::move(pdf_str);
            d.entries.emplace_back("T", std::move(v));
        }

        // /V (+ /AS) — concrete-aware (checkbox name / choice value / text).
        ApplyFieldValue(d, fp);

        // /Opt — choice-field option list.
        if (auto* ch =
                dynamic_cast<Aspose::Pdf::Forms::ChoiceField*>(fp)) {
            auto& opts = ch->Options();
            if (opts.Count() > 0) {
                foundation::objects::Array oarr;
                for (int i = 0; i < opts.Count(); ++i) {
                    foundation::objects::String s;
                    s.bytes = EncodePdfString(opts[i].Value());
                    s.kind = foundation::objects::StringKind::Literal;
                    foundation::objects::Value v;
                    v.v = std::move(s);
                    oarr.items.push_back(std::move(v));
                }
                foundation::objects::Value v;
                v.v = std::move(oarr);
                d.entries.emplace_back("Opt", std::move(v));
            }
        }

        if (ff != 0) {
            foundation::objects::Value v;
            v.v = ff;
            d.entries.emplace_back("Ff", std::move(v));
        }
        {
            const fa::TextLayoutStyle st = new_text_style(fp);
            if (st.quadding != 0)
                d.entries.emplace_back("Q", int_v(st.quadding));
            if (st.max_len > 0)
                d.entries.emplace_back("MaxLen", int_v(st.max_len));
        }

        std::uint32_t field_obj_id = 0;
        auto rit = form_->renditions_.find(fp);
        if (rit == form_->renditions_.end()) {
            // One rendition: the field and its widget are one object.
            std::uint32_t widget_page_id = 0;
            if (auto pit = form_->field_pages_.find(fp);
                    pit != form_->field_pages_.end())
                widget_page_id = page_id_of(pit->second);
            append_widget(d, fp, field.Rect(), widget_page_id);
            AddCalculateAction(d, fp);
            field_obj_id = next_id++;
            foundation::pdf_writer_incremental::DirtyObject obj;
            obj.id = field_obj_id;
            obj.generation = 0;
            obj.value.v = std::move(d);
            dirty.push_back(std::move(obj));
            if (widget_page_id != 0)
                page_widget_refs[widget_page_id].push_back(field_obj_id);
        } else {
            // Several renditions (Form::AddFieldAppearance): a parent field
            // holding the value, plus one /Kids widget per rendition.
            for (auto it = d.entries.begin(); it != d.entries.end();) {
                if (it->first == "Type" || it->first == "Subtype" ||
                    it->first == "AS")
                    it = d.entries.erase(it);
                else
                    ++it;
            }
            const bool is_checkbox =
                dynamic_cast<Aspose::Pdf::Forms::CheckboxField*>(fp) != nullptr;
            d.entries.emplace_back(
                "DA", str_v(is_checkbox ? std::string("/ZaDb 0 Tf 0 g")
                                        : da_of(new_text_style(fp))));
            field_obj_id = next_id++;
            foundation::objects::Array kids;
            for (const auto& rend : rit->second) {
                foundation::objects::Dict kd;
                kd.entries.emplace_back("Type", PageNameValue("Annot"));
                kd.entries.emplace_back("Subtype", PageNameValue("Widget"));
                kd.entries.emplace_back("Parent", ref_v(field_obj_id));
                const std::uint32_t kpage = page_id_of(rend.page);
                append_widget(kd, fp, rend.rect, kpage);
                if (is_checkbox) {
                    const bool on =
                        dynamic_cast<Aspose::Pdf::Forms::CheckboxField*>(fp)
                            ->Checked();
                    kd.entries.emplace_back("AS",
                                            PageNameValue(on ? "Yes" : "Off"));
                }
                const std::uint32_t kid_id = next_id++;
                foundation::pdf_writer_incremental::DirtyObject ko;
                ko.id = kid_id; ko.generation = 0; ko.value.v = std::move(kd);
                dirty.push_back(std::move(ko));
                if (kpage != 0) page_widget_refs[kpage].push_back(kid_id);
                kids.items.push_back(ref_v(kid_id));
            }
            { foundation::objects::Value v; v.v = std::move(kids);
              d.entries.emplace_back("Kids", std::move(v)); }
            foundation::pdf_writer_incremental::DirtyObject po;
            po.id = field_obj_id; po.generation = 0; po.value.v = std::move(d);
            dirty.push_back(std::move(po));
        }
        if (emitted != nullptr) (*emitted)[fp] = field_obj_id;

        fields_arr.items.push_back(ref_v(field_obj_id));
    }

    // Build the updated /AcroForm dict — merge over the existing one,
    // replacing /Fields and refreshing /SigFlags.
    foundation::objects::Dict acroform_dict =
        existing_acro ? *existing_acro : foundation::objects::Dict{};
    for (auto it = acroform_dict.entries.begin();
         it != acroform_dict.entries.end();) {
        if (it->first == "Fields" || it->first == "SigFlags")
            it = acroform_dict.entries.erase(it);
        else
            ++it;
    }
    {
        foundation::objects::Value v;
        v.v = std::move(fields_arr);
        acroform_dict.entries.emplace_back("Fields", std::move(v));
    }
    // Default appearance + resources so a viewer can resolve the widgets'
    // /DA fonts; added once if the AcroForm doesn't already carry them.
    auto acro_has = [&](const char* k) {
        for (const auto& e : acroform_dict.entries)
            if (e.first == k) return true;
        return false;
    };
    {
        // /DR /Font must resolve every /DA font: Helv and ZaDb always, plus
        // the faces new fields use. Existing entries are kept as they are.
        foundation::objects::Dict dr;
        for (const auto& e : acroform_dict.entries)
            if (e.first == "DR") dr = ResolveDictCopy(e.second, dump);
        foundation::objects::Dict fonts;
        for (const auto& e : dr.entries)
            if (e.first == "Font") fonts = ResolveDictCopy(e.second, dump);
        std::map<std::string, std::string> want = dr_faces;
        want.insert(loaded_dr_faces.begin(), loaded_dr_faces.end());
        want.emplace("Helv", "Helvetica");
        want.emplace("ZaDb", "ZapfDingbats");
        bool added = false;
        for (const auto& [key, base] : want) {
            if (DictGet(fonts, key) != nullptr) continue;
            foundation::objects::Dict f;
            f.entries.emplace_back("Type", PageNameValue("Font"));
            f.entries.emplace_back("Subtype", PageNameValue("Type1"));
            f.entries.emplace_back("BaseFont", PageNameValue(base.c_str()));
            foundation::objects::Value v; v.v = std::move(f);
            fonts.entries.emplace_back(key, std::move(v));
            added = true;
        }
        if (added) {
            for (auto it = dr.entries.begin(); it != dr.entries.end();) {
                if (it->first == "Font") it = dr.entries.erase(it);
                else ++it;
            }
            { foundation::objects::Value v; v.v = std::move(fonts);
              dr.entries.emplace_back("Font", std::move(v)); }
            for (auto it = acroform_dict.entries.begin();
                 it != acroform_dict.entries.end();) {
                if (it->first == "DR") it = acroform_dict.entries.erase(it);
                else ++it;
            }
            foundation::objects::Value v; v.v = std::move(dr);
            acroform_dict.entries.emplace_back("DR", std::move(v));
        }
    }
    if (!acro_has("DA")) {
        foundation::objects::String ps;
        ps.bytes = EncodePdfString("/Helv 12 Tf 0 g");
        ps.kind = foundation::objects::StringKind::Literal;
        foundation::objects::Value v; v.v = std::move(ps);
        acroform_dict.entries.emplace_back("DA", std::move(v));
    }
    if (form_->SignaturesExist() || form_->SignaturesAppendOnly()) {
        std::int64_t sf = 0;
        if (form_->SignaturesExist()) sf |= 1;
        if (form_->SignaturesAppendOnly()) sf |= 2;
        foundation::objects::Value v;
        v.v = sf;
        acroform_dict.entries.emplace_back("SigFlags", std::move(v));
    }

    if (acroform_id != 0) {
        // Existing AcroForm is its own object — update it in place.
        const auto* acro_obj = FindObject(dump, acroform_id);
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = acroform_id;
        d.generation = acro_obj ? acro_obj->generation : 0;
        d.value.v = std::move(acroform_dict);
        dirty.push_back(std::move(d));
    } else {
        // Inline (or new) AcroForm — write it into the catalog.
        foundation::objects::Dict updated_catalog = *catalog_dict;
        for (auto it = updated_catalog.entries.begin();
             it != updated_catalog.entries.end();) {
            if (it->first == "AcroForm")
                it = updated_catalog.entries.erase(it);
            else
                ++it;
        }
        foundation::objects::Value acroform_val;
        acroform_val.v = std::move(acroform_dict);
        updated_catalog.entries.emplace_back("AcroForm",
                                             std::move(acroform_val));
        foundation::pdf_writer_incremental::DirtyObject cat_dirty;
        cat_dirty.id = catalog->id;
        cat_dirty.generation = catalog->generation;
        cat_dirty.value.v = std::move(updated_catalog);
        dirty.push_back(std::move(cat_dirty));
    }

    // Splice page-bound widget refs into each target page's /Annots. A widget
    // referenced only from /AcroForm /Fields is not drawn; it must also be on
    // its page. Existing /Annots (markup annotations added earlier in Save)
    // are preserved and the widgets appended.
    for (const auto& [page_id, refs] : page_widget_refs) {
        const auto* page_obj = FindObject(dump, page_id);
        const auto* page_dict =
            page_obj ? std::get_if<foundation::objects::Dict>(
                           &page_obj->value.v)
                     : nullptr;
        if (page_dict == nullptr) continue;
        foundation::objects::Dict updated = *page_dict;
        foundation::objects::Array annots;
        for (const auto& a : PageAnnotsArray(*page_dict, dump).items) {
            const auto* r = std::get_if<foundation::objects::Ref>(&a.v);
            if (r != nullptr && drop_annots.count(r->id)) continue;
            annots.items.push_back(a);
        }
        for (auto it = updated.entries.begin(); it != updated.entries.end();) {
            if (it->first == "Annots")
                it = updated.entries.erase(it);
            else
                ++it;
        }
        for (std::uint32_t rid : refs) {
            foundation::objects::Value v;
            v.v = foundation::objects::Ref{rid, 0};
            annots.items.push_back(std::move(v));
        }
        foundation::objects::Value av;
        av.v = std::move(annots);
        updated.entries.emplace_back("Annots", std::move(av));
        foundation::pdf_writer_incremental::DirtyObject pd;
        pd.id = page_id;
        pd.generation = page_obj->generation;
        pd.value.v = std::move(updated);
        dirty.push_back(std::move(pd));
    }

    return foundation::pdf_writer_incremental::AppendIncremental(
        working_span,
        std::span<const foundation::pdf_writer_incremental::DirtyObject>(
            dirty.data(), dirty.size()));
}

// ===== Digital signatures ====================================================

namespace {

foundation::objects::Value SigNameVal(const char* name) {
    foundation::objects::Value v;
    v.v = std::string(name);
    return v;
}

foundation::objects::Value SigLiteralVal(const std::string& s) {
    foundation::objects::String ps;
    ps.bytes = EncodePdfString(s);
    ps.kind = foundation::objects::StringKind::Literal;
    foundation::objects::Value v;
    v.v = std::move(ps);
    return v;
}

foundation::objects::Value SigIntArray(const std::array<std::int64_t, 4>& a) {
    foundation::objects::Array arr;
    for (std::int64_t n : a) {
        foundation::objects::Value v;
        v.v = n;
        arr.items.push_back(std::move(v));
    }
    foundation::objects::Value v;
    v.v = std::move(arr);
    return v;
}

foundation::objects::Value SigRefVal(std::uint32_t id) {
    foundation::objects::Value v;
    v.v = foundation::objects::Ref{id, 0};
    return v;
}

// Follow one indirect reference.
const foundation::objects::Value* SigResolve(
        const foundation::objects::Dump& dump,
        const foundation::objects::Value* v) {
    if (v == nullptr) return nullptr;
    if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v)) {
        const auto* o = FindObject(dump, r->id);
        return o ? &o->value : nullptr;
    }
    return v;
}

const foundation::objects::Dict* SigResolveDict(
        const foundation::objects::Dump& dump,
        const foundation::objects::Value* v) {
    const auto* r = SigResolve(dump, v);
    return r ? std::get_if<foundation::objects::Dict>(&r->v) : nullptr;
}

bool SigErase(foundation::objects::Dict& d, const char* key) {
    bool erased = false;
    for (auto it = d.entries.begin(); it != d.entries.end();) {
        if (it->first == key) { it = d.entries.erase(it); erased = true; }
        else ++it;
    }
    return erased;
}

void SigSet(foundation::objects::Dict& d, const char* key,
            foundation::objects::Value v) {
    SigErase(d, key);
    d.entries.emplace_back(key, std::move(v));
}

// The DocMDP /P of a /Sig dict's /Reference (0 when not certifying).
int SigDocMdp(const foundation::objects::Dump& dump,
              const foundation::objects::Dict& sig) {
    const auto* rv = SigResolve(dump, DictGet(sig, "Reference"));
    const auto* refs = rv ? std::get_if<foundation::objects::Array>(&rv->v) : nullptr;
    if (refs == nullptr) return 0;
    for (const auto& item : refs->items) {
        const auto* sr = SigResolveDict(dump, &item);
        if (sr == nullptr) continue;
        const auto* tm = DictGet(*sr, "TransformMethod");
        const auto* tm_name = tm ? std::get_if<std::string>(&tm->v) : nullptr;
        if (tm_name == nullptr || *tm_name != "DocMDP") continue;
        int p = 2;  // PDF 32000 12.8.2.2: default /P is 2
        if (const auto* tp = SigResolveDict(dump, DictGet(*sr, "TransformParams")))
            if (const auto* pv = DictGet(*tp, "P"))
                if (const auto* n = std::get_if<std::int64_t>(&pv->v))
                    p = static_cast<int>(*n);
        return p;
    }
    return 0;
}

// Resolve an AcroForm Value (Ref or inline Dict) to its dict, recording the
// indirect id (0 when inline / absent).
std::string DecodePdfStr(const foundation::objects::Value* v) {
    if (v == nullptr) return {};
    if (const auto* s = std::get_if<foundation::objects::String>(&v->v)) {
        std::string out;
        out.reserve(s->bytes.size());
        for (auto b : s->bytes) out.push_back(static_cast<char>(b));
        return out;
    }
    return {};
}

}  // namespace

void Document::SignInternal(const SignatureRequest& req) {
    auto base_span =
        std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(base_span);
    if (trailer_bundle.root_id == 0) {
        throw std::runtime_error(
            "Aspose::Pdf::Document: cannot sign a document without a catalog");
    }
    const auto dump = foundation::objects::Parse(base_span);
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) {
        throw std::runtime_error(
            "Aspose::Pdf::Document: catalog is not a dictionary");
    }
    if (tree_->leaves.empty()) {
        throw std::runtime_error(
            "Aspose::Pdf::Document: cannot sign a document with no pages");
    }

    // The signer: the PKCS#12 file when given, else the bundled test key.
    foundation::pkcs7::Signer signer = foundation::pkcs7::BundledSigner();
    if (!req.pfx_path.empty()) {
        std::ifstream in(req.pfx_path, std::ios::binary);
        if (!in) {
            throw std::runtime_error(
                "Aspose::Pdf::Document: cannot read certificate file " +
                req.pfx_path);
        }
        std::vector<char> raw((std::istreambuf_iterator<char>(in)),
                              std::istreambuf_iterator<char>());
        signer = foundation::pkcs7::SignerFromPkcs12(
            std::span<const std::byte>(
                reinterpret_cast<const std::byte*>(raw.data()), raw.size()),
            req.pfx_password);
    }
    signer.rsa_pss = req.rsa_pss && signer.ec_curve_oid.empty();
    const std::string signer_name = req.name.empty() ? signer.name : req.name;
    // Reserve room for the CMS: its size does not depend on the content.
    const std::size_t capacity = std::max(
        req.contents_capacity,
        foundation::pkcs7::SignDetached({}, req.signing_time_utc, signer).size() + 32);

    // Resolve any existing AcroForm and its /Fields.
    std::uint32_t acroform_id = 0;
    const auto* acro_entry = DictGet(*catalog_dict, "AcroForm");
    const auto* existing_acro =
        ResolveAcroForm(dump, acro_entry, acroform_id);
    foundation::objects::Array existing_fields;
    if (existing_acro != nullptr) {
        if (const auto* f = DictGet(*existing_acro, "Fields")) {
            if (const auto* arr =
                    std::get_if<foundation::objects::Array>(&f->v)) {
                existing_fields = *arr;
            }
        }
    }

    // Allocate ids for the /Sig value dict and the signature field/widget.
    std::uint32_t max_id = trailer_bundle.size;
    for (const auto& o : dump.objects) max_id = std::max(max_id, o.id + 1);
    const std::uint32_t sig_value_id = max_id++;
    const std::uint32_t field_id = max_id++;
    const std::uint32_t page_id = tree_->leaves[0].id;
    const auto* page_obj = FindObject(dump, page_id);
    const auto* page_dict_in =
        page_obj ? std::get_if<foundation::objects::Dict>(&page_obj->value.v)
                 : nullptr;

    // Builds the full dirty list for a given /ByteRange. Rebuilt each
    // fixed-point iteration because the /Sig dict's /ByteRange widths shift
    // the /Contents offset.
    auto build_dirty =
        [&](const std::array<std::int64_t, 4>& byte_range) {
            std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;

            // /Sig value dict.
            foundation::objects::Dict sig;
            sig.entries.emplace_back("Type", SigNameVal("Sig"));
            sig.entries.emplace_back("Filter", SigNameVal("Adobe.PPKLite"));
            sig.entries.emplace_back("SubFilter",
                                     SigNameVal("adbe.pkcs7.detached"));
            if (!signer_name.empty())
                sig.entries.emplace_back("Name", SigLiteralVal(signer_name));
            if (!req.reason.empty())
                sig.entries.emplace_back("Reason", SigLiteralVal(req.reason));
            if (!req.location.empty())
                sig.entries.emplace_back("Location",
                                         SigLiteralVal(req.location));
            if (!req.contact.empty())
                sig.entries.emplace_back("ContactInfo",
                                         SigLiteralVal(req.contact));
            if (!req.date_pdf.empty())
                sig.entries.emplace_back("M", SigLiteralVal(req.date_pdf));
            if (req.docmdp_permissions != 0) {
                // Certifying signature: a DocMDP transform (PDF 32000 12.8.2.2).
                foundation::objects::Dict params;
                params.entries.emplace_back("Type", SigNameVal("TransformParams"));
                params.entries.emplace_back(
                    "P", foundation::objects::Value(
                             static_cast<std::int64_t>(req.docmdp_permissions)));
                params.entries.emplace_back("V", SigNameVal("1.2"));
                foundation::objects::Dict sigref;
                sigref.entries.emplace_back("Type", SigNameVal("SigRef"));
                sigref.entries.emplace_back("TransformMethod", SigNameVal("DocMDP"));
                sigref.entries.emplace_back(
                    "TransformParams", foundation::objects::Value(std::move(params)));
                foundation::objects::Array refs;
                refs.items.emplace_back(std::move(sigref));
                sig.entries.emplace_back("Reference",
                                         foundation::objects::Value(std::move(refs)));
            }
            sig.entries.emplace_back("ByteRange", SigIntArray(byte_range));
            {
                foundation::objects::String contents;
                contents.bytes.assign(capacity, std::byte{0});
                contents.kind = foundation::objects::StringKind::Hex;
                foundation::objects::Value v;
                v.v = std::move(contents);
                sig.entries.emplace_back("Contents", std::move(v));
            }
            {
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = sig_value_id;
                d.generation = 0;
                d.value.v = std::move(sig);
                dirty.push_back(std::move(d));
            }

            // Signature field + widget (combined object).
            foundation::objects::Dict field;
            field.entries.emplace_back("Type", SigNameVal("Annot"));
            field.entries.emplace_back("Subtype", SigNameVal("Widget"));
            field.entries.emplace_back("FT", SigNameVal("Sig"));
            field.entries.emplace_back("T", SigLiteralVal(req.field_name));
            field.entries.emplace_back("V", SigRefVal(sig_value_id));
            field.entries.emplace_back("P", SigRefVal(page_id));
            field.entries.emplace_back("F", [] {
                foundation::objects::Value v;
                v.v = static_cast<std::int64_t>(132);  // Print | Locked
                return v;
            }());
            field.entries.emplace_back("Rect", SigIntArray({0, 0, 0, 0}));
            {
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = field_id;
                d.generation = 0;
                d.value.v = std::move(field);
                dirty.push_back(std::move(d));
            }

            // Merge the field ref into page 1 /Annots.
            if (page_dict_in != nullptr) {
                foundation::objects::Dict page = *page_dict_in;
                foundation::objects::Array annots = PageAnnotsArray(page, dump);
                annots.items.push_back(SigRefVal(field_id));
                for (auto it = page.entries.begin();
                     it != page.entries.end();) {
                    if (it->first == "Annots")
                        it = page.entries.erase(it);
                    else
                        ++it;
                }
                foundation::objects::Value av;
                av.v = std::move(annots);
                page.entries.emplace_back("Annots", std::move(av));
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = page_id;
                d.generation = page_obj->generation;
                d.value.v = std::move(page);
                dirty.push_back(std::move(d));
            }

            // AcroForm: /Fields (existing + new) + /SigFlags 3.
            foundation::objects::Dict acro =
                existing_acro ? *existing_acro : foundation::objects::Dict{};
            foundation::objects::Array fields = existing_fields;
            fields.items.push_back(SigRefVal(field_id));
            for (auto it = acro.entries.begin(); it != acro.entries.end();) {
                if (it->first == "Fields" || it->first == "SigFlags")
                    it = acro.entries.erase(it);
                else
                    ++it;
            }
            {
                foundation::objects::Value fv;
                fv.v = std::move(fields);
                acro.entries.emplace_back("Fields", std::move(fv));
                foundation::objects::Value sf;
                sf.v = static_cast<std::int64_t>(3);  // SignaturesExist|AppendOnly
                acro.entries.emplace_back("SigFlags", std::move(sf));
            }

            if (acroform_id != 0) {
                // Existing AcroForm is its own indirect object: update it; the
                // catalog already references it.
                const auto* acro_obj = FindObject(dump, acroform_id);
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = acroform_id;
                d.generation = acro_obj ? acro_obj->generation : 0;
                d.value.v = std::move(acro);
                dirty.push_back(std::move(d));
            }
            if (acroform_id == 0 || req.docmdp_permissions != 0) {
                foundation::objects::Dict cat = *catalog_dict;
                if (acroform_id == 0) {
                    // Inline (or new) AcroForm: write it into the catalog.
                    SigSet(cat, "AcroForm", foundation::objects::Value(std::move(acro)));
                }
                if (req.docmdp_permissions != 0) {
                    // /Perms /DocMDP points at the certifying signature.
                    const auto* old = SigResolveDict(dump, DictGet(cat, "Perms"));
                    foundation::objects::Dict perms =
                        old ? *old : foundation::objects::Dict{};
                    SigSet(perms, "DocMDP", SigRefVal(sig_value_id));
                    SigSet(cat, "Perms", foundation::objects::Value(std::move(perms)));
                }
                foundation::pdf_writer_incremental::DirtyObject d;
                d.id = catalog->id;
                d.generation = catalog->generation;
                d.value.v = std::move(cat);
                dirty.push_back(std::move(d));
            }
            return dirty;
        };

    // Fixed-point: converge /ByteRange against the serialised /Contents gap.
    static constexpr char kNeedle[] = "/Contents <";
    std::array<std::int64_t, 4> br{0, 0, 0, 0};
    std::vector<std::byte> out;
    std::size_t open_pos = 0, close_pos = 0;
    for (int iter = 0; iter < 16; ++iter) {
        auto dirty = build_dirty(br);
        out = foundation::pdf_writer_incremental::AppendIncremental(
            base_span,
            std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                dirty.data(), dirty.size()));

        // Locate "/Contents <" in the appended region.
        std::size_t found = std::string::npos;
        const std::size_t needle_len = std::strlen(kNeedle);
        for (std::size_t i = bytes_.size();
             i + needle_len <= out.size(); ++i) {
            if (std::memcmp(out.data() + i, kNeedle, needle_len) == 0) {
                found = i;
                break;
            }
        }
        if (found == std::string::npos) {
            throw std::runtime_error(
                "Aspose::Pdf::Document: signature /Contents not found");
        }
        open_pos = found + needle_len - 1;  // index of '<'
        close_pos = open_pos;
        while (close_pos < out.size() &&
               static_cast<char>(out[close_pos]) != '>') {
            ++close_pos;
        }
        if (close_pos >= out.size()) {
            throw std::runtime_error(
                "Aspose::Pdf::Document: signature /Contents unterminated");
        }
        std::array<std::int64_t, 4> next{
            0, static_cast<std::int64_t>(open_pos),
            static_cast<std::int64_t>(close_pos + 1),
            static_cast<std::int64_t>(out.size() - (close_pos + 1))};
        if (next == br) break;
        br = next;
    }

    // Phase 2: digest the signed byte ranges, build the PKCS#7, and patch
    // it (hex) into the /Contents gap in place.
    std::vector<std::byte> signed_content;
    signed_content.reserve(open_pos + (out.size() - (close_pos + 1)));
    signed_content.insert(signed_content.end(), out.begin(),
                          out.begin() + static_cast<std::ptrdiff_t>(open_pos));
    signed_content.insert(
        signed_content.end(),
        out.begin() + static_cast<std::ptrdiff_t>(close_pos + 1), out.end());

    const auto pkcs7 = foundation::pkcs7::SignDetached(
        std::span<const std::byte>(signed_content.data(),
                                   signed_content.size()),
        req.signing_time_utc, signer);

    const std::size_t gap = close_pos - (open_pos + 1);  // hex digits available
    if (pkcs7.size() * 2 > gap) {
        throw std::runtime_error(
            "Aspose::Pdf::Document: PKCS#7 blob exceeds /Contents capacity");
    }
    static const char* kHex = "0123456789ABCDEF";
    std::size_t w = open_pos + 1;
    for (auto b : pkcs7) {
        const auto v = static_cast<std::uint8_t>(b);
        out[w++] = static_cast<std::byte>(kHex[v >> 4]);
        out[w++] = static_cast<std::byte>(kHex[v & 0x0F]);
    }
    while (w < close_pos) out[w++] = static_cast<std::byte>('0');

    bytes_ = std::move(out);
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
}

std::vector<Document::SignatureInfo>
Document::ReadSignaturesInternal() const {
    std::vector<SignatureInfo> out;
    auto base_span =
        std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(base_span);
        dump = foundation::objects::Parse(base_span);
    } catch (const std::exception&) {
        return out;
    }
    if (trailer_bundle.root_id == 0) return out;
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                : nullptr;
    if (catalog_dict == nullptr) return out;

    std::uint32_t acroform_id = 0;
    const auto* acro =
        ResolveAcroForm(dump, DictGet(*catalog_dict, "AcroForm"), acroform_id);
    if (acro == nullptr) return out;
    const auto* fields = DictGet(*acro, "Fields");
    const auto* fields_arr =
        fields ? std::get_if<foundation::objects::Array>(&fields->v) : nullptr;
    if (fields_arr == nullptr) return out;

    for (const auto& item : fields_arr->items) {
        const auto* ref = std::get_if<foundation::objects::Ref>(&item.v);
        if (ref == nullptr) continue;
        const auto* fobj = FindObject(dump, ref->id);
        const auto* fdict =
            fobj ? std::get_if<foundation::objects::Dict>(&fobj->value.v)
                 : nullptr;
        if (fdict == nullptr) continue;
        const auto* ft = DictGet(*fdict, "FT");
        const auto* ft_name = ft ? std::get_if<std::string>(&ft->v) : nullptr;
        if (ft_name == nullptr || *ft_name != "Sig") continue;

        SignatureInfo info;
        info.field_name = DecodePdfStr(DictGet(*fdict, "T"));

        const auto* vref =
            DictGet(*fdict, "V")
                ? std::get_if<foundation::objects::Ref>(&DictGet(*fdict, "V")->v)
                : nullptr;
        if (vref != nullptr) {
            const auto* sobj = FindObject(dump, vref->id);
            const auto* sdict =
                sobj ? std::get_if<foundation::objects::Dict>(&sobj->value.v)
                     : nullptr;
            if (sdict != nullptr) {
                info.has_value = true;
                info.name = DecodePdfStr(DictGet(*sdict, "Name"));
                info.reason = DecodePdfStr(DictGet(*sdict, "Reason"));
                info.location = DecodePdfStr(DictGet(*sdict, "Location"));
                info.contact = DecodePdfStr(DictGet(*sdict, "ContactInfo"));
                if (const auto* sf = DictGet(*sdict, "SubFilter"))
                    if (const auto* n = std::get_if<std::string>(&sf->v))
                        info.sub_filter = *n;
                if (const auto* cv = DictGet(*sdict, "Contents"))
                    if (const auto* s = std::get_if<foundation::objects::String>(&cv->v))
                        info.contents = s->bytes;
                info.docmdp_permissions = SigDocMdp(dump, *sdict);
                if (const auto* br = DictGet(*sdict, "ByteRange")) {
                    if (const auto* arr =
                            std::get_if<foundation::objects::Array>(&br->v)) {
                        for (const auto& e : arr->items) {
                            if (const auto* n =
                                    std::get_if<std::int64_t>(&e.v)) {
                                info.byte_range.push_back(
                                    static_cast<int>(*n));
                            }
                        }
                    }
                }
                if (info.byte_range.size() == 4 &&
                    info.byte_range[0] == 0) {
                    const long long end =
                        static_cast<long long>(info.byte_range[2]) +
                        info.byte_range[3];
                    info.covers_whole =
                        end == static_cast<long long>(bytes_.size());
                }
            }
        }
        out.push_back(std::move(info));
    }
    return out;
}

Document::SignatureCheck Document::VerifySignatureInternal(
        const std::string& field_name) const {
    SignatureCheck check;
    for (const auto& s : ReadSignaturesInternal()) {
        if (s.field_name != field_name) continue;
        check.found = true;
        check.has_value = s.has_value;
        if (!s.has_value) return check;
        const auto& br = s.byte_range;
        if (br.size() != 4 || br[0] < 0 || br[1] < 0 || br[2] < 0 || br[3] < 0 ||
            static_cast<std::size_t>(br[0]) + static_cast<std::size_t>(br[1]) >
                bytes_.size() ||
            static_cast<std::size_t>(br[2]) + static_cast<std::size_t>(br[3]) >
                bytes_.size()) {
            check.error = "bad /ByteRange";
            return check;
        }
        if (s.sub_filter != "adbe.pkcs7.detached" &&
            s.sub_filter != "ETSI.CAdES.detached" &&
            s.sub_filter != "adbe.pkcs7.sha1") {
            check.error = "unsupported /SubFilter " + s.sub_filter;
            return check;
        }
        std::vector<std::byte> content;
        content.reserve(static_cast<std::size_t>(br[1]) + static_cast<std::size_t>(br[3]));
        content.insert(content.end(), bytes_.begin() + br[0],
                       bytes_.begin() + br[0] + br[1]);
        content.insert(content.end(), bytes_.begin() + br[2],
                       bytes_.begin() + br[2] + br[3]);
        const auto v = foundation::pkcs7::VerifyDetached(s.contents, content);
        check.valid = v.valid;
        check.error = v.error;
        check.signer_name = v.signer.subject_cn;
        return check;
    }
    return check;
}

namespace {

// The DER objects in a file: every base64 block between "-----BEGIN"
// and "-----END" lines of a PEM file, else the whole file as DER.
std::vector<std::vector<std::byte>> LoadDerBlocks(const std::string& path, const char* what) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw std::runtime_error(std::string("Aspose::Pdf: cannot read ") + what + " file " + path);
    const std::string data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    std::vector<std::vector<std::byte>> out;
    std::size_t at = data.find("-----BEGIN");
    if (at == std::string::npos) {
        out.emplace_back(reinterpret_cast<const std::byte*>(data.data()),
                         reinterpret_cast<const std::byte*>(data.data()) + data.size());
        return out;
    }
    while (at != std::string::npos) {
        const std::size_t body = data.find('\n', at);
        const std::size_t stop = data.find("-----END", at);
        if (body == std::string::npos || stop == std::string::npos || stop < body) break;
        std::vector<std::byte> der;
        std::uint32_t acc = 0;
        int bits = 0;
        for (std::size_t i = body; i < stop; ++i) {
            const char c = data[i];
            int v = -1;
            if (c >= 'A' && c <= 'Z') v = c - 'A';
            else if (c >= 'a' && c <= 'z') v = c - 'a' + 26;
            else if (c >= '0' && c <= '9') v = c - '0' + 52;
            else if (c == '+') v = 62;
            else if (c == '/') v = 63;
            if (v < 0) continue;
            acc = (acc << 6) | static_cast<std::uint32_t>(v);
            bits += 6;
            if (bits >= 8) {
                bits -= 8;
                der.push_back(static_cast<std::byte>((acc >> bits) & 0xFF));
            }
        }
        out.push_back(std::move(der));
        at = data.find("-----BEGIN", stop + 8);
    }
    return out;
}

// Certificates from a PEM (every certificate block) or DER file.
std::vector<foundation::der::Certificate> LoadCertificates(const std::string& path) {
    std::vector<foundation::der::Certificate> out;
    for (const auto& der : LoadDerBlocks(path, "certificate")) {
        try {
            out.push_back(foundation::der::ParseCertificate(der));
        } catch (const std::exception&) {
        }
    }
    return out;
}

void AddCrl(foundation::revocation::Sources& src, std::span<const std::byte> der) {
    if (auto crl = foundation::revocation::ParseCrl(der)) src.crls.push_back(std::move(*crl));
}

void AddOcsp(foundation::revocation::Sources& src, std::span<const std::byte> der) {
    if (auto o = foundation::revocation::ParseOcsp(der)) src.ocsps.push_back(std::move(*o));
}

std::string ShowDate(const std::string& t) {
    return t.size() >= 8 ? t.substr(0, 4) + "-" + t.substr(4, 2) + "-" + t.substr(6, 2) : t;
}

// Current UTC time as "YYYYMMDDHHMMSS".
std::string NowUtc14() {
    const std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    gmtime_s(&tm, &t);
#else
    gmtime_r(&t, &tm);
#endif
    char buf[16];
    std::strftime(buf, sizeof buf, "%Y%m%d%H%M%S", &tm);
    return buf;
}

}  // namespace

bool Document::ValidateSignatureInternal(const std::string& field_name,
                                         const Aspose::Pdf::Security::ValidationOptions& options,
                                         Aspose::Pdf::Security::ValidationResult& result) const {
    using Aspose::Pdf::Security::ValidationMode;
    using Aspose::Pdf::Security::ValidationStatus;
    const SignatureCheck check = VerifySignatureInternal(field_name);
    if (!check.found || !check.has_value || !check.valid) {
        result.Status(ValidationStatus::Invalid);
        result.Message(!check.found       ? "no signature field named " + field_name
                       : !check.has_value ? std::string("the signature field is not signed")
                                          : check.error);
        return false;
    }
    if (options.Mode() == ValidationMode::None || !options.CheckCertificateChain()) {
        result.Status(ValidationStatus::Valid);
        result.Message("the signature verifies; the certificate chain was not checked");
        return true;
    }
    // The signer certificate, the CMS's other certificates and its
    // signing time.
    std::vector<std::byte> cms;
    for (const auto& s : ReadSignaturesInternal())
        if (s.field_name == field_name) cms = s.contents;
    const auto info = foundation::pkcs7::ReadCms(cms);
    const foundation::der::Certificate* signer = nullptr;
    for (const auto& c : info.certificates)
        if (signer == nullptr && c.subject_cn == check.signer_name) signer = &c;
    if (signer == nullptr) {
        result.Status(ValidationStatus::Invalid);
        result.Message("the signer certificate is not in the signature");
        return false;
    }
    std::vector<foundation::der::Certificate> trusted;
    for (const auto& path : options.TrustedCertificates())
        for (auto& c : LoadCertificates(path)) trusted.push_back(std::move(c));

    // Revocation data: the CMS, the document's /DSS, the caller's files.
    // /DSS /Certs also help build the chain.
    foundation::revocation::Sources sources;
    std::vector<foundation::der::Certificate> pool = info.certificates;
    for (const auto& der : info.crls) AddCrl(sources, der);
    for (const auto& der : info.ocsp_responses) AddOcsp(sources, der);
    {
        std::vector<std::vector<std::byte>> dss_crls, dss_ocsps, dss_certs;
        CollectDssInternal(dss_crls, dss_ocsps, dss_certs);
        for (const auto& der : dss_crls) AddCrl(sources, der);
        for (const auto& der : dss_ocsps) AddOcsp(sources, der);
        for (const auto& der : dss_certs) {
            try {
                pool.push_back(foundation::der::ParseCertificate(der));
            } catch (const std::exception&) {
            }
        }
    }
    for (const auto& path : options.Crls())
        for (const auto& der : LoadDerBlocks(path, "CRL")) AddCrl(sources, der);
    for (const auto& path : options.OcspResponses())
        for (const auto& der : LoadDerBlocks(path, "OCSP response")) AddOcsp(sources, der);

    const std::string time = info.signing_time.empty() ? NowUtc14() : info.signing_time;
    const auto chain = foundation::pkcs7::VerifyChain(*signer, pool, trusted, time);
    if (!chain.valid) {
        result.Status(ValidationStatus::Invalid);
        result.Message(chain.error);
        return false;
    }
    std::string path;
    for (const auto& cn : chain.path) path += (path.empty() ? "" : " -> ") + cn;

    // Revocation of every certificate below the trust anchor.
    using Method = Aspose::Pdf::Security::ValidationMethod;
    const bool use_ocsp = options.Method() != Method::Crl;
    const bool use_crl = options.Method() != Method::Ocsp;
    std::string checked, missing;
    for (std::size_t i = 0; i + 1 < chain.certs.size(); ++i) {
        const auto& cert = chain.certs[i];
        const auto r = foundation::revocation::Check(cert, chain.certs[i + 1], sources, time, use_ocsp,
                                                     use_crl, pool);
        if (r.status == foundation::revocation::Status::Revoked) {
            result.Status(ValidationStatus::Invalid);
            result.Message("certificate \"" + cert.subject_cn + "\" was revoked on " + ShowDate(r.date) + " (" +
                           r.source + ")");
            return false;
        }
        if (r.status == foundation::revocation::Status::Good)
            checked += (checked.empty() ? "" : ", ") + cert.subject_cn + " good (" + r.source + ")";
        else
            missing += (missing.empty() ? "\"" : ", \"") + cert.subject_cn + "\"";
    }
    if (options.Mode() == ValidationMode::Strict && !missing.empty()) {
        result.Status(ValidationStatus::Undefined);
        result.Message("certificate chain " + path + " is valid; no revocation information for " + missing);
        return false;
    }
    result.Status(ValidationStatus::Valid);
    std::string message = "certificate chain " + path;
    if (!checked.empty()) message += "; revocation: " + checked;
    if (!checked.empty() && !missing.empty()) message += "; not checked: " + missing;
    result.Message(message);
    return true;
}

void Document::CollectDssInternal(std::vector<std::vector<std::byte>>& crls,
                                  std::vector<std::vector<std::byte>>& ocsps,
                                  std::vector<std::vector<std::byte>>& certs) const {
    // /DSS << /CRLs [streams] /OCSPs [streams] /Certs [streams] >> in the
    // catalog (ISO 32000-2 §12.8.4.3).
    const auto base_span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(base_span);
        dump = foundation::objects::Parse(base_span);
    } catch (const std::exception&) {
        return;
    }
    auto resolve = [&](const foundation::objects::Value* v) -> const foundation::objects::Value* {
        if (v == nullptr) return nullptr;
        if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v)) {
            const auto* obj = FindObject(dump, r->id);
            return obj ? &obj->value : nullptr;
        }
        return v;
    };
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* cat = catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v) : nullptr;
    const auto* dss_v = cat ? resolve(DictGet(*cat, "DSS")) : nullptr;
    const auto* dss = dss_v ? std::get_if<foundation::objects::Dict>(&dss_v->v) : nullptr;
    if (dss == nullptr) return;
    auto each = [&](const char* key, auto&& fn) {
        const auto* arr_v = resolve(DictGet(*dss, key));
        const auto* arr = arr_v ? std::get_if<foundation::objects::Array>(&arr_v->v) : nullptr;
        if (arr == nullptr) return;
        for (const auto& item : arr->items) {
            const auto* sv = resolve(&item);
            if (const auto* st = sv ? std::get_if<foundation::objects::Stream>(&sv->v) : nullptr) {
                auto der = DecodeStreamBody(*st);
                if (!der.empty()) fn(std::move(der));
            }
        }
    };
    each("CRLs", [&](std::vector<std::byte> der) { crls.push_back(std::move(der)); });
    each("OCSPs", [&](std::vector<std::byte> der) { ocsps.push_back(std::move(der)); });
    each("Certs", [&](std::vector<std::byte> der) { certs.push_back(std::move(der)); });
}

void Document::RemoveSignatureInternal(const std::string& field_name,
                                       bool keep_field) {
    namespace fo = foundation::objects;
    using foundation::pdf_writer_incremental::DirtyObject;
    auto base_span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(base_span);
    const auto dump = fo::Parse(base_span);
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* catalog_dict =
        catalog ? std::get_if<fo::Dict>(&catalog->value.v) : nullptr;
    if (catalog_dict == nullptr) return;
    std::uint32_t acroform_id = 0;
    const auto* acro =
        ResolveAcroForm(dump, DictGet(*catalog_dict, "AcroForm"), acroform_id);
    if (acro == nullptr) return;
    const auto* fv = DictGet(*acro, "Fields");
    const auto* fields = fv ? std::get_if<fo::Array>(&fv->v) : nullptr;
    if (fields == nullptr) return;

    std::vector<DirtyObject> dirty;
    std::set<std::uint32_t> removed_values, removed_widgets;
    fo::Array kept;
    for (const auto& item : fields->items) {
        const auto* ref = std::get_if<fo::Ref>(&item.v);
        const auto* fobj = ref ? FindObject(dump, ref->id) : nullptr;
        const auto* fdict = fobj ? std::get_if<fo::Dict>(&fobj->value.v) : nullptr;
        const fo::Ref* vref = nullptr;
        if (fdict != nullptr) {
            const auto* ft = DictGet(*fdict, "FT");
            const auto* ft_name = ft ? std::get_if<std::string>(&ft->v) : nullptr;
            const auto* vv = DictGet(*fdict, "V");
            if (ft_name != nullptr && *ft_name == "Sig" && vv != nullptr &&
                (field_name.empty() ||
                 DecodePdfStr(DictGet(*fdict, "T")) == field_name))
                vref = std::get_if<fo::Ref>(&vv->v);
        }
        if (vref == nullptr) {
            kept.items.push_back(item);
            continue;
        }
        removed_values.insert(vref->id);
        if (keep_field) {
            kept.items.push_back(item);
            fo::Dict f = *fdict;
            SigErase(f, "V");
            dirty.push_back(DirtyObject{ref->id, fobj->generation, fo::Value(std::move(f))});
        } else {
            const auto* kv = DictGet(*fdict, "Kids");
            const auto* kids = kv ? std::get_if<fo::Array>(&kv->v) : nullptr;
            if (kids != nullptr && !kids->items.empty()) {
                for (const auto& k : kids->items)
                    if (const auto* kr = std::get_if<fo::Ref>(&k.v))
                        removed_widgets.insert(kr->id);
            } else {
                removed_widgets.insert(ref->id);
            }
        }
    }
    if (removed_values.empty()) return;

    // Drop the removed widgets from the pages' /Annots.
    if (!removed_widgets.empty() && tree_) {
        for (const auto& leaf : tree_->leaves) {
            const auto* pobj = FindObject(dump, leaf.id);
            const auto* pdict = pobj ? std::get_if<fo::Dict>(&pobj->value.v) : nullptr;
            if (pdict == nullptr) continue;
            const fo::Array annots = PageAnnotsArray(*pdict, dump);
            fo::Array left;
            for (const auto& a : annots.items) {
                const auto* ar = std::get_if<fo::Ref>(&a.v);
                if (ar != nullptr && removed_widgets.count(ar->id)) continue;
                left.items.push_back(a);
            }
            if (left.items.size() == annots.items.size()) continue;
            fo::Dict page = *pdict;
            SigSet(page, "Annots", fo::Value(std::move(left)));
            dirty.push_back(DirtyObject{leaf.id, pobj->generation, fo::Value(std::move(page))});
        }
    }

    fo::Dict cat = *catalog_dict;
    bool cat_changed = false;
    if (const auto* perms = SigResolveDict(dump, DictGet(cat, "Perms"))) {
        const auto* dm = DictGet(*perms, "DocMDP");
        const auto* dr = dm ? std::get_if<fo::Ref>(&dm->v) : nullptr;
        if (dr != nullptr && removed_values.count(dr->id)) {
            fo::Dict p = *perms;
            SigErase(p, "DocMDP");
            SigErase(cat, "Perms");
            if (!p.entries.empty()) SigSet(cat, "Perms", fo::Value(std::move(p)));
            cat_changed = true;
        }
    }
    if (!keep_field) {
        fo::Dict new_acro = *acro;
        SigSet(new_acro, "Fields", fo::Value(std::move(kept)));
        if (acroform_id != 0) {
            const auto* ao = FindObject(dump, acroform_id);
            dirty.push_back(DirtyObject{acroform_id, ao ? ao->generation : std::uint16_t{0},
                                        fo::Value(std::move(new_acro))});
        } else {
            SigSet(cat, "AcroForm", fo::Value(std::move(new_acro)));
            cat_changed = true;
        }
    }
    if (cat_changed)
        dirty.push_back(DirtyObject{catalog->id, catalog->generation, fo::Value(std::move(cat))});

    auto out = foundation::pdf_writer_incremental::AppendIncremental(
        base_span, std::span<const DirtyObject>(dirty.data(), dirty.size()));
    bytes_ = std::move(out);
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
}

Document::CatalogSignatureState
Document::ReadCatalogSignatureStateInternal() const {
    CatalogSignatureState st;
    try {
        auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
        const auto trailer_bundle = foundation::trailer::Parse(span);
        const auto dump = foundation::objects::Parse(span);
        const auto* catalog = FindObject(dump, trailer_bundle.root_id);
        const auto* cat =
            catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                    : nullptr;
        if (cat == nullptr) return st;
        st.dss = DictGet(*cat, "DSS") != nullptr;
        if (const auto* perms = SigResolveDict(dump, DictGet(*cat, "Perms"))) {
            st.usage_rights =
                DictGet(*perms, "UR3") != nullptr || DictGet(*perms, "UR") != nullptr;
            if (const auto* sig = SigResolveDict(dump, DictGet(*perms, "DocMDP")))
                st.docmdp_permissions = SigDocMdp(dump, *sig);
        }
    } catch (const std::exception&) {
    }
    return st;
}

bool Document::CatalogHasEntryInternal(const std::string& key) const noexcept {
    try {
        auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
        const auto trailer_bundle = foundation::trailer::Parse(span);
        const auto dump = foundation::objects::Parse(span);
        const auto* catalog = FindObject(dump, trailer_bundle.root_id);
        const auto* cat =
            catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v)
                    : nullptr;
        return cat != nullptr && DictGet(*cat, key) != nullptr;
    } catch (...) {
        return false;
    }
}

namespace {

namespace vp {  // Aspose ViewerPreference flags
constexpr int PageLayoutSinglePage = 1, PageLayoutOneColumn = 2,
              PageLayoutTwoColumnLeft = 4, PageLayoutTwoColumnRight = 8,
              PageModeUseNone = 16, PageModeUseOutlines = 32, PageModeUseThumbs = 64,
              PageModeFullScreen = 128, HideToolbar = 256, HideMenubar = 512,
              HideWindowUI = 1024, FitWindow = 2048, CenterWindow = 4096,
              NonFullScreenPageModeUseNone = 8192, NonFullScreenPageModeUseOutlines = 16384,
              NonFullScreenPageModeUseThumbs = 32768, DirectionL2R = 65536,
              DirectionR2L = 131072, DisplayDocTitle = 262144,
              NonFullScreenPageModeUseOC = 524288, PageModeUseOC = 1048576,
              PageModeUseAttachment = 2097152, Simplex = 4194304,
              DuplexFlipShortEdge = 8388608, DuplexFlipLongEdge = 16777216,
              PrintScalingAppDefault = 1 << 25, PrintScalingNone = 1 << 26,
              PickTrayByPDFSize = 1 << 27;
}  // namespace vp

std::string CatName(const foundation::objects::Dict& d, const char* key) {
    const auto* v = DictGet(d, key);
    const auto* n = v ? std::get_if<std::string>(&v->v) : nullptr;
    return n ? *n : std::string();
}

bool CatBool(const foundation::objects::Dict& d, const char* key) {
    const auto* v = DictGet(d, key);
    const auto* b = v ? std::get_if<bool>(&v->v) : nullptr;
    return b != nullptr && *b;
}

// The catalog's /ViewerPreferences as an inline dict (resolved, or empty).
foundation::objects::Dict CatViewerPrefs(const foundation::objects::Dump& dump,
                                         const foundation::objects::Dict& cat) {
    const auto* d = SigResolveDict(dump, DictGet(cat, "ViewerPreferences"));
    return d ? *d : foundation::objects::Dict{};
}

// Apply one staged edit to a catalog copy (indirect /ViewerPreferences and
// /AA are inlined).
void ApplyCatalogOp(foundation::objects::Dict& cat, const foundation::objects::Dump& dump,
                    const Document::CatalogOp& op) {
    namespace fo = foundation::objects;
    using K = Document::CatalogOp::Kind;
    auto js_action = [](const std::string& code) {
        fo::Dict a;
        a.entries.emplace_back("S", SigNameVal("JavaScript"));
        a.entries.emplace_back("JS", SigLiteralVal(code));
        return fo::Value(std::move(a));
    };
    if (op.kind == K::RemoveOpenAction) {
        SigErase(cat, "OpenAction");
        return;
    }
    if (op.kind == K::JavaScriptAction) {
        if (op.trigger == "DO") {
            SigSet(cat, "OpenAction", js_action(op.javascript));
        } else {
            const auto* old = SigResolveDict(dump, DictGet(cat, "AA"));
            fo::Dict aa = old ? *old : fo::Dict{};
            SigSet(aa, op.trigger.c_str(), js_action(op.javascript));
            SigSet(cat, "AA", fo::Value(std::move(aa)));
        }
        return;
    }
    fo::Dict prefs = CatViewerPrefs(dump, cat);
    bool prefs_changed = false;
    auto pref_name = [&](const char* key, const char* value) {
        SigSet(prefs, key, SigNameVal(value));
        prefs_changed = true;
    };
    auto pref_true = [&](const char* key) {
        SigSet(prefs, key, fo::Value(true));
        prefs_changed = true;
    };
    const int f = op.flag;
    if (f & vp::PageLayoutSinglePage) SigSet(cat, "PageLayout", SigNameVal("SinglePage"));
    if (f & vp::PageLayoutOneColumn) SigSet(cat, "PageLayout", SigNameVal("OneColumn"));
    if (f & vp::PageLayoutTwoColumnLeft) SigSet(cat, "PageLayout", SigNameVal("TwoColumnLeft"));
    if (f & vp::PageLayoutTwoColumnRight) SigSet(cat, "PageLayout", SigNameVal("TwoColumnRight"));
    if (f & vp::PageModeUseNone) SigSet(cat, "PageMode", SigNameVal("UseNone"));
    if (f & vp::PageModeUseOutlines) SigSet(cat, "PageMode", SigNameVal("UseOutlines"));
    if (f & vp::PageModeUseThumbs) SigSet(cat, "PageMode", SigNameVal("UseThumbs"));
    if (f & vp::PageModeFullScreen) SigSet(cat, "PageMode", SigNameVal("FullScreen"));
    if (f & vp::PageModeUseOC) SigSet(cat, "PageMode", SigNameVal("UseOC"));
    if (f & vp::PageModeUseAttachment) SigSet(cat, "PageMode", SigNameVal("UseAttachments"));
    if (f & vp::HideToolbar) pref_true("HideToolbar");
    if (f & vp::HideMenubar) pref_true("HideMenubar");
    if (f & vp::HideWindowUI) pref_true("HideWindowUI");
    if (f & vp::FitWindow) pref_true("FitWindow");
    if (f & vp::CenterWindow) pref_true("CenterWindow");
    if (f & vp::DisplayDocTitle) pref_true("DisplayDocTitle");
    if (f & vp::NonFullScreenPageModeUseNone) pref_name("NonFullScreenPageMode", "UseNone");
    if (f & vp::NonFullScreenPageModeUseOutlines) pref_name("NonFullScreenPageMode", "UseOutlines");
    if (f & vp::NonFullScreenPageModeUseThumbs) pref_name("NonFullScreenPageMode", "UseThumbs");
    if (f & vp::NonFullScreenPageModeUseOC) {
        SigSet(cat, "PageMode", SigNameVal("FullScreen"));
        pref_name("NonFullScreenPageMode", "UseOC");
    }
    if (f & vp::DirectionL2R) pref_name("Direction", "L2R");
    if (f & vp::DirectionR2L) pref_name("Direction", "R2L");
    if (f & vp::Simplex) pref_name("Duplex", "Simplex");
    if (f & vp::DuplexFlipShortEdge) pref_name("Duplex", "DuplexFlipShortEdge");
    if (f & vp::DuplexFlipLongEdge) pref_name("Duplex", "DuplexFlipLongEdge");
    if (f & vp::PrintScalingAppDefault) pref_name("PrintScaling", "AppDefault");
    if (f & vp::PrintScalingNone) pref_name("PrintScaling", "None");
    if (f & vp::PickTrayByPDFSize) pref_true("PickTrayByPDFSize");
    if (prefs_changed) SigSet(cat, "ViewerPreferences", fo::Value(std::move(prefs)));
}

int ViewerFlagsOf(const foundation::objects::Dump& dump, const foundation::objects::Dict& cat) {
    int f = 0;
    const std::string layout = CatName(cat, "PageLayout");
    if (layout == "SinglePage") f |= vp::PageLayoutSinglePage;
    else if (layout == "OneColumn") f |= vp::PageLayoutOneColumn;
    else if (layout == "TwoColumnLeft") f |= vp::PageLayoutTwoColumnLeft;
    else if (layout == "TwoColumnRight") f |= vp::PageLayoutTwoColumnRight;
    const std::string mode = CatName(cat, "PageMode");
    if (mode == "UseNone") f |= vp::PageModeUseNone;
    else if (mode == "UseOutlines") f |= vp::PageModeUseOutlines;
    else if (mode == "UseThumbs") f |= vp::PageModeUseThumbs;
    else if (mode == "FullScreen") f |= vp::PageModeFullScreen;
    else if (mode == "UseOC") f |= vp::PageModeUseOC;
    else if (mode == "UseAttachments") f |= vp::PageModeUseAttachment;
    const auto prefs = CatViewerPrefs(dump, cat);
    if (CatBool(prefs, "HideToolbar")) f |= vp::HideToolbar;
    if (CatBool(prefs, "HideMenubar")) f |= vp::HideMenubar;
    if (CatBool(prefs, "HideWindowUI")) f |= vp::HideWindowUI;
    if (CatBool(prefs, "FitWindow")) f |= vp::FitWindow;
    if (CatBool(prefs, "CenterWindow")) f |= vp::CenterWindow;
    if (CatBool(prefs, "DisplayDocTitle")) f |= vp::DisplayDocTitle;
    if (CatBool(prefs, "PickTrayByPDFSize")) f |= vp::PickTrayByPDFSize;
    const std::string nfs = CatName(prefs, "NonFullScreenPageMode");
    if (nfs == "UseNone") f |= vp::NonFullScreenPageModeUseNone;
    else if (nfs == "UseOutlines") f |= vp::NonFullScreenPageModeUseOutlines;
    else if (nfs == "UseThumbs") f |= vp::NonFullScreenPageModeUseThumbs;
    else if (nfs == "UseOC") f |= vp::NonFullScreenPageModeUseOC;
    const std::string dir = CatName(prefs, "Direction");
    if (dir == "L2R") f |= vp::DirectionL2R;
    else if (dir == "R2L") f |= vp::DirectionR2L;
    const std::string duplex = CatName(prefs, "Duplex");
    if (duplex == "Simplex") f |= vp::Simplex;
    else if (duplex == "DuplexFlipShortEdge") f |= vp::DuplexFlipShortEdge;
    else if (duplex == "DuplexFlipLongEdge") f |= vp::DuplexFlipLongEdge;
    const std::string scaling = CatName(prefs, "PrintScaling");
    if (scaling == "AppDefault") f |= vp::PrintScalingAppDefault;
    else if (scaling == "None") f |= vp::PrintScalingNone;
    return f;
}

// ---- stamp blocks (see ApplyTextStamps) --------------------------------------

struct StampBlock {
    std::size_t begin = 0, end = 0;     // [begin, end) in the stream text
    std::size_t body_begin = 0;         // after the header line
    std::size_t body_end = 0;           // where "Q EMC\n" starts
    int id = 0;
    double x = 0, y = 0, dx = 0, dy = 0;
    bool hidden = false;
};

double PropNum(const std::string& props, const std::string& key) {
    const auto p = props.find("/" + key + " ");
    if (p == std::string::npos) return 0.0;
    try {
        return std::stod(props.substr(p + key.size() + 2));
    } catch (...) {
        return 0.0;
    }
}

std::vector<StampBlock> FindStampBlocks(const std::string& text) {
    static const std::string kOpen = "/AspStamp <<";
    static const std::string kClose = "Q EMC\n";
    std::vector<StampBlock> out;
    std::size_t pos = 0;
    while ((pos = text.find(kOpen, pos)) != std::string::npos) {
        const auto props_end = text.find(">> BDC", pos);
        const auto line_end = props_end == std::string::npos ? std::string::npos
                                                             : text.find('\n', props_end);
        const auto close = line_end == std::string::npos ? std::string::npos
                                                         : text.find(kClose, line_end);
        if (close == std::string::npos) break;
        StampBlock b;
        b.begin = pos;
        b.body_begin = line_end + 1;
        b.body_end = close;
        b.end = close + kClose.size();
        const std::string props = text.substr(pos + kOpen.size(), props_end - pos - kOpen.size());
        b.id = static_cast<int>(PropNum(props, "StampId"));
        b.x = PropNum(props, "X");
        b.y = PropNum(props, "Y");
        b.dx = PropNum(props, "Dx");
        b.dy = PropNum(props, "Dy");
        b.hidden = props.find("/Hidden true") != std::string::npos;
        out.push_back(b);
        pos = b.end;
    }
    return out;
}

std::string StampHeader(const StampBlock& b) {
    return "/AspStamp <</StampId " + std::to_string(b.id) + " /X " + FmtNum(b.x) +
           " /Y " + FmtNum(b.y) + " /Dx " + FmtNum(b.dx) + " /Dy " + FmtNum(b.dy) +
           " /Hidden " + (b.hidden ? "true" : "false") + ">> BDC q 1 0 0 1 " +
           FmtNum(b.dx) + " " + FmtNum(b.dy) + " cm" + (b.hidden ? " 0 0 0 0 re W n" : "") +
           "\n";
}

}  // namespace

std::vector<Document::OutlineNode> Document::OutlineTreeInternal() {
    std::vector<OutlineNode> out;
    if (outlines_collection_) {
        for (int i = 1; i <= outlines_collection_->Count(); ++i)
            out.push_back(OutlineNodeFromItem((*outlines_collection_)[i]));
    } else if (outlines_dirty_) {
        out = staged_outlines_;
    } else {
        OutlineCollection loaded;
        LoadOutlines(loaded);
        for (int i = 1; i <= loaded.Count(); ++i)
            out.push_back(OutlineNodeFromItem(loaded[i]));
    }
    return out;
}

void Document::AppendOutlinesInternal(std::vector<OutlineNode> nodes) {
    auto all = OutlineTreeInternal();
    for (auto& n : nodes) all.push_back(std::move(n));
    SetStagedOutlines(std::move(all));
}

int Document::ImportAnnotationObjectsInternal(
        const foundation::objects::Dump& src,
        const std::vector<std::pair<int, std::uint32_t>>& annots,
        const std::map<std::uint32_t, int>& src_pages) {
    namespace fo = foundation::objects;
    if (!tree_ || annots.empty()) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(span);
    const fo::Dump dump = fo::Parse(span);
    std::uint32_t next = trailer_bundle.size;
    for (const auto& o : dump.objects) next = std::max(next, o.id + 1);

    auto structural = [&](std::uint32_t id) {
        const auto* o = FindObject(src, id);
        const auto* d = o ? std::get_if<fo::Dict>(&o->value.v) : nullptr;
        if (d == nullptr) return false;
        const auto* t = DictGet(*d, "Type");
        const auto* n = t ? std::get_if<std::string>(&t->v) : nullptr;
        return n != nullptr && (*n == "Page" || *n == "Pages" || *n == "Catalog" || *n == "FDF");
    };

    // The reachable graph, stopping at pages and the page tree.
    std::vector<std::uint32_t> order;
    std::set<std::uint32_t> seen;
    auto add = [&](std::uint32_t id) {
        if (FindObject(src, id) != nullptr && seen.insert(id).second) order.push_back(id);
    };
    std::set<std::uint32_t> annot_ids;
    for (const auto& [page, id] : annots) {
        if (page < 1 || static_cast<std::size_t>(page) > tree_->leaves.size()) continue;
        annot_ids.insert(id);
        add(id);
    }
    for (std::size_t i = 0; i < order.size(); ++i) {
        const auto* o = FindObject(src, order[i]);
        std::vector<std::uint32_t> refs;
        if (const auto* d = std::get_if<fo::Dict>(&o->value.v)) {
            for (const auto& kv : d->entries)
                if (kv.first != "P") CollectRefs(kv.second, refs);
        } else {
            CollectRefs(o->value, refs);
        }
        for (std::uint32_t r : refs)
            if (!src_pages.count(r) && !structural(r)) add(r);
    }
    if (order.empty()) return 0;

    std::map<std::uint32_t, std::uint32_t> remap;
    for (std::uint32_t id : order) remap[id] = next++;
    auto page_ref = [&](int page) {
        return fo::Ref{tree_->leaves[static_cast<std::size_t>(page - 1)].id, 0};
    };
    std::function<fo::Value(const fo::Value&)> map_value = [&](const fo::Value& in) -> fo::Value {
        if (const auto* r = std::get_if<fo::Ref>(&in.v)) {
            if (auto it = remap.find(r->id); it != remap.end()) return fo::Value(fo::Ref{it->second, 0});
            if (auto it = src_pages.find(r->id); it != src_pages.end() && it->second >= 1 &&
                static_cast<std::size_t>(it->second) <= tree_->leaves.size())
                return fo::Value(page_ref(it->second));
            return fo::Value();  // null
        }
        if (const auto* a = std::get_if<fo::Array>(&in.v)) {
            fo::Array out;
            for (const auto& it : a->items) out.items.push_back(map_value(it));
            return fo::Value(std::move(out));
        }
        if (const auto* d = std::get_if<fo::Dict>(&in.v)) {
            fo::Dict out;
            for (const auto& kv : d->entries) out.entries.emplace_back(kv.first, map_value(kv.second));
            return fo::Value(std::move(out));
        }
        if (const auto* s = std::get_if<fo::Stream>(&in.v)) {
            fo::Stream out;
            for (const auto& kv : s->header.entries)
                out.header.entries.emplace_back(kv.first, map_value(kv.second));
            out.body = s->body;
            return fo::Value(std::move(out));
        }
        return in;
    };

    std::map<std::uint32_t, int> target_page_of;
    for (const auto& [page, id] : annots)
        if (annot_ids.count(id) && !target_page_of.count(id)) target_page_of[id] = page;

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    for (std::uint32_t id : order) {
        fo::Value v = map_value(FindObject(src, id)->value);
        if (auto it = target_page_of.find(id); it != target_page_of.end())
            if (auto* d = std::get_if<fo::Dict>(&v.v)) {
                EraseDictKey(*d, "Page");  // FDF
                SetDictKey(*d, "P", fo::Value(page_ref(it->second)));
            }
        dirty.push_back(foundation::pdf_writer_incremental::DirtyObject{remap[id], 0, std::move(v)});
    }

    // Append to each target page's /Annots, in the given order.
    std::map<int, std::vector<std::uint32_t>> per_page;
    std::set<std::uint32_t> placed;
    for (const auto& [page, id] : annots)
        if (annot_ids.count(id) && placed.insert(id).second) per_page[page].push_back(remap[id]);
    for (const auto& [page, ids] : per_page) {
        const auto& leaf = tree_->leaves[static_cast<std::size_t>(page - 1)];
        const auto* po = FindObject(dump, leaf.id);
        const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
        if (pd == nullptr) continue;
        fo::Array arr = PageAnnotsArray(*pd, dump);
        for (std::uint32_t nid : ids) arr.items.push_back(fo::Value(fo::Ref{nid, 0}));
        fo::Dict updated = *pd;
        SetDictKey(updated, "Annots", fo::Value(std::move(arr)));
        dirty.push_back(foundation::pdf_writer_incremental::DirtyObject{
            leaf.id, po->generation, fo::Value(std::move(updated))});
    }
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                  dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    return static_cast<int>(placed.size());
}

std::vector<std::byte> Document::AppendIndependentFieldsUpdate(
        const std::vector<std::byte>& working) const {
    namespace fo = foundation::objects;
    if (!form_ || form_->independent_pages_.empty() || !tree_) return working;
    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer tr;
    fo::Dump dump;
    try {
        tr = foundation::trailer::Parse(span);
        dump = fo::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    std::uint32_t next = tr.size;
    for (const auto& o : dump.objects) next = std::max(next, o.id + 1);
    auto dict_of = [&](std::uint32_t id) -> const fo::Dict* {
        const auto* o = FindObject(dump, id);
        return o ? std::get_if<fo::Dict>(&o->value.v) : nullptr;
    };
    auto ref_of = [](const fo::Value* v) -> std::uint32_t {
        const auto* r = v ? std::get_if<fo::Ref>(&v->v) : nullptr;
        return r ? r->id : 0;
    };
    auto kids_of = [&](const fo::Dict& d) {
        std::vector<std::uint32_t> out;
        if (const auto* kv = DictGet(d, "Kids"))
            if (const auto* ka = std::get_if<fo::Array>(&kv->v))
                for (const auto& k : ka->items)
                    if (const auto* r = std::get_if<fo::Ref>(&k.v)) out.push_back(r->id);
        return out;
    };
    std::map<std::uint32_t, fo::Dict> changed;  // id -> new dict
    auto current = [&](std::uint32_t id) -> fo::Dict {
        if (auto it = changed.find(id); it != changed.end()) return it->second;
        const auto* d = dict_of(id);
        return d ? *d : fo::Dict{};
    };
    std::vector<std::uint32_t> new_top_fields;
    std::vector<std::pair<std::uint32_t, fo::Dict>> created;
    std::set<std::uint32_t> done;

    for (int page : form_->independent_pages_) {
        if (page < 1 || static_cast<std::size_t>(page) > tree_->leaves.size()) continue;
        const auto* pd = dict_of(tree_->leaves[static_cast<std::size_t>(page - 1)].id);
        if (pd == nullptr) continue;
        std::set<std::uint32_t> on_page;
        for (const auto& a : PageAnnotsArray(*pd, dump).items)
            if (const auto* r = std::get_if<fo::Ref>(&a.v)) on_page.insert(r->id);
        for (std::uint32_t wid : on_page) {
            const auto* wd = dict_of(wid);
            if (wd == nullptr || DictGet(*wd, "Popup") != nullptr || DictGet(*wd, "P") == nullptr)
                continue;
            const std::uint32_t parent = ref_of(DictGet(*wd, "Parent"));
            if (parent == 0 || on_page.count(parent) || done.count(parent)) continue;
            fo::Dict field = current(parent);
            const auto kids = kids_of(field);
            if (kids.size() <= 1) continue;
            // Group (non-terminal) fields and radio groups stay as they are.
            bool group = false;
            for (std::uint32_t k : kids)
                if (const auto* kd = dict_of(k); kd && DictGet(*kd, "T") != nullptr) group = true;
            const auto* ffv = DictGet(field, "Ff");
            const auto* ff = ffv ? std::get_if<std::int64_t>(&ffv->v) : nullptr;
            if (group || (ff != nullptr && (*ff & (1LL << 15)))) continue;
            done.insert(parent);
            std::vector<std::uint32_t> keep, moved;
            for (std::uint32_t k : kids) (on_page.count(k) ? moved : keep).push_back(k);
            if (keep.empty()) { keep.push_back(moved.back()); moved.pop_back(); }
            if (moved.empty()) continue;
            fo::Array keep_arr;
            for (std::uint32_t k : keep) keep_arr.items.push_back(fo::Value(fo::Ref{k, 0}));
            SetDictKey(field, "Kids", fo::Value(std::move(keep_arr)));
            changed[parent] = field;
            const std::string name = ReadStrOrName(DictGet(field, "T"));
            const std::uint32_t grand = ref_of(DictGet(field, "Parent"));
            for (std::size_t i = 0; i < moved.size(); ++i) {
                fo::Dict copy = field;
                fo::Array one;
                one.items.push_back(fo::Value(fo::Ref{moved[i], 0}));
                SetDictKey(copy, "Kids", fo::Value(std::move(one)));
                if (!name.empty()) {
                    fo::String t;
                    t.bytes = EncodePdfString(name + std::to_string(i));
                    t.kind = fo::StringKind::Literal;
                    SetDictKey(copy, "T", fo::Value(std::move(t)));
                }
                const std::uint32_t nid = next++;
                created.emplace_back(nid, std::move(copy));
                fo::Dict kid = current(moved[i]);
                SetDictKey(kid, "Parent", fo::Value(fo::Ref{nid, 0}));
                changed[moved[i]] = kid;
                if (grand != 0) {
                    fo::Dict g = current(grand);
                    fo::Array gk;
                    if (const auto* gv = DictGet(g, "Kids"))
                        if (const auto* ga = std::get_if<fo::Array>(&gv->v)) gk = *ga;
                    gk.items.push_back(fo::Value(fo::Ref{nid, 0}));
                    SetDictKey(g, "Kids", fo::Value(std::move(gk)));
                    changed[grand] = g;
                } else {
                    new_top_fields.push_back(nid);
                }
            }
        }
    }
    if (changed.empty()) return working;

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    for (auto& [id, d] : changed) {
        const auto* o = FindObject(dump, id);
        dirty.push_back({id, o ? o->generation : std::uint16_t{0}, fo::Value(std::move(d))});
    }
    for (auto& [id, d] : created) dirty.push_back({id, 0, fo::Value(std::move(d))});
    if (!new_top_fields.empty()) {
        const auto* catalog = FindObject(dump, tr.root_id);
        const auto* cat = catalog ? std::get_if<fo::Dict>(&catalog->value.v) : nullptr;
        std::uint32_t acro_id = 0;
        const auto* acro = cat ? ResolveAcroForm(dump, DictGet(*cat, "AcroForm"), acro_id) : nullptr;
        if (acro != nullptr) {
            fo::Dict a = *acro;
            fo::Array fields;
            if (const auto* fv = DictGet(a, "Fields"))
                if (const auto* fa2 = std::get_if<fo::Array>(&fv->v)) fields = *fa2;
            for (std::uint32_t id : new_top_fields) fields.items.push_back(fo::Value(fo::Ref{id, 0}));
            SetDictKey(a, "Fields", fo::Value(std::move(fields)));
            if (acro_id != 0) {
                const auto* ao = FindObject(dump, acro_id);
                dirty.push_back({acro_id, ao ? ao->generation : std::uint16_t{0}, fo::Value(std::move(a))});
            } else {
                fo::Dict c = *cat;
                SetDictKey(c, "AcroForm", fo::Value(std::move(a)));
                dirty.push_back({catalog->id, catalog->generation, fo::Value(std::move(c))});
            }
        }
    }
    return foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                  dirty.data(), dirty.size()));
}

void Document::AddAttachmentInternal(const std::string& path,
                                     const std::string& description) {
    std::ifstream in(path, std::ios::binary);
    if (!in)
        throw std::runtime_error("Aspose::Pdf::Document: cannot read attachment " + path);
    std::vector<char> raw((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    FileSpecification fs(std::filesystem::path(path).filename().string(), description);
    fs.content_.resize(raw.size());
    for (std::size_t i = 0; i < raw.size(); ++i) fs.content_[i] = static_cast<std::byte>(raw[i]);
    EmbeddedFiles().Add(std::move(fs));
}

void Document::StageCatalogOpInternal(CatalogOp op) {
    catalog_ops_.push_back(std::move(op));
}

int Document::ViewerPreferenceInternal() const {
    try {
        auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
        const auto trailer_bundle = foundation::trailer::Parse(span);
        const auto dump = foundation::objects::Parse(span);
        const auto* catalog = FindObject(dump, trailer_bundle.root_id);
        const auto* cat_in =
            catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v) : nullptr;
        foundation::objects::Dict cat = cat_in ? *cat_in : foundation::objects::Dict{};
        for (const auto& op : catalog_ops_) ApplyCatalogOp(cat, dump, op);
        return ViewerFlagsOf(dump, cat);
    } catch (const std::exception&) {
        return 0;
    }
}

std::vector<std::byte> Document::AppendCatalogOpsUpdate(
        const std::vector<std::byte>& working) const {
    if (catalog_ops_.empty()) return working;
    auto span = std::span<const std::byte>(working.data(), working.size());
    foundation::trailer::Trailer trailer_bundle;
    foundation::objects::Dump dump;
    try {
        trailer_bundle = foundation::trailer::Parse(span);
        dump = foundation::objects::Parse(span);
    } catch (const std::exception&) {
        return working;
    }
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* cat_in =
        catalog ? std::get_if<foundation::objects::Dict>(&catalog->value.v) : nullptr;
    if (cat_in == nullptr) return working;
    foundation::objects::Dict cat = *cat_in;
    for (const auto& op : catalog_ops_) ApplyCatalogOp(cat, dump, op);
    foundation::pdf_writer_incremental::DirtyObject d{catalog->id, catalog->generation,
                                                      foundation::objects::Value(std::move(cat))};
    return foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(&d, 1));
}

int Document::EditStampsInternal(int page, const std::vector<StampEdit>& edits) {
    namespace fo = foundation::objects;
    if (!tree_ || edits.empty()) return 0;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto dump = fo::Parse(span);

    std::vector<std::size_t> leaves;
    if (page > 0) {
        if (static_cast<std::size_t>(page) <= tree_->leaves.size())
            leaves.push_back(static_cast<std::size_t>(page - 1));
    } else {
        for (std::size_t i = 0; i < tree_->leaves.size(); ++i) leaves.push_back(i);
    }

    int matched = 0;
    std::vector<std::vector<std::byte>> bodies;
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::size_t total_streams = 0;
    for (std::size_t leaf : leaves) {
        const auto* page_obj = FindPageObj(dump, tree_->leaves[leaf].id);
        const auto* page_dict = page_obj ? std::get_if<fo::Dict>(&page_obj->value.v) : nullptr;
        if (page_dict == nullptr) continue;
        std::vector<std::uint32_t> ids;
        if (const auto* c = DictGet(*page_dict, "Contents")) {
            if (const auto* r = std::get_if<fo::Ref>(&c->v)) ids.push_back(r->id);
            else if (const auto* a = std::get_if<fo::Array>(&c->v))
                for (const auto& it : a->items)
                    if (const auto* rr = std::get_if<fo::Ref>(&it.v)) ids.push_back(rr->id);
        }
        total_streams += ids.size();
        int index = 0;  // 0-based stamp index across the page's streams
        for (std::uint32_t sid : ids) {
            const auto* obj = FindPageObj(dump, sid);
            const auto* stream = obj ? std::get_if<fo::Stream>(&obj->value.v) : nullptr;
            if (stream == nullptr) continue;
            std::vector<std::byte> decoded;
            try {
                decoded = StreamIsFlate(stream->header)
                              ? foundation::flate::Decode(stream->body)
                              : std::vector<std::byte>(stream->body.begin(), stream->body.end());
            } catch (const std::exception&) {
                continue;
            }
            std::string text(reinterpret_cast<const char*>(decoded.data()), decoded.size());
            auto blocks = FindStampBlocks(text);
            if (blocks.empty()) continue;
            std::string out;
            std::size_t cursor = 0;
            bool changed = false;
            for (auto& b : blocks) {
                bool remove = false;
                const StampBlock before = b;
                for (const auto& e : edits) {
                    const bool hit = e.by_id ? (e.key != 0 && b.id == e.key) : (index == e.key);
                    if (!hit) continue;
                    ++matched;
                    switch (e.kind) {
                        case StampEdit::Kind::Delete: remove = true; break;
                        case StampEdit::Kind::Hide: b.hidden = true; break;
                        case StampEdit::Kind::Show: b.hidden = false; break;
                        case StampEdit::Kind::Move:
                            b.dx = e.x - b.x;
                            b.dy = e.y - b.y;
                            break;
                    }
                }
                ++index;
                out += text.substr(cursor, b.begin - cursor);
                if (!remove) {
                    const bool same = b.hidden == before.hidden && b.dx == before.dx &&
                                      b.dy == before.dy;
                    out += same ? text.substr(b.begin, b.end - b.begin)
                                : StampHeader(b) +
                                      text.substr(b.body_begin, b.end - b.body_begin);
                    if (!same) changed = true;
                } else {
                    changed = true;
                }
                cursor = b.end;
            }
            out += text.substr(cursor);
            if (!changed) continue;
            fo::Dict header = stream->header;
            SigErase(header, "Filter");
            SigErase(header, "DecodeParms");
            SigErase(header, "Length");
            bodies.emplace_back(reinterpret_cast<const std::byte*>(out.data()),
                                reinterpret_cast<const std::byte*>(out.data()) + out.size());
            fo::Stream sv;
            sv.header = std::move(header);
            dirty.push_back(foundation::pdf_writer_incremental::DirtyObject{
                sid, obj->generation, fo::Value(std::move(sv))});
        }
    }
    if (dirty.empty()) return matched;
    // Bodies are stable now: point each stream at its buffer.
    for (std::size_t i = 0; i < dirty.size(); ++i)
        std::get<fo::Stream>(dirty[i].value.v).body =
            std::span<const std::byte>(bodies[i].data(), bodies[i].size());
    (void)total_streams;
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                  dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
    return matched;
}

void Document::RemoveUsageRightsInternal() {
    namespace fo = foundation::objects;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(span);
    const auto dump = fo::Parse(span);
    const auto* catalog = FindObject(dump, trailer_bundle.root_id);
    const auto* cat_in = catalog ? std::get_if<fo::Dict>(&catalog->value.v) : nullptr;
    if (cat_in == nullptr) return;
    const auto* perms = SigResolveDict(dump, DictGet(*cat_in, "Perms"));
    if (perms == nullptr) return;
    fo::Dict p = *perms;
    const bool had_ur3 = SigErase(p, "UR3");
    const bool had_ur = SigErase(p, "UR");
    if (!had_ur3 && !had_ur) return;
    fo::Dict cat = *cat_in;
    SigErase(cat, "Perms");
    if (!p.entries.empty()) SigSet(cat, "Perms", fo::Value(std::move(p)));
    foundation::pdf_writer_incremental::DirtyObject d{catalog->id, catalog->generation,
                                                      fo::Value(std::move(cat))};
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(&d, 1));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
    page_annotations_.clear();
}

}  // namespace Aspose::Pdf

namespace Aspose::Pdf {

int Document::FieldPageNumberInternal(const Forms::Field& field) const {
    if (!form_) return 0;
    if (auto it = form_->field_pages_.find(&field);
            it != form_->field_pages_.end())
        return it->second;
    auto wit = form_->loaded_widget_ids_.find(&field);
    if (wit == form_->loaded_widget_ids_.end() || wit->second.empty() || !tree_)
        return 0;
    foundation::objects::Dump dump;
    try {
        dump = foundation::objects::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size()));
    } catch (const std::exception&) {
        return 0;
    }
    const std::set<std::uint32_t> ids(wit->second.begin(), wit->second.end());
    for (std::size_t i = 0; i < tree_->leaves.size(); ++i) {
        const auto* po = FindObject(dump, tree_->leaves[i].id);
        const auto* pd =
            po ? std::get_if<foundation::objects::Dict>(&po->value.v) : nullptr;
        if (pd == nullptr) continue;
        for (const auto& a : PageAnnotsArray(*pd, dump).items)
            if (const auto* r = std::get_if<foundation::objects::Ref>(&a.v);
                    r != nullptr && ids.count(r->id))
                return static_cast<int>(i + 1);
    }
    return 0;
}

}  // namespace Aspose::Pdf

namespace Aspose::Pdf {

// ===== Page layout (backs PdfFileEditor booklet / N-up / resize / margins /
// page break) ===============================================================

namespace {

double LayoutNum(const foundation::objects::Value* v) {
    if (v == nullptr) return 0.0;
    if (const auto* d = std::get_if<double>(&v->v)) return *d;
    if (const auto* i = std::get_if<std::int64_t>(&v->v))
        return static_cast<double>(*i);
    return 0.0;
}

// A page attribute, inherited through the /Pages tree (§7.7.3.4).
const foundation::objects::Value* InheritedPageAttr(
        const foundation::objects::Dict& page,
        const foundation::objects::Dump& dump, const char* key) {
    const foundation::objects::Dict* cur = &page;
    for (int depth = 0; cur != nullptr && depth < 32; ++depth) {
        if (const auto* v = DictGet(*cur, key)) return v;
        const auto* pv = DictGet(*cur, "Parent");
        const auto* pr = pv ? std::get_if<foundation::objects::Ref>(&pv->v)
                            : nullptr;
        const auto* po = pr ? FindObject(dump, pr->id) : nullptr;
        cur = po ? std::get_if<foundation::objects::Dict>(&po->value.v)
                 : nullptr;
    }
    return nullptr;
}

// The page's /MediaBox as [llx lly urx ury] (612 x 792 when absent).
std::array<double, 4> PageMediaBox(const foundation::objects::Dict& page,
                                   const foundation::objects::Dump& dump) {
    std::array<double, 4> box{0, 0, 612, 792};
    const auto* v = InheritedPageAttr(page, dump, "MediaBox");
    if (v != nullptr) {
        foundation::objects::Value resolved = *v;
        if (const auto* r = std::get_if<foundation::objects::Ref>(&v->v))
            if (const auto* o = FindObject(dump, r->id)) resolved = o->value;
        if (const auto* a = std::get_if<foundation::objects::Array>(&resolved.v);
                a != nullptr && a->items.size() == 4)
            for (std::size_t i = 0; i < 4; ++i) box[i] = LayoutNum(&a->items[i]);
    }
    if (box[2] < box[0]) std::swap(box[0], box[2]);
    if (box[3] < box[1]) std::swap(box[1], box[3]);
    return box;
}

// The decoded bytes of the page's content streams, concatenated.
std::vector<std::byte> PageContentBytes(const foundation::objects::Dict& page,
                                        const foundation::objects::Dump& dump) {
    std::vector<std::byte> out;
    const auto* cv = DictGet(page, "Contents");
    if (cv == nullptr) return out;
    std::vector<foundation::objects::Value> parts;
    foundation::objects::Value top = *cv;
    if (const auto* r = std::get_if<foundation::objects::Ref>(&cv->v))
        if (const auto* o = FindObject(dump, r->id)) {
            if (std::get_if<foundation::objects::Array>(&o->value.v))
                top = o->value;
        }
    if (const auto* a = std::get_if<foundation::objects::Array>(&top.v))
        parts = a->items;
    else
        parts.push_back(*cv);
    for (const auto& part : parts) {
        const foundation::objects::Stream* st = nullptr;
        if (const auto* r = std::get_if<foundation::objects::Ref>(&part.v))
            if (const auto* o = FindObject(dump, r->id))
                st = std::get_if<foundation::objects::Stream>(&o->value.v);
        if (st == nullptr) continue;
        const std::vector<std::byte> body = DecodeStreamBody(*st);
        out.insert(out.end(), body.begin(), body.end());
        out.push_back(static_cast<std::byte>('\n'));
    }
    return out;
}

std::string LayoutCm(const std::array<double, 6>& m) {
    std::string s;
    for (double v : m) s += FmtNum(v) + " ";
    return s + "cm\n";
}

}  // namespace

std::array<double, 2> Document::PageDisplaySizeInternal(int page) const {
    if (!tree_ || page < 1 ||
        static_cast<std::size_t>(page) > tree_->leaves.size())
        return {0, 0};
    const auto& leaf = tree_->leaves[static_cast<std::size_t>(page - 1)];
    const bool sideways = leaf.rotation == 90 || leaf.rotation == 270;
    return sideways ? std::array<double, 2>{leaf.height, leaf.width}
                    : std::array<double, 2>{leaf.width, leaf.height};
}

void Document::ComposePagesInternal(const std::vector<ComposedPage>& pages) {
    namespace fo = foundation::objects;
    if (pages.empty() || !tree_) return;
    // Blank output pages first (each Add re-parses the tree).
    const std::size_t first_new = tree_->leaves.size();
    for (const auto& cp : pages)
        AddPageInternal(0, false, 0, cp.width, cp.height);

    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(span);
    const fo::Dump dump = fo::Parse(span);
    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::unique_ptr<std::vector<std::byte>>> bodies;
    auto add_stream = [&](fo::Dict header, std::vector<std::byte> body) {
        bodies.push_back(std::make_unique<std::vector<std::byte>>(std::move(body)));
        fo::Stream st;
        st.header = std::move(header);
        st.body = std::span<const std::byte>(bodies.back()->data(),
                                             bodies.back()->size());
        const std::uint32_t id = next_id++;
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = id; d.generation = 0; d.value.v = std::move(st);
        dirty.push_back(std::move(d));
        return id;
    };
    auto num_v = [](double x) { fo::Value v; v.v = x; return v; };

    // Each source page once, as a Form XObject in its display orientation
    // (§8.10): its content, resources and media box, rotated per /Rotate.
    std::map<int, std::uint32_t> xobject_of;
    auto xobject_for = [&](int page) -> std::uint32_t {
        if (auto it = xobject_of.find(page); it != xobject_of.end())
            return it->second;
        const auto& leaf = tree_->leaves[static_cast<std::size_t>(page - 1)];
        const auto* po = FindObject(dump, leaf.id);
        const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
        if (pd == nullptr) return 0;
        const auto box = PageMediaBox(*pd, dump);
        const double w = box[2] - box[0], h = box[3] - box[1];
        const double llx = box[0], lly = box[1];
        std::array<double, 6> m{1, 0, 0, 1, -llx, -lly};
        switch (leaf.rotation) {
            case 90:  m = {0, -1, 1, 0, -lly, w + llx}; break;
            case 180: m = {-1, 0, 0, -1, w + llx, h + lly}; break;
            case 270: m = {0, 1, -1, 0, h + lly, -llx}; break;
            default: break;
        }
        fo::Dict header;
        header.entries.emplace_back("Type", PageNameValue("XObject"));
        header.entries.emplace_back("Subtype", PageNameValue("Form"));
        { fo::Array bb; for (double x : box) bb.items.push_back(num_v(x));
          fo::Value v; v.v = std::move(bb); header.entries.emplace_back("BBox", std::move(v)); }
        { fo::Array mm; for (double x : m) mm.items.push_back(num_v(x));
          fo::Value v; v.v = std::move(mm); header.entries.emplace_back("Matrix", std::move(v)); }
        if (const auto* res = InheritedPageAttr(*pd, dump, "Resources"))
            header.entries.emplace_back("Resources", *res);
        const std::uint32_t id = add_stream(std::move(header),
                                            PageContentBytes(*pd, dump));
        xobject_of[page] = id;
        return id;
    };

    for (std::size_t k = 0; k < pages.size(); ++k) {
        const auto& leaf = tree_->leaves[first_new + k];
        const auto* po = FindObject(dump, leaf.id);
        const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
        if (pd == nullptr) continue;
        std::string content;
        fo::Dict xobjects;
        int n = 0;
        for (const auto& item : pages[k].items) {
            if (item.page < 1 ||
                static_cast<std::size_t>(item.page) > first_new)
                continue;
            const std::uint32_t xid = xobject_for(item.page);
            if (xid == 0) continue;
            const std::string name = "AspPg" + std::to_string(++n);
            content += "q\n" + LayoutCm(item.cm) + "/" + name + " Do\nQ\n";
            fo::Value v; v.v = fo::Ref{xid, 0};
            xobjects.entries.emplace_back(name, std::move(v));
        }
        fo::Dict updated = *pd;
        EraseDictKey(updated, "Contents");
        EraseDictKey(updated, "Resources");
        const std::uint32_t cid = add_stream(
            fo::Dict{}, std::vector<std::byte>(
                            reinterpret_cast<const std::byte*>(content.data()),
                            reinterpret_cast<const std::byte*>(content.data()) +
                                content.size()));
        { fo::Value v; v.v = fo::Ref{cid, 0}; updated.entries.emplace_back("Contents", std::move(v)); }
        fo::Dict res;
        { fo::Value v; v.v = std::move(xobjects); res.entries.emplace_back("XObject", std::move(v)); }
        { fo::Value v; v.v = std::move(res); updated.entries.emplace_back("Resources", std::move(v)); }
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = leaf.id; d.generation = po->generation; d.value.v = std::move(updated);
        dirty.push_back(std::move(d));
    }

    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                  dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
}

void Document::SetPageTransitionInternal(int page, int transition_type,
                                         int transition_duration,
                                         int display_duration) {
    namespace fo = foundation::objects;
    if (!tree_ || page < 1 || static_cast<std::size_t>(page) > tree_->leaves.size()) return;
    if (transition_type == 0 && display_duration < 0) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const fo::Dump dump = fo::Parse(span);
    const auto& leaf = tree_->leaves[static_cast<std::size_t>(page - 1)];
    const auto* po = FindObject(dump, leaf.id);
    const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
    if (pd == nullptr) return;
    auto name = [](const char* n) { fo::Value v; v.v = std::string(n); return v; };
    auto num = [](double x) { fo::Value v; v.v = x; return v; };
    fo::Dict updated = *pd;
    if (transition_type >= 1 && transition_type <= 16) {
        // PdfPageEditor constants -> (/S, /Dm, /M, /Di), PDF 32000 12.4.4.1.
        struct T { const char* s; const char* dm; const char* m; int di; };
        static const T kTable[16] = {
            {"Split", "V", "O", -1}, {"Split", "H", "O", -1}, {"Split", "V", "I", -1},
            {"Split", "H", "I", -1}, {"Blinds", "V", nullptr, -1}, {"Blinds", "H", nullptr, -1},
            {"Box", nullptr, "I", -1}, {"Box", nullptr, "O", -1}, {"Wipe", nullptr, nullptr, 0},
            {"Wipe", nullptr, nullptr, 180}, {"Wipe", nullptr, nullptr, 90},
            {"Wipe", nullptr, nullptr, 270}, {"Dissolve", nullptr, nullptr, -1},
            {"Glitter", nullptr, nullptr, 0}, {"Glitter", nullptr, nullptr, 270},
            {"Glitter", nullptr, nullptr, 315}};
        const T& t = kTable[transition_type - 1];
        fo::Dict trans;
        trans.entries.emplace_back("Type", name("Trans"));
        trans.entries.emplace_back("D", num(transition_duration < 0 ? 1.0 : transition_duration));
        trans.entries.emplace_back("S", name(t.s));
        if (t.dm) trans.entries.emplace_back("Dm", name(t.dm));
        if (t.m) trans.entries.emplace_back("M", name(t.m));
        if (t.di >= 0) trans.entries.emplace_back("Di", num(t.di));
        fo::Value v; v.v = std::move(trans);
        SetDictKey(updated, "Trans", std::move(v));
    }
    if (display_duration >= 0) SetDictKey(updated, "Dur", num(display_duration));
    foundation::pdf_writer_incremental::DirtyObject d;
    d.id = leaf.id; d.generation = po->generation; d.value.v = std::move(updated);
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(&d, 1));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(std::span<const std::byte>(bytes_.data(), bytes_.size())));
}

void Document::TransformPageContentInternal(
        int page, const std::array<double, 6>& cm, double new_width,
        double new_height, const std::array<double, 4>* clip) {
    namespace fo = foundation::objects;
    if (!tree_ || page < 1 ||
        static_cast<std::size_t>(page) > tree_->leaves.size())
        return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto trailer_bundle = foundation::trailer::Parse(span);
    const fo::Dump dump = fo::Parse(span);
    std::uint32_t next_id = trailer_bundle.size;
    for (const auto& o : dump.objects) next_id = std::max(next_id, o.id + 1);
    const auto& leaf = tree_->leaves[static_cast<std::size_t>(page - 1)];
    const auto* po = FindObject(dump, leaf.id);
    const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
    if (pd == nullptr) return;

    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    std::vector<std::unique_ptr<std::vector<std::byte>>> bodies;
    auto add_stream = [&](const std::string& s) {
        bodies.push_back(std::make_unique<std::vector<std::byte>>(
            reinterpret_cast<const std::byte*>(s.data()),
            reinterpret_cast<const std::byte*>(s.data()) + s.size()));
        fo::Stream st;
        st.body = std::span<const std::byte>(bodies.back()->data(),
                                             bodies.back()->size());
        const std::uint32_t id = next_id++;
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = id; d.generation = 0; d.value.v = std::move(st);
        dirty.push_back(std::move(d));
        fo::Value v; v.v = fo::Ref{id, 0};
        return v;
    };
    auto num_v = [](double x) { fo::Value v; v.v = x; return v; };

    // [q (clip) cm, ...old content..., Q]: the old content, isolated, drawn
    // through `cm`, optionally clipped to `clip` (new page space).
    std::string pre = "q\n";
    if (clip != nullptr)
        pre += FmtNum((*clip)[0]) + " " + FmtNum((*clip)[1]) + " " +
               FmtNum((*clip)[2]) + " " + FmtNum((*clip)[3]) + " re W n\n";
    pre += LayoutCm(cm);
    fo::Array contents;
    contents.items.push_back(add_stream(pre));
    if (const auto* cv = DictGet(*pd, "Contents")) {
        fo::Value top = *cv;
        if (const auto* r = std::get_if<fo::Ref>(&cv->v))
            if (const auto* o = FindObject(dump, r->id))
                if (std::get_if<fo::Array>(&o->value.v)) top = o->value;
        if (const auto* a = std::get_if<fo::Array>(&top.v))
            for (const auto& it : a->items) contents.items.push_back(it);
        else
            contents.items.push_back(*cv);
    }
    contents.items.push_back(add_stream("Q\n"));

    fo::Dict updated = *pd;
    // Resources may be inherited: pin them on the page before it changes.
    if (DictGet(updated, "Resources") == nullptr)
        if (const auto* res = InheritedPageAttr(*pd, dump, "Resources"))
            updated.entries.emplace_back("Resources", *res);
    for (const char* key : {"Contents", "MediaBox", "CropBox", "BleedBox",
                            "TrimBox", "ArtBox"})
        EraseDictKey(updated, key);
    { fo::Value v; v.v = std::move(contents); updated.entries.emplace_back("Contents", std::move(v)); }
    { fo::Array mb; for (double x : {0.0, 0.0, new_width, new_height}) mb.items.push_back(num_v(x));
      fo::Value v; v.v = std::move(mb); updated.entries.emplace_back("MediaBox", std::move(v)); }

    // Annotation rectangles move with the content.
    auto transform_rect = [&](fo::Dict& ad) {
        const auto* rv = DictGet(ad, "Rect");
        const auto* ra = rv ? std::get_if<fo::Array>(&rv->v) : nullptr;
        if (ra == nullptr || ra->items.size() != 4) return;
        double x0 = 1e300, y0 = 1e300, x1 = -1e300, y1 = -1e300;
        for (int cx : {0, 2})
            for (int cy : {1, 3}) {
                const double x = LayoutNum(&ra->items[static_cast<std::size_t>(cx)]);
                const double y = LayoutNum(&ra->items[static_cast<std::size_t>(cy)]);
                const double px = cm[0] * x + cm[2] * y + cm[4];
                const double py = cm[1] * x + cm[3] * y + cm[5];
                x0 = std::min(x0, px); x1 = std::max(x1, px);
                y0 = std::min(y0, py); y1 = std::max(y1, py);
            }
        fo::Array nr;
        for (double x : {x0, y0, x1, y1}) nr.items.push_back(num_v(x));
        fo::Value v; v.v = std::move(nr);
        SetDictKey(ad, "Rect", std::move(v));
    };
    fo::Array annots = PageAnnotsArray(*pd, dump);
    bool annots_inline_changed = false;
    for (auto& item : annots.items) {
        if (auto* inline_d = std::get_if<fo::Dict>(&item.v)) {
            transform_rect(*inline_d);
            annots_inline_changed = true;
            continue;
        }
        const auto* r = std::get_if<fo::Ref>(&item.v);
        const auto* ao = r ? FindObject(dump, r->id) : nullptr;
        const auto* ad = ao ? std::get_if<fo::Dict>(&ao->value.v) : nullptr;
        if (ad == nullptr) continue;
        fo::Dict copy = *ad;
        transform_rect(copy);
        foundation::pdf_writer_incremental::DirtyObject d;
        d.id = r->id; d.generation = ao->generation; d.value.v = std::move(copy);
        dirty.push_back(std::move(d));
    }
    if (annots_inline_changed) {
        EraseDictKey(updated, "Annots");
        fo::Value v; v.v = std::move(annots);
        updated.entries.emplace_back("Annots", std::move(v));
    }

    foundation::pdf_writer_incremental::DirtyObject d;
    d.id = leaf.id; d.generation = po->generation; d.value.v = std::move(updated);
    dirty.push_back(std::move(d));
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(
                  dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(
            std::span<const std::byte>(bytes_.data(), bytes_.size())));
}

}  // namespace Aspose::Pdf

namespace Aspose::Pdf {

void Document::FlattenPageTreeInternal() {
    namespace fo = foundation::objects;
    if (!tree_) return;
    auto span = std::span<const std::byte>(bytes_.data(), bytes_.size());
    const auto tr = foundation::trailer::Parse(span);
    const fo::Dump dump = fo::Parse(span);
    const std::uint32_t root_id = FindPagesRootId(dump, tr.root_id);
    const auto* root_obj = root_id ? FindObject(dump, root_id) : nullptr;
    const auto* root = root_obj ? std::get_if<fo::Dict>(&root_obj->value.v) : nullptr;
    if (root == nullptr) return;
    // Already flat: the root's /Kids are exactly the leaves, in order.
    if (const auto* kv = DictGet(*root, "Kids"))
        if (const auto* ka = std::get_if<fo::Array>(&kv->v); ka && ka->items.size() == tree_->leaves.size()) {
            bool flat = true;
            for (std::size_t i = 0; i < ka->items.size() && flat; ++i) {
                const auto* r = std::get_if<fo::Ref>(&ka->items[i].v);
                flat = r != nullptr && r->id == tree_->leaves[i].id;
            }
            if (flat) return;
        }
    std::vector<foundation::pdf_writer_incremental::DirtyObject> dirty;
    fo::Array kids;
    for (const auto& leaf : tree_->leaves) {
        const auto* po = FindObject(dump, leaf.id);
        const auto* pd = po ? std::get_if<fo::Dict>(&po->value.v) : nullptr;
        if (pd == nullptr) continue;
        fo::Dict page = *pd;
        // Attributes inherited from intermediate nodes move onto the page.
        for (const char* key : {"Resources", "MediaBox", "CropBox", "Rotate"})
            if (DictGet(page, key) == nullptr)
                if (const auto* v = InheritedPageAttr(*pd, dump, key)) page.entries.emplace_back(key, *v);
        SetDictKey(page, "Parent", fo::Value(fo::Ref{root_id, 0}));
        dirty.push_back({leaf.id, po->generation, fo::Value(std::move(page))});
        kids.items.push_back(fo::Value(fo::Ref{leaf.id, 0}));
    }
    fo::Dict new_root = *root;
    SetDictKey(new_root, "Count", fo::Value(static_cast<std::int64_t>(kids.items.size())));
    SetDictKey(new_root, "Kids", fo::Value(std::move(kids)));
    dirty.push_back({root_id, root_obj->generation, fo::Value(std::move(new_root))});
    bytes_ = foundation::pdf_writer_incremental::AppendIncremental(
        span, std::span<const foundation::pdf_writer_incremental::DirtyObject>(dirty.data(), dirty.size()));
    tree_ = std::make_unique<foundation::pages_tree::Tree>(
        foundation::pages_tree::Parse(std::span<const std::byte>(bytes_.data(), bytes_.size())));
}

}  // namespace Aspose::Pdf

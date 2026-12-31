# Aspose.PDF FOSS for C++

[![CI](https://github.com/aspose-pdf-foss/Aspose.PDF-FOSS-for-Cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/aspose-pdf-foss/Aspose.PDF-FOSS-for-Cpp/actions/workflows/ci.yml) [![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT) [![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=cplusplus)](https://en.cppreference.com/w/cpp/20) [![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?logo=cmake)](https://cmake.org/)

[![Aspose.PDF FOSS for C++](https://products.aspose.org/media/pdf/cpp/banner-readme.png)](https://products.aspose.org/pdf/cpp/)

Aspose.PDF FOSS for C++ is a free, open-source, modern C++20 library for working with PDF
documents — opening and saving existing files, extracting text, rasterising pages to image
formats, and building documents from scratch (text, tables, vector graphics with colour and
gradient fills, watermarks, annotations, AcroForm fields, and bookmarks). It links against
nothing but the C++ standard library: every primitive, including the TIFF, JPEG, and PNG codecs
and the page rasteriser, is implemented from scratch with no dependency on any commercial PDF
stack. Its public API follows the commercial Aspose.PDF for .NET library — class names, method
names, and shapes mirror it where natural for migrants, with a few additions of its own such as
the trust-anchor and revocation-data setters of `Security::ValidationOptions` — and spec
references throughout follow ISO 32000-1 (PDF 1.7) and ISO 32000-2 (PDF 2.0).

## Navigation

- [At a Glance](#at-a-glance)
- [Key Capabilities](#key-capabilities)
- [Installation](#installation)
- [Dependencies](#dependencies)
- [Quick Start](#quick-start)
- [Additional Examples](#additional-examples)
- [Project Structure](#project-structure)
- [API Reference](#api-reference)
- [Documentation & Resources](#documentation--resources)
- [Scope and Limitations](#scope-and-limitations)
- [Development and Testing](#development-and-testing)
- [Third-Party Notices](#third-party-notices)
- [License](#license)

## At a Glance

```mermaid
%%{init: {"flowchart": {"useMaxWidth": true}}}%%
flowchart TD
  subgraph StartingPoints["Starting Points"]
    direction LR
    i1["An existing PDF document"]
    i2["Nothing — authored from scratch"]
  end
  PRODUCT["Aspose.PDF FOSS for C++"]
  subgraph Capabilities["Core Capabilities"]
    direction LR
    subgraph capl[" "]
      direction TB
      c1["Open, edit, and save existing PDF documents"]
      c2["Text extraction with TextAbsorber and TextFragmentAbsorber"]
      c3["Render pages to raster images (PNG, JPEG, BMP, TIFF)"]
      c4["Encrypt and decrypt documents"]
      c5["Sign and verify with PKCS#12 certificates"]
    end
    subgraph capr[" "]
      direction TB
      c6["Author new PDF documents from scratch"]
      c7["Annotations across a gallery of subtypes"]
      c8["AcroForm fields and form flattening"]
      c9["Outlines, named destinations, and embedded files"]
      c10["Classic Aspose.Pdf.Facades API"]
    end
  end
  subgraph Outputs["Outputs"]
    direction TB
    o1["PDF documents"]
    o2["PNG / JPEG / BMP / TIFF raster images"]
    o3["Plain text"]
  end
  StartingPoints --> PRODUCT --> Capabilities --> Outputs
```

## Key Capabilities

- Open, edit, and save existing PDF documents with `Document`: an unmodified document saves byte
  for byte, and metadata, page and annotation edits are appended as incremental updates that keep
  the original bytes in place (`Optimize` and `Decrypt` rewrite the file). Page edits work on
  nested `/Pages` trees too. Open password-protected files by supplying the user or owner password
  to `Document(path, password)` (files with no open password open with `Document(path)`), with
  `IsEncrypted()` reporting the state; call `Decrypt()` to read the page content and to save an
  unprotected copy (on `main`; the 26.11 release only clears the `IsEncrypted()` flag).
- Extract text with `Text::TextAbsorber`, which walks a whole `Document` or a single `Page`, or
  `Text::TextFragmentAbsorber` for positioned fragments with font, size, and colour.
- Render pages to raster images through `PngDevice`, `JpegDevice`, and `BmpDevice` (single page
  per call), or `TiffDevice` (single page, or a full multi-page document range in one call via
  `Process(Document, startPage, endPage, ostream)`) — an anti-aliased renderer with no third-party
  runtime dependency;
  `TiffDevice` supports 1/4/8/24-bpp output with median-cut palette quantisation, or a
  caller-supplied `IIndexBitmapConverter` (`Get1BppImage`/`Get4BppImage`/`Get8BppImage`) for
  caller-controlled palette generation, with LZW (the default), PackBits (`CompressionType::RLE`),
  no compression, or CCITT Group 3 / Group 4 fax compression (`CCITT3` / `CCITT4`, bi-level pages)
  set through `TiffSettings::Compression`.
- Encrypt with `Document::Encrypt(user, owner, permissions, algorithm)` — `RC4x40`, `RC4x128`,
  `AESx128`, or `AESx256` — governed by a granular `Permissions` flags enum (print, modify,
  extract, annotate, fill form, accessibility, assemble, high-res print); see Scope and
  Limitations for what the encrypted output does and does not protect.
- Sign documents with `Facades::PdfFileSignature` using your own certificate from a PKCS#12
  (`.pfx` / `.p12`) file — RSA or ECDSA (P-256, P-384, P-521) keys — as a detached CMS
  (`adbe.pkcs7.detached`) signature with a byte-exact `/ByteRange` (RSA-PSS through
  `Forms::Signature::UseRsaPss(true)` on `main`); certify with DocMDP permissions; verify
  signatures (RSA PKCS#1 v1.5, RSA-PSS, or ECDSA — the signed digest and the signature against the
  embedded certificate); on `main`, also check the signer's certificate chain against trust anchors
  you supply, with offline CRL / OCSP revocation data, through `Security::ValidationOptions`; and
  remove signatures and usage rights.
- Build documents from scratch: positioned and word-wrapped text through `Text::TextBuilder`,
  `TextFragment`, and `TextParagraph` (with font lookup via `FontRepository::FindFont`), tabular
  layout through `Table`/`Row`/`Cell` (column widths, coloured borders, table / row / cell
  backgrounds, cell font, colour and alignment, and column-spanning cells), vector shapes through
  `Drawing::Graph` (`Line`, `Rectangle` with rounded corners, `Circle`, `Ellipse`) with stroke
  colour, width and dash patterns and flat, translucent or gradient fills
  (`Color::PatternColorSpace` with `Drawing::GradientAxialShading` / `GradientRadialShading`),
  boxes through `FloatingBox`, page-wide colour or gradient backgrounds through
  `Page::Background`, a negative `ZIndex` to place a graph under the page text, and rotated,
  semi-transparent text overlays through `WatermarkArtifact`.
- References to the Standard-14 fonts (`/Helvetica`, `/Times-Roman`, `/Courier`, four styles
  each) without an embedded `/FontFile` paint correctly via system fonts, falling back to bundled
  Liberation substitutes (SIL OFL 1.1) so glyphs render even in fontless Linux/CI containers (on
  `main`, non-embedded `Symbol` and `ZapfDingbats` text renders through bundled DejaVu Sans
  subsets); text
  extracted through `TextDevice` goes through a pluggable `Encoding` — a BCL
  `System.Text.Encoding`-style charset codec supporting UTF-8, UTF-16LE, UTF-16BE, Latin-1, and
  Windows-1252 output.
- Add and manage annotations across a gallery of subtypes — `Highlight`, `Underline`, `Squiggly`,
  `StrikeOut`, `Square`, `Circle`, `Line`, `Ink`, `Text` (sticky note), `FreeText`, `Stamp`, `Link`
  (with `GoToAction`/`GoToURIAction`), `FileAttachment`, `RichMedia` (embedded video or audio
  with a poster), and printer's marks (trim, bleed, registration, colour bars, page information).
  The `Highlight`, `Underline`, `Squiggly`, `StrikeOut`, `Square`, `Circle`, `Line`, `Ink`,
  `FreeText`, `Stamp`, and `RichMedia` annotations and the printer's marks are written with a
  pre-generated `/AP` appearance stream; `Polygon`, `PolyLine`, `Text`, `Caret`, `Link`,
  `FileAttachment`, and `Redaction` annotations created with default settings carry none, and the
  viewer draws them. Read the text under a markup annotation with `GetMarkedText`.
- Add interactive AcroForm fields — `TextBoxField`, `CheckboxField`, `RadioButtonField`,
  `ComboBoxField`, `ListBoxField`, and push-button `ButtonField` — through the `Form` class
  (`Document::Form()`), and flatten every field into static page content with `Form::Flatten()`.
- Define a hierarchical outline (bookmark) tree with `OutlineItemCollection`, bold/italic styling,
  and `XYZExplicitDestination` targets; define reusable `NamedDestination`s; and attach
  document-level companion files via `Document::EmbeddedFiles()`.
- Read and write document metadata through typed `DocumentInfo` accessors (title, author,
  subject, keywords, creator, producer, dates) plus `Add`/`Remove`/`ClearCustomData` for
  arbitrary entries, and read XMP metadata via `Metadata`.
- Use the classic `Aspose::Pdf::Facades` API — `PdfConverter` (rasterise a PDF to multi-page TIFF
  or per-page PNG), `PdfExtractor` (text extraction honouring `StartPage`/`EndPage`),
  `PdfFileSecurity` (encrypt/decrypt/change passwords/privileges), `PdfFileSignature` (sign,
  certify, verify), `PdfBookmarkEditor` (create/extract bookmarks, XML import/export, HTML
  export), `PdfFileEditor` (concatenate, split, booklet, N-up, margins, resize, page breaks),
  `PdfFileStamp` (header/footer/page-number stamps), `PdfContentEditor` (attachments, document
  JavaScript actions, viewer preferences, image replacement, stamp editing), `PdfPageEditor`
  (rotation, zoom, page size, alignment, transitions), `PdfAnnotationEditor` (XFDF/FDF/PDF
  annotation import, bulk edits, flattening), and `FormEditor` (field editing, actions, submit
  buttons) — each binding independently to a `Document`.

## Installation

This library builds as a static library you link into your project. Either way, include the
whole public API through the single-entry header, or include individual headers from
`aspose/pdf/`:

```cpp
#include <aspose.pdf.foss.hpp>
```

### Visual Studio (NuGet)

Install the [`Aspose.PDF.Cpp.FOSS`](https://www.nuget.org/packages/Aspose.PDF.Cpp.FOSS) package
into a C++ project (`Install-Package Aspose.PDF.Cpp.FOSS`). It ships static libraries for x64,
x86, and ARM64 in Release and Debug. It adds the include path, links the matching library, and
raises the project to C++20.

### From a Release Archive

Each [GitHub release](https://github.com/aspose-pdf-foss/Aspose.PDF-FOSS-for-Cpp/releases) ships
prebuilt archives for Linux x64 (GCC 13) and Windows x64 (MSVC, with Release and Debug
libraries). Each archive contains the public headers, the static library, and a CMake package.
Extract it and point `CMAKE_PREFIX_PATH` at the extracted folder:

```cmake
find_package(aspose_pdf_foss CONFIG REQUIRED)
target_link_libraries(your_app PRIVATE aspose_pdf_foss::aspose_pdf_foss)
```

The same package is produced by `cmake --install build --prefix <dir>` from a source build.

### As a CMake Subdirectory

```cmake
add_subdirectory(aspose.pdf-foss-for-cpp)
target_link_libraries(your_app PRIVATE aspose_pdf_foss::aspose_pdf_foss)
```

Both forms of the target make your code compile as C++20.

### Requirements

- A C++20 compiler (clang 16+, gcc 13+, or MSVC 2022 17.5+)
- CMake 3.20 or later
- Python 3, build-time only — a generator step embeds the bundled font outlines into a generated
  source file

**Runtime dependencies: none.** Configuring the project always fetches
[GoogleTest](https://github.com/google/googletest) v1.14.0 via CMake `FetchContent`, so the
configure step needs network access; only the test executable uses it, never the library itself.

### Build From Source

```bash
cmake -S . -B build
cmake --build build
```

The static library lands at `build/libaspose_pdf_foss.a` (or `aspose_pdf_foss.lib` on MSVC), built
out-of-source under `build/`. For a release build, pass `-DCMAKE_BUILD_TYPE=Release` to the
configure step. `CMakePresets.json` also carries host-conditional Windows-MSVC presets — e.g.
`cmake --preset windows-msvc-debug`.

## Dependencies

### Required Package Dependencies

- `Python3` — required by the CMake configure step
  (`find_package(Python3 REQUIRED COMPONENTS Interpreter)` in `CMakeLists.txt`) to run a
  generator script that embeds the bundled Standard-14 font outlines into a generated source
  file; needed only to configure/build the library, not by the compiled library at runtime.

### Development Dependencies

- `googletest` (1.14.0) — fetched via CMake FetchContent in `CMakeLists.txt`; builds the
  `aspose_pdf_foss_tests` ctest binary only, never linked into the shipped `aspose_pdf_foss`
  library.

## Quick Start

Open a PDF, count its pages, extract text, and render page 1 to PNG at 150 DPI:

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/text_absorber.hpp>
#include <aspose/pdf/png_device.hpp>
#include <aspose/pdf/resolution.hpp>
#include <fstream>
#include <iostream>

int main() {
    Aspose::Pdf::Document doc("input.pdf");
    std::cout << "Pages: " << doc.Pages().Count() << "\n";

    Aspose::Pdf::Text::TextAbsorber absorber;
    absorber.Visit(doc);
    std::cout << absorber.Text() << "\n";

    Aspose::Pdf::Devices::PngDevice png(Aspose::Pdf::Devices::Resolution(150));
    std::ofstream out("page1.png", std::ios::binary);
    png.Process(doc.Pages()[1], out);
}
```

Additional Examples below extends this into a from-scratch showcase
([`examples/12_create_features.cpp`](examples/12_create_features.cpp), one of the 16 programs
under `examples/` — see `examples/README.md`, built via `cmake --build build` into
`build/examples/<name>`), styled as a pastel brochure: `Table`/`Row`/`Cell` layouts with row and
cell backgrounds, `Drawing::Graph` shapes (`Line`, `Rectangle`, `Circle`, `Ellipse`) with
translucent and gradient fills, a gradient `Page::Background`, annotations and AcroForm fields
(`TextBoxField`, `CheckboxField`, `RadioButtonField`, `ComboBoxField`, `ListBoxField`,
`ButtonField`) with a pre-generated `/AP` appearance stream, `Form::Flatten()`, an outline
(bookmark) tree, an embedded file, `/Info` metadata on a from-scratch document, and the
by-reference lifetime rule for `Paragraphs`/`Annotations`/`Form`/`Artifacts`/`Outlines` — each
parked in a `shared_ptr` until `Save()`. Signing is shown in example 13, below.

## Additional Examples

16 runnable examples live in [`examples/`](examples/) —
opening documents, metadata, text extraction, save round-trips, every raster device, a
from-scratch content-creation showcase, signing and verifying with a PKCS#12 certificate, the
Facades editors, embedded media, and fax (CCITT) TIFF output. After `cmake --build build`,
executables land at `build/examples/<name>` (see [`examples/README.md`](examples/README.md) for
the full tour).

The most illustrative beyond Quick Start is `12_create_features`, a 10-page showcase exercising
the whole creation surface and laid out as a pastel brochure — positioned text, a styled table,
vector graphics with gradient fills, a page background, and a watermark, built onto a page from an
empty `Document`. Its output is checked in as [`showcase.pdf`](showcase.pdf) — open it to see the
result without building anything:

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/text_builder.hpp>
#include <aspose/pdf/text_fragment.hpp>
#include <aspose/pdf/font_repository.hpp>
#include <aspose/pdf/position.hpp>
#include <aspose/pdf/table.hpp>
#include <aspose/pdf/border_info.hpp>
#include <aspose/pdf/drawing/graph.hpp>
#include <aspose/pdf/drawing/circle.hpp>
#include <aspose/pdf/drawing/gradient_axial_shading.hpp>
#include <aspose/pdf/paragraphs.hpp>
#include <aspose/pdf/artifact_collection.hpp>
#include <aspose/pdf/watermark_artifact.hpp>

namespace pdf = Aspose::Pdf;
namespace txt = Aspose::Pdf::Text;
namespace draw = Aspose::Pdf::Drawing;

pdf::Document doc;
pdf::Page page = doc.Pages().Add();   // Page is a lightweight handle
page.SetPageSize(595.0, 842.0);

// A gradient "colour": usable as a page background or any fill
pdf::Color lavenderToMint;
lavenderToMint.PatternColorSpace(std::make_shared<draw::GradientAxialShading>(
    pdf::Color::FromArgb(238, 240, 251), pdf::Color::FromArgb(228, 244, 236)));
page.Background(lavenderToMint);

// Positioned text
txt::TextFragment frag("Hello from Aspose.PDF FOSS for C++");
frag.TextState().Font(txt::FontRepository::FindFont("Helvetica"));
frag.TextState().FontSize(18.0f);
frag.Position(txt::Position(60.0, 760.0));
txt::TextBuilder{page}.AppendText(frag);

// Table — keep alive until doc.Save()
pdf::Table table;
table.ColumnWidths("250 120 120");
table.Border(pdf::BorderInfo(pdf::BorderSide::All, 0.5f));
pdf::Row& header = table.Rows().Add();
header.BackgroundColor(pdf::Color::FromArgb(201, 204, 242));
header.Cells().Add("Item"); header.Cells().Add("Qty"); header.Cells().Add("Price");
page.Paragraphs().Add(table);

// Vector graphics — keep alive until doc.Save()
draw::Graph g(495.0, 420.0);
g.Left(40.0); g.Top(40.0);
auto circle = std::make_unique<draw::Circle>(180.0f, 500.0f, 70.0f);
pdf::GraphInfo style;
style.FillColor(pdf::Color::FromArgb(160, 240, 138, 126));  // translucent coral
style.LineWidth(0.0f);                                       // no outline
circle->GraphInfo(style);
g.Shapes().push_back(std::move(circle));
page.Paragraphs().Add(g);

// Watermark
pdf::WatermarkArtifact watermark;
page.Artifacts().Add(watermark);

doc.Save("scratch.pdf");
```

> **Lifetime rule for creation.** `Paragraphs`, `Annotations`, `Form`, `Artifacts`, and `Outlines`
> store the object added to them **by reference**, so every table, graph, annotation, field,
> watermark, and outline item must outlive `Save()`.

<details>
<summary>View Additional Examples</summary>

| Example | Shows |
|---|---|
| `01_pages` | open a PDF, count pages, iterate the 1-based indexer |
| `02_read_metadata` / `03_write_metadata` | read `DocumentInfo`; edit + incremental-update save |
| `04_text_extraction` | `TextAbsorber::Visit(Document)` |
| `05_save_roundtrip` | byte-verbatim save |
| `06_devices_surface` | construct + round-trip device properties |
| `07_render_png` | end-to-end `PngDevice::Process(Page, ostream)` |
| `08_render_tiff` | multi-page TIFF via `TiffDevice::Process(Document, …)` |
| `09_indexed_tiff` | 8-bpp palettised TIFF (median-cut) |
| `10_render_text_pdf` | render a page with an embedded TrueType font |
| `11_render_standard14` | render `/Helvetica` with no embedded font (fallback path) |
| `12_create_features` | from-scratch 10-page showcase in a pastel design: text, image, styled tables, gradient graphics, annotations, AcroForm fields, bookmarks |
| `13_sign_and_verify` | sign with a PKCS#12 certificate (RSA or ECDSA) and verify the signature |
| `14_facades_edit` | `PdfFileStamp`, `PdfContentEditor`, `PdfPageEditor`, `PdfBookmarkEditor` on one document |
| `15_rich_media` | embed a video or audio file as a `RichMediaAnnotation` with a poster |
| `16_fax_tiff` | render every page to a CCITT Group 4 (fax) TIFF |

### Open a Password-Protected Document

```cpp
#include <aspose/pdf/document.hpp>

// Encrypted files: pass the user or owner password
Aspose::Pdf::Document locked("locked.pdf", "secret");
if (locked.IsEncrypted()) {
    // proceed to read pages, extract text, etc.
}
```

### Read and Update Document Metadata

Read existing `/Info` entries and update the document title through `DocumentInfo`:

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/document_info.hpp>
#include <iostream>

int main() {
    Aspose::Pdf::Document doc("input.pdf");
    auto& info = doc.Info();
    std::cout << "Title: " << info.Title() << "\n";
    std::cout << "Author: " << info.Author() << "\n";

    doc.SetTitle("Updated Report Title");
    doc.Save("output.pdf");
}
```

> A document without an `/Info` dictionary (one created from scratch, or a file that has none)
> gets a new `/Info` object on save, referenced from the new trailer.

### Render Every Page to a Multi-Page TIFF

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/page_collection.hpp>
#include <aspose/pdf/tiff_device.hpp>
#include <aspose/pdf/tiff_settings.hpp>
#include <aspose/pdf/color_depth.hpp>
#include <aspose/pdf/resolution.hpp>
#include <fstream>

Aspose::Pdf::Document doc("input.pdf");

// Every page -> one multi-page TIFF
Aspose::Pdf::Devices::TiffDevice tiff(Aspose::Pdf::Devices::Resolution(150));
std::ofstream tiffOut("all_pages.tiff", std::ios::binary);
tiff.Process(doc, 1, static_cast<int>(doc.Pages().Count()), tiffOut);

// 8-bpp palettised TIFF (median-cut palette)
Aspose::Pdf::Devices::TiffSettings settings;
settings.Depth(Aspose::Pdf::Devices::ColorDepth::Format8bpp);
Aspose::Pdf::Devices::TiffDevice indexed(Aspose::Pdf::Devices::Resolution(150), settings);
```

### Encrypt a Document

```cpp
#include <aspose/pdf/document.hpp>

int main() {
    Aspose::Pdf::Document doc("input.pdf");
    doc.Encrypt("user-password", "owner-password",
                Aspose::Pdf::Permissions(),
                Aspose::Pdf::CryptoAlgorithm::RC4x128);
    doc.Save("encrypted.pdf");
}
```

`CryptoAlgorithm` covers `RC4x40`, `RC4x128`, `AESx128`, and `AESx256`; the example uses RC4-128
because that output opens, with the password, in other PDF tools (see Scope and Limitations for
the AES variants). `Permissions` is a `[Flags]` enum (ISO 32000-1 §7.6.3.2 Table 22) — compose
with `|`. Permissions are enforced by viewers; the library itself is not a DRM mechanism.

### Sign and Verify a Document

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_file_signature.hpp>
#include <aspose/pdf/forms/pkcs7.hpp>

namespace fac = Aspose::Pdf::Facades;

{
    fac::PdfFileSignature sig{"input.pdf", "signed.pdf"};
    Aspose::Pdf::Forms::PKCS7 cert{"signer.p12", "pfx-password"};  // RSA or EC key
    cert.Reason("Approved");
    sig.Sign("Signature1", cert);  // detached CMS, byte-exact /ByteRange
    sig.Save();
}

fac::PdfFileSignature check{"signed.pdf"};
bool valid = check.VerifySignature("Signature1");   // false if the file was modified
std::string signer = check.GetSignerName("Signature1");
```

`Certify` writes a DocMDP certification instead; `SetCertificate(pfx, password)` sets the
certificate for every `Sign` call. `VerifySignature(name)` checks the digest of the signed bytes
and the signature against the embedded certificate — not the certificate's trust chain or
revocation. On `main`, pass `Security::ValidationOptions` to also check the chain:

```cpp
#include <aspose/pdf/security/validation_options.hpp>

Aspose::Pdf::Security::ValidationOptions options;
options.AddTrustedCertificate("ca.pem");               // a trust anchor you supply (PEM or DER)
Aspose::Pdf::Security::ValidationResult result;
bool trusted = check.VerifySignature("Signature1", options, result);
// result.Status(): Valid, Invalid, or Undefined; result.Message() says why
```

The output also verifies under the OpenSSL CLI (see
[`tests/pdf_file_signature_pfx_smoke_test.cpp`](tests/pdf_file_signature_pfx_smoke_test.cpp)).

### Add an Annotation

```cpp
#include <aspose/pdf/annotations/annotation_collection.hpp>
#include <aspose/pdf/annotations/highlight_annotation.hpp>

namespace ann = Aspose::Pdf::Annotations;
ann::HighlightAnnotation a(page, pdf::Rectangle(60, 700, 210, 716, true));  // keep alive until Save()
a.Color(pdf::Color::FromRgb(1.0, 0.95, 0.0));
a.Contents("Highlight");
page.Annotations().Add(a);
```

Available subtypes: `Highlight`, `Underline`, `Squiggly`, `StrikeOut`, `Square`, `Circle`, `Line`,
`Polygon`, `PolyLine`, `Ink`, `Text`, `FreeText`, `Stamp`, `Caret`, `Link` (with
`GoToAction`/`GoToURIAction`), `FileAttachment`, `Redaction`, `RichMedia`, and the printer's-mark
annotations (`PrinterMarkAnnotation::AddPrinterMarks`).

### Embed a Video

```cpp
#include <aspose/pdf/annotations/rich_media_annotation.hpp>

std::vector<std::byte> ReadBytes(const char* path);  // your file reader

ann::RichMediaAnnotation video(page, pdf::Rectangle(100, 400, 400, 600, true));  // keep alive
video.SetContent("clip.mp4", ReadBytes("clip.mp4"));
video.Type(ann::RichMediaAnnotation::ContentType::Video);
video.ActivateOn(ann::RichMediaAnnotation::ActivationEvent::PageOpen);
video.SetPoster(ReadBytes("poster.png"));  // PNG or JPEG shown until it plays
page.Annotations().Add(video);
```

The media file is embedded as an asset and played directly; pass a Flash player with
`CustomPlayer(bytes)` (and `CustomFlashVariables`) only if you need one.

### Build an AcroForm Field

```cpp
#include <aspose/pdf/forms/form.hpp>
#include <aspose/pdf/forms/text_box_field.hpp>

namespace frm = Aspose::Pdf::Forms;
frm::TextBoxField name(doc, pdf::Rectangle(190, 700, 470, 720, true));  // keep alive until Save()
name.PartialName("fullName");
name.Value("Alice Sample");
doc.Form().Add(name, /*pageNumber=*/1);
// doc.Form().Flatten();   // bake every field into static page content
```

Field types: `TextBoxField`, `CheckboxField`, `RadioButtonField`, `ComboBoxField`, `ListBoxField`,
`ButtonField`.

### Build an Outline (Bookmark) Tree

```cpp
#include <aspose/pdf/outline_collection.hpp>
#include <aspose/pdf/outline_item_collection.hpp>
#include <aspose/pdf/annotations/xyz_explicit_destination.hpp>

auto& root = doc.Outlines();
pdf::OutlineItemCollection item(root);               // keep alive until Save()
item.Title("Chapter 1");
item.Bold(true);
item.Destination(ann::XYZExplicitDestination(page, 0.0, 842.0, 0.0));
root.Add(item);
```

### Use a Facade (PdfConverter / PdfExtractor)

```cpp
#include <aspose/pdf/document.hpp>
#include <aspose/pdf/facades/pdf_converter.hpp>
#include <aspose/pdf/facades/pdf_extractor.hpp>

namespace facades = Aspose::Pdf::Facades;

// Rasterise every page to a multi-page TIFF via the real Devices::TiffDevice pipeline
facades::PdfConverter converter;
converter.BindPdf("input.pdf");
converter.SaveAsTIFF("output.tiff");

// Extract text honouring a StartPage/EndPage range, via the foundation TextAbsorber
facades::PdfExtractor extractor;
extractor.BindPdf("input.pdf");
extractor.StartPage(1);
extractor.EndPage(1);
extractor.ExtractText();
extractor.GetText("page1.txt");
```

`PdfConverter` also exposes a per-page cursor — `HasNextImage()`/`GetNextImage(outputFile)` — for
walking pages one at a time as PNGs via `Devices::PngDevice`, and `PageCount()` for the real page
count.

</details>

## Project Structure

Public-facing headers and their implementations sit under `include/aspose/pdf/` and `src/public/`;
internal foundation primitives (codecs, the rasteriser, crypto) live separately under
`include/internal/` and `src/internal/`:

```
├── include/
│   ├── aspose/pdf/            # Public-API headers (consumer-facing)
│   └── internal/              # Foundation primitive headers
├── src/
│   ├── public/                # Public-API implementation
│   └── internal/              # Foundation primitives (codecs, renderer, crypto)
├── tests/                     # GoogleTest unit + smoke tests
├── examples/                  # 16 runnable demo programs
├── pdfs/                      # Tiny sample PDFs for the examples
└── CMakeLists.txt
```

## API Reference
Aspose.PDF FOSS for C++ exposes 245 public types, listed in the table below; curated member detail for the
most-used entry points follows below it.

<details>
<summary>View the Public API Surface</summary>

### Aspose

| Class | Description |
|---|---|
| `AlignmentType` | Class with 4 methods. |
| `Annotation` | Class with 36 methods. |
| `AnnotationCollection` | Class with 11 methods. |
| `AnnotationSelector` | Class with 35 methods and 1 property. |
| `Artifact` | Class with 14 methods. |
| `ArtifactCollection` | Class with 7 methods and 1 property. |
| `BarcodeField` | Class with 6 methods. |
| `BaseParagraph` | Class with 23 methods and 1 property. |
| `BitmapInfo` | BitmapInfo enables creation of raw bitmap images with specified pixel format, width, height, and pixel data, supporting image handling without external dependencies. |
| `BleedMarkAnnotation` | BleedMarkAnnotation.Accept(visitor) implements the visitor pattern, allowing external visitor objects to process the annotation without exposing its internal structure. |
| `BmpDevice` | Class with 1 method. |
| `Bookmark` | Class with 35 methods. |
| `Bookmarks` | Bookmarks can be organized hierarchically; use Bookmark.ChildItem() or Bookmark.ChildItems() to access nested Bookmarks and set properties such as Action, Destination, and display flags like BoldFlag and ItalicFlag. |
| `Border` | Border appearance can be customized by setting its Width, Style, Effect, EffectIntensity, and corner radii via the Border class methods. |
| `BorderInfo` | BorderInfo provides getters and setters for each side’s GraphInfo via Left(), Right(), Top(), Bottom() and a RoundedBorderRadius property for rounded corners. |
| `ButtonField` | Class with 11 methods. |
| `CaretAnnotation` | Class with 5 methods. |
| `Cell` | Class with 27 methods. |
| `Cells` | Class with 9 methods. |
| `Characteristics` | Class with 3 methods. |
| `CheckboxField` | **CheckboxField** enables creation of interactive check‑box form fields, with methods to set style, active state, checked flag, and export value. |
| `ChoiceField` | Class with 14 methods. |
| `Circle` | Class with 7 methods. |
| `CircleAnnotation` | CircleAnnotation lets developers add circular annotation objects to a PDF page and process them via the visitor pattern. |
| `Color` | The Color class offers a full set of predefined color factories (e.g., Color::Blue(), Color::Black()) and methods to create custom colors from ARGB or RGB components, enabling consistent color handling in PDF content. |
| `ColorBarAnnotation` | Class with 3 methods. |
| `ComboBoxField` | Class with 5 methods. |
| `CommonFigureAnnotation` | CommonFigureAnnotation lets developers define figure annotations by setting an interior colour and a rectangular frame. |
| `CornerPrinterMarkAnnotation` | Class with 2 methods. |
| `DateField` | Class with 4 methods. |
| `DefaultAppearance` | Class with 8 methods. |
| `Device` | The Device base class provides a virtual destructor, ensuring proper cleanup of derived raster‑device objects such as PngDevice or JpegDevice. |
| `DocMDPSignature` | Class with 1 method. |
| `Document` | Document metadata can be read via `Document.Info()` and the accessor methods `Title()`, `Author()`, `Creator()`, `Producer()`, `Subject()`, and `Keywords()`. |
| `DocumentDevice` | Class with 4 methods. |
| `DocumentInfo` | Class with 24 methods and 1 property. |
| `DocumentPrivilege` | DocumentPrivilege lets developers query and modify PDF permission flags such as printing, copying, and form filling. |
| `Ellipse` | Class with 9 methods. |
| `EmbeddedFileCollection` | EmbeddedFileCollection provides Count() to retrieve the total number of embedded files and Keys() to obtain a list of their identifiers. |
| `Encoding` | Encoding enum lists the standard PDF character encodings that can be selected for text extraction and output. |
| `ExplicitDestination` | Class with 3 methods. |
| `ExternalSignature` | Class in the PDF C++ API. |
| `Facade` | `Facade.BindPdf` overloads accept either a file path string (srcFile) or an existing `Aspose::Pdf::Document` (srcDoc) to load PDF content. |
| `Field` | Field.Recalculate() recomputes the value of a form field and returns true on success. |
| `FileAttachmentAnnotation` | FileAttachmentAnnotation.File() gets or sets the attached file via a FileSpecification object, allowing embedding of external resources in a PDF. |
| `FileSelectBoxField` | Class with 1 method. |
| `FileSpecification` | FileSpecification objects allow setting metadata for embedded files, including MIME type, description, Unicode name, and compression via the Encoding property. |
| `FitBExplicitDestination` | Class with 1 method. |
| `FitBHExplicitDestination` | Class with 2 methods. |
| `FitBVExplicitDestination` | Class with 2 methods. |
| `FitExplicitDestination` | Class with 1 method. |
| `FitHExplicitDestination` | Class with 2 methods. |
| `FitRExplicitDestination` | Class with 5 methods. |
| `FitVExplicitDestination` | Class with 2 methods. |
| `FloatingBox` | FloatingBox.Width() returns the current width of the box as a double, and FloatingBox.Width(value) sets a new width. |
| `Font` | The Font class lets developers query whether a font is embedded in the PDF and whether it is subsetted, enabling compliance checks for PDF/A. |
| `FontRepository` | Class with 2 methods. |
| `Form` | Form text box fields can have a barcode added programmatically by calling `AddBarcode(code)` on a `TextBoxField` instance. |
| `FormEditor` | FormEditor class allows programmatic creation, modification, and removal of AcroForm fields within a PDF document. |
| `FormFieldFacade` | Class with 30 methods and 26 properties. |
| `FreeTextAnnotation` | Class with 23 methods. |
| `GoToAction` | Class with 4 methods. |
| `GoToURIAction` | Class with 4 methods. |
| `Graph` | Class with 16 methods. |
| `GraphInfo` | GraphInfo class encapsulates drawing attributes such as line width, colour, dash pattern, and geometric transformations for vector graphics. |
| `HighlightAnnotation` | Class with 1 method. |
| `Hyperlink` | Class with 6 methods and 1 property. |
| `IconFit` | IconFit allows fine‑grained control of form field scaling; developers can set ScalingReason, ScalingMode, and leftover margins before rendering. |
| `ImageDevice` | ImageDevice.GetBitmap(page) returns a BitmapInfo object that contains the rasterised image of the specified page. |
| `InkAnnotation` | InkAnnotation represents free‑hand ink strokes; its InkList property holds a StrokeList that can be read or replaced. |
| `JavascriptAction` | JavascriptAction encapsulates a JavaScript snippet attached to PDF objects; the script can be retrieved or updated via Script() getter/setter. |
| `JpegDevice` | Class with 1 method. |
| `Line` | Class with 3 methods. |
| `LineAnnotation` | Class with 25 methods. |
| `LinkAnnotation` | LinkAnnotation enables clickable areas in a PDF that can trigger a PdfAction or navigate to a named destination. |
| `ListBoxField` | Class with 3 methods. |
| `LoadOptions` | Class with 3 methods. |
| `MarginInfo` | MarginInfo allows precise control of page margins with double-precision getters and setters for left, right, top, and bottom values. |
| `Margins` | Margins provides getters and setters for the four page margin values (Left, Right, Top, Bottom). |
| `MarkupAnnotation` | MarkupAnnotation provides methods to set review state, opacity, title, and rich text for comment‑type annotations. |
| `Metadata` | Metadata class implements a dictionary-like interface with Add(key, value), Remove(key), and TryGetValue(key, value) for managing XMP metadata entries. |
| `MovieAnnotation` | MovieAnnotation lets you embed a video file in a PDF, with properties for title, poster flag, aspect ratio, and rotation. |
| `NamedAction` | Class with 3 methods. |
| `NamedDestination` | NamedDestination provides Name() to obtain the destination’s string identifier and ToString() for a human‑readable representation. |
| `NamedDestinationCollection` | Class with 6 methods and 1 property. |
| `NumberField` | Class with 3 methods. |
| `Option` | Class with 8 methods. |
| `OptionCollection` | Class with 9 methods. |
| `OutlineCollection` | OutlineCollection represents the document’s bookmark tree, enabling hierarchical navigation of PDF content. |
| `OutlineItemCollection` | Class with 18 methods. |
| `Outlines` | Class with 12 methods. |
| `PKCS1` | Class with 1 method. |
| `PKCS7` | Class with 1 method. |
| `PKCS7Detached` | Class with 1 method. |
| `Page` | Page labels (e.g., Roman numerals, custom prefixes) are managed through PageLabel and PageLabelCollection classes. |
| `PageCollection` | The PageCollection class provides methods to add a new blank page, insert a page at a specific position, and delete pages by number or range. |
| `PageDevice` | PageDevice.Process(page, outputFileName) can render a page directly to a file path. |
| `PageInformationAnnotation` | Class with 1 method. |
| `PageLabel` | PageLabel.StartingValue() gets or sets the numeric start for a page label sequence. |
| `PageLabelCollection` | PageLabelCollection.GetLabel(pageIndex) retrieves the PageLabel assigned to a specific page. |
| `PageSize` | PageSize.Width() and Height() get or set the page dimensions, while IsLandscape() indicates orientation. |
| `Paragraphs` | Paragraphs.Add(paragraph) inserts a new paragraph at the end of a collection, while Insert(index, paragraph) inserts a paragraph at a specific position. |
| `PasswordBoxField` | PasswordBoxField can be instantiated with its default constructor to create a password input field for PDF forms. |
| `PdfAction` | PdfAction.GetECMAScriptString() returns the JavaScript code attached to a PDF action, enabling inspection or modification of interactive scripts. |
| `PdfAnnotationEditor` | PdfAnnotationEditor can import annotations from FDF or XFDF files and flatten them into the page content, removing interactive elements. |
| `PdfBookmarkEditor` | PdfBookmarkEditor.CreateBookmarkOfPage(title, pageNumber) adds a new bookmark that points to the specified page. |
| `PdfContentEditor` | PdfContentEditor.ReplaceText(srcText, destText) searches the entire document and replaces matching strings, returning true when at least one replacement occurs. |
| `PdfConverter` | The PdfConverter class enables developers to rasterize PDF pages into multi‑page TIFF images using a single method call. |
| `PdfExtractor` | PdfExtractor extracts text by calling ExtractText() and then GetText(outputFile) to write the extracted plain‑text to a file. |
| `PdfFileEditor` | PdfFileEditor offers high‑level file manipulation operations such as concatenation, splitting, and page extraction without requiring a full Document load. |
| `PdfFileInfo` | PdfFileInfo provides getters and setters for standard metadata fields such as Author, Creator, and custom keys via GetMetaInfo(name) and SetMetaInfo(name, value). |
| `PdfFileSecurity` | Class with 20 methods. |
| `PdfFileSignature` | Class with 41 methods. |
| `PdfFileStamp` | Class with 26 methods and 8 properties. |
| `PdfPageEditor` | Class with 28 methods and 16 properties. |
| `PdfXmpMetadata` | Class with 15 methods. |
| `PngDevice` | Class with 3 methods. |
| `Point` | Point.X() and Point.Y() retrieve the X and Y coordinates of a point, while the overloads set new coordinate values. |
| `PolyAnnotation` | Class with 11 methods. |
| `PolygonAnnotation` | Class with 1 method. |
| `PolylineAnnotation` | PolylineAnnotation.Accept(visitor) enables a visitor object to process the annotation according to the Visitor pattern. |
| `PopupAnnotation` | Class with 5 methods. |
| `Position` | The Position class provides XIndent and YIndent getters and setters to fine‑tune the horizontal and vertical offset of annotations. |
| `PrinterMarkAnnotation` | PrinterMarkAnnotation can insert printer marks such as trim, bleed, registration, or colour bars into an entire document or a single page via AddPrinterMarks. |
| `RadioButtonField` | Class with 7 methods. |
| `RadioButtonOptionField` | RadioButtonOptionField represents a single option in a radio‑button group, exposing OptionName() and Style() accessors. |
| `Rectangle-Aspose_Pdf_Drawing` | Class with 11 methods. |
| `Rectangle-Aspose_Pdf` | Class with 28 methods. |
| `RedactionAnnotation` | RedactionAnnotation lets you permanently remove content while optionally overlaying custom text, fill colour, border colour and font size. |
| `RegistrationMarkAnnotation` | Class with 3 methods. |
| `RenderingOptions` | Class with 26 methods. |
| `Resolution` | Resolution stores horizontal and vertical DPI via X() and Y() getters and setters. |
| `Resources` | Class with 3 methods and 1 property. |
| `RichMediaAnnotation` | RichMediaAnnotation enables embedding of Flash or other rich media with activation events and custom variables. |
| `RichTextBoxField` | RichTextBoxField provides a form field that stores rich text with styling, justification, and formatted value. |
| `Row` | Class with 23 methods. |
| `Rows` | Rows and Row classes provide a table model for building PDF tables with per‑cell styling, borders, and padding. |
| `SaveableFacade` | SaveableFacade offers a simple interface to persist PDF objects to a file path via Save(destFile). |
| `ScreenAnnotation` | ScreenAnnotation allows getting and setting the annotation title through Title() getter and Title(value) setter. |
| `Shape` | Shape represents vector graphics and offers a GraphInfo property for low‑level shape data and a CheckBounds method to verify fitting within a container. |
| `Signature` | Signature objects allow creation and verification of detached PKCS#7 signatures on PDF documents. |
| `SignatureCustomAppearance` | SignatureCustomAppearance lets developers customize the visual appearance of a digital signature, including foreground image flag, font family, font size, foreground and background colors, and visibility of contact info, reason, and location. |
| `SignatureField` | Class with 2 methods. |
| `SignatureName` | SignatureName.HasSignature() returns true if the PDF contains a detached PKCS#7 signature, and ToString() provides a textual representation of the signature name. |
| `SoundAnnotation` | Class with 3 methods. |
| `SquareAnnotation` | Class with 1 method. |
| `SquigglyAnnotation` | Class with 1 method. |
| `StampAnnotation` | Class with 5 methods. |
| `StrikeOutAnnotation` | Class with 1 method. |
| `SubmitFormAction` | Class with 5 methods. |
| `SvgLoadOptions` | SvgLoadOptions allows SVG files to be imported with optional page‑size adjustment via the AdjustPageSize property. |
| `Table` | The Table class lets developers construct PDF tables with full control over rows, column widths, borders, cell padding, and default text state. |
| `TextAbsorber` | Class with 6 methods and 1 property. |
| `TextAnnotation` | TextAnnotation supports opening a sticky‑note annotation with Open() and setting its icon via Icon() and Icon(value). |
| `TextBoxField` | Class with 15 methods. |
| `TextBuilder` | Class with 2 methods. |
| `TextDevice` | TextDevice lets developers set the character encoding used during text extraction via SetEncoding(encoding) and retrieve the current encoding with GetEncoding(). |
| `TextFragment` | Class with 7 methods. |
| `TextFragmentAbsorber` | TextFragmentAbsorber extracts positioned text fragments together with font, size, and colour information. |
| `TextFragmentCollection` | Class with 2 methods. |
| `TextFragmentState` | Class with 1 method. |
| `TextMarkupAnnotation` | Class with 4 methods. |
| `TextParagraph` | Class with 18 methods. |
| `TextState` | The TextState class provides getters and setters for font, font size, foreground/background/stroking colors, and text decorations such as underline, strike‑out, subscript, and superscript. |
| `TextStyle` | Class with 9 methods. |
| `TiffDevice` | Class with 11 methods. |
| `TiffSettings` | Class with 13 methods. |
| `TrimMarkAnnotation` | TrimMarkAnnotation and UnderlineAnnotation both support the visitor pattern via an Accept method that forwards the annotation to a visitor object. |
| `UnderlineAnnotation` | Class with 1 method. |
| `VerticalAlignmentType` | VerticalAlignmentType offers static factory methods Top(), Center(), and Bottom() to obtain alignment objects, and ToString() to obtain their textual representation. |
| `WatermarkAnnotation` | WatermarkAnnotation enables adding a visual watermark to a PDF page and lets developers control its transparency. |
| `WatermarkArtifact` | Class in the PDF C++ API. |
| `WidgetAnnotation` | WidgetAnnotation provides access to AcroForm field attributes such as ReadOnly, Required, Exportable, and DefaultAppearance. |
| `XFA` | XFA provides access to XML‑based XFA form data; calling FieldNames() yields a list of all field identifiers present in the XFA document. |
| `XImage` | XImage exposes the pixel dimensions of an image via Width() and Height() methods. |
| `XImageCollection` | XImageCollection manages multiple XImage objects, providing Add, Replace, Delete, and Clear operations. |
| `XYZExplicitDestination` | **XYZExplicitDestination** supplies the three components of a PDF destination: **Left()**, **Top()**, and **Zoom()**, each returning a double value. |
| `XmpValue` | XmpValue offers conversion helpers such as ToString(), ToInteger(), ToDouble(), and ToArray() to retrieve typed XMP metadata values. |

#### Enumerations

| Class | Description |
|---|---|
| `AFRelationship` | AFRelationship enum values (Source, Data, Alternative, Supplement, Unspecified, EncryptedPayload, None) allow developers to specify the nature of an embedded file relationship within a PDF. |
| `Algorithm` | Enum with 2 members. |
| `AnnotationFlags` | AnnotationFlags enum includes a Locked flag that, when set, prevents further modifications to the annotation's properties. |
| `AnnotationState` | AnnotationState enum defines the possible lifecycle states of an annotation, including Marked, Unmarked, Accepted, Rejected, Cancelled, Completed, and None. |
| `AnnotationStateModel` | Enum with 3 members. |
| `AnnotationType` | Enum with 33 members. |
| `AutoRotateMode` | The AutoRotateMode enum lets developers specify how pages should be automatically rotated during rendering, with options None, ClockWise, and AntiClockWise. |
| `BlendingColorSpace` | BlendingColorSpace enum lets developers choose how colour values are blended when rendering PDF content, offering options such as Auto, DeviceRGB, and DeviceCMYK. |
| `BorderEffect` | BorderEffect enum provides visual border styles, with values None and Cloudy, for use in annotation appearance. |
| `BorderSide` | Enum with 7 members. |
| `BorderStyle` | BorderStyle enum provides five visual styles (Solid, Dashed, Beveled, Inset, Underline) for drawing annotation borders. |
| `BoxStyle` | Enum with 6 members. |
| `CapStyle` | Enum with 2 members. |
| `CaptionPosition` | Enum with 2 members. |
| `CaretSymbol` | CaretSymbol enum (None, Paragraph) specifies whether a caret is rendered as a simple marker or as a paragraph break during text extraction. |
| `ColorDepth` | Enum with 5 members. |
| `ColorsOfCMYK` | Enum with 4 members. |
| `CompressionType` | CompressionType enum lists the image compression algorithms (LZW, CCITT4, CCITT3, RLE, None) that the library can apply to PDF streams. |
| `CryptoAlgorithm` | Enum with 4 members. |
| `DataType` | Enum with 6 members. |
| `DefaultMetadataProperties` | DefaultMetadataProperties enum enumerates the standard metadata fields (Advisory, BaseURL, CreateDate, CreatorTool, Identifier, MetadataDate, ModifyDate, Nickname, Thumbnails) that can be accessed via the library’s metadata API. |
| `DocMDPAccessPermissions` | The DocMDPAccessPermissions enum defines the allowed modifications on a signed PDF: NoChanges prevents any edits, FillingInForms allows form filling, and AnnotationModification permits annotation changes. |
| `EncodingType` | Enum with 7 members. |
| `ExplicitDestinationType` | Enum with 8 members. |
| `FieldType` | FieldType enum defines the supported AcroForm field types such as Text, CheckBox, Radio, and Signature, allowing developers to create appropriate form fields in PDFs. |
| `FileEncoding` | Enum with 2 members. |
| `FileIcon` | Enum with 4 members. |
| `FontStyle` | FontStyle enum enumerates the standard 14 PDF fonts and their common styles, enabling selection of Courier, Helvetica, TimesRoman, Symbol, and their bold/oblique variants. |
| `FormPresentationMode` | Enum with 2 members. |
| `FormType` | Enum with 3 members. |
| `FreeTextIntent` | Enum with 4 members. |
| `HighlightingMode` | HighlightingMode enum defines visual styles for text‑highlight annotations, including None, Invert, Outline, Push, and Toggle. |
| `HorizontalAlignment` | Enum with 6 members. |
| `IconCaptionPosition` | Enum with 7 members. |
| `ImageMergeMode` | ImageMergeMode enum allows merging multiple images vertically, horizontally, or centering them when composing a single output. |
| `Justification` | Enum with 3 members. |
| `KeySize` | KeySize enum defines the supported encryption key lengths (40, 128, 256 bits) for PDF security operations. |
| `LineEnding` | Enum with 10 members. |
| `LineIntent` | LineIntent enum distinguishes between undefined lines, arrowed lines, and dimension lines for line annotations. |
| `NumberingStyle` | Enum with 6 members. |
| `PageCoordinateType` | PageCoordinateType enum values MediaBox and CropBox let developers choose which page rectangle is used for coordinate calculations. |
| `PasswordType` | Enum with 4 members. |
| `PdfFormat` | Enum with 27 members. |
| `Permissions` | Enum with 8 members. |
| `PolyIntent` | Enum with 4 members. |
| `PositioningMode` | Enum with 3 members. |
| `PredefinedAction` | Enum with 71 members. |
| `PrinterMarkCornerPosition` | Enum with 4 members. |
| `PrinterMarkSidePosition` | Enum with 4 members. |
| `PrinterMarksKind` | Enum with 7 members. |
| `PropertyFlag` | PropertyFlag enum defines the bit flags ReadOnly, Required, NoExport, and InvalidFlag for use with form‑field property settings. |
| `ReplyType` | ReplyType enum distinguishes between Reply, Group, and Undefined reply categories. |
| `RichTextFontStyles` | Enum with 4 members. |
| `Rotation` | Rotation enum provides four orientation values: None, on90, on180, on270. |
| `ScalingMode` | ScalingMode enum defines Proportional and Anamorphic scaling options for image transformations. |
| `ScalingReason` | ScalingReason enum indicates when scaling should be applied: Always, IconIsBigger, IconIsSmaller, or Never. |
| `ShapeType` | ShapeType enum (None, Landscape, Portrait) indicates the orientation of vector shapes when they are added to a PDF page. |
| `SoundIcon` | Enum with 2 members. |
| `StampIcon` | Enum with 14 members. |
| `StampType` | Enum with 2 members. |
| `SubjectNameElements` | Enum with 7 members. |
| `SubmitFormFlag` | Enum with 6 members. |
| `Symbology` | Enum with 3 members. |
| `TextAlignment` | TextAlignment enum provides Left, Center, and Right values for horizontal text alignment within a Cell. |
| `TextIcon` | TextIcon enum supplies a set of standard glyph identifiers (e.g., Note, Comment, Key) that can be used to specify the visual icon for a text annotation. |
| `VerticalAlignment` | Enum with 4 members. |
| `WordWrapMode` | WordWrapMode enum defines two text wrapping strategies: Default and ByWords. |

#### Detailed Member Reference

### Documents and Pages

- `Document` — `Document()` (from scratch), `Document(path)`, `Document(path, password)`
  - `Pages() -> PageCollection` (1-based indexer), `Info() -> DocumentInfo`, `Form() -> Forms::Form`, `Outlines()`, `EmbeddedFiles()`
  - `Save(path)`, `SetTitle(value)`
  - `Encrypt(user, owner, permissions, algorithm)` / `Decrypt()`, `IsEncrypted()`
- `Page` — `SetPageSize(width, height)`, `Background(color)`, `Paragraphs()`, `Annotations()`, `Artifacts()`, `AddImage(bytes, rect)`
- `PageCollection` — `Add()`, `Insert(index)`, `Delete(pageNumber)`, `Count()`

### Text Extraction and Building

- `Text::TextAbsorber` — `Visit(Document)` / `Visit(Page)`, `Text() -> string`
- `Text::TextFragmentAbsorber` — `TextFragments() -> TextFragmentCollection`
- `Text::TextBuilder(page)` — `AppendText(fragment)`, `AppendParagraph(paragraph)`
- `Text::TextFragment`, `Text::TextParagraph`, `Text::TextState` (font, size, colours, decorations)
- `FontRepository::FindFont(name)`

### Rendering Devices

- `PngDevice`, `JpegDevice`, `BmpDevice`, `TiffDevice` — each `Process(page, ostream)`; `TiffDevice` also accepts `TiffSettings` for palettised output
- `Resolution` — horizontal/vertical DPI
- `DocumentDevice`/`PageDevice` — base rendering surfaces

### Tables and Vector Graphics

- `Table` — `Rows()`, `ColumnWidths(value)`, `Border(value)`, `DefaultCellBorder(value)`, `BackgroundColor`, `DefaultCellTextState`, `DefaultCellPadding`
- `Row`/`Cell` — `Cells().Add(text)`, `Cell::ColSpan`, `BackgroundColor`, `BackgroundImage`, `DefaultCellTextState` (font, size, colour), `Cell::Alignment`, `Row::VerticalAlignment`
- `Drawing::Graph(width, height)` — `Shapes()` holding `Line`, `Rectangle` (`RoundedCornerRadius`), `Circle`, `Ellipse`, each styled by a `GraphInfo` (`Color`, `LineWidth`, `DashArray`, `FillColor`); `ZIndex(-1)` paints under the page text
- `Color::PatternColorSpace` — `Drawing::GradientAxialShading` / `GradientRadialShading` (`StartColor`, `EndColor`, `Start`, `End`, radii) as a gradient fill; `Color::FromArgb(alpha, r, g, b)` for translucent fills
- `FloatingBox` — `BackgroundColor`, `Border` (with `RoundedBorderRadius`), `Margin` placement
- `WatermarkArtifact` — configured via the inherited `Artifact` surface (`SetTextAndState`, `SetImage`, `Position`, `Rotation`, `Opacity`, `IsBackground`)

### Annotations and Actions

- `Annotation`/`AnnotationCollection` — base type and per-page collection
- Concrete subtypes: `HighlightAnnotation`, `TextAnnotation`, `FreeTextAnnotation`, `StampAnnotation`, `LinkAnnotation`, `InkAnnotation`, `RedactionAnnotation`, `RichMediaAnnotation` (`SetContent`, `SetPoster`, `CustomPlayer`), printer's marks, and more
- `PdfAction`, `GoToAction`, `GoToURIAction`, `NamedAction`, `JavascriptAction`, `SubmitFormAction`

### Forms (AcroForm)

- `Forms::Form` — `Document::Form()`, `Add(field, pageNumber)`, `Delete(field)`, `Flatten()`
- `Forms::Field` subtypes — `TextBoxField`, `CheckboxField`, `RadioButtonField`, `ComboBoxField`, `ListBoxField`, `ButtonField`, `DateField`, `NumberField`, `PasswordBoxField`, `FileSelectBoxField`, `RichTextBoxField`, `BarcodeField`

### Outlines, Named Destinations, and Metadata

- `OutlineCollection`/`OutlineItemCollection` — `Title`, `Bold`, `Destination`, `Add`
- `NamedDestinationCollection`, `ExplicitDestination` subtypes (`XYZExplicitDestination`, `FitExplicitDestination`, and more)
- `DocumentInfo` — `Title`/`Author`/`Creator`/`Producer`/`Subject`/`Keywords`, `Add`/`Remove`/`ClearCustomData`
- `Metadata`/`XmpValue` — dictionary-style XMP property access

### Security and Signing

- `CryptoAlgorithm` — `RC4x40`, `RC4x128`, `AESx128`, `AESx256`
- `Permissions` — `[Flags]` enum per ISO 32000-1 §7.6.3.2 Table 22
- `Facades::PdfFileSignature` — `Sign`/`Certify` with a PKCS#12 certificate (RSA or ECDSA), `VerifySignature` (with `Security::ValidationOptions` / `ValidationResult` on `main`), `RemoveSignature(s)`, `GetAccessPermissions`, usage rights, `IsLtvEnabled`
- `Forms::Signature::Verify()` — verifies a signature read from a loaded document's signature field
- `Facades::PdfFileSecurity` — encrypt/decrypt/change passwords, `SetPrivilege`

### Facades (Aspose.Pdf.Facades)

- `Facades::Facade` — base type; `BindPdf` overloads accept a file path or an existing `Document`
- `Facades::PdfConverter` — rasterise a PDF to multi-page TIFF or per-page PNG
- `Facades::PdfExtractor` — `StartPage`/`EndPage`-scoped text extraction
- `Facades::PdfBookmarkEditor` — `CreateBookmarkOfPage(title, pageNumber)`, `ExtractBookmarks`, `ExportBookmarksToXML`/`ImportBookmarksWithXML`, `ExportBookmarksToHtml`
- `Facades::PdfContentEditor` — attachments, `AddDocumentAdditionalAction`, `ChangeViewerPreference` (`ViewerPreference` flags), `ReplaceImage`, `ReplaceText`, stamp delete/hide/show/move
- `Facades::PdfPageEditor` — `Rotation`, `Zoom`, `PageSize`, alignment, `MovePosition`, transitions, `ApplyChanges`
- `Facades::PdfAnnotationEditor` — `ImportAnnotationsFromXfdf`/`ImportAnnotationsFromFdf`, `ImportAnnotations`, `ModifyAnnotations[Author]`, `FlatteningAnnotations`, `DeleteAnnotations`
- `Facades::FormEditor` — field attributes, appearance, limits, combs, scripts, submit buttons
- `Facades::PdfFileEditor` — `Concatenate(files, out)`, `SplitFromFirst`/`SplitToEnd`/`SplitToPages`/`SplitToBulks`, `MakeBooklet`, `MakeNUp`, `AddMargins`, `ResizeContents`, `AddPageBreak`, plus `Try*` non-throwing variants
- `Facades::PdfFileStamp` — `AddHeader(text, margin)`, `AddFooter(text, margin)`, `AddPageNumber(...)`, drawn as real text into each page

</details>

## Documentation & Resources

- **[Getting started guide](https://docs.aspose.org/pdf/cpp/)** — installation, walkthroughs, and feature guides for this library.
- **[How-to guides & FAQ](https://kb.aspose.org/pdf/cpp/)** — task-focused answers for common PDF-processing questions.
- **[Full API reference](https://reference.aspose.org/pdf/cpp/)** — the complete, browsable reference for all 245 public types (the [API Reference](#api-reference) section above covers the essentials).
- **[Contributing guide](CONTRIBUTING.md)** — how to propose changes and the project's coding conventions.
- **[Changelog](CHANGELOG.md)** — what changed in each release.
- Found a bug or have a feature request? [Open an issue](https://github.com/aspose-pdf-foss/Aspose.PDF-FOSS-for-Cpp/issues) on GitHub.

## Scope and Limitations

Aspose.PDF FOSS for C++ is a deliberate subset of the commercial Aspose.PDF for .NET library. A
few boundaries are worth noting:

- Encryption does not protect confidential content. `Document::Encrypt` and `PdfFileSecurity`
  append the encrypted objects as a new revision after the original ones, so the original
  plaintext revision stays in the saved file. The `AESx128` and `AESx256` outputs also omit the
  crypt-filter (`/CF`) dictionary, so qpdf (checked through pikepdf) and this library cannot decrypt them, whereas the
  `RC4x40` and `RC4x128` outputs decrypt in qpdf; `AESx256` writes revision 5 unless the
  five-argument `Document::Encrypt` overload is called with `usePdf20` set to `true`, which writes
  revision 6. Reading works the other way round: files encrypted by qpdf with RC4 or AES open and
  decrypt.
- `Permissions` set via encryption are enforced by the consuming PDF viewer, not by this library
  — the encryption bitfield is written into the file, but the library itself is not a DRM
  mechanism.
- `VerifySignature(name)` checks the signed digest and the signature against the embedded
  certificate; it does not check the certificate's trust or revocation status. On `main`, the
  overload taking `Security::ValidationOptions` also builds the chain to the trust anchors you
  supply (there is no system certificate store) and checks revocation offline from CRLs and OCSP
  responses already at hand — embedded in the signature, stored in the document's `/DSS`, or
  added with `AddCrl` / `AddOcspResponse`; nothing is fetched over the network, and indirect and
  delta CRLs are not supported.
- `Sign` and `Certify` with no certificate — neither on the `Signature` nor through
  `SetCertificate` — sign with a bundled test key instead of failing.
- `XmpValue` models strings, integers, doubles, arrays, structures, and named values; dates,
  `XmpField` values, and raw XML nodes are not modelled, so `IsDateTime`, `IsField`, and `IsRaw`
  always return `false`. Reading structures and named values from an XMP packet is on `main` only:
  in the 26.11 release `IsStructure`, `IsNamedValue`, and `IsNamedValues` return `false` as well.
- In the 26.11 release some methods that are not implemented throw `std::logic_error` naming the
  missing capability instead of silently doing nothing; none remain on `main`.
- Standard-14 font fallback in the 26.11 release covers 12 of the 14 standard fonts (Helvetica,
  Times-Roman, and Courier, four styles each) via bundled Liberation substitutes; `Symbol` and
  `ZapfDingbats` have no bundled fallback there, while on `main` they render through bundled
  DejaVu Sans subsets.

For enterprise features and support, see
[Aspose.PDF for C++ — Enterprise Edition](https://products.aspose.com/pdf/cpp/).

## Development and Testing

```bash
cmake --build build
cd build && ctest
```

A GoogleTest suite covers both the public-API surface and the foundation primitives; GoogleTest
is fetched at configure time and is the only test-time dependency. Public-API bodies under
`src/public/` call directly into foundation primitives under `src/internal/`; foundation
primitives never reach back into the public API.

CI builds and tests every push and pull request via
[`.github/workflows/ci.yml`](.github/workflows/ci.yml); releases (the NuGet package and the
GitHub release archives) are built via
[`.github/workflows/release.yml`](.github/workflows/release.yml), and once a release is published
[`.github/workflows/nuget-publishing.yml`](.github/workflows/nuget-publishing.yml) pushes its
signed NuGet package to nuget.org.

## Third-Party Notices

The compiled library links against nothing but the C++ standard library, and all codecs (TIFF,
JPEG, PNG, and more) are implemented from scratch within the library. It bundles the Liberation
font family (SIL Open Font License 1.1) to provide metrically-compatible substitutes for the
Standard-14 PDF fonts — see
[`src/internal/standard14_outlines.fonts/OFL.txt`](src/internal/standard14_outlines.fonts/OFL.txt).
On `main` it also bundles subsets of DejaVu Sans (Bitstream Vera license, with the DejaVu changes
in the public domain) that stand in for the non-embedded `Symbol` and `ZapfDingbats` fonts.
GoogleTest (BSD 3-Clause) is fetched via CMake `FetchContent` for the test suite only and is not
part of the shipped library. Full detail: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## License

This project is licensed under the [MIT License](LICENSE). The MIT License permits use, copying,
modification, distribution, sublicensing, and commercial use, provided its copyright and
permission notice are retained. The software is provided without warranty.

It bundles metric-compatible Liberation fonts (Sans / Serif / Mono), compiled into the static
library to render the PDF Standard-14 fonts when no embedded or system font is available. These
are licensed under the SIL Open Font License 1.1, which permits bundling with software under any
license — see [`src/internal/standard14_outlines.fonts/OFL.txt`](src/internal/standard14_outlines.fonts/OFL.txt).
The MIT license above covers the library's own code; the NuGet package declares the SPDX
expression `MIT AND OFL-1.1`.

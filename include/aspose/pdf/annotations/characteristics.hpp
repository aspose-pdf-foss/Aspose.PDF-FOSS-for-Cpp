#pragma once

// =============================================================================
// Aspose::Pdf::Annotations::Characteristics — annotation
// presentation-state carrier (background + border colors +
// rotation). Mirrors canonical Aspose.Pdf.Annotations.
// Characteristics (Aspose.PDF 26.4.0).
//
// Canonical Background and Border properties take System.Drawing
// .Color values — both drop automatically via the cpp
// translations.yaml dropped: cascade. Only Rotate (an
// Aspose.Pdf.Rotation enum getter/setter) ships.
// =============================================================================

#include <aspose/pdf/color.hpp>
#include <aspose/pdf/rotation.hpp>

namespace Aspose::Pdf::Annotations {

class Characteristics {
public:
    Characteristics() noexcept = default;

    Aspose::Pdf::Rotation Rotate() const noexcept;
    void Rotate(Aspose::Pdf::Rotation value) noexcept;

    // Canonical Characteristics.Background / Border — a widget's /MK /BG
    // and /BC colours. An empty Color (the default) = none: a new form
    // field then gets the standard white background / black border.
    const Aspose::Pdf::Color& Background() const noexcept;
    void Background(Aspose::Pdf::Color value) noexcept;
    const Aspose::Pdf::Color& Border() const noexcept;
    void Border(Aspose::Pdf::Color value) noexcept;

private:
    Aspose::Pdf::Rotation rotate_ = Aspose::Pdf::Rotation::None;
    Aspose::Pdf::Color background_{};
    Aspose::Pdf::Color border_{};
};

}  // namespace Aspose::Pdf::Annotations

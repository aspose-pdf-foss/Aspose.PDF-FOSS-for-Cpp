#include <aspose/pdf/annotations/characteristics.hpp>

#include <utility>

namespace Aspose::Pdf::Annotations {

Aspose::Pdf::Rotation Characteristics::Rotate() const noexcept {
    return rotate_;
}
void Characteristics::Rotate(Aspose::Pdf::Rotation v) noexcept {
    rotate_ = v;
}

const Aspose::Pdf::Color& Characteristics::Background() const noexcept { return background_; }
void Characteristics::Background(Aspose::Pdf::Color v) noexcept { background_ = std::move(v); }
const Aspose::Pdf::Color& Characteristics::Border() const noexcept { return border_; }
void Characteristics::Border(Aspose::Pdf::Color v) noexcept { border_ = std::move(v); }

}  // namespace Aspose::Pdf::Annotations

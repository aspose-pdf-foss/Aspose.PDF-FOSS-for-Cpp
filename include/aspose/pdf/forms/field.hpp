#pragma once

// =============================================================================
// Aspose::Pdf::Forms::Field — abstract base for AcroForm form
// fields (PDF §12.7.3). Mirrors canonical Aspose.Pdf.Forms.Field
// (Aspose.PDF 26.4.0); extends Aspose::Pdf::Annotations::WidgetAnnotation
// AND interface ICollection<WidgetAnnotation> — a Field IS a
// widget (it carries one default rendition) AND owns the list of
// widget renditions across pages when shared.
//
// Phased drops on this beat (drops.yaml + translations):
//   * CopyTo(Field[], int) — self-referential abstract-array drop
//   * CopyTo(WidgetAnnotation[], int) — abstract-array semantic
//   * GetEnumerator — IEnumerator translations cascade
//   * IsSynchronized + SyncRoot — System.Collections legacy
//   * ExecuteFieldJavaScript(JavascriptAction) — JavascriptAction
//     cascade
//   * ExportValueToJson(Stream, bool) — Stream cascade
//   * ImportValueFromJson(Stream) — Stream cascade
//   * ImportValueFromJson(Stream, string) — Stream cascade
// =============================================================================

#include <cstddef>
#include <string>
#include <vector>

#include <aspose/pdf/annotations/widget_annotation.hpp>
#include <aspose/pdf/point.hpp>
#include <aspose/pdf/rectangle.hpp>

namespace Aspose::Pdf {
class Document;
}

namespace Aspose::Pdf::Forms {

class Form;

class Field : public Aspose::Pdf::Annotations::WidgetAnnotation {
public:
    explicit Field(Aspose::Pdf::Document& doc);

    // ---- Methods ----

    // Recompute this field's value from its calculation script (/AA /C,
    // §12.6.3): Acrobat's AFSimple_Calculate (SUM, AVG, PRD, MIN, MAX over
    // named fields) and simplified field notation (/** BVCALC a + b * 2
    // EVCALC **/: numbers, field names, + - * / and parentheses). Field
    // values that are empty or not numbers count as 0. Returns false when
    // the field has no script, the script is not one of these forms, or a
    // division by zero occurs; the value is then left alone.
    bool Recalculate();

    // The field's calculation script ("" = none). Read from /AA /C on load;
    // a new field's script is written as a JavaScript action at Save.
    const std::string& CalculationScript() const noexcept;
    void CalculationScript(std::string value);

    // Flatten the field into the page content stream. It leaves its
    // form at once; the next Save draws its widgets into their pages and
    // removes the field, keeping the rest of the form interactive. No-op
    // for a field not added to a form.
    void Flatten();

    // Move the field's Rect so its lower-left corner is at
    // `point`. Width/height preserved.
    void SetPosition(Aspose::Pdf::Point point);

    // ---- Properties — naming ----

    const std::string& PartialName() const noexcept;
    void PartialName(std::string value);

    const std::string& AlternateName() const noexcept;
    void AlternateName(std::string value);

    const std::string& MappingName() const noexcept;
    void MappingName(std::string value);

    // ---- Properties — value (string form per PDF spec /V) ----

    const std::string& Value() const noexcept;
    void Value(std::string value);

    // ---- Properties — collection of widget renditions ----

    // Number of widget renditions in this field (1 for a normal
    // field; N for a shared field with N page placements).
    int Count() const noexcept;

    // True iff this field carries multiple widget renditions
    // (Count > 1).
    bool IsGroup() const noexcept;

    // Widget rendition by name (canonical /T entry of each
    // widget). Throws std::out_of_range on miss.
    Aspose::Pdf::Annotations::WidgetAnnotation&
        operator[](const std::string& name);
    // Widget rendition by 0-based index.
    Aspose::Pdf::Annotations::WidgetAnnotation&
        operator[](int index);

    // ---- Properties — placement ----

    // Annotation index on the field's page. AnnotationIndex is
    // 1-based and read/write per canonical.
    int AnnotationIndex() const noexcept;
    void AnnotationIndex(int value) noexcept;

    // Page index this field appears on (1-based). Read-only.
    int PageIndex() const noexcept;

    // True iff the field has multiple widget renditions sharing
    // the same field name (PDF §12.7.3.2 — kids array on a non-
    // terminal field).
    bool IsSharedField() const noexcept;
    void IsSharedField(bool value) noexcept;

    bool FitIntoRectangle() const noexcept;
    void FitIntoRectangle(bool value) noexcept;

    double MaxFontSize() const noexcept;
    void MaxFontSize(double value) noexcept;

    double MinFontSize() const noexcept;
    void MinFontSize(double value) noexcept;

    int TabOrder() const noexcept;
    void TabOrder(int value) noexcept;

protected:
    Field() noexcept = default;

    // True when this field was read from the document's /AcroForm.
    bool IsLoadedField() const noexcept;
    // Loaded field: queue one more widget for Save (`state` = its
    // on-state name for a check box option, empty for the field's own).
    void AddLoadedPlace(int page, Aspose::Pdf::Rectangle rect, std::string state);

    friend class TextBoxField;

private:
    std::string partial_name_;
    std::string alternate_name_;
    std::string mapping_name_;
    std::string value_;
    int annotation_index_ = 1;
    int page_index_ = 1;
    bool is_shared_field_ = false;
    bool fit_into_rectangle_ = false;
    double max_font_size_ = 0.0;
    double min_font_size_ = 0.0;
    int tab_order_ = 0;
    std::string calculation_script_;

    // Owned widget renditions when the field is shared across
    // pages. The "default" rendition is always this Field itself
    // (Field IS a WidgetAnnotation); kids beyond that are stored
    // here as non-owning pointers. v1 doesn't yet expose Add for
    // these — the storage is in place for the F8 save-through
    // beat to populate.
    std::vector<Aspose::Pdf::Annotations::WidgetAnnotation*> kids_;

    // The form this field was added to (set by Form::Add and on load);
    // Flatten() hands the field to it.
    friend class Form;
    friend class Aspose::Pdf::Document;
    Form* owner_form_ = nullptr;
};

}  // namespace Aspose::Pdf::Forms

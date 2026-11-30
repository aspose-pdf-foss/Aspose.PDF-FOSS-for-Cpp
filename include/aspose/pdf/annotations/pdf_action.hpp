#pragma once

// =============================================================================
// Aspose::Pdf::Annotations::PdfAction — abstract base of the action hierarchy.
// Mirrors canonical Aspose.Pdf.Annotations.PdfAction (Aspose.PDF 26.4.0):
// PdfAction is itself an IAppointment. Concrete actions: GoToURIAction
// (URI hyperlink), GoToAction (in-document navigation).
//
// Phased drops (drops.yaml cpp track):
//   * Next (ActionCollection) — action-chaining collection deferred
// =============================================================================

#include <memory>
#include <string>

#include <aspose/pdf/annotations/i_appointment.hpp>

namespace Aspose::Pdf {
class OutlineItemCollection;
}  // namespace Aspose::Pdf

namespace Aspose::Pdf::Annotations {

class PdfAction : public IAppointment {
public:
    ~PdfAction() override = default;

    // Canonical PdfAction.GetECMAScriptString() — JavaScript that performs
    // the action in a viewer (Acrobat JavaScript API): the script of a
    // JavascriptAction, app.launchURL for a URI, this.pageNum /
    // this.gotoNamedDest for a go-to, app.execMenuItem for a named action,
    // this.submitForm for a submit. Empty when there is no equivalent.
    virtual std::string GetECMAScriptString() const;

    // IAppointment — default action text form. Concrete actions refine this.
    std::string ToString() const override;

protected:
    PdfAction() = default;

    // Internal polymorphic copy used by PdfAction-typed properties
    // (LinkAnnotation::Action). Concrete actions implement this; the
    // IAppointment clone hook is satisfied by forwarding to it.
    virtual std::unique_ptr<PdfAction> CloneAction() const = 0;

    std::unique_ptr<IAppointment> CloneAppointment() const override;

    friend class LinkAnnotation;
    friend class Aspose::Pdf::OutlineItemCollection;
};

}  // namespace Aspose::Pdf::Annotations

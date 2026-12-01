#pragma once

// foundation/icc — CIE-based colour management for the renderer (§8.6.5):
// ICC profiles (ICC.1:2001-04 v2 and ICC.1:2010 v4) for /ICCBased colour
// spaces, plus the calibrated /CalGray and /CalRGB spaces.
//
// Every conversion goes through the D50 profile connection space and ends
// in sRGB with the relative colorimetric intent (the PDF default): source
// white maps to sRGB white via a Bradford adaptation.
//
// Supported profile shapes: matrix/TRC (RGB, gray), lut8 (mft1), lut16
// (mft2) and lutAtoB (mAB ) transforms, curv and para curves, an XYZ or
// Lab PCS, any input colour space with 1..8 channels. Absolute
// colorimetric, black point compensation and the v4 floating-point D2Bx
// tags are not implemented.

#include <array>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>

#include "colorspace.hpp"

namespace foundation::icc {

using Xyz = std::array<double, 3>;

// The D50 PCS illuminant (ICC.1 §7.2.16), as encoded in s15Fixed16.
inline constexpr Xyz kD50{0.9642, 1.0, 0.8249};

// Bradford chromatic adaptation of `xyz` from illuminant `from` to D50.
Xyz AdaptToD50(const Xyz& xyz, const Xyz& from);

// D50-relative XYZ to gamma-encoded sRGB, clamped to [0, 1].
colorspace::ColorRgb D50XyzToSrgb(const Xyz& xyz);

// CIE L*a*b* relative to `white` to XYZ relative to the same white.
Xyz LabToXyz(double L, double a, double b, const Xyz& white);

// Rendering intents (ICC.1 §7.2.15); each selects the A2B<intent> tag.
enum class Intent { Perceptual = 0, RelativeColorimetric = 1, Saturation = 2, AbsoluteColorimetric = 3 };

class Profile {
public:
    // nullptr when the profile is malformed or uses a shape this code does
    // not evaluate.
    static std::shared_ptr<const Profile> Parse(std::span<const std::byte> data,
                                                Intent intent = Intent::RelativeColorimetric);
    // Parse with the default intent through a small process-wide cache
    // keyed by the profile bytes (a page sets the same profile many times).
    static std::shared_ptr<const Profile> ParseCached(std::span<const std::byte> data);
    virtual ~Profile() = default;

    // Number of input channels (the profile's data colour space).
    virtual int Components() const = 0;

    // Input channels normalised to [0, 1] (for a Lab-space profile:
    // L/100, (a+128)/255, (b+128)/255) to D50-relative PCS XYZ.
    virtual Xyz ToXyz(std::span<const double> in) const = 0;

    colorspace::ColorRgb ToSrgb(std::span<const double> in) const { return D50XyzToSrgb(ToXyz(in)); }
};

// [/CalGray dict] and [/CalRGB dict] (§8.6.5.2, §8.6.5.3). /BlackPoint is
// ignored (no black point compensation).
struct CalGray {
    Xyz white{0.9505, 1.0, 1.089};
    double gamma = 1.0;
    colorspace::ColorRgb ToSrgb(double a) const;
};

struct CalRgb {
    Xyz white{0.9505, 1.0, 1.089};
    std::array<double, 3> gamma{1.0, 1.0, 1.0};
    std::array<double, 9> matrix{1, 0, 0, 0, 1, 0, 0, 0, 1};  // XA YA ZA XB YB ZB XC YC ZC
    colorspace::ColorRgb ToSrgb(std::span<const double> abc) const;
};

}  // namespace foundation::icc

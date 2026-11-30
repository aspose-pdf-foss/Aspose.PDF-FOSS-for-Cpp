#pragma once

// foundation/shading — PDF functions (§7.10), colour spaces as far as
// the renderer needs them to turn component values into sRGB (§8.6), and
// smooth shadings of every type (§8.7.4.5): function-based (1), axial
// (2), radial (3), free-form and lattice-form Gouraud triangle meshes
// (4, 5), Coons and tensor-product patch meshes (6, 7).

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "colorspace.hpp"
#include "objects.hpp"
#include "rasterizer.hpp"
#include "transform.hpp"

namespace foundation::shading {

// Access to the document's objects: indirect-reference resolution and
// stream decoding (filters applied).
struct Context {
    std::function<const objects::Value*(const objects::Value&)> resolve;
    std::function<std::vector<std::byte>(const objects::Stream&)> decode;
};

// A PDF function of any type (0 sampled, 2 exponential, 3 stitching,
// 4 PostScript calculator), or an array of 1-output functions.
class Function {
public:
    // nullptr when the value is not a function this code can evaluate.
    static std::shared_ptr<const Function> Load(const Context& ctx, const objects::Value& v);
    virtual ~Function() = default;
    virtual std::vector<double> Eval(std::span<const double> in) const = 0;
    std::vector<double> Eval1(double t) const { return Eval(std::span<const double>(&t, 1)); }
};

// A colour space that maps component values to sRGB.
class ColorSpace {
public:
    // `v` is a colour-space name or array (Device*, CalGray, CalRGB, Lab,
    // ICCBased, Indexed, Separation, DeviceN). nullptr when unknown.
    static std::shared_ptr<const ColorSpace> Load(const Context& ctx, const objects::Value& v);
    virtual ~ColorSpace() = default;
    virtual int Components() const = 0;
    virtual colorspace::ColorRgb ToRgb(std::span<const double> c) const = 0;
};

// Paint a shading (a shading dictionary or stream) onto `dst`.
// `to_device` maps shading space to device pixels. Only pixels inside
// `bounds` are touched; `coverage(x, y)` (may be empty for "everywhere")
// gives each pixel's coverage in [0, 1], multiplied by `alpha`. With
// `use_background` the shading's /Background paints the pixels the
// shading itself leaves uncovered (shading patterns do this, the `sh`
// operator does not). Returns false for an unsupported or broken
// shading, without painting.
bool Paint(const Context& ctx, const objects::Value& shading, rasterizer::Raster& dst,
           const transform::Matrix& to_device, const rasterizer::ClipRect& bounds,
           const std::function<double(std::uint32_t, std::uint32_t)>& coverage, double alpha,
           bool use_background);

}  // namespace foundation::shading

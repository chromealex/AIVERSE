// Modeling library: sculpt brushes (docs/modeling.md, "Sculpting"). The CPU reference is Fledge
// (engine/fledge/mesh_brush.fdg); GPU twin GpuSculpt.h, catalog modeling.sculpt, Tolerance.
//
// A stroke is a polyline of surface points in node-local coordinates (position, surface normal, pen pressure). It is
// expanded into dabs spaced `spacing * radius` apart (sculptDabs); symmetry mirrors every dab across the chosen local
// planes (x = 0, y = 0, z = 0). Each dab moves the welded vertices of MeshTopology (MeshOps.h) inside its radius:
//   weight w = strength * pressure * (1 - (d / r)^2)^2 * (1 - mask)
//   push / pull : p += n * (-/+ w * r * 0.1)          ("вдавить" / "вытянуть", along the dab's surface normal)
//   smooth      : p += w * (mean(neighbours) - p)   (Jacobi, reads the previous dab's positions)
//   flatten     : p -= n * dot(p - c, n) * w        (towards the dab's tangent plane)
//   mask        : mask = clamp(mask +/- w', 0, 1)   (w' without the (1 - mask) factor; erase subtracts)
//   mask invert / clear: every vertex, mask = 1 - mask / 0
// Mirrored dabs split the mesh at the symmetry planes, so each vertex is moved by exactly one dab of a mirrored set.
// Vertex state is float4 (xyz position, w mask). Authoring geometry, not simulation state: float, tolerance-verified.
#pragma once
#include "MeshOps.h"
#include <cstdint>
#include <string>
#include <vector>

namespace nemi::modeling {

enum class SculptBrush : uint32_t { Draw = 0, Smooth = 1, Flatten = 2, Mask = 3, MaskInvert = 4, MaskClear = 5 };

using SculptDab = fledge::BrushTouch; // strength: already multiplied by pressure
using SculptPoint = fledge::BrushPoint;
struct SculptStroke {
    SculptBrush brush = SculptBrush::Draw;
    float sign = 1, radius = .1f, strength = .5f, spacing = .25f;
    uint32_t symmetry = 0;   // bit 0 x, bit 1 y, bit 2 z
    std::vector<SculptPoint> points;
};

inline constexpr size_t kSculptMaxDabs = 65536;
inline constexpr double kSculptMaxWork = 5e8;   // welded vertices x dabs per sculpt modifier

// Dabs of one stroke in application order: for each placed dab the original, then its mirror images in increasing
// mirror-mask order. Global brushes (mask invert / clear) give one dab and ignore points and symmetry.
inline std::vector<SculptDab> sculptDabs(const SculptStroke& s) {
    return fledge::brushTouches({uint32_t(s.brush), s.sign, s.radius, s.strength, s.spacing, s.symmetry}, s.points);
}

// Packs welded positions with a zero mask.
inline std::vector<render::float4> sculptState(const std::vector<render::float3>& p) {
    std::vector<render::float4> out;
    out.reserve(p.size());
    for (const auto& v : p) out.push_back({v.x, v.y, v.z, 0.f});
    return out;
}

// Applies dabs in order; returns the final state.
inline std::vector<render::float4> sculptApply(const MeshTopology& t, std::vector<render::float4> state, const std::vector<SculptDab>& dabs) {
    fledge::applyBrush(state, t.links(), dabs);
    return state;
}

} // namespace nemi::modeling

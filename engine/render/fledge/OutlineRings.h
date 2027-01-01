#pragma once
// The rings of points around flat outlines that become solid with a bevel. Written in Fledge (outline_shape.fdg).
#include "engine/render/Math3D.h"
#include <cstdint>
#include <vector>

namespace nemi::fledge {

// One contour vertex: point, target (the point inset by the full bevel: along the inward miter, or the shared point of a
// run of edges that the bevel collapses), outward unit normals of the incoming and outgoing edge, smooth = 1 when both
// sides share one averaged normal.
struct OutlineVertex {
    render::float2 point, target, normalIn, normalOut;
    uint32_t smooth = 0;
};
// One profile ring: inset as a fraction t of the bevel (position = point (1 - t) + target t, exact at t = 0 and 1), z,
// and the profile normal as (outward weight a, z weight b), a^2 + b^2 = 1.
struct OutlineRing {
    float inset = 0, z = 0, a = 1, b = 0;
};
struct OutlineRingInputs {
    std::vector<OutlineVertex> vertices;
    std::vector<OutlineRing> rings;
};
struct OutlineRingOut {
    render::float3 position, normalIn, normalOut;
};
OutlineRingOut outlineRingVertex(const OutlineVertex& v, const OutlineRing& r);

} // namespace nemi::fledge

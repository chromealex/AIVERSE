// Shared render-only homogeneous clip rejection. Invalid/ambiguous inputs
// retain geometry; reject only when every corner is outside one plane.
#pragma once
namespace nemi::render {
// The box from x0, y0, z0 to x1, y1, z1. By engine/fledge/ground_rings.fdg.
bool conservativeClipAabbVisible(const double (&xs)[2],
        const double (&ys)[2],const double (&zs)[2],const float* vp,
        bool zeroToOne);
} // namespace nemi::render

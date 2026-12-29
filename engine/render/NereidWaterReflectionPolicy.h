// NEREID: one planar reflection pass must never be sampled at another Y.
// This is render/presentation policy, never a deterministic gameplay input.
#pragma once
namespace nemi::render {
bool sameWaterReflectionPlane(float surfaceY,float planarY,float tolerance=0.025f); // engine/fledge/water_looks.fdg
} // namespace nemi::render

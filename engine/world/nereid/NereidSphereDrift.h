#pragma once
#include "NereidSphereWater.h"

namespace aiverse::lib::nereid {

// Explicit opt-in for kinematic debris. A rigid-body host integrates drag instead.
struct WaterDrifterComponent { bool enabled = true; };
inline void io(Archive& a, WaterDrifterComponent& d) { a(d.enabled); }

// Follow the sampled tangent while preserving radial position. The host supplies
// the shoreline and adjacency policy. No movement for an invalid or dry probe.
template<class Accept>
Vec3 advectSphereCurrent(Vec3 pos, Vec3 center, const SphereWaterSample& water,
                         Fixed dt, Accept&& accept) {
    if (!water.found || dt <= Fixed{} || water.flow == Vec3{}) return pos;
    const Vec3 local = pos - center;
    const Fixed r = local.length();
    if (r <= Fixed{} || r < water.floorRadius || r > water.surfaceRadius ||
        water.floorRadius >= water.surfaceRadius) return pos;
    const Vec3 delta = water.flow * dt;
    if (delta == Vec3{}) return pos;
    const Vec3 moved = local + delta;
    const Fixed length = moved.length();
    if (length <= Fixed{}) return pos;
    // Multiply before dividing to avoid quantizing the scale to a whole Q16 step.
    Vec3 projected = (moved * r) / length;
    // Fixed division truncates toward zero. Remove the residual on the dominant
    // axis so an actor at the waterline cannot sink or leave the sea over time.
    Fixed* axis = fxAbs(projected.x) >= fxAbs(projected.y) ? &projected.x : &projected.y;
    if (fxAbs(projected.z) > fxAbs(*axis)) axis = &projected.z;
    const int sign = axis->raw < 0 ? -1 : 1;
    for (int i = 0; i < 6; ++i) {
        const auto actual = projected.length();
        if (actual == r) break;
        axis->raw += actual < r ? sign : -sign;
    }
    const Vec3 next = center + projected;
    return accept(next) ? next : pos;
}
} // namespace aiverse::lib::nereid

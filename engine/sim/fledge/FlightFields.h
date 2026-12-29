// The fields of a flight in the order of rules_packets.fdg (engine/fledge/Packet.h).
#pragma once
#include "engine/fledge/Packet.h"
#include "engine/sim/ProjectileData.h"

namespace nemi::projectile {
template <class F> void fields(ProjectileFlight& v, F&& f) {
    f(v.enabled, v.homing, v.blockTerrain, v.radius, v.maxDistance, v.lifetime, v.gravity, v.verticalSpeed, v.splitBudget, v.modifiers,
      v.arc, v.arcHeight, v.arcHeightPerDistance);
}
template <class F> void fields(ProjectileModifier& v, F&& f) {
    f(v.kind, v.factor, v.radius, v.angle, v.after, v.count, v.timed);
}
} // namespace nemi::projectile

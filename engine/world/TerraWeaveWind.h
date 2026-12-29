// TerraWeave: PHYSIS-neutral, bounded cosmetic tree sway policy.
// World/environment gameplay provides signed wind and an authoritative tick;
// nothing here is a force, collision change or physics simulation.
// In Fledge: engine/fledge/forest_wind.fdg, engine/world/fledge/ForestView.cpp.
#pragma once

#include "engine/world/TerraWeave.h"
#include <cstdint>
#include <stdexcept>

namespace nemi::terraweave {

struct ForestWindState {
    int32_t xCmPerSec = 0, zCmPerSec = 0; // horizontal world-space wind
    uint32_t gustPermille = 350;          // 0..1000 modulation around base lean
    uint32_t cycleTicks = 120;            // stable, per-tree staggered sway
    uint32_t maxLeanMilliDegrees = 1500;  // max angle at reference 50m/s
    uint32_t branchFlexPermille = 600;    // 0=root lean only; 1..1000=branch pose
    constexpr bool operator==(const ForestWindState&) const = default;
};

void validateForestWind(const ForestWindState& state);

struct ForestLeanMilliDegrees {
    int32_t towardX=0,towardZ=0;
    constexpr bool operator==(const ForestLeanMilliDegrees&) const = default;
};

// Stable piecewise-linear oscillation in [-1000,1000] from an integer tick.
// Per-tree phase prevents entire forests oscillating in lockstep.
ForestLeanMilliDegrees forestTreeLean(const ForestWindState& wind,uint64_t tick,uint64_t treeKey);

} // namespace nemi::terraweave

// Capped 8-neighbour distance from every cell to the nearest source cell (src != 0) on a w x h grid, the terrain stage's water distance
// (engine/fledge/map_ground.fdg). GPU twin: GpuGenDistance in engine/game/gen/GpuGen.h.
#pragma once
#include "engine/game/fledge/MapMake.h"

namespace nemi::gen {

inline std::vector<int32_t> distanceToSources(int w, int h, const std::vector<uint8_t>& src, int cap) { return fledge::mapDistances(w, h, src, cap); }

} // namespace nemi::gen

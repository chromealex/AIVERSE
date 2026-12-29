#pragma once
// Deterministic unique triangle charts for a building's generated PBR maps.
// The work is in Fledge: engine/fledge/building_pages.fdg.
// CPU-only, no changes to source geometry/collision and no external assets.
#include <engine/toolkit/BuildingStyle.h>
#include <array>

namespace nemi::lib::systems {
struct BuildingAtlas {
    StyledMesh mesh;
    std::array<BuildingSurfacePixels,4> maps;
    int size=0;
    size_t charts=0;
};

BuildingAtlas buildUniqueBuildingAtlas(const StyledMesh& source);
} // namespace nemi::lib::systems

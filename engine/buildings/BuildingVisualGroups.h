#pragma once
// The work is in Fledge: engine/fledge/building_pages.fdg.
// Shared CPU ownership map for runtime render groups and GLB serialization.
// Atlas remapping is supported only for a mesh with identical part/triangle
// order (the existing BuildingTextureAtlas preserves this contract).
#include "engine/toolkit/BuildingStructure.h"
#include <map>
#include <string>
#include <vector>
#include <cstdint>

namespace nemi::lib::systems {
struct BuildingVisualGroup {
    std::string name;
    std::map<int,std::vector<uint32_t>> indices;
};
std::vector<BuildingVisualGroup> buildingVisualGroups(const StyledStructure& source, const StyledMesh& output);
} // namespace nemi::lib::systems

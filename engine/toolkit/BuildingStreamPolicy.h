#pragma once
// Presentation-only streaming policy. Never changes authoritative instance
// placement, collision, navigation, ECS or dynamic aperture state.
// The rules are in Fledge: engine/fledge/building_stream.fdg.
#include "BuildingInstances.h"
#include <functional>
#include <set>
#include <span>
#include <string>
#include <vector>

namespace nemi::lib::systems {
struct BuildingStreamPolicy {
    double enterDistance=250,exitDistance=300;
    size_t maxInstances=2048,maxModels=256,maxNewModels=4;
};
struct BuildingStreamPlan {
    // Borrowed pointers: input storage must outlive frame preparation.
    std::vector<const BuildingPlacedInstance*> instances;
    std::set<uint64_t> selectedIds;
    std::set<std::string> selectedModels;
    size_t outside=0,deferred=0,newModels=0;
};
bool validBuildingStreamPolicy(const BuildingStreamPolicy& p);
// Distance to the rotated mesh AABB, not the placement pivot. Includes
// overhangs and respects the minimum-corner quarter-turn convention.
bool buildingStreamDistanceSquared(const BuildingPlacedInstance& i,Vec3 eye,double& out);
// Stable distance/ID priority independent of input order. A shared model
// is charged once, even when multiple placements need it. A zero budget
// is legal and lets the host pause uploads or visual draws.
bool planBuildingStream(std::span<const BuildingPlacedInstance> input,Vec3 eye,
    const BuildingStreamPolicy& policy,const std::set<uint64_t>& previous,
    const std::function<bool(const std::string&)>& isResident,BuildingStreamPlan& out,std::string* error=nullptr);
} // namespace nemi::lib::systems

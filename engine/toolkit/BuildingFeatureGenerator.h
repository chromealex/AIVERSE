#pragma once
// ARCHON functional building generator facade.
// Builds an apertured structural shell + enterable interior + collision graph from a
// FunctionalBuildingRecipe and BuildingStyle; engine/fledge/house_feature.fdg does the work.
// CPU-only; callable by both native Studio and shipping game code.

#include "BuildingStructure.h"
#include "BuildingStructureGraph.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::systems {

struct BuildingFeatureAnchor {
    BuildingFeatureKind kind = BuildingFeatureKind::PersonnelDoor;
    BuildingFeatureSide side = BuildingFeatureSide::Front;
    uint32_t index = 0;
    uint32_t featureIndex = 0;
    std::string socketId;
    Vec3 outside{}; // ground access point / roof hatch centre
    float width = 0, height = 0, depth = 0, open = 0;
};

struct FunctionalBuildingResult {
    StyledStructure building;
    BuildingStructureGraph graph;
    std::vector<BuildingFeatureAnchor> anchors;
    std::string error;
    explicit operator bool() const noexcept {
        return error.empty() && !building.mesh.vertices.empty();
    }
};

// What Studio tells of the building as a JSON object, or what the file beside its model keeps (engine/fledge/house_report.fdg). Throws if it can not be made.
std::string functionalBuildingReport(const BuildingStyle& style, const FunctionalBuildingRecipe& recipe, bool saved);

// Reads and checks a portable recipe (engine/fledge/recipe_file.fdg).
FunctionalBuildingRecipe readFunctionalBuildingRecipe(
    const Json& json, const std::string& path = "building.features");

// Presentation, collision and anchors of a building with rooms (engine/fledge/house_feature.fdg).
FunctionalBuildingResult generateFunctionalBuilding(
    const BuildingStyle& style, const FunctionalBuildingRecipe& recipe,
    Vec3 origin = {}, uint32_t yaw = 0,
    bool includeInitialLiftPlatform = true,
    bool includeDynamicPanels = true, uint32_t visualDetail = 0);

void generateFunctionalBuildingVisualLods(
    const BuildingStyle& style, const FunctionalBuildingRecipe& recipe,
    FunctionalBuildingResult& base, Vec3 origin = {}, uint32_t yaw = 0,
    bool includeInitialLiftPlatform = true, bool includeDynamicPanels = true);

} // namespace nemi::lib::systems

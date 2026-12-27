// Compile-only contract: Renderer3D bridge is usable in a packaged game
// without linking Studio, editor or GLB export code.
#include "engine/buildings/RuntimeBuildingModel.h"
#include "engine/buildings/BuildingEcsObstruction.h"
#include "engine/buildings/BuildingEcsReconcile.h"
#include "engine/buildings/BuildingRenderer3DScene.h"
#include <memory>
#include <type_traits>

using nemi::building::runtimeBuildingModel;
using nemi::lib::systems::StyledStructure;

static_assert(std::is_same_v<
    decltype(runtimeBuildingModel(std::declval<const StyledStructure&>())),
    std::unique_ptr<nemi::render::Model>>);

std::unique_ptr<nemi::render::Model> generatedModelCpu(const StyledStructure& geometry) {
    // This is a CPU-only conversion. The game Renderer3D owner invokes
    // render::uploadModel(device, *model) on the GPU/device thread later.
    return runtimeBuildingModel(geometry);
}

static_assert(std::is_same_v<
    decltype(nemi::building::registerBuildingEcsPersistence(
        std::declval<nemi::Simulation&>(),std::declval<uint64_t>())),
    void>);
static_assert(std::is_same_v<
    decltype(nemi::building::buildingEcsSweptOccupied(
        std::declval<const nemi::World&>(),
        std::declval<const nemi::world::Bounds&>(),
        std::declval<const nemi::world::Bounds&>())),
    bool>);
static_assert(std::is_same_v<
    decltype(std::declval<nemi::building::BuildingDualLeafOwner&>().attachRestored(
        std::declval<const std::vector<nemi::building::BuildingAperturePose>&>(),
        std::declval<const std::map<std::string,nemi::building::BuildingDualLeafIds>&>(),
        std::declval<const std::map<std::string,uint16_t>&>(),
        uint64_t{},std::declval<nemi::world::SpatialWorld&>(),uint64_t{},
        std::declval<nemi::building::BuildingDualLeafOwner::SweptObstruction>())),
    bool>);
static_assert(std::is_same_v<
    decltype(std::declval<nemi::building::BuildingRenderer3DScene&>().draw(
        std::declval<nemi::render::Renderer3D&>(),nemi::world::Cell{},int{},uint32_t{})),
    bool>);

#include "engine/buildings/BuildingWorldRuntime.h"
static_assert(std::is_same_v<decltype(nemi::building::BuildingWorldRuntime::install(
    std::declval<nemi::Simulation&>(),std::declval<nemi::world::SpatialWorld&>(),
    std::declval<nemi::scene::SceneCollisionNamespaces&>(),uint16_t{},
    std::declval<nemi::building::BuildingWorldRuntime::OwnsActor>())),
    std::shared_ptr<nemi::building::BuildingWorldRuntime>>);

#include "engine/net/buildings/BuildingReplicaRenderScene.h"
static_assert(!std::is_copy_constructible_v<nemi::building::BuildingReplicaRenderScene>);

#include "engine/buildings/BuildingAgentLocomotion.h"
static_assert(std::is_copy_constructible_v<nemi::building::BuildingAgentRoute>);

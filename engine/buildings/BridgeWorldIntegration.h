#pragma once
// Stage 4: Live world integration between ARCHON BridgeGenerator, NEREID water
// (WaterFlowObstructionComponent for river piers & cutwaters, WaterBuoyancyComponent
// for floating pontoons), TerraWeave terrain probes, and RoadNetwork drawbridges.
// Pure engine-layer ECS adapter (no GPU, Studio, or game module dependencies).
#include "engine/buildings/BridgeWater.h"
#include "engine/roads/RoadNet.h"
#include "engine/toolkit/BridgeGenerator.h"
#include "engine/world/nereid/NereidBuoyancySystems.h"
#include "engine/world/nereid/NereidFlowObstacles.h"
#include "engine/world/nereid/NereidWaterSystems.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <optional>
#include <vector>

namespace nemi::building {

struct BridgeNereidBinding {
    uint64_t bridgeId = 0;
    std::vector<Entity> pierObstacleEntities;
    std::vector<Entity> pontoonEntities;
};

namespace bridgeWorldDetail {
inline Real toFx(float m) {
    return Real::fromRatio(int64_t(std::llround(double(m) * 1000.0)), 1000);
}
inline Real mm(int64_t v) { return Real::fromRatio(v, 1000); }
} // namespace bridgeWorldDetail

// Spawns deterministic NEREID ECS water entities for a generated bridge:
//  - Every pier intersecting water receives a WaterFlowObstructionComponent so
//    sampleWater() deflects river currents around pier shafts & hydrodynamic cutwaters.
//  - Every floating pontoon receives WaterProbeComponent + WaterContactComponent +
//    WaterBuoyancyComponent + WaterVelocityInputComponent + WaterForceComponent.
inline BridgeNereidBinding attachBridgeToNereid(
    World& world, Entity waterBody, const nemi::lib::systems::GeneratedBridge& bridge,
    Vec3 worldOrigin, uint64_t bridgeId, uint32_t yaw = 0) {
    using namespace nemi::lib::nereid;
    BridgeNereidBinding binding;
    binding.bridgeId = bridgeId ? bridgeId : 1ull;
    if (!bridge) return binding;

    const float L = bridge.structure.constructionSize.width;
    const float W = bridge.structure.constructionSize.depth;

    if (waterBody.valid() && world.alive(waterBody)) {
        for (size_t i = 0; i < bridge.piers.size(); ++i) {
            const auto& pier = bridge.piers[i];
            if (!pier.inWater) continue;
            const auto at = bridges::pierInWater(pier, L, W, yaw);
            const Entity e = world.create();
            WaterFlowObstructionComponent obs;
            obs.waterBody = waterBody;
            obs.center = {worldOrigin.x + bridgeWorldDetail::mm(at.x), worldOrigin.z + bridgeWorldDetail::mm(at.z)};
            obs.radius = bridgeWorldDetail::mm(at.radius);
            obs.bottomY = worldOrigin.y + bridgeWorldDetail::mm(at.bottom);
            obs.topY = worldOrigin.y + bridgeWorldDetail::mm(at.top);
            if (obs.topY <= obs.bottomY) obs.topY = obs.bottomY + 1_fx;
            obs.permeabilityPermille = 50u;                        // solid masonry/concrete pier
            obs.deflectionPermille = uint32_t(at.turnsAside);       // pointed cutwaters cleanly split current
            obs.sourceKey = (binding.bridgeId << 16) | (uint64_t(i) + 1ull);
            obs.enabled = true;
            world.add<WaterFlowObstructionComponent>(e, obs);
            binding.pierObstacleEntities.push_back(e);
        }
    }

    for (size_t i = 0; i < bridge.pontoons.size(); ++i) {
        const auto at = bridges::floatInWater(bridge.pontoons[i], L, W, yaw);
        const Vec3 pos{worldOrigin.x + bridgeWorldDetail::mm(at.x), worldOrigin.y + bridgeWorldDetail::mm(at.y), worldOrigin.z + bridgeWorldDetail::mm(at.z)};
        const Entity e = world.create();
        world.add<WaterProbeComponent>(e, WaterProbeComponent{pos});
        world.add<WaterContactComponent>(e, WaterContactComponent{});
        WaterBuoyancyComponent buoy;
        buoy.buoyancyAcceleration = bridgeWorldDetail::mm(at.lift);
        buoy.linearDrag = Real::fromRatio(5, 2); // moored pontoon damping in river current
        buoy.immersionHeight = bridgeWorldDetail::mm(at.dips);
        buoy.enabled = true;
        world.add<WaterBuoyancyComponent>(e, buoy);
        world.add<WaterVelocityInputComponent>(e, WaterVelocityInputComponent{});
        world.add<WaterForceComponent>(e, WaterForceComponent{});
        binding.pontoonEntities.push_back(e);
    }

    return binding;
}

inline void detachBridgeFromNereid(World& world, BridgeNereidBinding& binding) {
    for (Entity e : binding.pierObstacleEntities)
        if (world.alive(e)) world.destroy(e);
    for (Entity e : binding.pontoonEntities)
        if (world.alive(e)) world.destroy(e);
    binding.pierObstacleEntities.clear();
    binding.pontoonEntities.clear();
}

// Queries live NEREID water and TerraWeave terrain elevation along [bankA, bankB]
// to construct a physically grounded BridgeSpec ready for generateBridge().
struct RiverBridgePlacement {
    nemi::lib::systems::BridgeSpec spec;
    Vec3 worldOrigin{};
    Entity waterBody = kNullEntity;
    float riverbedMinY = 0.f;
    float waterSurfaceY = 0.f;
    bool overWater = false;
};

inline RiverBridgePlacement buildBridgeSpecFromWaterAndTerrain(
    const World& world, Vec3 bankA, Vec3 bankB,
    nemi::lib::systems::BridgeScheme scheme,
    nemi::lib::systems::BridgeMaterialSystem material,
    float widthM, float clearanceAboveWaterM,
    const std::function<float(float, float)>& terrainHeightAt) {
    using namespace nemi::lib::nereid;
    RiverBridgePlacement out;
    const float ax = float(bankA.x.toDouble()), az = float(bankA.z.toDouble());
    const float bx = float(bankB.x.toDouble()), bz = float(bankB.z.toDouble());
    const float bankAY = terrainHeightAt ? terrainHeightAt(ax, az) : float(bankA.y.toDouble());
    const float bankBY = terrainHeightAt ? terrainHeightAt(bx, bz) : float(bankB.y.toDouble());
    std::array<Entity, bridges::kLooks> found;
    found.fill(kNullEntity);
    const auto river = bridges::lookAtRiver(ax, az, bx, bz, bankAY, bankBY, terrainHeightAt,
        [&](int look, float x, float bed, float z) -> std::optional<std::pair<float, float>> {
            const WaterSample ws = sampleWater(world, {bridgeWorldDetail::toFx(x), bridgeWorldDetail::toFx(bed), bridgeWorldDetail::toFx(z)});
            if (!ws.found) return std::nullopt;
            found[size_t(look)] = ws.body;
            return std::pair{float(ws.surfaceY.toDouble()), float(ws.bottomY.toDouble())};
        });

    out.waterBody = river.look < 0 ? kNullEntity : found[size_t(river.look)];
    out.overWater = out.waterBody.valid();
    out.riverbedMinY = river.bed;
    out.waterSurfaceY = river.water;
    out.worldOrigin = {bankA.x, bridgeWorldDetail::toFx(river.bed), bankA.z};
    const auto size = bridges::fittingBridge(river, bankAY, bankBY, widthM, clearanceAboveWaterM);
    out.spec.scheme = scheme;
    out.spec.material = material;
    out.spec.length = size.length;
    out.spec.width = size.width;
    out.spec.deckHeight = size.deck;
    out.spec.waterLevel = size.water;
    out.spec.footingDepth = 2.0f;
    return out;
}

// Updates a movable drawbridge edge in a RoadNetwork and returns whether vehicles may cross.
inline bool setRoadDrawbridgeOpen(nemi::roads::RoadNetwork& net, int32_t edgeId, Real openFraction) {
    const int idx = net.edgeIndex(edgeId);
    if (idx < 0) return false;
    auto& br = net.edges[size_t(idx)].bridge;
    br.openFraction = fxClamp(openFraction, Real{}, Real::fromInt(1));
    return br.passable();
}

} // namespace nemi::building

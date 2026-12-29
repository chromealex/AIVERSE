#pragma once
// Bridges in rivers, written in Fledge: bridge_water.fdg. BridgeWorldIntegration.h puts them into the world.
#include "engine/toolkit/BridgeGenerator.h"
#include <cstdint>
#include <functional>
#include <optional>
#include <utility>

namespace nemi::building::bridges {
// Millimetres from the corner of the bridge, which is `wide` by `deep` m and turned by quarters.
struct PierInWater {
    int64_t x, z, radius, bottom, top;
    int32_t turnsAside; // of 1000 of the current
};
struct FloatInWater {
    int64_t x, y, z, lift, dips;
};
PierInWater pierInWater(const lib::systems::BridgePierInfo& pier, float wide, float deep, uint32_t quarters);
FloatInWater floatInWater(const lib::systems::BridgePontoonInfo& pontoon, float wide, float deep, uint32_t quarters);

inline constexpr int kLooks = 17; // between the banks
struct River {
    float bed, water;
    int32_t look; // the one that found the highest water, -1: none did
    float length;
};
// `water(look, x, bed, z)`: its surface and its bottom there.
River lookAtRiver(float ax, float az, float bx, float bz, float bankA, float bankB, const std::function<float(float, float)>& ground,
    const std::function<std::optional<std::pair<float, float>>(int, float, float, float)>& water);
struct FittingBridge {
    float length, width, deck, water;
};
FittingBridge fittingBridge(const River& river, float bankA, float bankB, float width, float clear);
} // namespace nemi::building::bridges

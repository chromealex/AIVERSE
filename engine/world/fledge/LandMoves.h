#pragma once
// Shores, trees that fall, food in the water of an old save and news about the land, written in Fledge: shore_banks.fdg, fallen_tree.fdg,
// wood_split.fdg, land_news.fdg. TerraWeaveShorelineRaster.h, TerraWeaveFallenPhysics.h, TerraWeaveFallenNavigation.h,
// TerraWeaveForestMicroNutrients.h, TerraWeaveNereidMicroNutrients.h and TerraWeaveReplication.h in engine/world are what other code uses.
#include <array>
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace nemi::terraweave {
struct FallenPlantBodySpec;
struct ForestLegacyMicroClaim;
struct ForestMicroKey;
struct ForestMicroWaterCell;
struct ForestDeadwoodWaterCell;
struct PlantFallEvent;
struct TerraWeaveStateDelta;
} // namespace nemi::terraweave

namespace nemi::fledge {
namespace tw = terraweave;

// Corners of the ground at a shore, by rows.
struct WetCorner {
    int64_t surfaceCm = 0, bottomCm = 0;
    int32_t groundCm = 0;
    bool found = false;
};
struct ShoreCorners {
    int64_t west = 0, north = 0; // the first one
    int32_t wide = 0, deep = 0, gridCm = 0;
    int32_t splashCm = 0, deepestCm = 0, shallowestCm = 0, contact = 0;
    bool beds = false;
};
struct ShoreCorner {
    int64_t x, z, wetX, wetZ;
    int32_t groundCm, wetGroundCm, contact, slope;
};
std::vector<ShoreCorner> shoreCorners(const ShoreCorners& rules, const std::function<WetCorner(int64_t, int64_t)>& water);

// The body of a tree that falls. Throws if there can be none.
struct FallingBody {
    std::array<float, 3> place, axis, spin;
    float tilt, radius, half;
};
bool goodFalling(const tw::FallenPlantBodySpec& spec);
FallingBody fallingBody(const tw::PlantFallEvent& fall, const tw::FallenPlantBodySpec& spec);
// The ground that a lying tree closes: from x, z to x, z in cm, the ends not in it.
std::array<int64_t, 4> fallenGround(const std::array<float, 3>& place, const std::array<float, 4>& turn, uint32_t heightCm, uint32_t sizePermille, uint32_t clearanceCm);

// Units that go from cells of 32 m, which lose them, to cells of 4 m.
uint64_t splitWater(std::vector<tw::ForestDeadwoodWaterCell>& coarse, std::vector<tw::ForestMicroWaterCell>& fine, std::span<const tw::ForestLegacyMicroClaim> claims,
    const std::function<bool(tw::ForestMicroKey)>& wet);
std::optional<std::pair<int64_t, int64_t>> nearestWater(int64_t xCm, int64_t zCm, uint32_t reach, const std::function<bool(int64_t, int64_t)>& wet);

const char* newsFault(const tw::TerraWeaveStateDelta& news); // nothing: they can be true
} // namespace nemi::fledge

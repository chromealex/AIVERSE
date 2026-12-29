// Terrain scatter: where a "Vegetation & objects" brush dab puts things (trees, bushes, rocks, any object type).
// Deterministic for a seed: candidates come from an integer hash of (seed, index), are spread uniformly over the
// brush disc and kept only if they respect the minimum spacing (to each other and to objects already there), the
// slope limit and the height band of the ground under them. Each kept candidate gets a yaw and a scale from the same
// hash. The caller turns placements into map objects (editor op terrain_scatter) or anything else.
//
// The work is in Fledge: engine/fledge/ground_brush.fdg.
// GPU-TWIN: exempt — interactive authoring control path, at most 1024 hashed candidates per dab with an
// order-dependent spacing test (each acceptance depends on the previous ones); no bulk compute to move.
#pragma once
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace nemi::world::terrain_scatter {

inline constexpr int kMaxPerDab = 256;        // placements one dab can return

struct Settings {
    float x = 0, z = 0, radius = 4;      // brush disc, world units
    float densityPer100 = 10;            // target objects per 100 square world units (before spacing / rules)
    float minSpacing = 1;                // world units between any two objects (new and existing)
    uint32_t seed = 1;
    float maxSlopeDeg = 90;              // 0..90; steeper ground is skipped
    float minHeight = -1e9f, maxHeight = 1e9f;   // ground height band, world units
    float scaleMin = 1, scaleMax = 1;    // uniform scale range
    bool randomYaw = true;               // false: yaw 0
};
struct Placement {
    float x = 0, z = 0, y = 0;           // y = ground height at (x, z)
    float yawDeg = 0, scale = 1;
};

// height(x, z) -> ground height in world units, asked in order for each candidate. existing: (x, z) of objects already on the map near the dab.
std::vector<Placement> scatter(const Settings& s, const std::function<float(float, float)>& height, const std::vector<std::pair<float, float>>& existing = {});

} // namespace nemi::world::terrain_scatter

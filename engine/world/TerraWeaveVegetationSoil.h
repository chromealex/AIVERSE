// TerraWeave vegetation ecology and soil anchorage. The work is in Fledge: engine/fledge/plant_soil.fdg.
// Tree/shrub roots are optional presentation geometry; grass is processed as
// bounded coverage patches, not one entity or allocation per blade.
#pragma once
#include "engine/world/fledge/Forest.h"
#include "engine/world/TerraWeave.h"
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {

struct PlantEnvironment {
    uint64_t ageTicks=0;           // native game simulation ticks
    uint64_t matureTicks=0;        // 0 => full grown, backward compatible
    uint64_t lifespanTicks=0;      // 0 => no aging senescence
    uint32_t lightPermille=1000;   // 0..1000
    uint32_t waterPermille=1000;
    uint32_t nutrientsPermille=1000;
    constexpr bool operator==(const PlantEnvironment&) const = default;
};

struct PlantAppearance {
    uint32_t sizePermille=1000;
    uint32_t foliagePermille=1000;
    uint32_t vigorPermille=1000;
    uint32_t agingPermille=0;
    constexpr bool operator==(const PlantAppearance&) const = default;
};

inline PlantAppearance plantAppearance(const PlantEnvironment& env) {
    const auto look=fledge::plantLook(env);
    if(!look.sizePermille)
        throw std::invalid_argument("TerraWeave plant environment");
    return look;
}

struct RootProfile {
    PlantHabit habit=PlantHabit::Tree;
    uint32_t radiusCm=180;         // tree spread; shrub ~45cm; grass 0
    uint32_t depthCm=120;          // buried anchoring depth; shrub ~25cm
    uint32_t exposureThresholdCm=10; // do not allocate mesh before exposed
    uint32_t fallSupportPermille=280; // <= threshold => uprooted
    uint32_t segmentCount=6;       // 0 for grass; tree 6, shrub 3
    constexpr bool operator==(const RootProfile&) const = default;
};

inline RootProfile defaultRootProfile(PlantHabit habit) {
    switch(habit) {
        case PlantHabit::Tree:return {};
        case PlantHabit::Shrub:return {habit,45,25,5,220,3};
        case PlantHabit::Grass:return {habit,0,0,0,0,0};
    }
    throw std::invalid_argument("TerraWeave plant habit");
}

inline void validateRootProfile(const RootProfile& profile) {
    if(!fledge::goodRoots(profile))
        throw std::invalid_argument("TerraWeave invalid root profile");
}

struct RootAnchor {
    uint64_t plantKey=0;
    uint32_t speciesId=0;
    int64_t xCm=0,zCm=0;
    int32_t plantedHeightCm=0;  // historic ground level, not current
    RootProfile roots{};
};
struct RootState {
    uint64_t plantKey=0;
    uint32_t speciesId=0;
    PlantHabit habit=PlantHabit::Tree;
    int32_t plantedHeightCm=0;  // stable planting Y: do not sink tree into an eroded pit
    uint32_t exposedCm=0;        // max positive soil loss among sampled ring
    uint32_t supportPermille=1000;
    bool hasVisibleRoots=false;
    bool uprooted=false;
    int32_t fallDirectionXPermille=0;
    int32_t fallDirectionZPermille=0;
    constexpr bool operator==(const RootState&) const = default;
};

// Immutable terrain snapshot input. Missing samples are treated as *unknown*
// (safe standing/no new exposure), not an arbitrary abyss under the tree.
using SoilHeightSampler=std::function<std::optional<int32_t>(int64_t,int64_t)>;

inline RootState evaluateRootSupport(const RootAnchor& anchor,
                                    const SoilHeightSampler& ground) {
    validateRootProfile(anchor.roots);
    if(!ground || anchor.xCm < -kWorldLimitCm ||
       anchor.xCm > kWorldLimitCm ||
       anchor.zCm < -kWorldLimitCm ||
       anchor.zCm > kWorldLimitCm)
        throw std::invalid_argument("TerraWeave root sampler/coordinates");
    return fledge::holdRoots(anchor,ground);
}

// Geometry data is produced ONLY when a tree/shrub has exposed roots.
// Render as a bark mesh through Arbor; no grass roots are generated.
struct ExposedRootSegment {
    int32_t startXcm=0,startYcm=0,startZcm=0;
    int32_t endXcm=0,endYcm=0,endZcm=0;
    uint32_t radiusCm=1;
};
inline std::vector<ExposedRootSegment> generateExposedRoots(
        const RootAnchor& anchor,const RootState& state) {
    validateRootProfile(anchor.roots);
    if(state.plantKey!=anchor.plantKey ||
       state.speciesId!=anchor.speciesId ||
       state.habit!=anchor.roots.habit)
        throw std::invalid_argument("TerraWeave mismatched roots");
    if(!state.hasVisibleRoots || anchor.roots.habit==PlantHabit::Grass)
        return {};
    return fledge::bareRoots(anchor,state.exposedCm);
}

// One grass patch represents many blades; its immutable key & environment
// determines all samples. Digging and erosion reduce coverage once per area,
// not one grass ECS component per individual plant.
struct GrassPatch {
    uint64_t key=0;
    RectCm bounds{};
    uint32_t maximumBlades=0;        // up to 262144 in this patch
    uint32_t coveragePermille=1000;  // 0..1000
    PlantEnvironment environment{};
    uint64_t seed=0;
};
struct GrassPatchDraw {
    uint64_t key=0;
    RectCm bounds{};
    uint32_t bladeCount=0;
    uint32_t meanLightPermille=1000;
    uint32_t meanAgePermille=1000;
    uint64_t seed=0;
};

inline GrassPatchDraw prepareGrassPatch(const GrassPatch& patch) {
    uint32_t blades=0,size=0;
    if(!fledge::grassDraw(patch,blades,size))
        throw std::invalid_argument("TerraWeave grass patch limits");
    return {patch.key,patch.bounds,blades,
            patch.environment.lightPermille,size,patch.seed};
}
// Bounded geometry and ecology of all of them.
inline void checkGrassPatches(std::span<const GrassPatch> patches) {
    if(!fledge::goodGrass(patches))
        throw std::invalid_argument("TerraWeave grass patch limits");
}

inline void erodeGrassCoverage(GrassPatch& patch,uint32_t disruptedPermille) {
    if(disruptedPermille>1000)
        throw std::invalid_argument("TerraWeave grass disturbance");
    patch.coveragePermille=uint32_t(
        uint64_t(patch.coveragePermille)*(1000u-disruptedPermille)/1000u);
}

// Sparse deterministic per-blade attributes generated on demand by GPU/CPU
// instance preparation. NOT retained as ECS state or a giant vector.
struct GrassBladeAttributes {
    int64_t xCm=0,zCm=0;
    uint32_t agePermille=0;
    uint32_t lightPermille=1000;
    uint32_t visualScalePermille=1000;
};
inline GrassBladeAttributes sampleGrassBlade(const GrassPatch& patch,
                                             uint32_t bladeIndex) {
    if(bladeIndex>=prepareGrassPatch(patch).bladeCount)
        throw std::out_of_range("TerraWeave grass blade index");
    return fledge::grassBlade(patch,bladeIndex);
}

} // namespace nemi::terraweave

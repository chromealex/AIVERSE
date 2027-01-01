#pragma once
// Plants in the ground, the life of a forest and what dead wood gives back, written in Fledge: plant_soil.fdg, forest.fdg, dead_wood.fdg,
// grass_cover.fdg and earthworks.fdg. The headers TerraWeave*.h in engine/world have the types and are what other code uses.
#include <cstdint>
#include <functional>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave {
struct AnchoredPlant;
struct AnchoredPlantId;
struct EarthVertexEdit;
struct EarthworkBrush;
struct ExposedRootSegment;
struct ForestDeadwoodClimate;
struct ForestDeadwoodRecord;
struct ForestDeadwoodResource;
struct ForestDeadwoodDecayOutcome;
struct ForestDeadwoodDecaySettings;
struct ForestDeadwoodSoilCell;
struct ForestEcologyClimate;
struct ForestEcologyGeometry;
struct ForestEcologyResource;
struct ForestEcologyResult;
struct ForestEcologySettings;
struct ForestEcologySpecies;
struct ForestMicroJunction;
struct ForestMicroOutcome;
struct ForestMicroSample;
struct ForestMicroSettings;
struct ForestMicroSoilSample;
struct ForestNutrientCellClimate;
struct ForestNutrientCycleOutcome;
struct ForestNutrientCycleSettings;
struct ForestNutrientDownstream;
struct ForestNutrientJunctionLink;
struct GrassBladeAttributes;
struct GrassPatch;
struct PlantAppearance;
struct PlantEnvironment;
struct RootAnchor;
struct RootProfile;
struct RootState;
struct ShorePatchClimate;
struct ShoreRecoveryPatchState;
struct ShoreRecoverySettings;
} // namespace nemi::terraweave

namespace nemi::fledge {
namespace tw = terraweave;
using GroundHeight = std::function<std::optional<int32_t>(int64_t, int64_t)>;

tw::PlantAppearance plantLook(const tw::PlantEnvironment& care); // size 0: no plant can be like that
bool goodRoots(const tw::RootProfile& roots);
tw::RootState holdRoots(const tw::RootAnchor& anchor, const GroundHeight& ground);
std::pair<int32_t, int32_t> evenFall(const tw::AnchoredPlantId& plant); // where it falls when no side is weaker, thousandths
std::vector<tw::ExposedRootSegment> bareRoots(const tw::RootAnchor& anchor, uint32_t lostCm);
bool grassDraw(const tw::GrassPatch& patch, uint32_t& blades, uint32_t& sizePermille); // as it is now; false: there is no such patch
bool goodGrass(std::span<const tw::GrassPatch> patches);
tw::GrassBladeAttributes grassBlade(const tw::GrassPatch& patch, uint32_t blade);

// Grass on ground that changes, and strokes of digging: grass_cover.fdg, earthworks.fdg.
bool crowdedGrass(std::span<const tw::GrassPatch* const> patches); // too many patches in one place
std::vector<int32_t> digGrass(std::span<const tw::GrassPatch* const> patches, std::span<const tw::EarthVertexEdit> edits, int32_t gridCm); // cover of each; empty: bad edits
struct GroundPlace {
    int64_t x, z; // cm
};
std::vector<uint32_t> soilShields(std::span<const tw::GrassPatch* const> patches, std::span<const int32_t> shields, std::span<const GroundPlace> places);
// `periods` of `ticks` in all pass over patches, each in its own weather; `covers` change with them. False: there is no such weather.
bool recoverGrass(std::span<tw::ShoreRecoveryPatchState> states, std::span<int32_t> covers, std::span<const tw::ShorePatchClimate> climates,
    const tw::ShoreRecoverySettings& settings, uint32_t periods, uint64_t ticks);
enum class EarthFault { None, Brush, Outside, TooMany, TooHigh };
std::vector<tw::EarthVertexEdit> strokeEarth(const tw::EarthworkBrush& brush, int32_t gridCm, int32_t bedrockCm, const std::function<int32_t(int64_t, int64_t)>& height,
    EarthFault& fault);

bool goodForest(const tw::ForestEcologySpecies& species);
bool goodForest(const tw::ForestEcologySettings& settings);
bool goodForest(const tw::ForestEcologyResource& forest);
// One step of the life of a forest. The caller has checked everything but the plants; `forest` and `rooted` change only if nothing is thrown.
tw::ForestEcologyResult stepForest(tw::ForestEcologyResource& forest, std::vector<tw::AnchoredPlant>& rooted, uint64_t tick,
    std::span<const tw::ForestEcologySpecies> species, const GroundHeight& ground, const std::function<tw::ForestEcologyClimate(const tw::AnchoredPlant&)>& climate,
    const tw::ForestEcologySettings& settings, const tw::ForestEcologyGeometry* geometry);
// What the crowns of a forest do: the light of each plant that is left of its sun, and for places whether their 32 m are crowded and
// whether a plant stands closer than `space`.
struct CanopyPlace {
    int64_t x, z;
    int64_t space;
};
struct CanopyLook {
    std::vector<uint32_t> light;
    std::vector<bool> crowded, taken;
};
CanopyLook lookAtCanopy(std::span<const tw::AnchoredPlant> plants, std::span<const tw::ForestEcologySpecies> species, const std::vector<bool>& dead,
    std::span<const uint32_t> sun, std::span<const CanopyPlace> places);

bool goodDeadwood(const tw::ForestDeadwoodResource& wood);
uint32_t fertileGround(std::span<const tw::ForestDeadwoodSoilCell> soil, int64_t x, int64_t z, uint32_t ground);
uint64_t woodOfPlant(uint32_t rootRadius, bool tree);
int32_t rotsAt(const tw::ForestDeadwoodClimate& climate); // thousandths, below 0: no such weather
tw::ForestDeadwoodDecayOutcome rotWood(tw::ForestDeadwoodResource& wood, uint64_t tick, const tw::ForestDeadwoodDecaySettings& settings,
    const std::function<tw::ForestDeadwoodClimate(const tw::ForestDeadwoodRecord&)>& climate);
tw::ForestNutrientCycleOutcome feedForest(tw::ForestDeadwoodResource& wood, uint64_t tick, const tw::ForestNutrientCycleSettings& settings,
    std::span<const tw::ForestNutrientJunctionLink> links, const std::function<tw::ForestNutrientCellClimate(int64_t, int64_t)>& climate,
    const std::function<std::optional<tw::ForestNutrientDownstream>(int64_t, int64_t, const tw::ForestNutrientCellClimate&)>& routing);
tw::ForestMicroOutcome feedForest(tw::ForestDeadwoodResource& wood, uint64_t tick, const tw::ForestMicroSettings& settings,
    std::span<const tw::ForestMicroJunction> links, const std::function<tw::ForestMicroSoilSample(int64_t, int64_t)>& soil,
    const std::function<tw::ForestMicroSample(int64_t, int64_t, uint64_t)>& water);
} // namespace nemi::fledge

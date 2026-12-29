// What is known of single plants of a forest: which were cut, fell or died, which grow again, their care and roots, and saplings that came up.
// Presentation only; the game owns what it means. In Fledge: engine/fledge/forest_view.fdg, engine/world/fledge/ForestView.cpp.
#pragma once
#include "engine/world/TerraWeaveFlora.h"
#include "engine/world/TerraWeaveVegetationSoil.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace nemi::terraweave {

// A stable resource/tree identity for gameplay-driven removal and restoration.
// The presentation forest does not own a gameplay entity for each tree.
// Native games may serialize this POD key set alongside their save data.
struct ForestTreeIdentity {
    uint64_t key = 0;
    uint32_t speciesId = 0;
    constexpr bool operator<(const ForestTreeIdentity& other) const {
        return speciesId == other.speciesId ? key < other.key :
                                             speciesId < other.speciesId;
    }
    constexpr bool operator==(const ForestTreeIdentity&) const = default;
};

// Persistent sparse lifecycle presentation state, keyed by procedural tree ID.
// The game owns authoritative harvesting, save/replication and actual growth
// mechanics. The forest host only filters/scales instances on a supplied tick.
struct ForestRegrowthSchedule {
    ForestTreeIdentity tree{};
    uint64_t regrowAtTick = 0;   // hidden before this tick
    uint64_t matureAtTick = 0;   // fully grown on/after this tick
    uint32_t initialScalePermille = 150; // relative to generated tree size
    constexpr bool operator==(const ForestRegrowthSchedule&) const = default;
};

// Optional sparse author/simulation overrides; default per-plant age and
// environmental values come from seeded FoliageInstance placement.
struct ForestPlantCondition {
    ForestTreeIdentity tree{};
    PlantEnvironment environment{};
};

// Rows of the same plant are in order of species and key.
class ForestPlants {
public:
    uint64_t tick = 0;

    void scheduleRegrowth(const ForestRegrowthSchedule& schedule);
    bool cancelRegrowth(ForestTreeIdentity id);
    void setRegrowthSchedules(std::vector<ForestRegrowthSchedule> schedules);
    const std::vector<ForestRegrowthSchedule>& regrowthSchedules() const { return growing_; }

    void setPlantEnvironment(ForestTreeIdentity id, const PlantEnvironment& environment);
    void clearPlantEnvironment(ForestTreeIdentity id);
    void setPlantConditions(std::vector<ForestPlantCondition> conditions);
    const std::vector<ForestPlantCondition>& plantConditions() const { return care_; }

    // The list to pass to setRootStates, checked and in order.
    static std::vector<RootState> checkedRootStates(std::vector<RootState> states);
    void setRootStates(std::vector<RootState> checked) { roots_ = std::move(checked); }
    const std::vector<RootState>& rootStates() const { return roots_; }
    std::optional<RootState> rootState(ForestTreeIdentity id) const;

    void setFallenTrees(std::vector<ForestTreeIdentity> fallen);
    const std::vector<ForestTreeIdentity>& fallenTrees() const { return fallen_; }
    void setDeadTrees(std::vector<ForestTreeIdentity> dead);
    const std::vector<ForestTreeIdentity>& deadTrees() const { return dead_; }

    bool removeTree(ForestTreeIdentity id);
    bool restoreTree(ForestTreeIdentity id);
    void setRemovedTrees(std::vector<ForestTreeIdentity> ids);
    const std::vector<ForestTreeIdentity>& removedTrees() const { return cut_; }

    // Kept by squares of `side` centimetres, so that the picture and local questions look at the near ones only.
    void setRecruitedPlants(std::vector<FoliageInstance> plants, std::span<const FoliageSpecies> species, int32_t side);
    const std::vector<FoliageInstance>& recruitedPlants() const { return recruits_; }
    // Those on the squares that have the rectangle; it has its low sides and not its high ones.
    std::vector<FoliageInstance> recruitedIn(const RectCm& area) const;

    // As one sees it, or nothing if it is not there.
    std::optional<FoliageInstance> shown(const FoliageInstance& plant) const;
    // Adds the plants one sees to `out`.
    void appendShown(std::span<const FoliageInstance> plants, std::vector<FoliageInstance>& out) const;
    // A nearer plant than `best`, or the lower identity at the same distance. `farthest` is the square of the distance that counts, and of the one found.
    void nearest(std::span<const FoliageInstance> plants, int64_t x, int64_t z, int64_t radius, std::optional<FoliageInstance>& best, int64_t& farthest) const;
    // Adds the plants one sees in `area`. False if there would be more than `most` then.
    bool inside(std::span<const FoliageInstance> plants, const RectCm& area, size_t most, std::vector<FoliageInstance>& out) const;
    // Order for an answer: species, key, place.
    static void sort(std::vector<FoliageInstance>& plants);

    struct Reach {
        float low[3], high[3]; // metres from the origin, however the wind bends the plants
        std::vector<std::pair<uint32_t, uint64_t>> shown; // species and key of those one sees
    };
    // Nothing if a plant is larger than it was planted, or stands in more wind than `most`. `radii` go with `species`.
    std::optional<Reach> reach(std::span<const FoliageInstance> plants, std::span<const uint64_t> species, std::span<const float> radii,
                               const int64_t (&originCm)[3], double wind, float most) const;

private:
    std::vector<ForestTreeIdentity> cut_, fallen_, dead_;
    std::vector<ForestRegrowthSchedule> growing_;
    std::vector<ForestPlantCondition> care_;
    std::vector<RootState> roots_;
    std::vector<FoliageInstance> recruits_;
    std::vector<int64_t> places_; // of the recruits: z and x of the square and which one
    int32_t side_ = 1;
};

// The squares of a forest around the eye, the nearest first; `only` are those there are, in order, if it ends somewhere.
std::vector<std::pair<int64_t, int64_t>> forestSquares(int64_t xCm, int64_t zCm, int32_t side, uint32_t radius, uint32_t most,
                                                       std::span<const std::pair<int64_t, int64_t>> only);
} // namespace nemi::terraweave

// Wind over a forest, whose ground is whose, and which plants one sees: engine/fledge/forest_wind.fdg, owned_ground.fdg, forest_view.fdg.
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveForestPlants.h"
#include "engine/world/TerraWeaveWindField.h"
#include "engine/world/VegetationOwnershipCatalog.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <string>

namespace nemi::terraweave {
using fledge::detail::Items;
using fledge::detail::items;
using fledge::detail::SmallMemory;
using fledge::detail::ThreadMemory;

// Wind ---------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
::ForestWind given(const ForestWindState& w) {
    static_assert(sizeof(::ForestWind) == sizeof(ForestWindState) && offsetof(::ForestWind, gust) == offsetof(ForestWindState, gustPermille) &&
                  offsetof(::ForestWind, flex) == offsetof(ForestWindState, branchFlexPermille));
    return std::bit_cast<::ForestWind>(w);
}
::WindGrid grid(const ForestWindField& f) {
    return {.x = f.originXcm, .z = f.originZcm, .wide = f.spacingCm, .columns = int32_t(f.columns), .rows = int32_t(f.rows)};
}
fl_arr_int points(const ForestWindField& f) {
    static_assert(sizeof(ForestWindSample) == 3 * sizeof(int32_t));
    return {reinterpret_cast<int32_t*>(const_cast<ForestWindSample*>(f.samples.data())), int64_t(3 * f.samples.size())};
}
} // namespace

void validateForestWind(const ForestWindState& state) {
    if (!nemi_fdg_forest_wind_good(given(state))) throw std::invalid_argument("TerraWeave wind presentation");
}
ForestLeanMilliDegrees forestTreeLean(const ForestWindState& wind, uint64_t tick, uint64_t treeKey) {
    const ::TreeLean lean = nemi_fdg_forest_wind_lean(given(wind), tick, treeKey);
    return {lean.x, lean.z};
}
void ForestWindField::validate() const {
    const int fault = nemi_fdg_forest_wind_grid_good(grid(*this), points(*this));
    if (fault) throw std::invalid_argument(fault == 1 ? "TerraWeave wind field lattice" : "TerraWeave wind presentation");
}
ForestWindState sampleForestWindField(const ForestWindField* field, int64_t xCm, int64_t zCm, ForestWindState fallback) {
    if (!field || field->columns == 0) return fallback;
    return std::bit_cast<ForestWindState>(nemi_fdg_forest_wind_at(grid(*field), points(*field), xCm, zCm, given(fallback)));
}
ForestWindState blendForestWind(ForestWindState local, ForestWindState macro, uint32_t macroPermille) {
    return std::bit_cast<ForestWindState>(nemi_fdg_forest_wind_mixed(given(local), given(macro), int32_t(std::min(macroPermille, 1000u))));
}

// Whose ground -------------------------------------------------------------------------------------------------------------------------------------------
namespace {
constexpr size_t OWNED = 6;
using Area = std::array<int64_t, 4>;
Area area(const VegetationOwnershipRect& r) { return {r.minX, r.minZ, r.maxX, r.maxZ}; }

std::vector<int64_t> rows(std::span<const VegetationOwnershipGroup> groups) {
    std::vector<int64_t> out;
    out.reserve(OWNED * groups.size());
    for (const auto& g : groups) out.insert(out.end(), {int64_t(g.id), g.area.minX, g.area.minZ, g.area.maxX, g.area.maxZ, int64_t(g.owner)});
    return out;
}
Items pairs(std::span<const std::pair<int64_t, int64_t>> cells) {
    static_assert(sizeof(cells[0]) == 2 * sizeof(int64_t));
    return {const_cast<std::pair<int64_t, int64_t>*>(cells.data()), 2 * cells.size(), sizeof(int64_t)};
}
} // namespace

std::optional<VegetationOwnershipCatalog> VegetationOwnershipCatalog::build(uint64_t revision, VegetationOwnershipRect domain,
                                                                            std::span<const VegetationOwnershipGroup> groups) {
    if (!revision || groups.empty() || groups.size() > 256) return {};
    const Area whole = area(domain);
    const auto list = rows(groups);
    ThreadMemory memory;
    if (!nemi_fdg_owned_sound(items(std::span(whole)), items(std::span(list)))) return {};
    VegetationOwnershipCatalog out;
    out.revision_ = revision;
    out.domain_ = domain;
    out.groups_.assign(groups.begin(), groups.end());
    return out;
}
std::optional<VegetationOwnershipCatalog> VegetationOwnershipCatalog::fromForestCells(uint64_t revision, VegetationOwnershipRect domain, int64_t side,
                                                                                      std::span<const std::pair<int64_t, int64_t>> cells) {
    if (!revision || cells.empty() || cells.size() > 256) return {};
    const Area whole = area(domain);
    std::vector<VegetationOwnershipGroup> groups;
    {
        ThreadMemory memory;
        const auto list = nemi_fdg_owned_of_cells(items(std::span(whole)), side, pairs(cells));
        for (int64_t i = 0; i < list.len; i += OWNED) {
            const int64_t* r = list.ptr + i;
            groups.push_back({uint64_t(r[0]), {r[1], r[2], r[3], r[4]}, VegetationOwner(r[5])});
        }
    }
    return build(revision, domain, groups);
}
bool VegetationOwnershipCatalog::coveredBy(int64_t side, std::span<const std::pair<int64_t, int64_t>> cells) const {
    if (cells.empty()) return false;
    const auto list = rows(groups_);
    ThreadMemory memory;
    return nemi_fdg_owned_covered(items(std::span(list)), side, pairs(cells));
}
const VegetationOwnershipGroup* VegetationOwnershipCatalog::find(int64_t x, int64_t z) const noexcept {
    // Groups are the rows as they lie; the last word has the owner in its low 8 bits.
    static_assert(sizeof(VegetationOwnershipGroup) == OWNED * sizeof(int64_t) && offsetof(VegetationOwnershipGroup, area) == 8 &&
                  offsetof(VegetationOwnershipGroup, owner) == 40);
    static_assert(sizeof(VegetationOwnershipRect) == sizeof(Area));
    const int i = nemi_fdg_owned_row_at({reinterpret_cast<int64_t*>(const_cast<VegetationOwnershipRect*>(&domain_)), 4},
                                        {reinterpret_cast<int64_t*>(const_cast<VegetationOwnershipGroup*>(groups_.data())), int64_t(OWNED * groups_.size())}, x, z);
    return i < 0 ? nullptr : &groups_[size_t(i)];
}

// Plants -------------------------------------------------------------------------------------------------------------------------------------------------
namespace {
static_assert(std::endian::native == std::endian::little);
constexpr size_t PLANT = 12, MOST = 1000000;
static_assert(sizeof(FoliageInstance) == PLANT * 8 && offsetof(FoliageInstance, speciesId) == 8 && offsetof(FoliageInstance, xCm) == 16 &&
              offsetof(FoliageInstance, heightCm) == 32 && offsetof(FoliageInstance, yawMilliDegrees) == 36 && offsetof(FoliageInstance, scalePermille) == 40 &&
              offsetof(FoliageInstance, ageTicks) == 48 && offsetof(FoliageInstance, lightPermille) == 72 && offsetof(FoliageInstance, nutrientsPermille) == 80 &&
              offsetof(FoliageInstance, habit) == 84 && offsetof(FoliageInstance, foliagePermille) == 88);
static_assert(sizeof(ForestTreeIdentity) == 16 && offsetof(ForestTreeIdentity, speciesId) == 8);
static_assert(sizeof(ForestRegrowthSchedule) == 40 && offsetof(ForestRegrowthSchedule, regrowAtTick) == 16 && offsetof(ForestRegrowthSchedule, initialScalePermille) == 32);
static_assert(sizeof(ForestPlantCondition) == 56 && offsetof(ForestPlantCondition, environment) == 16 && offsetof(PlantEnvironment, lightPermille) == 24 &&
              offsetof(PlantEnvironment, nutrientsPermille) == 32);
static_assert(sizeof(RootState) == 40 && offsetof(RootState, speciesId) == 8 && offsetof(RootState, plantedHeightCm) == 16);

template <class T> fl_arr_u64 words(std::span<T> rows) {
    static_assert(sizeof(T) % 8 == 0 && std::is_trivially_copyable_v<std::remove_const_t<T>>);
    return {reinterpret_cast<uint64_t*>(const_cast<std::remove_const_t<T>*>(rows.data())), int64_t(rows.size() * (sizeof(T) / 8))};
}
template <class T> fl_arr_u64 words(const std::vector<T>& rows) { return words(std::span<const T>(rows)); }

ForestTreeIdentity name(const ForestTreeIdentity& id) { return id; }
ForestTreeIdentity name(const ForestRegrowthSchedule& s) { return s.tree; }
ForestTreeIdentity name(const ForestPlantCondition& c) { return c.tree; }
ForestTreeIdentity name(const FoliageInstance& p) { return {p.key, p.speciesId}; }
ForestTreeIdentity name(const RootState& r) { return {r.plantKey, r.speciesId}; }

template <class T> auto place(T& rows, const ForestTreeIdentity& id) {
    return std::lower_bound(rows.begin(), rows.end(), id, [](const auto& row, const ForestTreeIdentity& of) { return name(row) < of; });
}
template <class T> bool holds(const std::vector<T>& rows, const ForestTreeIdentity& id) {
    const auto at = place(rows, id);
    return at != rows.end() && name(*at) == id;
}
// False if it was there already; then it is replaced.
template <class T> bool put(std::vector<T>& rows, const T& row) {
    const auto at = place(rows, name(row));
    if (at != rows.end() && name(*at) == name(row)) {
        *at = row;
        return false;
    }
    rows.insert(at, row);
    return true;
}
template <class T> bool drop(std::vector<T>& rows, const ForestTreeIdentity& id) {
    const auto at = place(rows, id);
    if (at == rows.end() || !(name(*at) == id)) return false;
    rows.erase(at);
    return true;
}
// Takes away what is in `others`, both in order.
template <class T, class Other> void dropAll(std::vector<T>& rows, const std::vector<Other>& others) {
    if (rows.empty() || others.empty()) return;
    std::erase_if(rows, [&](const T& row) { return holds(others, name(row)); });
}
// Puts rows in order. False if two were of the same plant.
template <class T> bool inOrder(std::vector<T>& rows) {
    int32_t n = 0;
    ThreadMemory memory;
    const bool once = nemi_fdg_forest_rows(words(rows), int32_t(sizeof(T) / 8), {&n, 1});
    rows.resize(size_t(n));
    return once;
}
// Checks rows and puts them in order; `check` throws. Of two faults the one that comes first in the list is told.
template <class T, class Check> void takeOnce(std::vector<T>& rows, const char* twice, Check check) {
    for (size_t i = 0; i < rows.size(); ++i) try {
        check(rows[i]);
    } catch (...) {
        std::vector<T> before(rows.begin(), rows.begin() + std::ptrdiff_t(i));
        if (!inOrder(before)) throw std::invalid_argument(twice);
        throw;
    }
    if (!inOrder(rows)) throw std::invalid_argument(twice);
}
void checkGrowth(const ForestRegrowthSchedule& s) {
    if (!nemi_fdg_forest_growth_good(s.tree.speciesId, s.initialScalePermille, s.regrowAtTick, s.matureAtTick))
        throw std::invalid_argument("TerraWeave regrowth schedule");
}
[[noreturn]] void badCare() { throw std::invalid_argument("TerraWeave plant environment"); }
void atMost(size_t count, size_t most, const char* what) {
    if (count > most) throw std::length_error(what);
}
void takeNames(std::vector<ForestTreeIdentity>& ids, const char* fault) {
    takeOnce(ids, fault, [&](const ForestTreeIdentity& id) {
        if (!id.key || !id.speciesId) throw std::invalid_argument(fault);
    });
}
// What is known of plants, as the calls take it.
#define NEMI_FOREST words(cut_), words(fallen_), words(dead_), words(growing_), words(care_), words(roots_), tick
} // namespace

void ForestPlants::scheduleRegrowth(const ForestRegrowthSchedule& schedule) {
    checkGrowth(schedule);
    if (growing_.size() >= MOST && !holds(growing_, schedule.tree)) throw std::length_error("TerraWeave regrowth state too large");
    put(growing_, schedule);
    drop(cut_, schedule.tree);
}
bool ForestPlants::cancelRegrowth(ForestTreeIdentity id) { return drop(growing_, id); }
void ForestPlants::setRegrowthSchedules(std::vector<ForestRegrowthSchedule> schedules) {
    atMost(schedules.size(), MOST, "TerraWeave regrowth state too large");
    takeOnce(schedules, "TerraWeave duplicate regrowth key", checkGrowth);
    dropAll(cut_, schedules);
    growing_ = std::move(schedules);
}

void ForestPlants::setPlantEnvironment(ForestTreeIdentity id, const PlantEnvironment& environment) {
    if (!id.speciesId) throw std::invalid_argument("TerraWeave plant id");
    (void)plantAppearance(environment); // throws
    if (care_.size() >= MOST && !holds(care_, id)) throw std::length_error("TerraWeave condition budget");
    put(care_, ForestPlantCondition{id, environment});
}
void ForestPlants::clearPlantEnvironment(ForestTreeIdentity id) { drop(care_, id); }
void ForestPlants::setPlantConditions(std::vector<ForestPlantCondition> conditions) {
    atMost(conditions.size(), MOST, "TerraWeave condition budget");
    takeOnce(conditions, "TerraWeave duplicate plant condition", [](const ForestPlantCondition& c) {
        if (!c.tree.speciesId) throw std::invalid_argument("TerraWeave plant id");
        (void)plantAppearance(c.environment);
    });
    care_ = std::move(conditions);
}

std::vector<RootState> ForestPlants::checkedRootStates(std::vector<RootState> states) {
    atMost(states.size(), MOST, "TerraWeave root-state budget");
    takeOnce(states, "TerraWeave duplicate root state", [](const RootState& s) {
        if (!s.speciesId || s.habit == PlantHabit::Grass || s.supportPermille > 1000) throw std::invalid_argument("TerraWeave invalid root state");
    });
    return states;
}
std::optional<RootState> ForestPlants::rootState(ForestTreeIdentity id) const {
    const auto at = place(roots_, id);
    return at != roots_.end() && name(*at) == id ? std::optional(*at) : std::nullopt;
}

void ForestPlants::setFallenTrees(std::vector<ForestTreeIdentity> fallen) {
    atMost(fallen.size(), MOST, "TerraWeave fallen tree visibility budget");
    takeNames(fallen, "TerraWeave duplicate/invalid fallen tree");
    fallen_ = std::move(fallen);
}
void ForestPlants::setDeadTrees(std::vector<ForestTreeIdentity> dead) {
    atMost(dead.size(), MOST, "TerraWeave dead forest tree budget");
    takeNames(dead, "TerraWeave duplicate/invalid dead tree");
    dead_ = std::move(dead);
}

bool ForestPlants::removeTree(ForestTreeIdentity id) {
    if (!id.speciesId) throw std::invalid_argument("TerraWeave tree species");
    if (cut_.size() >= MOST && !holds(cut_, id)) throw std::length_error("TerraWeave removed-tree state too large");
    drop(growing_, id); // cut again, so it no longer grows
    return put(cut_, id);
}
bool ForestPlants::restoreTree(ForestTreeIdentity id) {
    const bool grew = drop(growing_, id), wasCut = drop(cut_, id);
    return grew || wasCut;
}
void ForestPlants::setRemovedTrees(std::vector<ForestTreeIdentity> ids) {
    atMost(ids.size(), MOST, "TerraWeave removed-tree state too large");
    for (const auto& id : ids)
        if (!id.speciesId) throw std::invalid_argument("TerraWeave tree species");
    inOrder(ids);
    cut_ = std::move(ids);
    dropAll(growing_, cut_);
}

void ForestPlants::setRecruitedPlants(std::vector<FoliageInstance> plants, std::span<const FoliageSpecies> species, int32_t side) {
    std::vector<uint64_t> kinds;
    for (const auto& s : species) kinds.insert(kinds.end(), {uint64_t(s.id), uint64_t(s.habit)});
    ThreadMemory memory;
    takeOnce(plants, "TerraWeave duplicated recruited sapling", [&](const FoliageInstance& p) {
        if (!nemi_fdg_forest_plants_good(words(std::span(&p, 1)), items(std::span(kinds)))) throw std::invalid_argument("TerraWeave invalid/unregistered sapling");
    });
    const auto places = nemi_fdg_forest_placed(words(plants), side);
    places_.assign(places.ptr, places.ptr + places.len);
    recruits_ = std::move(plants);
    side_ = side;
}
std::vector<FoliageInstance> ForestPlants::recruitedIn(const RectCm& area) const {
    if (recruits_.empty()) return {};
    ThreadMemory memory;
    const auto near = nemi_fdg_forest_on_squares(words(recruits_), items(std::span(places_)), detail::floorDiv(area.minX, side_),
                                                 detail::floorDiv(area.minZ, side_), detail::floorDiv(area.maxX - 1, side_), detail::floorDiv(area.maxZ - 1, side_));
    std::vector<FoliageInstance> out(size_t(near.len) / PLANT);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), near.ptr, size_t(near.len) * 8);
    return out;
}

std::optional<FoliageInstance> ForestPlants::shown(const FoliageInstance& plant) const {
    FoliageInstance out;
    SmallMemory memory;
    const int n = nemi_fdg_forest_shown(words(std::span(&plant, 1)), NEMI_FOREST, words(std::span(&out, 1)), 0);
    if (n < 0) badCare();
    return n ? std::optional(out) : std::nullopt;
}
void ForestPlants::appendShown(std::span<const FoliageInstance> plants, std::vector<FoliageInstance>& out) const {
    if (plants.empty()) return;
    const size_t had = out.size();
    out.resize(had + plants.size());
    SmallMemory memory;
    const int n = nemi_fdg_forest_shown(words(plants), NEMI_FOREST, words(std::span(out)), int32_t(had));
    if (n < 0) badCare();
    out.resize(size_t(n));
}
void ForestPlants::nearest(std::span<const FoliageInstance> plants, int64_t x, int64_t z, int64_t radius, std::optional<FoliageInstance>& best,
                           int64_t& farthest) const {
    if (plants.empty()) return;
    FoliageInstance found = best.value_or(FoliageInstance{});
    SmallMemory memory;
    const int n = nemi_fdg_forest_nearest(words(plants), NEMI_FOREST, x, z, radius, best.has_value(), words(std::span(&found, 1)), {&farthest, 1});
    if (n < 0) badCare();
    if (n) best = found;
}
bool ForestPlants::inside(std::span<const FoliageInstance> plants, const RectCm& area, size_t most, std::vector<FoliageInstance>& out) const {
    if (plants.empty()) return true;
    const size_t had = out.size();
    int32_t fault = 0;
    ThreadMemory memory;
    const auto list = nemi_fdg_forest_inside(words(plants), NEMI_FOREST, area.minX, area.minZ, area.maxX, area.maxZ, int32_t(most - had), {&fault, 1});
    const size_t n = size_t(list.len) / PLANT;
    if (n > most - had) return false;
    if (fault) badCare();
    out.resize(had + n);
    if (n) std::memcpy(static_cast<void*>(out.data() + had), list.ptr, n * sizeof(FoliageInstance));
    return true;
}
void ForestPlants::sort(std::vector<FoliageInstance>& plants) {
    ThreadMemory memory;
    nemi_fdg_forest_sorted(words(plants));
}

std::optional<ForestPlants::Reach> ForestPlants::reach(std::span<const FoliageInstance> plants, std::span<const uint64_t> species, std::span<const float> radii,
                                                       const int64_t (&originCm)[3], double wind, float most) const {
    std::array<float, 6> box;
    std::vector<uint64_t> who(2 * plants.size());
    ThreadMemory memory;
    const int n = nemi_fdg_forest_reach(words(plants), NEMI_FOREST, items(species), items(radii), items(std::span(originCm)), wind, most, items(std::span(box)),
                                        items(std::span(who)));
    if (n == -2) badCare();
    if (n < 0) return {};
    Reach out{{box[0], box[1], box[2]}, {box[3], box[4], box[5]}, {}};
    out.shown.reserve(size_t(n));
    for (size_t i = 0; i < size_t(n); ++i) out.shown.emplace_back(uint32_t(who[2 * i]), who[2 * i + 1]);
    return out;
}
#undef NEMI_FOREST

std::vector<FloraBatch> buildFloraBatches(const std::vector<FoliageInstance>& placements, const FloraView& v) {
    struct Group {
        uint32_t species;
        int32_t level, count;
    };
    std::vector<Group> groups;
    int32_t fault = 0;
    ThreadMemory memory;
    const auto list = nemi_fdg_forest_batches(words(placements),
                                              {.x = v.cameraXcm, .z = v.cameraZcm, .high = v.highRangeCm, .medium = v.mediumRangeCm, .low = v.lowRangeCm,
                                               .end = v.cullRangeCm, .share = int32_t(v.farDensityPermille), .blend = v.impostorBlendWidthCm},
                                              {&fault, 1}, {[](void* to, int64_t species, int32_t level, int32_t count) {
                                                                static_cast<std::vector<Group>*>(to)->push_back({uint32_t(species), level, count});
                                                            },
                                                            &groups});
    if (fault == 1) throw std::invalid_argument("TerraWeave Flora view");
    if (fault) throw std::out_of_range("TerraWeave Flora world coordinates");
    std::vector<FloraBatch> out(groups.size());
    const uint64_t* from = list.ptr;
    for (size_t i = 0; i < groups.size(); ++i) {
        out[i].speciesId = groups[i].species;
        out[i].lod = TreeLOD(groups[i].level);
        out[i].instances.resize(size_t(groups[i].count));
        std::memcpy(static_cast<void*>(out[i].instances.data()), from, size_t(groups[i].count) * sizeof(FoliageInstance));
        from += PLANT * size_t(groups[i].count);
    }
    return out;
}

std::vector<std::pair<int64_t, int64_t>> forestSquares(int64_t xCm, int64_t zCm, int32_t side, uint32_t radius, uint32_t most,
                                                       std::span<const std::pair<int64_t, int64_t>> only) {
    ThreadMemory memory;
    const auto list = nemi_fdg_forest_squares(xCm, zCm, side, int32_t(radius), int32_t(std::min<uint32_t>(most, INT32_MAX)), pairs(only));
    std::vector<std::pair<int64_t, int64_t>> out;
    out.reserve(size_t(list.len) / 2);
    for (int64_t i = 0; i < list.len; i += 2) out.emplace_back(list.ptr[i], list.ptr[i + 1]);
    return out;
}
} // namespace nemi::terraweave

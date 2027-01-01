#include "engine/world/fledge/Forest.h"
#include "engine/fledge/Call.h"
#include "engine/world/TerraWeaveForestMicroNutrients.h"
#include "engine/world/TerraWeaveForestNutrientCycle.h"
#include "engine/world/TerraWeaveShoreRecovery.h"
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <exception>
#include <memory>
#include <string>

namespace nemi::fledge {
using namespace terraweave;
using detail::items;
using detail::SmallMemory;
using detail::ThreadMemory;

namespace {
// A function of the caller. What it throws waits here until the Fledge call is over, and Fledge gets `bad`.
struct Asked {
    std::exception_ptr thrown;
    template <class Answer, class Ask> Answer ask(Answer bad, const Ask& question) {
        if (thrown) return bad;
        try {
            return question();
        } catch (...) {
            thrown = std::current_exception();
            return bad;
        }
    }
    void check() const {
        if (thrown) std::rethrow_exception(thrown);
    }
};
struct AskedHeight : Asked {
    const GroundHeight& height;
    explicit AskedHeight(const GroundHeight& of) : height(of) {}
    static int32_t at(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<AskedHeight*>(user);
        return a.ask(INT32_MIN, [&] { return a.height(x, z).value_or(INT32_MIN); });
    }
};

PlantCare care(const PlantEnvironment& e) {
    static_assert(sizeof(PlantCare) == sizeof(PlantEnvironment) && offsetof(PlantCare, light) == offsetof(PlantEnvironment, lightPermille));
    return std::bit_cast<PlantCare>(e);
}
RootForm form(const RootProfile& r) {
    return {.kind = int32_t(r.habit), .radius = int32_t(r.radiusCm), .depth = int32_t(r.depthCm), .shows = int32_t(r.exposureThresholdCm),
        .falls = int32_t(r.fallSupportPermille), .parts = int32_t(r.segmentCount)};
}
GrassArea area(const GrassPatch& g) {
    return {.x0 = g.bounds.minX, .z0 = g.bounds.minZ, .x1 = g.bounds.maxX, .z1 = g.bounds.maxZ, .blades = g.maximumBlades, .covered = g.coveragePermille};
}
PlantId name(const AnchoredPlantId& id) { return {.key = id.key, .species = id.speciesId}; }
PlantId name(const RootAnchor& a) { return {.key = a.plantKey, .species = a.speciesId}; }
} // namespace

PlantAppearance plantLook(const PlantEnvironment& c) {
    const SmallMemory memory;
    const auto l = nemi_fdg_plant_look(care(c));
    return {l.size, l.leaves, l.vigour, l.ageing};
}
bool goodRoots(const RootProfile& r) {
    const SmallMemory memory;
    return nemi_fdg_roots_good(form(r));
}
RootState holdRoots(const RootAnchor& a, const GroundHeight& ground) {
    const SmallMemory memory;
    AskedHeight asked(ground);
    const auto h = nemi_fdg_roots_hold(a.xCm, a.zCm, a.plantedHeightCm, form(a.roots), {AskedHeight::at, &asked});
    asked.check();
    return {a.plantKey, a.speciesId, a.roots.habit, a.plantedHeightCm, uint32_t(h.lost), uint32_t(h.holds), h.shown, h.falls, h.x, h.z};
}
std::pair<int32_t, int32_t> evenFall(const AnchoredPlantId& plant) {
    const SmallMemory memory;
    const int32_t k = nemi_fdg_roots_fall(name(plant));
    return {nemi_fdg_roots_way(k, false), nemi_fdg_roots_way(k, true)};
}
std::vector<ExposedRootSegment> bareRoots(const RootAnchor& a, uint32_t lostCm) {
    static_assert(sizeof(ExposedRootSegment) == sizeof(BareRoot));
    const ThreadMemory memory;
    return detail::copiedAs<ExposedRootSegment>(nemi_fdg_roots_bare(name(a), form(a.roots), int32_t(std::min(lostCm, a.roots.depthCm))));
}
bool grassDraw(const GrassPatch& g, uint32_t& blades, uint32_t& sizePermille) {
    const SmallMemory memory;
    const auto d = nemi_fdg_grass_draw(area(g), care(g.environment));
    blades = uint32_t(d.blades), sizePermille = uint32_t(d.size);
    return d.blades >= 0;
}
bool goodGrass(std::span<const GrassPatch> patches) {
    const ThreadMemory memory;
    GrassArea areas[128];
    PlantCare cares[128];
    while (!patches.empty()) { // by pieces that stay in the cache
        const size_t n = std::min(patches.size(), std::size(areas));
        for (size_t i = 0; i < n; ++i) areas[i] = area(patches[i]), cares[i] = care(patches[i].environment);
        if (!nemi_fdg_grass_good(items(std::span(areas, n)), items(std::span(cares, n)))) return false;
        patches = patches.subspan(n);
    }
    return true;
}
GrassBladeAttributes grassBlade(const GrassPatch& g, uint32_t blade) {
    const SmallMemory memory;
    const auto b = nemi_fdg_grass_blade(area(g), care(g.environment), g.key, g.seed, int32_t(blade));
    return {b.x, b.z, b.age, b.light, b.size};
}

// Grass on ground that changes, and digging.
namespace {
std::vector<GrassArea> areas(std::span<const GrassPatch* const> patches) {
    std::vector<GrassArea> out;
    out.reserve(patches.size());
    for (const auto* p : patches) out.push_back(area(*p));
    return out;
}
struct AskedCorner : Asked {
    const std::function<int32_t(int64_t, int64_t)>& height;
    static int32_t at(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<AskedCorner*>(user);
        return a.ask(0, [&] { return a.height(x, z); });
    }
};
} // namespace

bool crowdedGrass(std::span<const GrassPatch* const> patches) {
    const ThreadMemory memory;
    const auto all = areas(patches);
    return nemi_fdg_grass_crowded(items(std::span(all)));
}
std::vector<int32_t> digGrass(std::span<const GrassPatch* const> patches, std::span<const EarthVertexEdit> edits, int32_t gridCm) {
    static_assert(sizeof(EarthVertexEdit) == sizeof(EarthEdit) && offsetof(EarthVertexEdit, afterCm) == offsetof(EarthEdit, after));
    const ThreadMemory memory;
    const auto all = areas(patches);
    return detail::copiedAs<int32_t>(nemi_fdg_grass_dig(items(std::span(all)), items(edits), gridCm));
}
std::vector<uint32_t> soilShields(std::span<const GrassPatch* const> patches, std::span<const int32_t> shields, std::span<const GroundPlace> places) {
    const ThreadMemory memory;
    const auto all = areas(patches);
    return detail::copiedAs<uint32_t>(nemi_fdg_grass_shields(items(std::span(all)), items(shields),
        {const_cast<int64_t*>(reinterpret_cast<const int64_t*>(places.data())), int64_t(2 * places.size())}));
}
bool recoverGrass(std::span<ShoreRecoveryPatchState> states, std::span<int32_t> covers, std::span<const ShorePatchClimate> climates,
    const ShoreRecoverySettings& s, uint32_t periods, uint64_t ticks) {
    static_assert(sizeof(ShoreRecoveryPatchState) == sizeof(ShorePatch) && offsetof(ShoreRecoveryPatchState, soilCoverPermille) == offsetof(ShorePatch, keeps));
    static_assert(sizeof(ShorePatchClimate) == sizeof(ShoreAir) && offsetof(ShorePatchClimate, nutrientsPermille) == offsetof(ShoreAir, food));
    const ThreadMemory memory;
    return nemi_fdg_grass_recover(items(states), items(covers), items(climates),
        {.drowns = int32_t(s.floodDamagePermillePerPeriod), .regrows = int32_t(s.regrowthPermillePerPeriod), .seeds = int32_t(s.seedGainPermillePerPeriod),
            .holds = int32_t(s.soilCoverGainPermillePerPeriod), .loses = int32_t(s.soilCoverLossPermillePerPeriod), .wet = int32_t(s.wetThresholdPermille),
            .least = int32_t(s.minLightPermille)},
        int32_t(periods), ticks);
}
std::vector<EarthVertexEdit> strokeEarth(const EarthworkBrush& b, int32_t gridCm, int32_t bedrockCm, const std::function<int32_t(int64_t, int64_t)>& height, EarthFault& fault) {
    const ThreadMemory memory;
    const EarthBrush brush{.x = b.centerXcm, .z = b.centerZcm, .radius = b.radiusCm, .depth = b.depthCm, .fills = b.mode == EarthworkMode::Fill};
    fault = EarthFault(nemi_fdg_earth_check(brush, gridCm));
    if (fault != EarthFault::None) return {};
    AskedCorner asked{{}, height};
    auto edits = detail::copiedAs<EarthVertexEdit>(nemi_fdg_earth_stroke(brush, gridCm, bedrockCm, {AskedCorner::at, &asked}));
    asked.check();
    if (brush.fills && !edits.empty() && edits.back().afterCm < edits.back().beforeCm) fault = EarthFault::TooHigh;
    return edits;
}

// The life of a forest.
namespace {
const ForestWeather noWeather{.sun = -1, .flood = 0, .water = 0, .food = 0};
const ForestSpot noSpot{.x = 0, .z = 0, .ground = 0, .good = false};
ForestSpecies kind(const ForestEcologySpecies& s) {
    return {.ripe = s.matureTicks, .life = s.lifespanTicks, .sows = s.seedIntervalTicks, .shade_kills = s.shadeDeathTicks, .flood_kills = s.floodDeathTicks,
        .drought_kills = s.droughtDeathTicks, .species = s.speciesId, .shade = int32_t(s.shadeTolerancePermille), .flood = int32_t(s.floodTolerancePermille),
        .water = int32_t(s.minSoilWaterPermille), .crown = int32_t(s.crownRadiusFactorPermille), .spread = int32_t(s.seedSpreadCm),
        .inherits = int32_t(s.inheritancePermille), .varies = int32_t(s.variationPermille)};
}
std::vector<ForestSpecies> kinds(std::span<const ForestEcologySpecies> species) {
    std::vector<ForestSpecies> out;
    for (const auto& s : species) out.push_back(kind(s));
    return out;
}
ForestRules rules(const ForestEcologySettings& s, bool mapped) {
    return {.every = int32_t(s.intervalTicks), .slice = int32_t(s.maxPlantsPerStep), .most = int32_t(s.maxTrackedPlants), .births = int32_t(s.maxRecruitsPerStep),
        .water = int32_t(s.minimumSoilWaterPermille), .food = int32_t(s.minimumSoilNutrientsPermille), .mapped = mapped};
}
ForestPlant planted(const AnchoredPlant& p, size_t from) {
    const auto& a = p.anchor;
    return {.care = care(p.environment), .id = name(a), .x = a.xCm, .z = a.zCm, .ground = a.plantedHeightCm, .roots = int32_t(a.roots.radiusCm),
        .kind = int32_t(a.roots.habit), .from = int32_t(from), .fallen = p.fallen, .born = false};
}
std::vector<ForestLife> lives(const std::vector<ForestEcologyPlantState>& plants) {
    std::vector<ForestLife> out;
    out.reserve(plants.size());
    for (const auto& p : plants) {
        const auto& g = p.lineage;
        out.push_back({.id = name(p.id), .seen = p.lastEvaluatedTick, .shade = p.shadeStressTicks, .flood = p.floodStressTicks, .drought = p.droughtStressTicks,
            .sown = p.lastSeedEpoch, .parent = g.parentKey, .generation = g.generation, .ripens = g.maturityFactor, .drinks = g.waterFactor,
            .settled = g.established, .dead = p.dead, .sapling = p.recruited});
    }
    return out;
}
ForestEcologyPlantState state(const ForestLife& l) {
    return {{l.id.species, l.id.key}, l.seen, l.shade, l.flood, l.drought, l.sown, l.dead, l.sapling, {l.parent, l.generation, l.ripens, l.drinks, l.settled}};
}

struct AskedForest : Asked {
    const std::vector<AnchoredPlant>& rooted;
    const GroundHeight& ground;
    const std::function<ForestEcologyClimate(const AnchoredPlant&)>& climate;
    const ForestEcologyGeometry* geometry;
};
ForestWeather weatherOf(void* user, int32_t plant) {
    auto& a = *static_cast<AskedForest*>(user);
    const auto& p = a.rooted[size_t(plant)];
    return a.ask(noWeather, [&]() -> ForestWeather {
        if (!a.climate) return {.sun = 1000, .flood = 0, .water = int32_t(p.environment.waterPermille), .food = int32_t(p.environment.nutrientsPermille)};
        const auto c = a.climate(p);
        return {.sun = int32_t(c.sunPermille), .flood = int32_t(c.floodedPermille), .water = int32_t(c.waterPermille), .food = int32_t(c.nutrientsPermille)};
    });
}
int32_t groundOf(void* user, int64_t x, int64_t z) {
    auto& a = *static_cast<AskedForest*>(user);
    return a.ask(INT32_MIN, [&] { return a.ground(x, z).value_or(INT32_MIN); });
}
int32_t lightOf(void* user, int32_t plant, int32_t sun) {
    auto& a = *static_cast<AskedForest*>(user);
    return a.ask(-1, [&] { return int32_t(a.geometry->light(a.rooted[size_t(plant)], uint32_t(sun))); });
}
ForestSpot spotOf(void* user, int32_t plant, uint64_t key, int64_t dx, int64_t dz) {
    auto& a = *static_cast<AskedForest*>(user);
    const auto& p = a.rooted[size_t(plant)];
    return a.ask(noSpot, [&]() -> ForestSpot {
        const AnchoredPlantId child{p.anchor.speciesId, key};
        const auto at = a.geometry->recruit(p, child, dx, dz);
        if (!at) return noSpot;
        if (at->speciesId != child.speciesId || at->plantKey != child.key || at->roots != p.anchor.roots)
            throw std::invalid_argument("TerraWeave invalid recruit identity/profile");
        return {.x = at->xCm, .z = at->zCm, .ground = at->plantedHeightCm, .good = true};
    });
}
// Numbers in the report and the marks of forest.fdg.
enum { PLANTS, LOOKED, BIRTHS, NEXT, INHERITED, FAULT, REPORT };
enum { CHANGED = 1, DIED = 2 };
enum { FINE, BAD, TOO_MUCH };
} // namespace

bool goodForest(const ForestEcologySpecies& s) {
    const SmallMemory memory;
    return nemi_fdg_forest_species(kind(s));
}
bool goodForest(const ForestEcologySettings& s) {
    const SmallMemory memory;
    return nemi_fdg_forest_rules(rules(s, false));
}
bool goodForest(const ForestEcologyResource& f) {
    const SmallMemory memory;
    const auto all = lives(f.plants);
    return nemi_fdg_forest_lives(items(std::span(all)), f.version != 1, f.initialized, f.lastStepTick);
}

ForestEcologyResult stepForest(ForestEcologyResource& forest, std::vector<AnchoredPlant>& rooted, uint64_t tick, std::span<const ForestEcologySpecies> species,
    const GroundHeight& ground, const std::function<ForestEcologyClimate(const AnchoredPlant&)>& climate, const ForestEcologySettings& settings,
    const ForestEcologyGeometry* geometry) {
    const ThreadMemory memory;
    const size_t n = rooted.size();
    std::vector<ForestPlant> plants;
    plants.reserve(n + settings.maxRecruitsPerStep);
    for (const auto& p : rooted) {
        if (p.anchor.roots.habit == PlantHabit::Grass &&
            (!geometry || !geometry->allowGrassClumps || p.fallen || p.anchor.roots != defaultRootProfile(PlantHabit::Grass)))
            throw std::invalid_argument("TerraWeave invalid rooted ecology population");
        plants.push_back(planted(p, plants.size()));
    }
    plants.resize(n + settings.maxRecruitsPerStep);
    const auto before = lives(forest.plants);
    std::vector<ForestLife> after(plants.size());
    std::vector<int32_t> marks(settings.maxPlantsPerStep, -1);
    std::array<int64_t, REPORT> report{};
    const auto policies = kinds(species);
    AskedForest asked{{}, rooted, ground, climate, geometry};
    nemi_fdg_forest_step(items(std::span(plants)), int32_t(n), items(std::span(before)), items(std::span(after)), items(std::span(policies)),
        rules(settings, geometry != nullptr), tick, forest.revision == 0 ? forest.initialTick : tick, forest.cursor, {weatherOf, &asked}, {groundOf, &asked},
        {lightOf, &asked}, {spotOf, &asked}, items(std::span(marks)), items(std::span(report)));
    asked.check();
    if (report[FAULT] == TOO_MUCH) throw std::overflow_error("TerraWeave forest generation");
    if (report[FAULT] != FINE) throw std::invalid_argument("TerraWeave invalid rooted ecology population, climate or canopy light");

    ForestEcologyResult result;
    const size_t now = size_t(report[PLANTS]);
    std::vector<ForestEcologyPlantState> histories;
    std::vector<AnchoredPlant> next;
    histories.reserve(now);
    next.reserve(now);
    for (size_t i = 0; i < now; ++i) {
        const auto& p = plants[i];
        histories.push_back(state(after[i]));
        auto& to = next.emplace_back();
        if (p.born) {
            to.anchor = rooted[size_t(p.from)].anchor;
            to.anchor.plantKey = p.id.key;
            to.anchor.xCm = p.x;
            to.anchor.zCm = p.z;
            to.anchor.plantedHeightCm = p.ground;
        } else {
            to = rooted[size_t(p.from)];
        }
        to.environment = std::bit_cast<PlantEnvironment>(p.care);
    }
    const auto idOf = [&](int32_t from) {
        const auto& a = rooted[size_t(from)].anchor;
        return AnchoredPlantId{a.speciesId, a.plantKey};
    };
    result.processed = size_t(report[LOOKED]);
    for (const int32_t mark : marks) {
        if (mark < 0) continue;
        if (mark & DIED) result.died.push_back({idOf(mark / 4), tick});
        if (mark & CHANGED) result.changed.push_back(idOf(mark / 4));
    }
    // In the order of their births, which is that of the marks of their parents.
    for (const int32_t mark : marks)
        for (size_t i = 0; mark >= 0 && result.born.size() < size_t(report[BIRTHS]) && i < now; ++i)
            if (plants[i].born && plants[i].from == mark / 4)
                result.born.push_back({{plants[i].id.species, plants[i].id.key}, idOf(plants[i].from), plants[i].x, plants[i].z, tick});
    result.populationChanged = !result.born.empty();
    forest.plants = std::move(histories);
    forest.cursor = uint64_t(report[NEXT]);
    forest.lastStepTick = tick;
    if (n) {
        if (report[INHERITED]) forest.version = 2;
        result.revision = ++forest.revision;
    }
    rooted = std::move(next);
    return result;
}

CanopyLook lookAtCanopy(std::span<const AnchoredPlant> plants, std::span<const ForestEcologySpecies> species, const std::vector<bool>& dead,
    std::span<const uint32_t> sun, std::span<const CanopyPlace> places) {
    const ThreadMemory memory;
    std::vector<ForestPlant> all;
    for (const auto& p : plants) all.push_back(planted(p, all.size()));
    const auto policies = kinds(species);
    const std::unique_ptr<bool[]> gone(new bool[plants.size()]());
    std::copy(dead.begin(), dead.end(), gone.get());
    const auto got = nemi_fdg_forest_canopy(items(std::span(all)), items(std::span(policies)), {gone.get(), int64_t(plants.size())}, items(sun),
        {const_cast<int64_t*>(reinterpret_cast<const int64_t*>(places.data())), int64_t(3 * places.size())});
    CanopyLook out;
    out.light.assign(got.ptr, got.ptr + sun.size());
    for (size_t i = sun.size(); i < size_t(got.len); ++i) {
        out.crowded.push_back(got.ptr[i] & 1);
        out.taken.push_back(got.ptr[i] & 2);
    }
    return out;
}

// Dead wood.
namespace {
// Numbers in the lists of dead_wood.fdg.
enum { ALL, AIR, CUT, EATEN, LEFT_WORLD, WASHED, NEXT_LOG, NEXT_SOIL, NEXT_WATER, BOOK };
enum { LOST, FED, GONE, ROT_FAULT, ROT };
enum { SOILS, WATERS, LINKS, ATE, WASHES, CARRIED, JOINED, SOIL_LEFT, FEED_FAULT, FEED };
enum { TOO_MANY = 2, FULL = 3, TOO_LATE = 4 };
using Book = std::array<uint64_t, BOOK>;

Book book(const ForestDeadwoodResource& w, bool fine) {
    return {w.totalInitialUnits, w.totalRespiredUnits, w.totalExportedUnits, w.totalAbsorbedUnits, w.totalRunoffExportUnits, w.totalLeachedUnits, w.cursor, w.soilCursor,
        fine ? w.microWaterCursor : w.waterCursor};
}
std::span<const DeadLog> logs(std::span<const ForestDeadwoodRecord> of) {
    static_assert(sizeof(AnchoredPlantId) == sizeof(PlantId) && offsetof(AnchoredPlantId, speciesId) == offsetof(PlantId, species));
    static_assert(sizeof(ForestDeadwoodRecord) == sizeof(DeadLog) && offsetof(ForestDeadwoodRecord, initialUnits) == offsetof(DeadLog, first) &&
        offsetof(ForestDeadwoodRecord, nutrientCarry) == offsetof(DeadLog, feeds) && offsetof(ForestDeadwoodRecord, fromFall) == offsetof(DeadLog, fell));
    return {reinterpret_cast<const DeadLog*>(of.data()), of.size()};
}
template <class Cell> std::span<const SoilFood> cells(const std::vector<Cell>& of) {
    static_assert(sizeof(Cell) == sizeof(SoilFood) && offsetof(Cell, z) == offsetof(SoilFood, z));
    return {reinterpret_cast<const SoilFood*>(of.data()), of.size()};
}
std::span<const WaterFood> cells(const std::vector<ForestMicroWaterCell>& of) {
    static_assert(sizeof(ForestMicroWaterCell) == sizeof(WaterFood) && offsetof(ForestMicroWaterCell, z) == offsetof(WaterFood, z));
    return {reinterpret_cast<const WaterFood*>(of.data()), of.size()};
}
[[noreturn]] void fail(uint64_t fault, const char* what) {
    if (fault == TOO_MANY || fault == TOO_LATE) throw std::length_error(std::string(what) + " budget");
    if (fault == FULL) throw std::overflow_error(std::string(what) + " overflow");
    throw std::invalid_argument(std::string(what) + " input");
}

struct AskedWood : Asked {
    const std::function<ForestDeadwoodClimate(const ForestDeadwoodRecord&)>& climate;
    std::vector<ForestDeadwoodRecord>& logs;
};
WoodWeather woodWeather(void* user, int32_t log) {
    auto& a = *static_cast<AskedWood*>(user);
    return a.ask(WoodWeather{.warm = 0, .damp = -1}, [&]() -> WoodWeather {
        const auto c = a.climate ? a.climate(a.logs[size_t(log)]) : ForestDeadwoodClimate{};
        return {.warm = c.temperatureCentiC, .damp = int32_t(c.moisturePermille)};
    });
}

const FoodPlace noPlace{.body = 0, .rain = -1, .damp = 0, .under = 0, .vx = 0, .vz = 0, .hunger = 0};

struct AskedCoarse : Asked {
    const std::function<ForestNutrientCellClimate(int64_t, int64_t)>& climate;
    const std::function<std::optional<ForestNutrientDownstream>(int64_t, int64_t, const ForestNutrientCellClimate&)>& routing;
    static FoodPlace place(const ForestNutrientCellClimate& c) {
        return {.body = c.waterBodyKey, .rain = int32_t(c.rainfallPermille), .damp = int32_t(c.soilMoisturePermille), .under = int32_t(c.submergedPermille),
            .vx = c.currentXcmPerSec, .vz = c.currentZcmPerSec, .hunger = int32_t(c.demandUnits)};
    }
    static FoodPlace soil(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<AskedCoarse*>(user);
        return a.ask(noPlace, [&] { return place(a.climate(x, z)); });
    }
    static FoodPlace water(void* user, int64_t x, int64_t z, uint64_t) { return soil(user, x, z); }
    static FoodWay way(void* user, int64_t x, int64_t z, FoodPlace p) {
        auto& a = *static_cast<AskedCoarse*>(user);
        return a.ask(FoodWay{.x = x, .z = z, .speed = INT32_MAX}, [&]() -> FoodWay {
            const auto to = a.routing(x, z, {uint32_t(p.rain), uint32_t(p.damp), uint32_t(p.under), p.vx, p.vz, p.body, uint32_t(p.hunger)});
            return to ? FoodWay{.x = to->x, .z = to->z, .speed = int32_t(std::min(to->speedCmPerSec, uint32_t(INT32_MAX)))} : FoodWay{.x = x, .z = z, .speed = -1};
        });
    }
};
struct AskedFine : Asked {
    const std::function<ForestMicroSoilSample(int64_t, int64_t)>& soils;
    const std::function<ForestMicroSample(int64_t, int64_t, uint64_t)>& waters;
    static FoodPlace soil(void* user, int64_t x, int64_t z) {
        auto& a = *static_cast<AskedFine*>(user);
        return a.ask(noPlace, [&]() -> FoodPlace {
            const auto s = a.soils(x, z);
            return {.body = 0, .rain = int32_t(s.rainfallPermille), .damp = int32_t(s.moisturePermille), .under = 0, .vx = 0, .vz = 0, .hunger = int32_t(s.demandUnits)};
        });
    }
    static FoodPlace water(void* user, int64_t x, int64_t z, uint64_t body) {
        auto& a = *static_cast<AskedFine*>(user);
        return a.ask(noPlace, [&]() -> FoodPlace {
            const auto s = a.waters(x, z, body);
            return {.body = s.bodyKey, .rain = 0, .damp = 0, .under = s.submerged ? 1000 : 0, .vx = s.currentXcmPerSec, .vz = s.currentZcmPerSec, .hunger = 0};
        });
    }
    static FoodWay way(void*, int64_t x, int64_t z, FoodPlace) { return {.x = x, .z = z, .speed = -1}; }
};

// One step over `soil` and `water`. `wood` changes only if nothing went wrong; its water is left to the caller.
template <class From> std::pair<std::vector<WaterFood>, std::array<uint64_t, FEED>> feed(ForestDeadwoodResource& wood, uint64_t tick, const FoodRules& rules,
    std::span<const WaterFood> water, std::span<const FoodLink> links, From& asked) {
    std::array<uint64_t, FEED> report{};
    auto numbers = book(wood, rules.fine);
    auto soil = wood.soil;
    const auto got = nemi_fdg_wood_feed(items(cells(soil)), items(water), items(links), rules, items(std::span(numbers)), tick, {From::soil, &asked}, {From::water, &asked},
        {From::way, &asked}, items(std::span(report)));
    asked.check();
    if (report[FEED_FAULT]) fail(report[FEED_FAULT], "TerraWeave nutrient cycle");
    const bool changed = report[ATE] || report[WASHES] || report[CARRIED] || report[JOINED];
    if (changed && wood.revision == UINT64_MAX) throw std::overflow_error("TerraWeave nutrient revision overflow");
    auto out = detail::copiedAs<WaterFood>(got);
    soil.resize(size_t(report[SOIL_LEFT]));
    wood.soil = std::move(soil);
    wood.totalAbsorbedUnits = numbers[EATEN];
    wood.totalLeachedUnits = numbers[WASHED];
    wood.soilCursor = numbers[NEXT_SOIL];
    (rules.fine ? wood.microWaterCursor : wood.waterCursor) = numbers[NEXT_WATER];
    wood.nutrientInitialized = true;
    wood.lastNutrientTick = tick;
    wood.revision += changed;
    return {std::move(out), report};
}
} // namespace

bool goodDeadwood(const ForestDeadwoodResource& w) {
    const SmallMemory memory;
    const auto numbers = book(w, false);
    return nemi_fdg_wood_good(items(logs(w.logs)), items(cells(w.soil)), items(cells(w.water)), items(cells(w.microWater)), items(std::span(numbers)));
}
uint32_t fertileGround(std::span<const ForestDeadwoodSoilCell> soil, int64_t x, int64_t z, uint32_t ground) {
    const SmallMemory memory;
    return uint32_t(nemi_fdg_wood_fertile({const_cast<SoilFood*>(reinterpret_cast<const SoilFood*>(soil.data())), int64_t(soil.size())}, x, z, int32_t(ground)));
}
uint64_t woodOfPlant(uint32_t rootRadius, bool tree) {
    const SmallMemory memory;
    return uint64_t(nemi_fdg_wood_matter(int32_t(rootRadius), tree));
}
int32_t rotsAt(const ForestDeadwoodClimate& c) {
    const SmallMemory memory;
    return nemi_fdg_wood_rots({.warm = c.temperatureCentiC, .damp = int32_t(std::min(c.moisturePermille, 1001u))});
}

ForestDeadwoodDecayOutcome rotWood(ForestDeadwoodResource& wood, uint64_t tick, const ForestDeadwoodDecaySettings& settings,
    const std::function<ForestDeadwoodClimate(const ForestDeadwoodRecord&)>& climate) {
    const ThreadMemory memory;
    const size_t total = wood.logs.size();
    const size_t count = std::min<size_t>(settings.maxLogsPerStep, total);
    const size_t start = total ? size_t(wood.cursor % total) : 0;
    std::vector<ForestDeadwoodRecord> some(count);
    for (size_t i = 0; i < count; ++i) some[i] = wood.logs[(start + i) % total];
    auto numbers = book(wood, false);
    std::vector<int32_t> gone(count);
    std::array<uint64_t, ROT> report{};
    // The caller sees a log as it was and with its new time, as Fledge has not written it back yet.
    auto seen = some;
    for (auto& log : seen) log.lastEvaluatedTick = tick;
    AskedWood asked{{}, climate, seen};
    const auto soil = nemi_fdg_wood_rot(items(logs(some)), items(cells(wood.soil)), items(std::span(numbers)), tick, settings.maxElapsedTicksPerLog,
        {woodWeather, &asked}, items(std::span(gone)), items(std::span(report)));
    asked.check();
    if (report[ROT_FAULT]) fail(report[ROT_FAULT], "TerraWeave deadwood");
    if (report[LOST] && wood.revision == UINT64_MAX) throw std::overflow_error("TerraWeave deadwood revision overflow");
    ForestDeadwoodDecayOutcome result;
    result.processed = count;
    result.decayedUnits = report[LOST];
    result.nutrientsReturned = report[FED];
    result.respiredUnits = report[LOST] - report[FED];
    for (size_t i = 0; i < size_t(report[GONE]); ++i) result.fullyDecayed.push_back(some[size_t(gone[i])].id);
    wood.soil = detail::copiedAs<ForestDeadwoodSoilCell>(soil);
    for (size_t i = 0; i < count; ++i) wood.logs[(start + i) % total] = some[i];
    wood.totalRespiredUnits = numbers[AIR];
    wood.initialized = true;
    wood.lastStepTick = tick;
    wood.cursor = total ? (start + count) % total : 0;
    wood.revision += report[LOST] != 0;
    result.revision = wood.revision;
    return result;
}

ForestNutrientCycleOutcome feedForest(ForestDeadwoodResource& wood, uint64_t tick, const ForestNutrientCycleSettings& s, std::span<const ForestNutrientJunctionLink> links,
    const std::function<ForestNutrientCellClimate(int64_t, int64_t)>& climate,
    const std::function<std::optional<ForestNutrientDownstream>(int64_t, int64_t, const ForestNutrientCellClimate&)>& routing) {
    static_assert(sizeof(ForestNutrientJunctionLink) == sizeof(FoodLink) && offsetof(ForestNutrientJunctionLink, targetBodyKey) == offsetof(FoodLink, to_body) &&
        offsetof(ForestNutrientJunctionLink, maxTransferUnits) == offsetof(FoodLink, most));
    const ThreadMemory memory;
    std::vector<WaterFood> water;
    water.reserve(wood.water.size());
    for (const auto& c : wood.water) water.push_back({.body = 0, .x = c.x, .z = c.z, .units = c.dissolvedUnits});
    AskedCoarse asked{{}, climate, routing};
    const auto [after, report] = feed(wood, tick,
        {.soils = int32_t(s.maxSoilCellsPerStep), .waters = int32_t(s.maxWaterCellsPerStep), .links = int32_t(s.maxJunctionTransfersPerStep),
            .eaten = int32_t(s.maxUptakeUnitsPerCell), .washed = int32_t(s.maxLeachUnitsPerCell), .carried = int32_t(s.maxAdvectionUnitsPerCell),
            .least = int32_t(s.minFlowCmPerSec), .fine = false, .routed = bool(routing)},
        water, {reinterpret_cast<const FoodLink*>(links.data()), links.size()}, asked);
    wood.water.clear();
    for (const auto& c : after) wood.water.push_back({c.x, c.z, c.units});
    return {size_t(report[SOILS]), size_t(report[WATERS]), report[ATE], report[WASHES], report[CARRIED] + report[JOINED], report[JOINED], uint32_t(report[LINKS]), wood.revision};
}

ForestMicroOutcome feedForest(ForestDeadwoodResource& wood, uint64_t tick, const ForestMicroSettings& s, std::span<const ForestMicroJunction> links,
    const std::function<ForestMicroSoilSample(int64_t, int64_t)>& soil, const std::function<ForestMicroSample(int64_t, int64_t, uint64_t)>& water) {
    const ThreadMemory memory;
    std::vector<FoodLink> ways;
    for (const auto& l : links)
        ways.push_back({.key = l.linkKey, .x = l.source.x, .z = l.source.z, .to_x = l.destination.x, .to_z = l.destination.z, .body = l.source.bodyKey,
            .to_body = l.destination.bodyKey, .most = l.maximumUnits});
    AskedFine asked{{}, soil, water};
    const auto before = wood.microWater;
    const auto [after, report] = feed(wood, tick,
        {.soils = int32_t(s.maxSoilPerStep), .waters = int32_t(s.maxWaterPerStep), .links = int32_t(s.maxJunctions), .eaten = int32_t(s.maxUptakePerSoil),
            .washed = int32_t(s.maxLeachPerSoil), .carried = int32_t(s.maxTransportPerWater), .least = int32_t(s.minimumFlowCmPerSec), .fine = true, .routed = false},
        cells(before), ways, asked);
    wood.microWater.assign(reinterpret_cast<const ForestMicroWaterCell*>(after.data()), reinterpret_cast<const ForestMicroWaterCell*>(after.data()) + after.size());
    return {true, uint32_t(report[SOILS]), uint32_t(report[WATERS]), uint32_t(report[LINKS]), report[ATE], report[WASHES], report[CARRIED], report[JOINED], wood.revision};
}
} // namespace nemi::fledge

// The life of a forest (engine/fledge/plant_soil.fdg, forest.fdg, dead_wood.fdg, grass_cover.fdg, earthworks.fdg) through engine/world. All of it
// belongs to the simulation and is compared with digests of the C++ that was here before, to the bit.
#include "engine/world/TerraWeaveForestEcology.h"
#include "engine/world/TerraWeaveForestMicroNutrients.h"
#include "engine/world/TerraWeaveForestNutrientCycle.h"
#include "engine/world/TerraWeaveShoreRecovery.h"
#include <cstdio>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
uint64_t state = 1, sum = 0;
int bad = 0;

uint64_t mixed(uint64_t z) {
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
uint64_t next() { return mixed(state += 0x9e3779b97f4a7c15ull); }
int64_t whole(int64_t low, int64_t high) { return low + int64_t(next() % uint64_t(high - low + 1)); }
uint32_t some(uint32_t n) { return uint32_t(next() % n); }

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
template <class T> void addAll(T& v) {
    std::string bytes;
    Archive a(&bytes);
    a(v);
    for (const char c : bytes) add(uint8_t(c));
}
void done(const char* what, uint64_t expected) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    state = 1, sum = 0;
}

std::vector<AnchoredPlant> plants(int n, int64_t field) {
    std::vector<AnchoredPlant> out;
    for (int i = 0; i < n; ++i) {
        AnchoredPlant p;
        p.anchor.plantKey = next() | 1;
        p.anchor.speciesId = 3 * (1 + some(6));
        p.anchor.roots = defaultRootProfile(some(3) ? PlantHabit::Tree : PlantHabit::Shrub);
        p.anchor.roots.radiusCm = 20 + int32_t(some(300));
        p.anchor.xCm = whole(-field, field);
        p.anchor.zCm = whole(-field, field);
        p.anchor.plantedHeightCm = int32_t(some(500));
        p.fallen = some(30) == 0;
        if (some(3)) {
            p.environment.ageTicks = some(5000);
            p.environment.matureTicks = some(3) ? 400 : 0;
            p.environment.lifespanTicks = some(2) ? 90000 : 0;
        }
        out.push_back(p);
    }
    return out;
}

void ecology(const char* what, int n, int steps, int64_t field, bool mapped, uint64_t expected) {
    std::vector<ForestEcologySpecies> kinds;
    for (uint32_t k = 1; k <= 5; ++k) {
        ForestEcologySpecies s;
        s.speciesId = k * 3;
        s.matureTicks = 200 + 100 * k;
        s.lifespanTicks = 40000 * k;
        s.seedIntervalTicks = 100 + k * 30;
        s.shadeDeathTicks = 20000;
        s.floodDeathTicks = 9000;
        s.droughtDeathTicks = 8000;
        s.crownRadiusFactorPermille = 1000 + k * 900;
        s.seedSpreadCm = 500 * k;
        if (k % 2) s.inheritancePermille = 700, s.variationPermille = 40 * k;
        kinds.push_back(s);
    }
    auto all = plants(n, field);
    ForestEcologyResource forest;
    ForestEcologySettings settings;
    settings.maxTrackedPlants = uint32_t(n + n / 2 + 100);
    settings.maxRecruitsPerStep = 24;
    ForestEcologyGeometry round;
    round.light = [](const AnchoredPlant& p, uint32_t sun) { return uint32_t(sun * (500 + p.anchor.plantKey % 500) / 1000); };
    round.recruit = [](const AnchoredPlant& p, AnchoredPlantId child, int64_t x, int64_t z) -> std::optional<RootAnchor> {
        if ((x + z) % 3 == 0) return {};
        auto a = p.anchor;
        a.plantKey = child.key;
        a.xCm = x;
        a.zCm = z;
        a.plantedHeightCm = int32_t(x % 100);
        return a;
    };
    const auto ground = [](int64_t x, int64_t z) -> std::optional<int32_t> {
        if ((x + z) % 7 == 0) return {};
        return int32_t(x % 300);
    };
    for (int step = 0; step < steps; ++step) {
        const uint64_t tick = uint64_t(step) * 97;
        const ForestEcologyClimateSampler air = [tick](const AnchoredPlant& p) {
            const uint64_t h = mixed(p.anchor.plantKey + tick / 3000);
            return ForestEcologyClimate{uint32_t(600 + h % 401), uint32_t((h >> 10) % 700), uint32_t(200 + (h >> 20) % 801), uint32_t(300 + (h >> 30) % 701)};
        };
        const auto now = advanceForestEcology(forest, all, tick, kinds, ground, step % 5 == 4 ? ForestEcologyClimateSampler{} : air, settings, mapped ? &round : nullptr);
        add(now.processed, now.populationChanged, now.revision);
        for (const auto& c : now.changed) add(c.speciesId, c.key);
        for (const auto& c : now.died) add(c.id.key, c.tick);
        for (const auto& c : now.born) add(c.id.key, c.parent.key, c.parent.speciesId, c.xCm, c.zCm, c.tick);
        if (step % 29 == 28) all.erase(all.begin() + int64_t(some(uint32_t(all.size()))));
    }
    addAll(forest);
    for (const auto& p : all) add(p.anchor.plantKey, p.anchor.xCm, p.anchor.plantedHeightCm, p.fallen, p.environment.ageTicks, p.environment.lightPermille);
    done(what, expected);
}

ForestDeadwoodResource wood(int n, int64_t field) {
    ForestDeadwoodResource out;
    for (int i = 0; i < n; ++i) {
        ForestDeadwoodRecord log;
        log.id = {1 + uint32_t(i % 5), uint64_t(i) * 7 + 1};
        log.xCm = whole(-field, field);
        log.zCm = whole(-field, field);
        log.remainingUnits = log.initialUnits = 100 + some(9000);
        log.rateUnitsPer1000Ticks = 40 + some(3000);
        log.nutrientsPermille = some(1001);
        out.totalInitialUnits += log.initialUnits;
        out.logs.push_back(log);
    }
    std::sort(out.logs.begin(), out.logs.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
    return out;
}

void coarse(ForestDeadwoodResource& w, uint64_t tick, int step) {
    const auto air = [tick](int64_t x, int64_t z) {
        const uint64_t h = mixed(uint64_t(x * 7919 + z) + tick / 2000);
        ForestNutrientCellClimate c;
        c.rainfallPermille = uint32_t(h % 1001);
        c.soilMoisturePermille = uint32_t((h >> 10) % 1001);
        c.submergedPermille = (h >> 20) % 4 ? uint32_t((h >> 22) % 1001) : 0;
        c.currentXcmPerSec = int32_t((h >> 30) % 241) - 120;
        c.currentZcmPerSec = int32_t((h >> 40) % 241) - 120;
        c.waterBodyKey = (h >> 50) % 3;
        c.demandUnits = uint32_t((h >> 52) % 60);
        return c;
    };
    std::vector<ForestNutrientJunctionLink> links;
    for (uint64_t k = 1; k <= 90 && !w.water.empty(); ++k) {
        const uint64_t h = mixed(k + uint64_t(step));
        const auto& c = w.water[h % w.water.size()];
        links.push_back({k * 2, c.x, c.z, c.x + 1, c.z - 1, k, k + 1, uint32_t(h % 50)});
    }
    ForestNutrientRouting route;
    if (step % 3 == 0)
        route = [](int64_t x, int64_t z, const ForestNutrientCellClimate& c) -> std::optional<ForestNutrientDownstream> {
            if (c.demandUnits % 5 == 0) return {};
            return ForestNutrientDownstream{x - 1, z, uint32_t(c.demandUnits)};
        };
    const auto r = advanceForestNutrientCycle(w, tick, air, {}, links, route);
    add(r.soilCellsProcessed, r.waterCellsProcessed, r.absorbedUnits, r.leachedUnits, r.advectedUnits, r.junctionTransferredUnits, r.junctionLinksProcessed, r.revision);
    if (w.water.empty()) return;
    const auto c = w.water[some(uint32_t(w.water.size()))];
    add(exportForestDissolvedNutrients(w, c.x, c.z, 40, uint64_t(step)));
}

void fine(ForestDeadwoodResource& w, uint64_t tick, int step) {
    const auto soil = [tick](int64_t x, int64_t z) {
        const uint64_t h = mixed(uint64_t(x * 7919 + z) + tick / 2000);
        return ForestMicroSoilSample{uint32_t(h % 1001), uint32_t((h >> 10) % 1001), uint32_t((h >> 20) % 60)};
    };
    const auto water = [](int64_t x, int64_t z, uint64_t before) {
        const uint64_t h = mixed(uint64_t((x >> 3) * 7919 + (z >> 2)));
        ForestMicroSample m;
        m.bodyKey = before && h % 5 ? before : 1 + h % 4;
        m.submerged = (h >> 8) % 5 != 0;
        m.currentXcmPerSec = int32_t((h >> 30) % 241) - 120;
        m.currentZcmPerSec = int32_t((h >> 40) % 241) - 120;
        return m;
    };
    std::vector<ForestMicroJunction> links;
    for (uint64_t k = 1; k <= 60 && !w.microWater.empty(); ++k) {
        const uint64_t h = mixed(k + uint64_t(step));
        const auto& c = w.microWater[h % w.microWater.size()];
        links.push_back({k * 2, {c.bodyKey, c.x, c.z}, {c.bodyKey + 1, c.x + 1, c.z}, uint32_t(h % 50)});
    }
    const auto r = advanceForestMicroNutrients(w, tick, soil, water, {}, links);
    add(r.due, r.soilProcessed, r.waterProcessed, r.junctionsProcessed, r.absorbed, r.leached, r.advected, r.junctionTransferred, r.stateRevision);
    if (w.microWater.empty()) return;
    const auto c = w.microWater[some(uint32_t(w.microWater.size()))];
    add(exportForestMicroDissolvedNutrients(w, {c.bodyKey, c.x, c.z}, 40, uint64_t(step)));
}

void rotting(const char* what, bool small, uint64_t expected) {
    constexpr int64_t field = 200000;
    auto w = wood(2000, field);
    AnchoredPlant extra;
    extra.anchor.plantKey = 999999;
    extra.anchor.speciesId = 77;
    extra.anchor.roots = defaultRootProfile(PlantHabit::Shrub);
    add(seedForestDeadwood(w, extra, 0));
    add(seedForestDeadwood(w, extra, 0));
    for (int step = 1; step <= 90; ++step) {
        const uint64_t tick = uint64_t(step) * 300;
        const auto r = advanceForestDeadwood(w, tick, {64, 300}, [tick](const ForestDeadwoodRecord& l) {
            return ForestDeadwoodClimate{int32_t((l.id.key * 31 + tick) % 9000) - 3000, uint32_t((l.id.key + l.lastEvaluatedTick + l.remainingUnits) % 1001)};
        });
        add(r.processed, r.decayedUnits, r.nutrientsReturned, r.respiredUnits, r.revision);
        for (const auto& id : r.fullyDecayed) add(id.key, id.speciesId);
        if (small) fine(w, tick, step);
        else coarse(w, tick, step);
        if (step % 7 == 0) add(extractForestDeadwood(w, w.logs[some(uint32_t(w.logs.size()))].id));
        const int64_t x = whole(0, field), z = whole(-field, 0);
        add(deadwoodNutrientsPermille(w, x, z, 500));
    }
    addAll(w);
    done(what, expected);
}

void roots() {
    for (int i = 0; i < 20000; ++i) {
        RootAnchor a;
        a.plantKey = next();
        a.speciesId = 1 + some(9);
        a.xCm = whole(-1000000000, 1000000000);
        a.zCm = i % 50 ? whole(0, 200000) : kWorldLimitCm - whole(0, 100);
        a.plantedHeightCm = int32_t(whole(-2000, 2000));
        a.roots = defaultRootProfile(PlantHabit(some(10) ? some(2) : 2));
        if (a.roots.radiusCm) a.roots.radiusCm = 1 + int32_t(some(400)), a.roots.depthCm = 1 + int32_t(some(200)), a.roots.segmentCount = 1 + some(16);
        const uint64_t seed = next();
        const auto s = evaluateRootSupport(a, [seed](int64_t x, int64_t z) -> std::optional<int32_t> {
            const uint64_t v = mixed(seed ^ uint64_t(x * 31 + z));
            if (v % 9 == 0) return {};
            return int32_t((v >> 8) % 4400) - 2400;
        });
        add(s.exposedCm, s.supportPermille, s.hasVisibleRoots, s.uprooted, s.fallDirectionXPermille, s.fallDirectionZPermille);
        for (const auto& e : generateExposedRoots(a, s)) add(e.startYcm, e.endXcm, e.endYcm, e.endZcm, e.radiusCm);
    }
    RootSupportRegistry held;
    for (int i = 0; i < 500; ++i) {
        RootAnchor a;
        a.plantKey = uint64_t(i) + 1;
        a.speciesId = 1 + uint32_t(i % 3);
        a.xCm = i * 100;
        a.roots = defaultRootProfile(PlantHabit::Tree);
        held.upsert(a);
    }
    const auto fell = held.initialize([](int64_t x, int64_t) -> std::optional<int32_t> { return x % 700 < 350 ? -500 : 0; }, 3, 4);
    for (const auto& f : fell.fell) add(f.id.key, f.fallDirectionXPermille, f.fallDirectionZPermille);
    done("roots", 0xafbe5db690ae3124ull);
}

GrassPatch patch(uint64_t key) {
    GrassPatch g;
    g.key = key;
    g.seed = next();
    g.bounds.minX = whole(-60000, 60000);
    g.bounds.minZ = whole(-60000, 60000);
    g.bounds.maxX = g.bounds.minX + whole(1, 6400);
    g.bounds.maxZ = g.bounds.minZ + whole(1, 6400);
    g.maximumBlades = some(262145);
    g.coveragePermille = some(1001);
    g.environment.ageTicks = some(100000);
    g.environment.matureTicks = some(3) ? some(50000) : 0;
    g.environment.lifespanTicks = some(2) ? some(150000) : 0;
    g.environment.lightPermille = some(1001);
    g.environment.waterPermille = some(1001);
    g.environment.nutrientsPermille = some(1001);
    return g;
}

void grass() {
    for (int i = 0; i < 20000; ++i) {
        const auto g = patch(next());
        const auto look = plantAppearance(g.environment);
        add(look.sizePermille, look.foliagePermille, look.vigorPermille, look.agingPermille);
        const auto w = prepareGrassPatch(g);
        add(w.bladeCount, w.meanAgePermille);
        if (!w.bladeCount) continue;
        const auto b = sampleGrassBlade(g, some(w.bladeCount));
        add(b.xCm, b.zCm, b.agePermille, b.lightPermille, b.visualScalePermille);
    }
    done("grass", 0xc8d76a8212e2261dull);
}

void cover() {
    std::vector<GrassPatch> all;
    for (uint64_t k = 1; k <= 1000; ++k) all.push_back(patch(k * 3));
    GrassCoverRegistry registry;
    registry.setSnapshot(all);
    for (int i = 0; i < 100; ++i) {
        const int32_t side = i % 3 == 0 ? 9000 : i % 3 == 1 ? 200 : 50;
        EarthworkChange change;
        change.revision = uint64_t(i);
        const int64_t x0 = whole(-60000, 60000) / side, z0 = whole(-60000, 60000) / side, n = whole(1, 30);
        for (int64_t z = 0; z < n; ++z)
            for (int64_t x = 0; x < n; ++x) change.vertices.push_back({{x0 + x, z0 + z}, 0, int32_t(whole(-30, 30))});
        for (const auto& c : registry.applyEarthwork(change, side)) add(c.key, c.beforeCoveragePermille, c.afterCoveragePermille, c.earthRevision);
    }
    for (const auto& p : registry.snapshot()) add(p.key, p.coveragePermille);
    ShoreRecoveryResource shore;
    for (uint64_t i = 0; i < 100; ++i) {
        const uint64_t tick = i * 700;
        const auto r = advanceShoreRecovery(shore, all, tick, [tick](const GrassPatch& p) {
            const uint64_t h = mixed(p.key + tick / 20000);
            return ShorePatchClimate{(h >> 5) % 3 ? 0u : uint32_t(h % 1001), uint32_t((h >> 10) % 1001), uint32_t((h >> 20) % 1001), uint32_t((h >> 30) % 1001)};
        });
        add(r.evaluatedPatches, r.revision);
        for (const auto& c : r.changed) add(c.key, c.oldCoveragePermille, c.newCoveragePermille, c.soilCoverPermille, c.environment.ageTicks, c.environment.lightPermille);
    }
    addAll(shore);
    done("cover", 0x6f99b319e02f6e74ull);
}

void digging() {
    EarthworksLayer earth(200, [](int64_t x, int64_t z) { return int32_t((x * 3 + z * 7) % 900); }, -300);
    for (int i = 0; i < 500; ++i) {
        EarthworkBrush b;
        b.centerXcm = whole(-30000, 30000);
        b.centerZcm = whole(-30000, 30000);
        b.radiusCm = 1 + int32_t(some(i % 10 ? 2000 : 9000));
        b.depthCm = 1 + int32_t(some(400));
        b.mode = EarthworkMode(some(2));
        const auto c = earth.sculpt(b);
        add(c.revision, c.movedVolumeCm3, c.dirty.minX, c.dirty.minZ, c.dirty.maxX, c.dirty.maxZ);
        for (const auto& v : c.vertices) add(v.vertex.x, v.vertex.z, v.beforeCm, v.afterCm);
    }
    done("digging", 0x47d0551d40be1737ull);
}
} // namespace

int main() {
    ecology("sparse forest", 1500, 200, 60000, false, 0xf0294943ccc40336ull);
    ecology("dense forest", 1500, 200, 4000, false, 0x33ac4aa2116ca7f7ull);
    ecology("round forest", 1000, 150, 60000, true, 0xed150657f19dea2bull);
    rotting("coarse water", false, 0x3115b15910e10b6cull);
    rotting("fine water", true, 0xcdbe8c2608d67811ull);
    roots();
    grass();
    cover();
    digging();
    if (!bad) std::puts("ok");
    return bad != 0;
}

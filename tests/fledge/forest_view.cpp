// Wind over a forest, whose ground is whose, and which plants one sees (engine/fledge/forest_wind.fdg, owned_ground.fdg, forest_view.fdg behind
// engine/world). The digests are those of the C++ before. Prints times with an argument.
#include "engine/core/HashPrimitives.h"
#include "engine/core/Random.h"
#include "engine/world/TerraWeaveForestScene.h"
#include "engine/world/VegetationOwnershipCatalog.h"
#include <chrono>
#include <cstdio>
#include <string>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
int failed = 0;
constexpr uint64_t kStart = 1469598103934665603ull;
template <class T> void add(uint64_t& h, const T& v) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&v), sizeof v, h); }
void add(uint64_t& h, const std::string& s) { h = fnv1a64(reinterpret_cast<const uint8_t*>(s.data()), s.size(), h), add(h, uint8_t(255)); }
void add(uint64_t& h, const ForestTreeIdentity& t) { add(h, t.key), add(h, t.speciesId); }
void add(uint64_t& h, const RootState& r) {
    add(h, r.plantKey), add(h, r.speciesId), add(h, uint8_t(r.habit)), add(h, r.plantedHeightCm), add(h, r.exposedCm), add(h, r.supportPermille);
}
void add(uint64_t& h, const FoliageInstance& p) {
    add(h, p.key), add(h, p.speciesId), add(h, p.xCm), add(h, p.zCm), add(h, p.heightCm), add(h, p.yawMilliDegrees), add(h, p.scalePermille), add(h, p.ageTicks);
    add(h, p.matureTicks), add(h, p.lifespanTicks), add(h, p.lightPermille), add(h, p.waterPermille), add(h, p.nutrientsPermille), add(h, uint8_t(p.habit));
    add(h, p.foliagePermille);
}
void add(uint64_t& h, const std::vector<FloraBatch>& all) {
    for (const auto& b : all) {
        add(h, b.speciesId), add(h, uint8_t(b.lod)), add(h, uint64_t(b.instances.size()));
        for (const auto& p : b.instances) add(h, p);
    }
}
void add(uint64_t& h, const ForestWindState& w) { h = fnv1a64(reinterpret_cast<const uint8_t*>(&w), sizeof w, h); }
template <class F> void tried(uint64_t& h, F f) {
    try { f(); } catch (const std::exception& e) { add(h, std::string(e.what())); }
}
void same(const char* what, uint64_t h, uint64_t wanted) {
    std::printf("%s 0x%016llx\n", what, (unsigned long long)h);
    if (h != wanted) std::printf("FAILED %s, expected 0x%016llx\n", what, (unsigned long long)wanted), ++failed;
}
int64_t between(Random& r, int64_t from, int64_t to) { return from + int64_t(r.below(uint32_t(to - from + 1))); }

ForestWindState wind(Random& r, bool wild) {
    const int64_t e = wild ? 5200 : 3500;
    return {int32_t(between(r, -e, e)), int32_t(between(r, -e, e)), r.below(wild ? 1010 : 1001), wild ? r.below(4200) : 8 + r.below(4089), r.below(wild ? 3100 : 3001),
            r.below(1001)};
}
uint64_t winds(int rounds) {
    Random r(5);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        tried(h, [&] { const auto w = wind(r, true); validateForestWind(w), add(h, uint8_t(1)); });
        const auto w = wind(r, false);
        for (int k = 0; k < 8; ++k) {
            uint64_t tick = r.next();
            tick >>= r.below(60);
            const auto lean = forestTreeLean(w, tick, r.next());
            add(h, lean.towardX), add(h, lean.towardZ);
        }
        ForestWindField f;
        f.columns = 2 + r.below(6), f.rows = 2 + r.below(6);
        const int least = r.below(30) ? 100 : 90, widest = r.below(5) ? 9000 : 10000000;
        f.spacingCm = int32_t(between(r, least, widest));
        f.originXcm = between(r, -100000, 100000), f.originZcm = between(r, -100000, 100000);
        if (r.below(20) == 0) f.originXcm = r.below(2) ? 999990000 : -1000000100;
        for (uint32_t k = 0; k < f.columns * f.rows; ++k) f.samples.push_back({int32_t(between(r, -3500, 3500)), int32_t(between(r, -3500, 3500)), r.below(1001)});
        if (r.below(20) == 0) f.samples[r.below(uint32_t(f.samples.size()))].xCmPerSec = 5001;
        if (r.below(20) == 0) f.samples.pop_back();
        bool good = false;
        tried(h, [&] { f.validate(), good = true, add(h, uint8_t(2)); });
        if (!good) continue;
        const int64_t wide = int64_t(f.columns) * f.spacingCm, deep = int64_t(f.rows) * f.spacingCm;
        for (int k = 0; k < 16; ++k) {
            const int64_t x = f.originXcm - 50 + between(r, 0, wide), z = f.originZcm - 50 + between(r, 0, deep);
            const auto a = sampleForestWindField(&f, x, z, w);
            add(h, a), add(h, blendForestWind(a, w, r.below(1200)));
        }
        add(h, sampleForestWindField(&f, f.originXcm + (f.columns - 1) * int64_t(f.spacingCm), f.originZcm, w)), add(h, sampleForestWindField(nullptr, 0, 0, w));
    }
    return h;
}

uint64_t grounds(int rounds) {
    Random r(9);
    uint64_t h = kStart;
    const auto told = [&](const std::optional<VegetationOwnershipCatalog>& c, int64_t reach) {
        add(h, uint8_t(c.has_value()));
        if (!c) return;
        add(h, c->revision());
        for (const auto& g : c->groups()) add(h, g.id), add(h, g.area.minX), add(h, g.area.minZ), add(h, g.area.maxX), add(h, g.area.maxZ), add(h, uint8_t(g.owner));
        for (int k = 0; k < 20; ++k) {
            const int64_t x = between(r, -reach, reach), z = between(r, -reach, reach);
            const auto* g = c->find(x, z);
            add(h, g ? g->id : 0), add(h, uint8_t(c->owns(VegetationOwner::Forest, x, z))), add(h, uint8_t(c->owns(VegetationOwner::Horizon, x, z)));
        }
    };
    for (int i = 0; i < rounds; ++i) {
        const int64_t side = between(r, r.below(20) ? 100 : 50, 900), n = between(r, 1, 6);
        const VegetationOwnershipRect all{-n * side - between(r, 0, 200), -n * side, n * side, n * side + between(r, r.below(20) ? 0 : -3, 300)};
        std::vector<std::pair<int64_t, int64_t>> cells;
        for (int64_t z = -n; z < n; ++z)
            for (int64_t x = -n; x < n; ++x)
                if (r.below(3) == 0) cells.push_back({x, z});
        if (r.below(20) == 0 && !cells.empty()) cells.push_back(cells.front());
        if (r.below(20) == 0) cells.push_back({n, 0});
        for (size_t k = cells.size(); k > 1; --k) std::swap(cells[k - 1], cells[r.below(uint32_t(k))]);
        const auto c = VegetationOwnershipCatalog::fromForestCells(r.below(20), all, side, cells);
        told(c, 7 * side);
        // Any groups: halves, and halves of them, some wrong.
        std::vector<VegetationOwnershipGroup> g{{1, {-1000, -1000, 1000, 1000}, VegetationOwner::Forest}};
        for (uint32_t k = r.below(12); k > 0; --k) {
            auto& from = g[r.below(uint32_t(g.size()))];
            if (from.area.maxX - from.area.minX < 4 || from.area.maxZ - from.area.minZ < 4) continue;
            auto other = from;
            if (r.below(2)) other.area.minX = from.area.maxX = between(r, from.area.minX + 1, from.area.maxX - 1);
            else other.area.minZ = from.area.maxZ = between(r, from.area.minZ + 1, from.area.maxZ - 1);
            other.owner = VegetationOwner(r.below(3)), g.push_back(other);
        }
        for (size_t k = 0; k < g.size(); ++k) g[k].id = k + 1;
        if (r.below(4) == 0) {
            auto& bad = g[r.below(uint32_t(g.size()))];
            switch (r.below(4)) {
            case 0: bad.area.maxX += 1; break;
            case 1: bad.area.minZ += 1; break;
            case 2: bad.id = 1; break;
            default: bad.owner = VegetationOwner(3);
            }
        }
        told(VegetationOwnershipCatalog::build(3, {-1000, -1000, 1000, 1000}, g), 1100);
    }
    return h;
}

FoliageInstance plant(Random& r, int64_t reach, uint32_t keys) {
    FoliageInstance p;
    p.key = 1 + r.below(keys), p.speciesId = 5 + r.below(3), p.xCm = between(r, -reach, reach), p.zCm = between(r, -reach, reach);
    p.heightCm = int32_t(between(r, -900, 900)), p.yawMilliDegrees = r.below(360000), p.scalePermille = 1 + r.below(2000);
    p.ageTicks = r.below(5000), p.matureTicks = r.below(3) ? r.below(4000) : 0, p.lifespanTicks = r.below(3) ? 0 : 1000 + p.matureTicks + r.below(6000);
    p.lightPermille = r.below(1001), p.waterPermille = r.below(1001), p.nutrientsPermille = r.below(1001);
    return p;
}
uint64_t pictures(int rounds) {
    Random r(21);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        FloraView v;
        v.highRangeCm = int32_t(r.below(4000)), v.mediumRangeCm = v.highRangeCm + int32_t(r.below(4000)), v.impostorBlendWidthCm = int32_t(r.below(3) ? r.below(3000) : 0);
        v.lowRangeCm = v.mediumRangeCm + v.impostorBlendWidthCm / 2 + int32_t(r.below(4000)), v.cullRangeCm = v.lowRangeCm + (v.impostorBlendWidthCm + 1) / 2 + int32_t(r.below(9000));
        v.farDensityPermille = r.below(1001), v.cameraXcm = between(r, -5000, 5000), v.cameraZcm = between(r, -5000, 5000);
        if (r.below(25) == 0) v.lowRangeCm -= int32_t(r.below(5000));
        if (r.below(40) == 0) v.farDensityPermille = 1001;
        if (r.below(40) == 0) v.cameraXcm = 1000000001;
        std::vector<FoliageInstance> all;
        for (uint32_t k = r.below(300); k > 0; --k) all.push_back(plant(r, 15000, 400));
        if (r.below(40) == 0 && !all.empty()) all[all.size() / 2].zCm = -1000000001;
        tried(h, [&] { add(h, buildFloraBatches(all, v)); });
    }
    return h;
}

// Everything one can do with the plants of a forest, in random order, and what one sees then.
uint64_t forests(int rounds, int steps) {
    Random r(33);
    uint64_t h = kStart;
    for (int i = 0; i < rounds; ++i) {
        ForestSceneSettings s;
        s.chunkSizeCm = int32_t(between(r, 1500, 3000)), s.radiusChunks = r.below(3), s.maxResidentChunks = 1 + r.below(20);
        s.scatter.spacingCm = 500, s.scatter.densityPermille = 900;
        s.view = {0, 0, 1500, 3000, 5000, 9000, 700, 800};
        TerraWeaveForestScene scene(s);
        for (uint32_t id = 5; id < 7; ++id) {
            TreeProfile t;
            t.speciesId = id, t.primaryBranches = 3;
            FoliageSpecies f;
            f.id = id, f.biomeMask = kLandBiomes | biomeBit(Biome::Ocean), f.maxSlopePermille = 100000;
            scene.addSpecies(t, f, id, {4, true});
        }
        std::vector<ForestTreeIdentity> known;
        const auto some = [&]() -> ForestTreeIdentity {
            if (r.below(60) == 0) return {r.below(3), r.below(2) * 5};
            if (known.empty() || r.below(12) == 0) return {1 + r.below(40), 5 + r.below(2)};
            return known[r.below(uint32_t(known.size()))];
        };
        const auto many = [&](uint32_t most, bool once) {
            std::vector<ForestTreeIdentity> out;
            for (uint32_t k = r.below(most); k > 0; --k) out.push_back(some());
            if (once && r.below(8)) {
                std::sort(out.begin(), out.end()), out.erase(std::unique(out.begin(), out.end()), out.end());
                for (size_t k = out.size(); k > 1; --k) std::swap(out[k - 1], out[r.below(uint32_t(k))]);
            }
            return out;
        };
        const auto growth = [&](ForestTreeIdentity id) {
            const uint64_t from = r.below(1000);
            uint64_t grown = from + r.below(1000);
            if (r.below(60) == 0) --grown;
            return ForestRegrowthSchedule{id, from, grown, r.below(80) ? 1 + r.below(1000) : 0};
        };
        const auto care = [&] {
            return PlantEnvironment{r.below(4000), r.below(3000), r.below(2) ? 0 : 4000 + r.below(3000), r.below(1001), r.below(1001), r.below(60) ? r.below(1001) : 1001};
        };
        ForestCameraCm eye{between(r, -90000, 90000), between(r, -90000, 90000)};
        for (int k = 0; k < steps; ++k) {
            tried(h, [&] {
                switch (r.below(16)) {
                case 0: eye.x += between(r, -4000, 4000), eye.z += between(r, -4000, 4000); [[fallthrough]];
                case 1: scene.streamAt(eye); break;
                case 2: add(h, uint8_t(scene.removeTree(some()))); break;
                case 3: add(h, uint8_t(scene.restoreTree(some()))); break;
                case 4: scene.setRemovedTrees(many(12, false)); break;
                case 5: scene.scheduleRegrowth(growth(some())); break;
                case 6: add(h, uint8_t(scene.cancelRegrowth(some()))); break;
                case 7: {
                    std::vector<ForestRegrowthSchedule> all;
                    for (const auto& id : many(12, true)) all.push_back(growth(id));
                    scene.setRegrowthSchedules(all);
                    break;
                }
                case 8: scene.setPlantEnvironment(some(), care()); break;
                case 9: scene.clearPlantEnvironment(some()); break;
                case 10: {
                    std::vector<ForestPlantCondition> all;
                    for (const auto& id : many(12, true)) all.push_back({id, care()});
                    scene.setPlantConditions(all);
                    break;
                }
                case 11: {
                    std::vector<RootState> all;
                    for (const auto& id : many(12, true)) {
                        RootState root;
                        root.plantKey = id.key, root.speciesId = id.speciesId, root.plantedHeightCm = int32_t(r.below(900)), root.exposedCm = r.below(90);
                        root.supportPermille = r.below(1001);
                        if (r.below(200) == 0) root.supportPermille += 1000;
                        all.push_back(root);
                    }
                    scene.setRootStates(all);
                    break;
                }
                case 12: scene.setFallenTrees(many(6, true)); break;
                case 13: scene.setDeadTrees(many(6, true)); break;
                case 14: {
                    std::vector<FoliageInstance> all;
                    for (uint32_t n = r.below(60); n > 0; --n) {
                        auto p = plant(r, 6000, 100000);
                        p.speciesId = r.below(300) ? 5 + r.below(2) : 7, p.xCm += eye.x, p.zCm += eye.z;
                        if (r.below(300) == 0) p.scalePermille = 0;
                        all.push_back(p);
                    }
                    if (r.below(8) == 0 && !all.empty()) all.push_back(all.front());
                    scene.setRecruitedPlants(all);
                    break;
                }
                default: scene.setPresentationTick(r.below(2200));
                }
            });
            tried(h, [&] {
                const auto all = scene.visibleBatches();
                add(h, all);
                if (k % 4 == 0) known.clear();
                for (const auto& b : all)
                    for (const auto& p : b.instances) known.push_back({p.key, p.speciesId});
            });
            tried(h, [&] {
                const int64_t x = eye.x + between(r, -5000, 5000), z = eye.z + between(r, -5000, 5000);
                const auto n = scene.nearestTreeAt(x, z, int32_t(between(r, r.below(30) ? 1 : 0, 3000)));
                if (n) add(h, *n);
            });
            tried(h, [&] {
                const int64_t x = eye.x + between(r, -6000, 4000), z = eye.z + between(r, -6000, 4000);
                const RectCm area{x, z, x + between(r, r.below(30) ? 1 : 0, 6000), z + between(r, 1, 6000)};
                for (const auto& p : scene.treesInRect(area, 1 + r.below(120))) add(h, p);
            });
            for (const auto& id : scene.removedTrees()) add(h, id);
            for (const auto& id : scene.fallenTrees()) add(h, id);
            for (const auto& id : scene.deadTrees()) add(h, id);
            for (const auto& g : scene.regrowthSchedules()) add(h, g.tree), add(h, g.regrowAtTick), add(h, g.matureAtTick), add(h, g.initialScalePermille);
            for (const auto& c : scene.plantConditions()) add(h, c.tree), add(h, c.environment.ageTicks), add(h, c.environment.nutrientsPermille);
            for (const auto& root : scene.rootStates()) add(h, root);
            if (const auto root = scene.rootState(some())) add(h, *root);
            add(h, uint64_t(scene.recruitedPlantCount())), add(h, uint64_t(scene.stats().chunks)), add(h, uint64_t(scene.stats().instances));
        }
    }
    return h;
}

template <class F> void timed(const char* what, int n, F f) {
    f();
    const auto from = std::chrono::steady_clock::now();
    for (int i = 0; i < n; ++i) f();
    std::printf("%s %.3f us\n", what, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - from).count() / n);
}
void times() {
    Random r(1);
    uint64_t h = 0;
    const auto w = wind(r, false);
    timed("lean of a tree", 200000, [&] { h += uint64_t(forestTreeLean(w, h & 1023, h).towardX); });
    ForestWindField f;
    f.columns = f.rows = 32, f.spacingCm = 3200;
    for (int k = 0; k < 1024; ++k) f.samples.push_back({int32_t(r.below(3000)), int32_t(r.below(3000)), r.below(1001)});
    timed("wind at a place", 200000, [&] { h += uint64_t(sampleForestWindField(&f, int64_t(h & 65535), 40000, w).xCmPerSec); });
    std::vector<FoliageInstance> all;
    for (int k = 0; k < 20000; ++k) all.push_back(plant(r, 24000, 1u << 30));
    timed("groups of 20000 plants", 50, [&] { h += buildFloraBatches(all, {0, 0, 3000, 9000, 12000, 24000, 650, 3000}).size(); });
    ForestSceneSettings s;
    s.scatter.spacingCm = 500, s.scatter.densityPermille = 900;
    TerraWeaveForestScene scene(s);
    TreeProfile t;
    t.speciesId = 5, t.primaryBranches = 3;
    FoliageSpecies sp;
    sp.id = 5, sp.biomeMask = kLandBiomes | biomeBit(Biome::Ocean), sp.maxSlopePermille = 100000;
    scene.addSpecies(t, sp, 5, {4, true});
    scene.streamAt({0, 0});
    std::vector<ForestTreeIdentity> cut;
    for (const auto& p : scene.treesInRect({-6000, -6000, 6000, 6000}, 100000)) cut.push_back({p.key, p.speciesId});
    scene.setRemovedTrees(cut);
    std::printf("%zu plants, %zu of them cut\n", scene.stats().instances, cut.size());
    timed("what one sees of a forest", 50, [&] { h += scene.visibleBatches().size(); });
    timed("nearest tree", 5000, [&] { h += scene.nearestTreeAt(9000, 9000, 700).has_value(); });
    timed("trees in 20 m", 5000, [&] { h += scene.treesInRect({8000, 8000, 10000, 10000}).size(); });
    std::printf("%llu\n", (unsigned long long)h);
}
} // namespace

int main(int n, char**) {
    same("wind", winds(3000), 0xdb283361eed6b2c5);
    same("ground", grounds(3000), 0x819c3775ec7f7055);
    same("picture", pictures(600), 0x2b969d5e6dba454c);
    same("forest", forests(12, 250), 0xe71ea3f424a896d6);
    if (n > 1) times();
    return failed;
}

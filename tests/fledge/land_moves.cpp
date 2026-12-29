// Shores, trees that fall, food in the water of an old save and news about the land (engine/fledge/shore_banks.fdg, fallen_tree.fdg, wood_split.fdg,
// land_news.fdg) through the headers of engine/world, compared with digests of the C++ that was here before.
#include "engine/world/TerraWeaveFallenTree.h"
#include "engine/world/TerraWeaveNereidMicroNutrients.h"
#include "engine/world/TerraWeaveReplication.h"
#include "engine/world/TerraWeaveShorelineRaster.h"
#include <chrono>
#include <cstdio>
#include <cmath>

using namespace nemi;
using namespace nemi::terraweave;

namespace {
constexpr bool kFixed = std::is_same_v<Real, Fixed>;
uint64_t state = 1, sum = 0;
int bad = 0;
int worked = 0, refused = 0;
double spent = 0;

uint64_t next() {
    uint64_t z = state += 0x9e3779b97f4a7c15ull;
    z = (z ^ z >> 30) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ z >> 27) * 0x94d049bb133111ebull;
    return z ^ z >> 31;
}
int64_t whole(int64_t low, int64_t high) { return low + int64_t(next() % uint64_t(high - low + 1)); }
int32_t some(int32_t low, int32_t high) { return int32_t(whole(low, high)); }
bool rarely(int one_in) { return next() % uint64_t(one_in) == 0; }
Real metres(int64_t cm) { return Real::fromRatio(cm, 100); }

template <class... T> void add(T... v) { ((sum = (sum ^ uint64_t(v)) * 1099511628211ull, sum ^= sum >> 29), ...); }
void addPlace(const Vec3& v) { add(q16(v.x), q16(v.y), q16(v.z)); }
template <class F> void timed(const F& f) {
    const auto from = std::chrono::steady_clock::now();
    f();
    spent += std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - from).count();
}
// What a call does, or which kind of fault it has.
template <class F> void attempt(const F& f) {
    try {
        f();
        ++worked;
    } catch (const std::length_error&) {
        add(1), ++refused;
    } catch (const std::out_of_range&) {
        add(2), ++refused;
    } catch (const std::overflow_error&) {
        add(3), ++refused;
    } catch (const std::invalid_argument&) {
        add(4), ++refused;
    }
}
void done(const char* what, uint64_t expected, bool talk) {
    if (sum != expected) std::printf("%s: 0x%016llx\n", what, static_cast<unsigned long long>(sum)), ++bad;
    if (talk) std::printf("%s: %d worked, %d refused, %.1f ms\n", what, worked, refused, spent);
    state = 1, sum = 0, worked = refused = 0, spent = 0;
}

int32_t hills(int64_t x, int64_t z) { return int32_t((x * 37 + z * 91) % 700 + (x / 900 * (z / 1100)) % 500 - 350); }

void someWater(World& world, std::vector<Entity>* bodies = nullptr) {
    for (int n = some(0, 6); n > 0; --n) {
        lib::nereid::WaterBodyComponent b;
        b.footprint = rarely(3) ? lib::nereid::WaterFootprint::Disc : lib::nereid::WaterFootprint::Box;
        b.center = {metres(whole(-4000, 4000)), Real{}, metres(whole(-4000, 4000))};
        const int64_t level = whole(-300, 400);
        b.surfaceY = metres(level), b.bottomY = metres(level - whole(1, 900));
        b.halfExtents = {metres(whole(100, 3000)), metres(whole(100, 3000))};
        b.radius = metres(whole(100, 3000));
        b.flow = {metres(whole(-300, 300)), Real{}, metres(whole(-300, 300))};
        b.priority = some(0, 2);
        const Entity e = world.create();
        world.add<lib::nereid::WaterBodyComponent>(e, b);
        if (bodies) bodies->push_back(e);
    }
}

void shores(int rounds) {
    for (int i = 0; i < rounds; ++i) {
        World world;
        someWater(world);
        const EarthworksLayer earth(some(50, 400), hills);
        ShorelineRasterSettings s;
        s.area.minX = whole(-5000, 0), s.area.minZ = whole(-5000, 0);
        s.area.maxX = s.area.minX + whole(rarely(9) ? -5 : 1, 6000), s.area.maxZ = s.area.minZ + whole(1, 6000);
        s.splashHeightCm = rarely(6) ? 0 : some(0, 500);
        s.maxWaterDepthCm = some(1, 1200);
        s.includeWetBedCells = rarely(2);
        s.minWetBedDepthCm = some(0, rarely(2) ? 20 : 400);
        s.waveEnergyPermille = uint32_t(some(0, 1000));
        s.minContactPermille = uint32_t(some(1, 600));
        if (rarely(20)) s.maxBankCells = uint32_t(some(1, 200));
        attempt([&] {
            std::vector<AutoShorelineBank> banks;
            timed([&] {
                banks = discoverNereidShoreline(world, earth, s, [](EarthVertex v, int32_t h) { return lib::nereid::ShoreSoil(uint64_t(v.x * 7 + v.z + h) % 6); },
                    [&](EarthVertex v) { return uint32_t(uint64_t(v.x * 31 + v.z * 17) % (i % 50 == 0 ? 1100 : 1000)); });
            });
            add(banks.size());
            for (const auto& b : banks) {
                add(b.vertex.x, b.vertex.z, b.substrate, b.wetContactPermille, b.bankSlopePermille, b.waveEnergyPermille, b.rootBindingPermille, b.groundCm, b.bedrockCm);
                addPlace(b.wetProbePosition);
            }
        });
    }
}

FallenPlantBodySpec form() {
    FallenPlantBodySpec s;
    s.heightCm = uint32_t(some(30, 4000)), s.radiusCm = uint32_t(some(1, 90)), s.modelScalePermille = uint32_t(some(200, 3000));
    s.initialTiltMilliDegrees = uint32_t(some(1000, 40000));
    s.density = float(some(1, 90000)) * 0.013f, s.angularSpeed = float(some(0, 2000)) * 0.01f, s.friction = float(some(0, 200)) * 0.01f;
    switch (some(0, 60)) {
    case 0: s.heightCm = uint32_t(some(0, 29)); break;
    case 1: s.heightCm = 100000, s.modelScalePermille = 10000, s.radiusCm = 10000; break;
    case 2: s.radiusCm = uint32_t(some(0, 1)) * 10001; break;
    case 3: s.modelScalePermille = uint32_t(some(0, 1)) * 10001; break;
    case 4: s.initialTiltMilliDegrees = uint32_t(some(0, 1)) * 40001; break;
    case 5: s.density = rarely(2) ? NAN : 0.0f; break;
    case 6: s.angularSpeed = rarely(2) ? INFINITY : -0.1f; break;
    case 7: s.friction = rarely(2) ? NAN : 2.1f; break;
    }
    return s;
}

// The numbers here come from Fledge, after a physics scene with bodies of the C++ before had given the same places, turns and closed ground.
void fallen(int rounds) {
    for (int i = 0; i < rounds; ++i) {
        PlantFallEvent f;
        f.id = {uint32_t(some(1, 9)), next() | 1};
        f.xCm = whole(-500000, 500000), f.zCm = whole(-500000, 500000), f.plantedHeightCm = some(-20000, 90000);
        if (!rarely(3)) f.fallDirectionXPermille = some(-1000, 1000), f.fallDirectionZPermille = some(-1000, 1000);
        const auto s = form();
        attempt([&] {
            validateFallenPlantBodySpec(s);
            fledge::FallingBody b;
            timed([&] { b = fledge::fallingBody(f, s); });
            for (const auto* v : {&b.place, &b.axis, &b.spin})
                for (const float x : *v) add(std::lround(x * 100));
            add(std::lround(b.tilt * 1000), std::lround(b.radius * 1000), std::lround(b.half * 100));
            std::array<float, 4> turn{float(some(-100, 100)), float(some(-100, 100)), float(some(-100, 100)), float(some(1, 100))};
            const float n = std::sqrt(turn[0] * turn[0] + turn[1] * turn[1] + turn[2] * turn[2] + turn[3] * turn[3]);
            for (float& x : turn) x /= n;
            for (const auto x : fledge::fallenGround(b.place, turn, s.heightCm, s.modelScalePermille, uint32_t(some(5, 1000)))) add(x);
        });
    }
}

void claims(int rounds) {
    for (int i = 0; i < rounds; ++i) {
        ForestDeadwoodResource wood;
        const auto put = [&](uint64_t units) { return wood.totalInitialUnits += units, units; };
        for (int64_t x = -3; x < 3; ++x)
            for (int64_t z = -3; z < 3; ++z)
                if (!rarely(3)) wood.water.push_back({x, z, put(uint64_t(whole(1, 900)))});
        for (uint64_t body = 1; body < 4; ++body)
            for (int64_t x = -24; x < 24; ++x)
                for (int64_t z = -24; z < 24; ++z)
                    if (rarely(9)) wood.microWater.push_back({body, x, z, put(uint64_t(whole(1, 90)))});
        std::vector<ForestLegacyMicroClaim> plan;
        for (const auto& cell : wood.water) {
            if (!rarely(3)) continue;
            ForestLegacyMicroClaim c{cell.x, cell.z, {}};
            uint64_t left = cell.dissolvedUnits;
            while (left) {
                ForestMicroKey key{uint64_t(some(1, 3)), cell.x * 8 + some(0, 7), cell.z * 8 + some(0, 7)};
                if (std::any_of(c.allocations.begin(), c.allocations.end(), [&](const auto& a) { return a.key == key; })) {
                    if (!rarely(150)) continue;
                }
                const uint64_t units = c.allocations.size() == 60 ? left : std::min<uint64_t>(left, uint64_t(whole(1, 400)));
                c.allocations.push_back({key, units}), left -= units;
            }
            plan.push_back(c);
        }
        if (!plan.empty()) {
            auto& c = plan[size_t(whole(0, int64_t(plan.size()) - 1))];
            switch (some(0, 24)) {
            case 0: c.coarseX += 1; break;
            case 1: c.allocations.clear(); break;
            case 2: c.allocations[0].units += 1; break;
            case 3: c.allocations[0].units = 0; break;
            case 4: c.allocations[0].key.bodyKey = 0; break;
            case 5: c.allocations[0].key.x += 8; break;
            case 6: c.allocations.resize(65, c.allocations[0]); break;
            case 7: plan.push_back(plan[0]); break;
            case 8: c.allocations[0].units = UINT64_MAX; break;
            case 9: std::reverse(plan.begin(), plan.end()); break;
            }
        }
        const uint64_t dry = rarely(5) ? next() % 40 : 1000;
        attempt([&] {
            uint64_t moved = 0;
            timed([&] {
                moved = claimForestLegacyWater(wood, plan, [&](ForestMicroKey k) {
                    if (dry == 7) throw std::length_error("asked");
                    return uint64_t(k.x * 5 + k.z) % 1000 != dry;
                });
            });
            add(moved);
        });
        add(wood.revision);
        for (const auto& c : wood.water) add(c.x, c.z, c.dissolvedUnits);
        for (const auto& c : wood.microWater) add(c.bodyKey, c.x, c.z, c.dissolvedUnits);
    }
}

void mouths(int rounds) {
    for (int i = 0; i < rounds; ++i) {
        const uint64_t seed = next(), wet = uint64_t(some(2, 200));
        ForestNereidMicroJunctionSettings s;
        s.searchRadiusFineCells = uint32_t(some(rarely(30) ? 0 : 1, rarely(30) ? 17 : 8));
        Vec3 mouth{metres(whole(-90000, 90000)), Real{}, metres(whole(-90000, 90000))};
        if (rarely(5)) mouth.x = metres((whole(-200, 200) * 400) + 200), mouth.z = metres(whole(-200, 200) * 400);
        if (rarely(60)) mouth.x = metres(kWorldLimitCm);
        attempt([&] {
            std::optional<ForestMicroKey> at;
            timed([&] {
                at = nearestNereidMicroCell(mouth, uint64_t(some(rarely(30) ? 0 : 1, 3)),
                    [&](int64_t x, int64_t z, uint64_t body) -> ForestMicroSample {
                        const uint64_t h = (uint64_t(x) * 0x9e3779b97f4a7c15ull ^ uint64_t(z) * 0xbf58476d1ce4e5b9ull ^ seed) >> 40;
                        if (h % 90001 == 0) return {body, true, 20000, 0};
                        return {h % 3 ? body : body + 1, h % wet == 0, 0, 0};
                    },
                    s);
            });
            add(at.has_value());
            if (at) add(at->bodyKey, at->x, at->z);
        });
    }
}

TerraWeaveStateDelta someNews() {
    TerraWeaveStateDelta d;
    d.tick = next() % 9000, d.beforeSoilRevision = next() % 500;
    for (int n = rarely(4) ? 0 : some(1, 200); n > 0; --n) d.terrain.push_back({{whole(-30, 30), whole(-3000, 3000)}, some(-900, 0), some(1, 900)});
    std::sort(d.terrain.begin(), d.terrain.end(), [](const auto& a, const auto& b) { return a.vertex < b.vertex; });
    d.terrain.erase(std::unique(d.terrain.begin(), d.terrain.end(), [](const auto& a, const auto& b) { return a.vertex == b.vertex; }), d.terrain.end());
    d.afterSoilRevision = d.beforeSoilRevision + !d.terrain.empty();
    uint64_t key = 0;
    for (int n = some(0, 60); n > 0; --n) {
        PlantSupportChange c;
        c.id = {uint32_t(n > 30 ? 1 : 2), key += uint64_t(some(1, 5))};
        c.support.plantKey = c.id.key, c.support.speciesId = c.id.speciesId;
        c.support.uprooted = c.fallen = rarely(3);
        d.rooted.push_back(c);
        if (c.fallen && rarely(2)) {
            PlantFallEvent f;
            f.id = c.id, f.tick = d.tick, f.sourceSoilRevision = d.afterSoilRevision, f.supportPermille = uint32_t(some(0, 1000));
            f.habit = rarely(2) ? PlantHabit::Shrub : PlantHabit::Tree;
            d.fell.push_back(f);
        }
    }
    std::sort(d.rooted.begin(), d.rooted.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
    std::sort(d.fell.begin(), d.fell.end(), [](const auto& a, const auto& b) { return a.id < b.id; });
    key = 0;
    for (int n = some(0, 60); n > 0; --n) d.grass.push_back({key += uint64_t(some(1, 5)), 700, 300, d.afterSoilRevision});
    return d;
}
template <class T> T& any(std::vector<T>& of) {
    if (of.empty()) of.emplace_back();
    return of[size_t(whole(0, int64_t(of.size()) - 1))];
}
void news(int rounds) {
    for (int i = 0; i < rounds; ++i) {
        auto d = someNews();
        switch (some(0, 30)) {
        case 0: d.beforeSoilRevision = UINT64_MAX; break;
        case 1: d.afterSoilRevision += 1; break;
        case 2: d.terrain.push_back(any(d.terrain)); break;
        case 3: any(d.terrain).afterCm = any(d.terrain).beforeCm; break;
        case 4: d.rooted.push_back(any(d.rooted)); break;
        case 5: d.grass.push_back(any(d.grass)); break;
        case 6: any(d.grass).earthRevision += 1; break;
        case 7: d.fell.push_back(any(d.fell)); break;
        case 8: any(d.fell).tick += 1; break;
        case 9: any(d.fell).habit = PlantHabit::Grass; break;
        case 10: any(d.fell).supportPermille = 1001; break;
        case 11: any(d.rooted).fallen = false; break;
        case 12: any(d.rooted).support.uprooted = false; break;
        case 13: any(d.fell).id.key += 1; break;
        case 14: any(d.grass).key = 0; break;
        case 15: d.terrain.resize(65537); break;
        }
        const char* fault = "";
        std::string kept;
        try {
            timed([&] { validateTerraWeaveStateDelta(d); });
            ++worked;
        } catch (const std::invalid_argument& e) {
            kept = e.what(), fault = kept.c_str(), ++refused;
        }
        for (const char* c = fault; *c; ++c) add(*c);
        attempt([&] {
            const auto bytes = encodeTerraWeaveStateDelta(d);
            add(save_detail::digest(bytes.data(), bytes.size()));
            const auto back = decodeTerraWeaveStateDelta(bytes);
            add(back.terrain.size(), back.fell.size());
        });
    }
}
} // namespace

int main(int argc, char**) {
    const bool talk = argc > 1;
    shores(400);
    done("shores", kFixed ? 0x1b6c04bd465cd58a : 0xc24ef92240c0503c, talk);
    fallen(4000);
    done("fallen trees", 0xe60e6e7dcb7a2935, talk);
    claims(300);
    done("split water", 0xec7cfd7e892cbc27, talk);
    mouths(4000);
    done("mouths", 0xd74043fb684ad155, talk);
    news(3000);
    done("news", 0xdbb2f93df7a47ca7, talk);
    return bad;
}

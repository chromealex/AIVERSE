// PHYSIS on the ECS (engine/fledge/climate_grid.fdg, climate_chunks, climate_drift, climate_picture, nature_touch) against the digests of the C++ code it
// came from: small random worlds with winds, shelters, gravity, storms, fronts, fires and things of nature that load, break and are mended.
#include "engine/physis/PhysisFractureOutbox.h"
#include "engine/physis/PhysisSceneGeometry.h"
#include "engine/physis/PhysisStreaming.h"
#include "engine/physis/PhysisLightning.h"
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
using namespace nemi;
using namespace nemi::physis;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real num(int64_t a, int64_t b) { return Real::fromRatio(in(a * 4096, b * 4096), 4096); }
static Real part() { return Real::fromRatio(in(0, 4096), 4096); }
static Vec3 vec(int64_t m) { const Real x = num(-m, m), y = num(-m, m), z = num(-m, m); return {x, y, z}; }
struct Sum {
    uint64_t h = 1469598103934665603ull; long n = 0;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; ++n; }
    void r(Real v) { uint64_t b; Real w = v == Real{} ? Real{} : v; std::memcpy(&b, &w, 8); u(b); }
    void v(Vec3 p) { r(p.x); r(p.y); r(p.z); }
};
static std::map<std::string, uint64_t> sums;
static void show(const char* k, const Sum& s) { sums[k] = sums[k] * 1099511628211ull ^ s.h; }

template <class T> static void each(World& w, Sum& s, void (*f)(Sum&, const T&)) {
    const World& read = w;
    read.eachExistingConst<T>([&](Entity e, const T& v) { s.u(e.packed()); f(s, v); });
}
static void contact(Sum& s, const NatureContactComponent& c) {
    s.v(c.position); s.v(c.windVelocity); s.v(c.gravityAcceleration);
    for (Real r : {c.temperature, c.humidity, c.pressureHpa, c.rain, c.snow, c.wetness, c.snowpack, c.ice, c.runoffPotential, c.fire, c.quake}) s.r(r);
    s.u(c.climateTick); s.u(c.sampledSimulationTick); s.u(c.hasAtmosphere * 4 + c.hasHazards * 2 + c.valid);
}
static void strain(Sum& s, const NatureStressOutputComponent& c) {
    s.v(c.aerodynamicForceN);
    for (Real r : {c.windLoadN, c.bendingMomentNm, c.normalizedLoad, c.accumulatedDamage}) s.r(r);
    s.u(c.sampledClimateTick); s.u(c.fractured * 4 + c.newlyFractured * 2 + c.valid);
}
static void news(Sum& s, const NatureFractureOutboxComponent& c) {
    s.u(c.eventKey); s.u(c.climateTick); s.v(c.aerodynamicForceN); s.r(c.bendingMomentNm); s.r(c.accumulatedDamage); s.u(uint64_t(c.delivery));
}
static World make(int size, int things, Settings& st) {
    World w;
    st = {};
    st.width = int(in(1, size)); st.height = int(in(1, size)); st.originX = int(in(-20, 20)); st.originZ = int(in(-20, 20));
    st.cellSizeMeters = int(in(1, 200)); st.seed = rng();
    std::vector<Entity> junk;
    for (int i = 0; i < 5; ++i) junk.push_back(w.create());
    initialize(w, st);
    for (Entity e : junk) w.destroy(e);
    const auto cells = w.resourceConst<State>()->cells;
    for (Entity e : cells) {
        w.get<Cell>(e).elevation = num(-50, 300);
        if (chance(40)) { SurfaceMaterial m; m.permeability = num(-1, 2); m.tractionDry = num(0, 2); w.add<SurfaceMaterial>(e, m); }
        auto& a = w.get<Atmosphere>(e);
        a.rain = part(); a.snow = part(); a.wind = {num(-30, 30), num(-30, 30)};
        auto& g = w.get<Surface>(e);
        g.wetness = part(); g.snowpack = num(0, 2); g.ice = part();
    }
    if (chance(70)) {
        initializeDisasters(w);
        for (Entity e : cells) { auto& h = w.get<HazardCell>(e); h.fire = part(); h.quake = part(); h.waterDepth = num(0, 3); if (chance(5)) w.remove<HazardCell>(e); }
    }
    const int64_t cx = int64_t(st.originX) * st.cellSizeMeters, cz = int64_t(st.originZ) * st.cellSizeMeters, wide = int64_t(st.width) * st.cellSizeMeters, deep = int64_t(st.height) * st.cellSizeMeters;
    const auto place = [&] { const Real x = num(cx - 20, cx + wide + 20), y = num(-20, 200), z = num(cz - 20, cz + deep + 20); return Vec3{x, y, z}; };
    const auto far = [&](int n) { return int(in(0, n)); };
    for (int i = far(4); i > 0; --i) { WindZone z; z.center = place(); z.radiusMeters = num(1, 300); z.velocity = vec(40); z.gustAmplitude = num(0, 20); z.seed = rng(); z.gustPeriodTicks = uint32_t(in(0, 9)); { const Entity e = w.create(); w.add<WindZone>(e, z); }; }
    for (int i = far(2); i > 0; --i) { WindShelter z; z.center = place(); z.radiusMeters = num(1, 200); z.attenuation = part(); { const Entity e = w.create(); w.add<WindShelter>(e, z); }; }
    for (int i = far(3); i > 0; --i) { GravityField z; z.center = place(); z.radiusMeters = num(0, 300); z.acceleration = vec(20); z.mode = GravityMode(in(0, 2)); z.priority = int(in(0, 3)); z.overrideBaseline = chance(30); z.enabled = chance(90); { const Entity e = w.create(); w.add<GravityField>(e, z); } }
    for (int i = far(3); i > 0; --i) { StormEvent z; z.center = place(); z.driftPerTick = vec(20); z.eyeRadiusMeters = num(1, 50); z.outerRadiusMeters = num(60, 900); z.kind = StormKind(in(0, 2)); z.clockwise = chance(50); z.enabled = chance(85); z.startTick = uint64_t(in(0, 2)); z.durationTicks = uint32_t(in(0, 3)); { const Entity e = w.create(); w.add<StormEvent>(e, z); } }
    for (int i = far(3); i > 0; --i) { WeatherFront f; f.center = {num(-20, 40), num(-20, 40)}; f.velocity = {num(-3, 3), num(-3, 3)}; f.radiusCells = num(0, 20); f.temperatureDelta = num(-20, 20); f.precipitationBoost = part(); { const Entity e = w.create(); w.add<WeatherFront>(e, f); } }
    std::vector<Entity> gone;
    for (int i = 0; i < things; ++i) {
        const Entity e = w.create();
        if (chance(10)) gone.push_back(e);
        const Vec3 p = place();
        if (chance(95)) w.add<NatureContactComponent>(e, NatureContactComponent{});
        if (chance(95)) { NatureProbeComponent c; c.position = p; c.enabled = chance(92); w.add<NatureProbeComponent>(e, c); }
        if (chance(95)) { ForceReceiver c; c.position = chance(96) ? p : place(); c.velocity = vec(20); c.massKg = num(chance(5) ? 0 : 1, 100); c.areaSqMeters = num(0, 40); c.gravityScale = num(0, 2); c.enabled = chance(95); w.add<ForceReceiver>(e, c); }
        if (chance(95)) w.add<ForceOutput>(e, ForceOutput{});
        if (chance(95)) { NatureStressReceiverComponent c; c.leverArmMeters = num(0, chance(5) ? 3000 : 10); c.forceLimitN = num(chance(3) ? 0 : 1, 3000); c.bendingLimitNm = num(1, 9000); c.fatigueRate = part(); c.recoveryRate = part() / 8; c.fireDamageRate = part() / 4; c.quakeDamageRate = part() / 4; c.catastrophicLoadRatio = num(chance(3) ? 0 : 1, 20); c.enabled = chance(95); w.add<NatureStressReceiverComponent>(e, c); }
        if (chance(95)) { NatureStressOutputComponent c; c.accumulatedDamage = chance(50) ? part() : Real{}; c.fractured = chance(5); w.add<NatureStressOutputComponent>(e, c); }
        if (chance(95)) w.add<NatureFractureOutboxComponent>(e, NatureFractureOutboxComponent{});
    }
    for (Entity e : gone) w.destroy(e);
    return w;
}
int main(int argc, char**) {
    const bool print = argc > 1;
    int faults = 0;
    rng.seed(20261229);
    for (int c = 0; c < 300; ++c) {
        Settings st;
        World w = make(9, 14, st);
        if (chance(50)) enableStreaming(w, int(in(4, 7)));
        for (int i = int(in(0, 3)); i > 0; --i) { const Real x = num(-3000, 3000), z = num(-3000, 3000), r = num(-5, 900); if (chance(40)) addActivityAnchor(w, {x, Real{}, z}, r); }
        const int64_t cx = int64_t(st.originX) * st.cellSizeMeters, cz = int64_t(st.originZ) * st.cellSizeMeters;
        if (chance(50)) { const Real x = num(cx, cx + 300), z = num(cz, cz + 300), r = num(0, 200); addActivityAnchor(w, {x, Real{}, z}, r); }
        Sum chunks, touch, load, broke, drift, pics, tiles;
        const int ticks = int(in(1, 4));
        for (int t = 0; t < ticks; ++t) {
            updateActiveChunks(w);
            if (const auto* m = std::as_const(w).resourceConst<ActiveChunks>()) { chunks.u(m->all); chunks.u(m->revision); for (auto v : m->active) chunks.u(v); }
            chunks.u(activeCellCount(w));
            if (chance(85)) { if (std::as_const(w).resourceConst<DisasterState>()) advanceEnvironmentWithStormsAndDisasters(w); else advanceEnvironmentWithStorms(w); }
            each<StormEvent>(w, drift, [](Sum& s, const StormEvent& e) { s.v(e.center); });
            each<WeatherFront>(w, drift, [](Sum& s, const WeatherFront& e) { s.r(e.center.x); s.r(e.center.y); });
            for (int i = 0; i < 6; ++i) {
                EnvironmentalResponse r; const int x = st.originX + int(in(-1, st.width)), z = st.originZ + int(in(-1, st.height));
                touch.u(environmentAt(w, x, z, r));
                for (Real v : {r.temperature, r.tractionMultiplier, r.runoffPotential, r.fireSuppression, r.ice}) touch.r(v);
            }
            advanceForces(w);
            advanceNatureContacts(w, uint32_t(t + 7));
            each<NatureContactComponent>(w, touch, contact);
            advanceNatureStress(w);
            if (chance(20)) advanceNatureStress(w);
            each<NatureStressOutputComponent>(w, load, strain);
            each<NatureStressReceiverComponent>(w, load, [](Sum& s, const NatureStressReceiverComponent& r) { s.u(validNatureStressReceiver(r)); });
            advanceNatureFractureOutbox(w);
            const auto list = pendingNatureFractures(w);
            for (const auto& e : list) {
                broke.u(e.entity.packed()); broke.u(e.eventKey); broke.u(e.climateTick); broke.v(e.aerodynamicForceN); broke.r(e.bendingMomentNm); broke.r(e.accumulatedDamage);
                const bool take = chance(60);
                if (take) broke.u(acknowledgeNatureFracture(w, e.entity, e.eventKey + uint64_t(chance(10)), e.climateTick));
                const bool mend = chance(50);
                if (take && mend) { auto& s = w.get<NatureStressOutputComponent>(e.entity); const Real left = chance(20) ? part() : Real{}; s = {}; s.accumulatedDamage = left; s.sampledClimateTick = 0; }
            }
            {
                std::vector<std::pair<Entity, NatureFractureOutboxComponent>> all;
                std::as_const(w).eachExistingConst<NatureFractureOutboxComponent>([&](Entity e, const NatureFractureOutboxComponent& o) { all.push_back({e, o}); });
                for (auto& [e, o] : all) broke.u(rearmNatureFractureAfterRepair(w, e, o.eventKey, o.climateTick));
            }
            each<NatureFractureOutboxComponent>(w, broke, news);
            const World kept = w;
            const FieldSpatialIndex index(kept);
            DiagnosticRequest q;
            q.originX = st.originX + int(in(-3, 3)); q.originZ = st.originZ + int(in(-3, 3)); q.width = int(in(chance(5) ? -1 : 1, 14)); q.height = int(in(1, 14)); q.stride = int(in(chance(5) ? 0 : 1, 4));
            q.layer = DiagnosticLayer(in(0, 13));
            DiagnosticRaster a, b;
            for (int k = 0; k < 2; ++k) {
                auto& r = k ? b : a;
                pics.u(k ? sampleDiagnosticRasterIndexed(index, q, r) : sampleDiagnosticRaster(chance(50) ? kept : w, q, r));
                pics.u(uint64_t(r.minRaw)); pics.u(uint64_t(r.maxRaw)); pics.u(r.sampleCount); pics.u(r.tick); pics.u(uint64_t(r.width) * 1000 + uint64_t(r.height));
                for (size_t i = 0; i < r.rawValues.size(); ++i) {
                    pics.u(uint64_t(r.rawValues[i]) * 2 + r.valid[i]); pics.u(diagnosticNormalized(r, i));
                    const auto col = diagnosticColor(r, i, DebugPalette(in(0, 2))); pics.u(col.r * 16777216u + col.g * 65536u + col.b * 256u + col.a);
                }
            }
            const Real lift = part();
            for (const auto& o : makeSceneDiagnosticTiles(w, a, DebugPalette(in(0, 2)), lift)) {
                tiles.u(uint64_t(uint32_t(o.cellX)) * 65536 + uint32_t(o.cellZ)); for (auto& p : o.corners) tiles.v(p);
                tiles.u(o.color.r * 16777216u + o.color.g * 65536u + o.color.b * 256u + o.color.a);
            }
        }
        for (int i = 0; i < 20; ++i) { const auto s = uint16_t(rng()); const auto p = DebugPalette(in(0, 2)); const auto col = debugColor(s, p); tiles.u(col.r * 65536u + col.g * 256u + col.b); }
        show("chunks", chunks); show("touch", touch); show("load", load); show("broke", broke); show("drift", drift); show("pictures", pics); show("tiles", tiles);
    }
    const auto check = [&](const char* name, uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("climate: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("chunks", 0xec0923461172c4a2, 0xec0923461172c4a2);
    check("touch", 0xe8a500059a97ef37, 0x0cfdf65641ff75a4);
    check("load", 0xba86921322a5092f, 0x8db472a49dc2b130);
    check("broke", 0x3a060f9d812e16bc, 0xed7bee4e54d098de);
    check("drift", 0xa56ab5e2e85fc2e1, 0x691feebf47d24f70);
    check("pictures", 0x460a36e599dbc6a0, 0xf7620cc73b61228c);
    check("tiles", 0x9ea12707e10863cd, 0x880e8fd030975cf0);
    if (!print && !faults) std::printf("climate ok\n");
    return faults ? 1 : 0;
}

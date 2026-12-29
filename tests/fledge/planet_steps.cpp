// Banks, footings, frames, wires, weather for plants and dead trees on planets (engine/fledge/planet_steps.fdg) against the digests of the C++ code
// they came from, on random numbers.
#include "nemilib/world/CircuitSurfaceWiring.h"
#include "nemilib/world/EvolvePlanetEcologySampling.h"
#include "nemilib/world/EvolvePlanetForestRetirement.h"
#include "nemilib/world/FracturePlanetFoundation.h"
#include "nemilib/world/MorphPlanetModelFrame.h"
#include "nemilib/world/NereidPlanetBankErosion.h"
#include "nemilib/world/PlanetCharacterGravityFrame.h"
#include "nemilib/world/PlanetGranularPhysicalFrame.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi;
namespace wp = nemi::lib::worldprocess;
namespace nw = nemi::lib::nereid;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static Real milli(int64_t a, int64_t b) { return Real::fromRatio(in(a, b), 1000); }
static Vec3 vec(int64_t a, int64_t b) { const Real x = milli(a, b), y = milli(a, b), z = milli(a, b); return {x, y, z}; }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void r(Real v) { double d = v.toDouble(); if (d == 0) d = 0; uint64_t b; std::memcpy(&b, &d, 8); u(b); }
    void v(Vec3 a) { r(a.x); r(a.y); r(a.z); }
};
static int kinds[24];

static std::shared_ptr<game::Surface> planets() {
    auto s = std::make_shared<game::Surface>();
    const int many = int(in(1, 3));
    for (int i = 0; i < many; ++i) {
        game::BodyDef b;
        b.id = "p" + std::to_string(i);
        b.faceSize = int(in(3, 12));
        b.radius = Real::fromInt(in(12, 200));
        s->bodies.push_back(b);
    }
    s->build();
    return s;
}
static int someCell(const game::Surface& s) {
    const int body = int(in(0, int64_t(s.bodies.size()) - 1)), n = s.bodies[size_t(body)].faceSize;
    const int f = int(in(0, 5)), x = int(in(0, n - 1)), y = int(in(0, n - 1));
    return s.gridCell(body, f, x, y);
}
static Vec3 somewhere(const game::Surface& s) { return s.project(s.cellCenter(someCell(s))); }
static std::string bodyOf(const game::Surface& s, Vec3 at) { const auto f = wp::surfaceFrame(&s, at); return f && !chance(4) ? s.bodies[size_t(f->body)].id : "p0"; }

static void bank(Sum& s) {
    const auto surface = planets();
    World w;
    const int cell = someCell(*surface);
    const auto frame = wp::surfaceFrame(surface.get(), surface->cellCenter(cell));
    if (!frame) return;
    const auto radius = surface->bodies[size_t(frame->body)].radius;
    const auto sea = w.create();
    nw::WaterSphereComponent ocean;
    ocean.center = game::Surface::anchor(frame->body);
    ocean.surfaceRadius = radius + milli(-1000, 8000);
    ocean.floorRadius = radius / 2;
    ocean.currentSpeed = milli(0, 25000);
    w.add<nw::WaterSphereComponent>(sea, ocean);
    nw::PlanetBankSoilComponent b;
    b.bodyId = surface->bodies[size_t(frame->body)].id; b.surfaceCell = cell; b.waterBody = sea;
    b.soil = nw::ShoreSoil(in(0, int64_t(nw::ShoreSoil::Rock)));
    b.bedrock16 = int16_t(in(-40, 2)); b.ceiling16 = int16_t(in(-1, 40));
    if (chance(60)) { b.bedrock16 = -320; b.ceiling16 = 320; }
    b.rootBindingPermille = uint32_t(in(0, 1000));
    if (chance(70)) b.suspendedCm3 = uint64_t(in(0, 1000000000000));
    b.erosionCarryMilliCm = uint32_t(in(0, 999)); b.depositionCarryMilliCm = uint32_t(in(0, 999));
    b.demand100 = int32_t(in(-3200, 3200));
    if (chance(30)) b.demand100 /= 20;
    b.settings.maxCutCmPerStep = uint32_t(in(0, 100)); b.settings.maxDepositCmPerStep = uint32_t(in(0, 100)); b.settings.ratePermille = uint32_t(in(0, 10000));
    const uint32_t wave = uint32_t(in(0, 300)), slope = uint32_t(in(0, 900)), shield = uint32_t(in(0, 900)), ms = uint32_t(in(1, 1000));
    auto ground = surface;
    for (uint32_t tick = 5; tick < 9; ++tick) {
        const auto p = nw::planPlanetBankErosion(w, *ground, b, tick - 5, tick, ms, milli(0, 9000), wave, slope, shield);
        ++kinds[!p ? 0 : !p->geometry ? 1 : 2];
        s.u(p.has_value());
        if (!p) break;
        s.u(uint64_t(p->bank.demand100)); s.u(p->bank.suspendedCm3); s.u(p->bank.erosionCarryMilliCm); s.u(p->bank.depositionCarryMilliCm); s.u(p->bank.lastTick);
        s.u(p->geometry.has_value());
        b = p->bank;
        if (p->geometry) { s.u(uint64_t(p->geometry->heightDelta16)); s.u(p->geometry->movedVolumeCm3); for (auto c : p->geometry->surface->corners) s.u(uint64_t(c)); ground = std::make_shared<game::Surface>(*p->geometry->surface); }
    }
}
static void houses(Sum& s) {
    const auto before = planets();
    auto after = std::make_shared<game::Surface>(*before);
    for (auto& c : before->corners) if (chance(5)) c = int16_t(in(-20, 20));
    after->corners = before->corners;
    for (auto& c : after->corners) if (chance(15)) c = int16_t(c + in(-30, 10));
    World w;
    std::vector<fracture::PlanetFoundation> all;
    std::vector<Entity> members;
    const int many = int(in(0, 5));
    for (int i = 0; i < many; ++i) {
        fracture::PlanetFoundation f;
        f.member = w.create();
        fracture::Member m;
        m.anchored = !chance(15); m.broken = chance(5); m.detached = chance(5) && !m.anchored;
        w.add<fracture::Member>(f.member, m);
        const int feet = int(in(chance(2) ? 0 : 1, 6)), cell = someCell(*before);
        const Vec3 middle = before->cellCenter(cell);
        f.bodyId = bodyOf(*before, middle);
        if (chance(98)) { const auto frame = wp::surfaceFrame(before.get(), middle); if (frame) f.bodyId = before->bodies[size_t(frame->body)].id; }
        for (int k = 0; k < feet; ++k) {
            Vec3 at = middle;
            if (const auto frame = wp::surfaceFrame(before.get(), middle)) { const Real a = milli(-900, 900), b = milli(-900, 900); at = middle + frame->east * a + frame->south * b; }
            at = before->project(at);
            if (chance(8)) at = at + vec(-400, 400);
            f.feet.push_back(at);
        }
        const int fewer = int(in(0, 3)), least = chance(2) ? 0 : 1;
        f.minimumContacts = uint16_t(in(least, std::max(1, feet - fewer)));
        if (chance(40)) f.maximumGap = milli(0, chance(3) ? 5000 : 900);
        members.push_back(f.member);
        all.push_back(f);
        if (chance(2) && chance(50)) all.push_back(f);
    }
    for (size_t i = 1; i < members.size(); ++i) if (chance(60)) {
        fracture::Bond b; b.first = members[i - 1]; b.second = members[i]; b.strength = in(1, 100);
        w.add<fracture::Bond>(w.create(), b);
    }
    const auto r = fracture::reconcilePlanetFoundations(w, *before, *after, all, uint32_t(in(1, 99)));
    ++kinds[!r ? 3 : r->lostAnchors.empty() ? 4 : 5];
    s.u(r.has_value());
    if (r) { for (auto e : r->lostAnchors) s.u(e.packed()); for (auto e : r->newlyDetached) s.u(e.packed()); for (auto e : r->preservePose) s.u(e); }
    for (auto e : members) { const auto* m = w.tryGetConst<fracture::Member>(e); s.u(uint64_t(m->anchored + 2 * m->broken + 4 * m->detached)); }
}
static void frames(Sum& s) {
    const auto surface = planets();
    World w;
    const Vec3 at = somewhere(*surface);
    const auto body = bodyOf(*surface, at);
    { // A character.
        physis::State climate;
        w.setResource<physis::State>(climate);
        const auto g = w.create();
        physis::GravityField pull;
        pull.acceleration = vec(-6000, 6000);
        if (chance(10)) pull.acceleration = pull.acceleration / Real::fromInt(600);
        if (chance(2)) pull.acceleration = pull.acceleration * Real::fromInt(90);
        pull.overrideBaseline = chance(80);
        if (!chance(10)) w.add<physis::GravityField>(g, pull);
        Vec3 ahead = vec(-1500, 1500);
        if (chance(15)) ahead = {};
        if (chance(3)) ahead.y = milli(-3000, 3000);
        const Real least = chance(5) ? milli(-10, 250000) : milli(1, 9000);
        const auto f = wp::planetCharacterGravityFrame(w, *surface, at, body, ahead, least);
        ++kinds[!f ? 6 : f->allowGround ? 7 : 8];
        s.u(f.has_value());
        if (f) { s.u(uint64_t(f->body)); s.v(f->acceleration); s.v(f->up); s.r(f->magnitude); s.u(f->allowGround); s.r(f->rotation.x); s.r(f->rotation.y); s.r(f->rotation.z); s.r(f->rotation.w); }
    }
    { // Clay that stands on the ground.
        const auto e = w.create();
        const auto frame = wp::surfaceFrame(surface.get(), at);
        Transform t; t.pos = at; w.add<Transform>(e, t);
        WorldTransform wt;
        if (frame) {
            const Vec3 axes[] = {{Real::fromInt(1), {}, {}}, {{}, Real::fromInt(1), {}}, {{}, {}, Real::fromInt(1)}, frame->origin};
            wt.position = at;
            for (int c = 0; c < 4; ++c) { wt.affine.m[size_t(4 * 0 + c)] = axes[c].x; wt.affine.m[size_t(4 * 1 + c)] = axes[c].y; wt.affine.m[size_t(4 * 2 + c)] = axes[c].z; }
        }
        if (chance(40)) { const int row = int(in(0, 2)), column = int(in(0, 3)); wt.affine.m[size_t(4 * row + column)] = wt.affine.at(size_t(row), size_t(column)) + milli(-14, 14); }
        if (chance(20)) wt.scale.y = Real::fromInt(1) + milli(-14, 14);
        w.add<WorldTransform>(e, wt);
        const auto m = morph::resolvePlanetModelFrame(w, *surface, e, body, int32_t(in(1, 5000)));
        ++kinds[!m ? 9 : 10];
        s.u(m.has_value());
    }
    { // Loose ground.
        const auto e = w.create();
        granular::Field f; f.width = uint16_t(in(1, 24)); f.height = f.width;
        f.sampledTick = 7; f.mass.assign(size_t(f.width) * f.height, 5); f.solid.assign(f.mass.size(), 0); w.add<granular::Field>(e, f);
        Transform t; t.pos = at; if (chance(30)) t.pos = t.pos + vec(-160, 160);
        w.add<Transform>(e, t);
        wp::PlanetGranularScale scale; scale.cellSizeCm = int32_t(in(10, 300)); scale.depthCm = int32_t(in(10, chance(20) ? 10000 : 1500)); scale.bottomClearanceCm = int32_t(in(0, 900));
        const auto r = wp::resolvePlanetGranularPhysicalFrame(w, *surface, e, body, scale, 7, chance(50) ? std::string_view(body) : std::string_view());
        ++kinds[!r ? 11 : 12];
        s.u(r.has_value());
        if (r) { s.v(r->patchOrigin); s.v(r->publicationOffset); s.u(uint64_t(r->depthCm)); }
    }
}
static void wires(Sum& s) {
    const auto surface = planets();
    World w;
    std::vector<Entity> all;
    const int many = int(in(1, chance(3) ? 200 : 20));
    std::vector<Entity> gone;
    for (int i = 0; i < many; ++i) { const auto e = w.create(); if (chance(20)) gone.push_back(e); }
    for (auto e : gone) w.destroy(e);
    for (int i = 0; i < many; ++i) {
        const auto e = w.create();
        circuit::Node n; n.enabled = !chance(4); if (chance(50)) n.supply = in(0, 5);
        w.add<circuit::Node>(e, n);
        Transform t; t.pos = somewhere(*surface);
        if (chance(40)) t.pos = t.pos + vec(-3000, 3000);
        if (chance(1)) t.pos.x = Real::fromInt(1500000);
        if (!chance(3)) w.add<Transform>(e, t);
        all.push_back(e);
    }
    for (int k = 0; k < 4; ++k) {
        const auto from = all[size_t(in(0, many - 1))];
        const Real reach = chance(4) ? milli(-9000, 20000000) : milli(0, 200000);
        const auto r = circuit::localWireCandidates(w, surface.get(), from, reach, chance(20) ? size_t(in(0, 5)) : 64);
        ++kinds[!r ? 13 : r->empty() ? 14 : 15];
        s.u(r.has_value());
        if (r) for (const auto& c : *r) { s.u(c.node.packed()); s.r(c.distance); }
    }
}
static void plants(Sum& s) {
    const auto surface = planets();
    World w;
    std::vector<Entity> skies;
    const int many = int(in(1, 4));
    for (int i = 0; i < many; ++i) {
        const auto e = w.create();
        physis::Atmosphere air; air.temperature = milli(-20000, 30000); air.humidity = milli(0, 1000); air.rain = milli(0, chance(2) ? 1400 : 1000);
        physis::Surface soil; soil.wetness = milli(0, 1000); soil.snowpack = milli(chance(2) ? -100 : 0, 900); soil.ice = milli(0, 1000);
        w.add<physis::Atmosphere>(e, air); if (!chance(2)) w.add<physis::Surface>(e, soil);
        skies.push_back(e);
    }
    std::vector<evolve::PlanetEcologyRequest> asked;
    const int sites = int(in(0, 4));
    for (int i = 0; i < sites; ++i) {
        evolve::PlanetEcologyRequest q;
        q.ground = somewhere(*surface);
        if (chance(10)) q.ground = q.ground + vec(-90, 90);
        const auto f = wp::surfaceFrame(surface.get(), q.ground);
        q.expectedBody = f ? surface->bodies[size_t(f->body)].id : "p0";
        q.baseline.sunPermille = uint32_t(in(0, 1000)); q.baseline.floodedPermille = uint32_t(in(0, 1000)); q.baseline.waterPermille = uint32_t(in(0, 1000)); q.baseline.nutrientsPermille = uint32_t(in(0, 1000));
        if (chance(80) && f) {
            evolve::PlanetWeatherSource source;
            source.cell = skies[size_t(in(0, many - 1))]; source.ground = surface->cellCenter(f->cell);
            const int64_t low = chance(2) ? -5 : 0, high = chance(2) ? 5000000 : 90000;
            source.maxGroundDistance = milli(low, high); source.capWaterBySurfaceWetness = chance(70);
            q.weather = source;
        }
        asked.push_back(q);
    }
    const auto r = evolve::samplePlanetEcology(w, *surface, asked);
    ++kinds[!r ? 16 : 17];
    s.u(r.has_value());
    if (r) for (const auto& p : *r) { s.u(uint64_t(p.surfaceCell)); s.u(p.climate.waterPermille); s.u(p.climate.floodedPermille); s.u(p.climate.sunPermille); s.u(p.weather.has_value()); if (p.weather) s.r(p.weather->wetness); }
}
static void trunks(Sum& s) {
    using namespace terraweave;
    const auto surface = planets();
    World w;
    TerraWeaveAuthorityResource roots;
    evolve::PlanetRootDeliveryResource delivery;
    evolve::PlanetDeadwoodResource wood;
    wood.topology = evolve::planetDeadwoodTopology(*surface);
    wp::PlanetConsequenceResource source;
    const int many = int(in(1, 8));
    uint64_t key = 0;
    for (int i = 0; i < many; ++i) {
        AnchoredPlant plant;
        key += uint64_t(in(1, 5));
        plant.anchor.plantKey = key; plant.anchor.speciesId = uint32_t(in(1, 3)); plant.fallen = !chance(8);
        const AnchoredPlantId id{plant.anchor.speciesId, plant.anchor.plantKey};
        evolve::PlanetRootBinding b;
        b.id = id; b.plantedPosition = somewhere(*surface);
        const auto f = wp::surfaceFrame(surface.get(), b.plantedPosition);
        b.bodyId = f ? surface->bodies[size_t(f->body)].id : "p0";
        const uint32_t fell = uint32_t(in(1, 30));
        if (!chance(8)) (void)evolve::seedPlanetDeadwood(wood, *surface, plant, b, uint32_t(in(1, 30)));
        evolve::PlanetPlantFallRecord record;
        record.acknowledged = !chance(8);
        record.fall.event.id = id; record.fall.event.habit = PlantHabit(0); record.fall.event.sourceSoilRevision = 3; record.fall.event.tick = fell;
        record.fall.bodyId = b.bodyId; record.fall.plantedPosition = b.plantedPosition;
        if (chance(4)) record.fall.plantedPosition.x = record.fall.plantedPosition.x + milli(1, 9);
        wp::ConsequenceBody body;
        body.key = wp::consequenceKey(record.fall); body.body = b.bodyId; body.motion.position = b.plantedPosition;
        if (chance(40)) body.lastMotionTick = fell + uint32_t(in(0, 12));
        if (chance(3)) body.key.tick++;
        if (chance(3)) body.body = "x";
        if (!chance(5)) source.bodies.push_back(body);
        roots.rooted.push_back(plant); delivery.bindings.push_back(b); delivery.events.push_back(record);
    }
    for (auto& log : wood.ledger.logs) if (chance(75)) { wood.ledger.totalRespiredUnits += log.remainingUnits; log.remainingUnits = 0; }
    if (chance(3)) delivery.bindings.back().id = delivery.bindings.front().id;
    if (chance(3)) roots.rooted.back().anchor.plantKey = roots.rooted.front().anchor.plantKey;
    if (chance(50)) { std::swap(roots.rooted.front(), roots.rooted.back()); std::swap(delivery.bindings.front(), delivery.bindings[delivery.bindings.size() / 2]); }
    w.setResource<TerraWeaveAuthorityResource>(roots); w.setResource<evolve::PlanetRootDeliveryResource>(delivery);
    w.setResource<evolve::PlanetDeadwoodResource>(wood); w.setResource<wp::PlanetConsequenceResource>(source);
    const auto r = wp::retireSpentPlanetForestBodies(w, *surface, uint32_t(in(15, 45)));
    ++kinds[!r ? 18 : r->retired.empty() ? 19 : 20];
    s.u(r.has_value());
    if (r) for (const auto& k : r->retired) { s.u(k.source); s.u(k.species); s.u(k.tick); }
    const auto* left = w.resourceConst<wp::PlanetConsequenceResource>();
    for (const auto& b : left->bodies) { s.u(b.key.source); s.u(b.lastMotionTick); }
}

int main(int argc, char** argv) {
    void (*const parts[])(Sum&) = {bank, houses, frames, wires, plants, trunks};
    const char* const names[] = {"bank", "houses", "frames", "wires", "plants", "trunks"};
    if (argc > 1 && argv[1][0] == 't') {
        World w; auto surface = std::make_shared<game::Surface>();
        game::BodyDef b; b.id = "p0"; b.faceSize = 32; b.radius = Real::fromInt(200); surface->bodies.push_back(b); surface->build();
        const int many = std::atoi(argv[2]); std::vector<Entity> all;
        for (int i = 0; i < many; ++i) { const auto e = w.create(); w.add<circuit::Node>(e, circuit::Node{}); Transform t; t.pos = somewhere(*surface); w.add<Transform>(e, t); all.push_back(e); }
        const auto time = [&](const char* name, int n, auto f) { double best = 1e9; for (int k = 0; k < 5; ++k) { const auto a = std::chrono::steady_clock::now(); for (int i = 0; i < n; ++i) f(i); best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - a).count() / n); } printf("%-10s %10.1f ns\n", name, best); };
        size_t sink = 0;
        time("wires", 40000 / many + 1, [&](int i) { sink += circuit::localWireCandidates(w, surface.get(), all[size_t(i % many)], Real::fromInt(200))->size(); });
        const Vec3 at = surface->cellCenter(5);
        time("character", 20000, [&](int i) { sink += wp::planetCharacterGravityFrame(w, *surface, at, "p0", {Real::fromInt(1), {}, Real::fromRatio(i % 9, 9)}).has_value(); });
        printf("%zu\n", sink);
        return 0;
    }
    const bool print = argc > 1 && argv[1][0] == 'p';
    const int seed = print ? std::atoi(argv[2]) : 1, many = print ? std::atoi(argv[3]) : 300;
#ifdef NEMI_NUMERIC_FLOAT
    static const uint64_t want[] = {0x607f66aa3df738ddull, 0x365bfa1a3ac0d97eull, 0xfe174430bd3a840bull, 0x6fb67e181f66e073ull, 0xf86c0689682b3a36ull, 0x048516fbac3fd444ull};
#else
    static const uint64_t want[] = {0xf98bfcc2c5cf1e2bull, 0x365bfa1a3ac0d97eull, 0x83747e172f99d148ull, 0x504ecb6ccd84bd72ull, 0x293669e2cd5a3335ull, 0x048516fbac3fd444ull};
#endif
    bool ok = true;
    for (size_t i = 0; i < std::size(parts); ++i) {
        rng.seed(uint64_t(seed) * 977 + i);
        Sum s;
        for (int k = 0; k < many; ++k) { parts[i](s); if (print && k % 50 == 0) printf("%s %d %016llx\n", names[i], k, (unsigned long long)s.h); }
        if (print) printf("%s 0x%016llxull\n", names[i], (unsigned long long)s.h);
        else if (s.h != want[i]) { ok = false; printf("%s: %016llx\n", names[i], (unsigned long long)s.h); }
    }
    if (print) { for (int k : kinds) printf("%d ", k); printf("\n"); }
    if (!print) puts(ok ? "planet steps ok" : "planet steps differ from the C++");
    return ok ? 0 : 1;
}

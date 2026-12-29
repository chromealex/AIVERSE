// Pieces of the ground of planets, soil that is dug, whose turn it is to work, lamps and tyre marks of cars and places of things that are free
// (engine/fledge/planet_tiles.fdg, entity_turns.fdg, car_lights.fdg, smart_places.fdg) against the digests of the C++ code they came from, on random numbers.
#ifdef WITH_BODIES // the shapes that the physics gets, only next to the old code
#include "nemilib/world/PlanetTerrainCollision.h"
#endif
#include "nemilib/BehaviorSmartObjects.h"
#include "nemilib/mechanics/vehicle-fx/TyreTrails.h"
#include "nemilib/mechanics/vehicle-fx/VehicleLights.h"
#include "nemilib/world/GranularPlanetSoilGeometry.h"
#include "nemilib/world/PlanetTerrainResidency.h"
#include "nemilib/world/WorldProcessEntityBudget.h"
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
using namespace nemi::lib::worldprocess;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
static double real(double a, double b) { return a + (b - a) * double(in(0, 1 << 20)) / (1 << 20); }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void d(double v) { if (v == 0) v = 0; uint64_t b; std::memcpy(&b, &v, 8); u(v != v ? 1 : b); }
};
static int kinds[24];

static std::shared_ptr<game::Surface> planets(int most) {
    auto s = std::make_shared<game::Surface>();
    const int many = int(in(1, 3));
    for (int i = 0; i < many; ++i) {
        game::BodyDef b;
        b.id = "p" + std::to_string(i);
        b.faceSize = int(in(2, most));
        const int64_t small = chance(5) ? 1 : 12, large = chance(5) ? 1600 : 200;
        b.radius = Real::fromInt(in(small, large));
        s->bodies.push_back(b);
    }
    s->build();
    const int body = int(in(0, many - 1));
    const auto& cube = s->cubeOf(body);
    const int n = cube.faceSize(), base = int(in(-40, 40)), by = chance(30) ? 0 : int(in(0, chance(5) ? 900 : 60));
    const int spoiled = chance(15) ? int(in(0, 3)) : 0;
    for (int f = 0; f < 6; ++f) for (int j = 0; j <= n; ++j) for (int i = 0; i <= n; ++i) {
        int same[3];
        const int c = cube.cornerDuplicates(f, i, j, same);
        const int16_t height = int16_t(base + in(-by, by));
        for (int k = 0; k < c; ++k) s->corners[s->bodies[size_t(body)].cornerBase + size_t(same[k])] = height;
    }
    for (int k = 0; k < spoiled; ++k) s->corners[size_t(in(0, int64_t(s->corners.size()) - 1))] += 1;
    return s;
}

static uint64_t pieces() {
    Sum s;
    const auto ground = planets(chance(20) ? 70 : 30);
    for (int k = 0; k < 4; ++k) {
        const int64_t lowest = chance(3) ? -1 : 0, highest = int64_t(ground->bodies.size()) - (chance(3) ? 0 : 1);
        const int body = int(in(lowest, highest));
        PlanetTerrainCollisionConfig c;
        c.streamed = chance(80);
        c.maxResidentTiles = size_t(chance(5) ? 0 : chance(40) ? in(1, 12) : in(20, 400));
        const int many = c.streamed ? int(in(chance(5) ? 0 : 1, 4)) : chance(5);
        for (int i = 0; i < many; ++i) {
            const int on = body >= 0 && size_t(body) < ground->bodies.size() && !chance(3) ? body : 0;
            const int n = ground->bodies[size_t(on)].faceSize;
            const int f = int(in(0, 5)), x = int(in(0, n - 1)), y = int(in(0, n - 1));
            const int few = chance(3) ? 0 : 1, much = chance(20) ? 65 : 9, rings = int(in(few, much));
            c.regions.push_back({ground->cellCenter(ground->gridCell(on, f, x, y)), rings});
        }
        const auto tiles = planPlanetTerrainTiles(*ground, body, c);
        s.u(tiles.has_value()); kinds[0] += tiles.has_value(); kinds[1] += !tiles;
        if (tiles) for (const auto& t : *tiles) { s.u(uint64_t(t.face)); s.u(uint64_t(t.x)); s.u(uint64_t(t.y)); }
    }
    return s.h;
}

static uint64_t soil() {
    Sum s;
    const auto ground = planets(12);
    for (int k = 0; k < 12; ++k) {
        const int body = int(in(chance(2) ? -1 : 0, int64_t(ground->bodies.size()) - 1));
        const int on = std::max(body, 0), n = ground->bodies[size_t(on)].faceSize;
        const int f = int(in(0, 5)), x = int(in(0, chance(50) ? 0 : n - 1)), y = int(in(0, n - 1));
        const int cell = chance(3) ? int(in(-1, int64_t(ground->W) * ground->H)) : ground->gridCell(on, f, x, y);
        const auto print = planetTerrainFootprint(*ground, body, cell);
        s.u(print.has_value()); kinds[2] += print.has_value(); kinds[3] += !print;
        if (!print) continue;
        for (const auto& c : print->corners) { s.u(uint64_t(c.canonical)); s.u(uint64_t(c.aliasCount)); s.u(uint64_t(c.beforeHeight16)); for (int a : c.aliases) s.u(uint64_t(a)); }
        for (int c : print->affectedCells) s.u(uint64_t(c));
        granular::PlanetSoilTarget t;
        t.bodyId = print->bodyId; t.body = body; t.surfaceCell = cell; t.footprint = *print;
        t.direction = chance(50) ? granular::PlanetSoilDirection::Dig : granular::PlanetSoilDirection::Fill;
        t.volumeBudgetCm3 = chance(3) ? UINT64_MAX : uint64_t(1) << in(10, 60);
        if (chance(3)) t.footprint.affectedCells.pop_back();
        const int low = chance(3) ? 0 : 1, high = chance(20) ? 33 : 6, quanta = int(in(low, high));
        const int16_t least = int16_t(chance(10) ? 0 : -1200), most = int16_t(chance(10) ? 30 : 1200);
        const auto preview = granular::previewPlanetSoilGeometry(*ground, t, quanta, least, most);
        s.u(preview.has_value()); kinds[4] += preview.has_value(); kinds[5] += !preview;
        if (!preview) continue;
        s.u(preview->movedVolumeCm3); s.u(uint64_t(preview->heightDelta16));
        for (int16_t h : preview->surface->corners) s.u(uint64_t(h));
    }
    return s.h;
}

static uint64_t turns() {
    Sum s;
    EntityBudgetState state;
    uint32_t tick = uint32_t(in(0, 9));
    const size_t most = size_t(chance(10) ? 8 : 100);
    std::vector<Entity> all;
    uint64_t id = uint64_t(in(0, 3));
    const int many = int(in(0, 12));
    for (int i = 0; i < many; ++i) { all.push_back(Entity::fromPacked(id)); id += uint64_t(chance(30) ? in(1, 5) << 32 : in(1, 5)); if (chance(3)) id += uint64_t(1) << 63; }
    for (int k = 0; k < 25; ++k) {
        EntityWorkPlan plan;
        plan.diagnostics.tick = tick;
        for (const auto e : all) if (chance(90)) { EntityWorkDecision d; d.entity = e; d.lod.due = chance(40); plan.entities.push_back(d); }
        if (chance(2) && plan.entities.size() > 1) std::swap(plan.entities[0], plan.entities[1]);
        if (chance(1)) plan.entities.push_back({});
        std::vector<Entity> wake;
        const int calls = chance(40) ? int(in(1, 5)) : 0;
        for (int i = 0; i < calls; ++i) wake.push_back(chance(5) || all.empty() ? Entity{uint32_t(in(0, 90)), 0} : all[size_t(in(0, int64_t(all.size()) - 1))]);
        if (chance(1)) wake.push_back({});
        const size_t visits = size_t(chance(5) ? 100 : in(0, 4));
        const auto batch = prepareEntityBudget(plan, state, {visits, wake}, most);
        s.u(batch.has_value()); kinds[6] += batch.has_value(); kinds[7] += !batch;
        if (batch) {
            const auto& b = *batch;
            for (size_t v : {b.queued, b.removed, b.remaining, b.woken, b.ignoredWake, b.urgentSelected, b.urgentRemaining, size_t(b.next.lastServedId), size_t(b.next.lastUrgentId), size_t(b.next.preferUrgent), size_t(*b.next.lastTick)}) s.u(v);
            for (const auto* list : {&b.selected, &b.next.pending}) { s.u(list->size()); for (const auto& p : *list) { s.u(p.entity.packed()); s.u(p.firstDueTick); s.u(p.urgent); } }
            kinds[8] += int(b.urgentSelected); kinds[9] += int(b.selected.size());
            if (chance(95)) state = b.next;
        }
        if (chance(1)) state.lastTick.reset();
        tick += uint32_t(in(chance(3) ? 0 : 1, 3));
    }
    return s.h;
}

static uint64_t cars() {
    Sum s;
    VehicleLightsConfig c;
    if (chance(40)) { c.blinkPeriod = chance(10) ? 0 : real(0.1, 2); c.blinkOn = real(0, 1); c.brakeHold = real(0, 1); c.brakeDecel = float(real(0, 5)); c.strobePeriod = chance(10) ? 0 : real(0.1, 2); c.strobeRightOffset = real(0, 1); }
    VehicleLights l;
    l.headlights = chance(50); l.hazards = chance(20); l.beacons = chance(50); l.roofSign = chance(50);
    TyreTrailsConfig tc;
    if (chance(40)) { tc.limit = size_t(in(1, 9)); tc.lifetime = real(0, 9); tc.fadeTail = chance(10) ? 0 : real(0, 9); tc.minStep = float(real(0, 1)); tc.slipLateral = float(real(0, 9)); }
    TyreTrails trails;
    const char* names[] = {"headlight", "tail", "brake", "reverse", "indicator", "indicator_left", "beacon", "beacon_2", "strobe", "roof_sign", "taxi_available", "destination", "", "door", "indicat", "brakes"};
    double now = real(0, 100);
    float speed = 0;
    TrailPoint at[4];
    for (int i = 0; i < 40; ++i) {
        const double dt = chance(3) ? 0 : real(0.001, 0.1);
        now += dt;
        const float before = speed;
        speed = float(real(0, chance(50) ? 1 : 20));
        const float ahead = chance(30) ? -speed : speed;
        const bool pedal = chance(10);
        l.motion(before, speed, ahead, dt, now, pedal, c);
        l.indicateFromSteer(float(real(-1, 1)));
        s.d(l.brakeUntil); s.u(l.braking); s.u(l.reversing); s.u(l.left); s.u(l.right);
        for (const char* name : names) { const float a = l.level(name, true, now, c), b = l.level(name, false, now, c); s.d(a); s.d(b); s.u(uint64_t(vehicleLampOf(name))); kinds[10] += a > 0; }
        s.u(l.blinkPhase(now, c)); s.u(l.strobePhase(false, now, c));
        const float yaw = float(real(-2, 2)), steer = float(real(-1, 1));
        const bool grounded = chance(90), drift = chance(10);
        const uint32_t mask = uint32_t(chance(10) ? 2 : 0);
        const bool slips = TyreTrails::slipping(speed, yaw, steer, grounded, drift, mask, tc);
        s.u(slips); kinds[11] += slips;
        for (int w = 0; w < 4; ++w) {
            const float ax = float(real(-1, 1)), az = float(real(-1, 1)), x = float(real(-1, 1)), y = float(real(-0.1, 0.1)), z = float(real(-1, 1));
            const TrailPoint p = wheelContact({x, y, z}, ax, az, 0.8f, 1.3f, w);
            s.d(p.x); s.d(p.y); s.d(p.z);
            at[w] = {at[w].x + p.x * 0.4f, p.y, at[w].z + p.z * 0.4f};
            const bool active = slips || chance(60);
            trails.sample(uint64_t(w), at[w], active, now, tc);
        }
        if (chance(20)) trails.expire(now, tc);
        if (chance(3)) trails.keepOnly({0, 2});
        s.u(trails.segments.size()); s.u(trails.wheels.size()); kinds[12] += int(trails.segments.size());
        for (const auto& m : trails.segments) { s.d(m.a.x); s.d(m.b.z); s.d(m.born); s.d(trails.fade(m, now + 1, tc)); }
    }
    return s.h;
}

static uint64_t seats() {
    Sum s;
    systems::ReservationBook book;
    systems::Quantities there;
    for (int i = 1; i <= 12; ++i) if (chance(90)) there[i] = in(1, 3);
    for (int i = 1; i <= 14; ++i) if (chance(60)) { const int64_t owner = in(1, 4), thing = in(1, 12); systems::reserve(book, there, i, owner, {{thing, 1}}); }
    for (int k = 0; k < 6; ++k) {
        std::vector<AiSmartSlot> slots;
        for (int i = 1; i <= 12; ++i) {
            if (chance(25)) continue;
            AiSmartSlot slot;
            slot.slot = i; slot.object = uint64_t(in(chance(1) ? 0 : 1, 5)); slot.action = 3;
            slot.sample.id = uint64_t(chance(1) ? 40 : i); slot.sample.tags = uint64_t(in(0, 3));
            slot.sample.pathCost = int32_t(in(chance(1) ? -1 : 0, 100)); slot.sample.exposure = int32_t(in(0, 100)); slot.sample.utility = int32_t(in(-50, 100)); slot.sample.reachable = chance(80);
            slots.push_back(slot);
        }
        if (chance(30) && slots.size() > 1) std::swap(slots.front(), slots.back());
        if (chance(3) && !slots.empty()) slots.push_back(slots.front());
        AiQueryConfig q;
        q.requiredTags = uint64_t(in(0, 1)); q.excludedTags = uint64_t(chance(10) ? in(1, 2) : 0); q.pathWeight = int32_t(in(0, 5)); q.maxPathCost = int32_t(in(50, 200));
        const size_t budget = size_t(chance(5) ? 0 : chance(5) ? 70000 : chance(10) ? 5 : 50), top = size_t(chance(5) ? 0 : chance(5) ? 2000 : in(1, 9)), tickets = size_t(chance(5) ? 0 : chance(5) ? 2000000 : chance(10) ? 20 : 1000);
        for (const auto& r : {querySmartObjects(slots, q, budget, top), queryAvailableSmartObjects(slots, book, there, q, budget, top, tickets)}) {
            s.u(uint64_t(r.status)); kinds[13 + int(r.status)]++;
            for (const auto& x : r.ranked) { s.u(x.id); s.u(uint64_t(x.score)); }
        }
        if (!slots.empty()) {
            const bool may = chance(80);
            const int64_t ticket = in(chance(5) ? 0 : 1, 30), owner = in(1, 4);
            s.u(uint64_t(claimSmartObject(book, there, slots[0], ticket, owner, [&](auto...) { return may; })));
        }
    }
    return s.h;
}

#ifdef WITH_BODIES
static Sum* shapes;
static uint32_t made;
namespace nemi::physics {
Scene::Scene(const SceneConfig&) {}
Scene::~Scene() {}
BodyHandle Scene::create(const BodyDesc& d) {
    for (const auto& v : d.vertices) { shapes->d(v.x); shapes->d(v.y); shapes->d(v.z); }
    for (int i : d.indices) shapes->u(uint64_t(i));
    return ++made;
}
bool Scene::destroy(BodyHandle h) { shapes->u(h); return true; }
bool Scene::valid(BodyHandle h) const { return h != 0; }
}
static uint64_t bodies() {
    Sum s;
    shapes = &s; made = 0;
    static physics::Scene* scene = new physics::Scene();
    auto ground = planets(20);
    PlanetTerrainCollision terrain;
    for (int k = 0; k < 4; ++k) {
        std::shared_ptr<terraweave::PlanetSnowFineMeshSet> fine;
        const auto& cube = ground->cubeOf(0);
        const int n = cube.faceSize();
        if (chance(70)) {
            fine = std::make_shared<terraweave::PlanetSnowFineMeshSet>();
            fine->geometry = ground;
            const int many = int(in(1, 12)), bump = chance(20) ? int(in(1, 20000)) : 0;
            for (int i = 0; i < many; ++i) {
                const int f = int(in(0, 5)), x = int(in(0, n - 1)), y = int(in(0, std::min(n - 1, 3)));
                const uint32_t factor = 1u << in(1, 3);
                auto mesh = terraweave::buildPlanetSnowCellMesh(factor, uint8_t(chance(50) ? 15 : 0), [&](uint32_t u, uint32_t v) -> std::optional<terraweave::PlanetSnowMeshVertex> {
                    const auto up = cube.dirFromFace(f, fromQ16((int64_t(x) << 16) + u), fromQ16((int64_t(y) << 16) + v));
                    terraweave::PlanetSnowMeshVertex out;
                    out.position = terraweave::planetSnowPoint(up * (ground->bodies[0].radius + Real::fromInt(1)));
                    out.position[0] += in(-bump, bump);
                    out.uRaw = u; out.vRaw = v;
                    return out;
                });
                if (mesh && fine->bodies[0].emplace(terraweave::PlanetTrackKey{f, x, y}, std::make_shared<const terraweave::PlanetSnowCellMesh>(*mesh)).second) fine->triangleCount += mesh->indices.size() / 3;
            }
        }
        const bool ok = terrain.publish(*scene, ground, 0, uint64_t(k), {}, fine);
        s.u(ok); s.u(terrain.count()); kinds[17 + ok]++; if (fine) kinds[19 + ok]++;
        if (chance(50)) { auto next = std::make_shared<game::Surface>(*ground); int same[3]; const int i = int(in(0, n)); const int c = cube.cornerDuplicates(2, i, 1, same); for (int j = 0; j < c; ++j) next->corners[size_t(same[j])] += 2; ground = next; }
    }
    return s.h;
}
#endif

int main(int argc, char** argv) {
    constexpr int count = 5;
    const char* names[count] = {"pieces", "soil", "turns", "cars", "seats"};
    uint64_t (*parts[count])() = {pieces, soil, turns, cars, seats};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 200;
    const uint64_t wanted[2][count] = {{0x098e4a95bb4dde43, 0x4edd24f44ba0b11a, 0xbf7529580bfefc83, 0x881f505cb29ce7fe, 0xc377d2d17cb500ec},
                                       {0x098e4a95bb4dde43, 0xcfe3922fa66fc59e, 0xbf7529580bfefc83, 0x881f505cb29ce7fe, 0xc377d2d17cb500ec}};
    int bad = 0;
    for (int k = 0; k < count; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < cases; ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: %016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
#ifdef WITH_BODIES
    if (print) { rng.seed(seed); Sum s; for (int i = 0; i < cases; ++i) s.u(bodies()); printf("bodies %016llx ", (unsigned long long)s.h); }
#endif
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "planet_pieces FAILED\n" : "planet_pieces ok\n");
    return bad;
}

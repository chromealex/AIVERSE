// Buildings that break, wounds and illnesses, and trains over structures.fdg, wounds.fdg and rails.fdg. The digests come from the C++ that they
// took the place of.
#include "engine/mechanics/Railways.h"
#include "engine/mechanics/StructureDestruction.h"
#include "engine/mechanics/WoundsDisease.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
long count[3][8]; long steps = 0, refused = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t low, int64_t high) {
    const auto x = part(low, high), y = part(low, high), z = part(low, high);
    return {x, y, z};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(v.bits()); }
void add(Vec3 v) { add(v.x); add(v.y); add(v.z); }
void add(const world::Bounds& b) { add(b.min); add(b.max); }
void add(const DebrisBody& d) { add(uint64_t(d.id)); add(uint64_t(d.piece)); add(d.box); add(d.velocity); add(uint64_t(d.spawnTick)); add(uint64_t(d.resting)); }
void add(const StructureState& s) {
    for (const auto& [id, p] : s.pieces) {
        for (const auto v : {id, p.id, p.health, p.armor, int64_t(p.anchored), int64_t(p.fractureX), int64_t(p.fractureY), int64_t(p.fractureZ), p.fractureThreshold}) add(uint64_t(v));
        add(p.box);
    }
    for (const auto& [id, d] : s.debris) { add(uint64_t(id)); add(d); }
    for (const auto v : {s.nextId, s.nextDebris, int64_t(s.lastTick), int64_t(s.initialized)}) add(uint64_t(v));
}

void structures() {
    StructureConfig c;
    c.gravity = part(once(100) ? -5 : 0, 1500);
    c.groundY = part(-100, 100);
    c.contactTolerance = part(0, 10);
    c.debrisRestSpeed = part(once(100) ? 0 : 1, 200);
    c.bounce = part(0, once(60) ? 101 : 90);
    c.debrisLifetime = uint32_t(pick(5, 60));
    c.maxPieces = size_t(pick(once(100) ? 0 : 1, 300));
    c.maxDebris = size_t(pick(1, 60));
    c.collapseUnsupported = !once(4);
    add(uint64_t(valid(c)));
    StructureState s;
    const int64_t wide = pick(1, 6), tall = pick(1, 5), deep = pick(1, 4);
    for (int64_t x = 0; x < wide; ++x) for (int64_t y = 0; y < tall; ++y) for (int64_t z = 0; z < deep; ++z) {
        if (once(6)) continue;
        StructurePiece p;
        p.id = once(20) ? s.nextId + pick(0, 3) : 0;
        const auto low = Vec3{Real::fromInt(x * 2), Real::fromInt(y * 3), Real::fromInt(z * 2)};
        p.box = {low + point(0, once(4) ? 20 : 0), low + Vec3{2_fx, 3_fx, 2_fx} + point(once(200) ? -400 : 0, 4)};
        p.health = pick(once(300) ? 0 : 1, 200);
        p.armor = pick(0, 20);
        p.anchored = y == 0 && !once(5);
        p.fractureX = int32_t(pick(once(200) ? 0 : 1, 4));
        p.fractureY = int32_t(pick(1, 4));
        p.fractureZ = int32_t(pick(1, once(200) ? 9 : 4));
        p.fractureThreshold = once(2) ? 0 : pick(1, 80);
        add(uint64_t(validBox(p.box)));
        add(uint64_t(addPiece(s, p)));
    }
    add(uint64_t(valid(s)));
    if (s.pieces.size() > 1) {
        const auto &a = s.pieces.begin()->second, &b = s.pieces.rbegin()->second;
        add(uint64_t(touching(a.box, b.box, c.contactTolerance)));
        add(boxDistance(a.box, point(-500, 1500)));
    }
    for (const auto id : supportedPieces(s, c.contactTolerance)) add(uint64_t(id));
    const auto passes = [](const StructurePiece& p) { return p.id % 3 != 0; };
    for (const auto id : supportedPieces(s, c.contactTolerance, passes, [&](const StructurePiece& a, const StructurePiece& b, Real t) { return passes(a) && touching(a.box, b.box, t); })) add(uint64_t(id));
    uint32_t tick = uint32_t(pick(0, 50));
    for (int i = 0; i < 40; ++i) {
        std::vector<StructureDamage> hits(size_t(once(3) ? pick(0, 4) : 0));
        for (size_t k = 0; k < hits.size(); ++k) {
            hits[k] = {int64_t(once(200) ? 1 : 10 - k), point(-200, 1500), part(once(200) ? 0 : 1, 700), pick(0, 250), point(-900, 900)};
            if (hits[k].center.y > 9_fx) hits[k].center.y = 2_fx;
        }
        const auto dt = part(once(300) ? 0 : 1, once(300) ? 200 : 20);
        const bool own = once(3);
        const auto out = own ? stepStructureWithSupport(c, s, tick, dt, hits, [&](const StructureState& now, Real t, const StructureReport& r) {
            add(uint64_t(r.removed.size()));
            add(uint64_t(now.pieces.size()));
            return supportedPieces(now, t);
        }) : stepStructure(c, s, tick, dt, hits);
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else {
            for (const auto& b : out->removed) add(b);
            for (const auto& b : out->added) add(b);
            add(uint64_t(out->dirty.has_value()));
            if (out->dirty) add(*out->dirty);
            for (const auto& e : out->events) { ++count[0][int(e.kind)]; add(uint64_t(e.kind)); add(uint64_t(e.piece)); add(uint64_t(e.value)); }
            for (const auto& d : out->spawned) add(d);
            for (const auto& [child, parent] : out->fractureChildren) { add(uint64_t(child)); add(uint64_t(parent)); }
        }
        add(s);
        tick += uint32_t(once(100) ? 0 : pick(1, 4));
    }
}

void add(const HealthState& s) {
    for (const auto& [id, b] : s.bodies) {
        for (const auto v : {id, b.bloodMilli, b.nextWound, int64_t(b.dead)}) add(uint64_t(v));
        for (const auto& [k, w] : b.wounds) for (const auto v : {k, w.type, w.part, w.severity, int64_t(w.treated), int64_t(w.since), int64_t(w.bleeding), int64_t(w.infected)}) add(uint64_t(v));
        for (const auto& [k, x] : b.diseases) for (const auto v : {k, int64_t(x.phase), int64_t(x.since)}) add(uint64_t(v));
        for (const auto& [k, until] : b.immuneUntil) { add(uint64_t(k)); add(uint64_t(until)); }
    }
    add(uint64_t(s.lastTick) * 2 + s.initialized);
}
void wounds() {
    HealthData d;
    d.seed = state;
    const auto kinds = pick(1, 5), illnesses = pick(0, 4);
    for (int64_t i = 1; i <= illnesses; ++i) {
        DiseaseDef x;
        x.id = once(300) ? 0 : i;
        x.incubationTicks = uint32_t(pick(0, 20));
        x.sickTicks = uint32_t(pick(once(300) ? 0 : 1, 30));
        x.immunityTicks = uint32_t(pick(0, 60));
        x.contagionPerContactMicro = pick(0, once(2) ? 1000000 : 100000);
        x.damagePerTickMilli = pick(0, 9000);
        x.penaltyMilli = pick(0, once(300) ? 1001 : 700);
        x.painMilli = pick(0, 500);
        x.curedBy = uint32_t(pick(0, 15));
        d.diseases[i] = x;
    }
    for (int64_t i = 1; i <= kinds; ++i) {
        WoundTypeDef w;
        w.id = once(300) ? 0 : i;
        w.bleedPerTickMilli = once(3) ? 0 : pick(1, 9000);
        w.painPerSeverity = pick(0, 3);
        w.healTicksPerSeverity = uint32_t(pick(0, 4));
        w.stopsBleeding = uint32_t(pick(0, 15));
        w.needsToHeal = uint32_t(once(2) ? 0 : pick(0, 15));
        w.infectionPerTickMicro = once(3) ? 0 : pick(0, 200000);
        w.preventsInfection = uint32_t(pick(0, 15));
        w.disease = illnesses && !once(3) ? pick(1, once(200) ? illnesses + 1 : illnesses) : 0;
        d.wounds[i] = w;
    }
    add(uint64_t(valid(d)));
    HealthState s;
    uint32_t tick = once(20) ? 4294967200u : uint32_t(pick(0, 50));
    const auto people = pick(1, 12);
    for (int i = 0; i < 60; ++i) {
        std::vector<NewWound> fresh;
        std::vector<Treatment> helps;
        std::vector<Contact> near;
        if (once(3)) for (auto n = pick(1, 3); n > 0; --n) fresh.push_back({pick(once(300) ? 0 : 1, people), pick(1, once(300) ? kinds + 1 : kinds), pick(0, 5), pick(1, once(2) ? 5 : 300)});
        if (once(3)) for (const auto& [id, b] : s.bodies) if (once(4)) helps.push_back({id, once(2) || b.wounds.empty() ? 0 : b.wounds.rbegin()->first, uint32_t(pick(0, 15)), illnesses && once(2) ? pick(1, illnesses) : 0});
        if (once(300)) helps.push_back({99, 0, 1, 0});
        for (auto n = pick(0, 6); n > 0; --n) { const auto a = pick(1, people + 2), b = pick(1, people + 2); if (a != b || once(100)) near.push_back({a, b}); }
        const auto out = stepHealth(d, s, tick, fresh, helps, near);
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else {
            for (const auto& b : out->bodies) for (const auto v : {b.body, b.bloodMilli, b.painMilli, b.penaltyMilli, int64_t(b.bleeding), int64_t(b.dead)}) add(uint64_t(v));
            for (const auto& e : out->events) ++count[1][int(e.kind)];
        }
        add(s);
        add(uint64_t(valid(s)));
        add(uint64_t(roll(d, tick, pick(1, 9), pick(1, 9), pick(-1, 1000000))));
        tick += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

void trains() {
    RailNetwork n;
    const auto tracks = pick(2, 14);
    for (int64_t i = 1; i <= tracks; ++i) n.segments[i] = {once(400) ? 0 : i, once(2) ? i : pick(1, tracks), once(3) ? pick(1, 9) : 0, part(once(400) ? 0 : 50, 1500), part(once(400) ? 0 : 50, 3000)};
    std::map<int64_t, TrainDef> all;
    for (auto k = pick(1, 6), i = int64_t(1); i <= k; ++i) {
        TrainDef t;
        t.id = i;
        for (auto m = pick(once(300) ? 0 : 1, 6); m > 0; --m) t.route.push_back(pick(1, once(300) ? tracks + 1 : tracks));
        t.maxSpeed = part(once(300) ? 0 : 10, 3000);
        t.accel = part(1, 500);
        t.brake = part(1, 800);
        t.dwellTicks = uint32_t(pick(0, 10));
        all[i] = t;
    }
    add(uint64_t(valid(n)));
    add(uint64_t(valid(n, all)));
    auto placed = placeTrains(n, all);
    add(uint64_t(placed.has_value()));
    RailState s;
    if (placed) s = *placed;
    else for (const auto& [id, t] : all) if (n.segments.contains(id)) s.trains[id] = {};
    uint32_t tick = once(20) ? 4294967200u : uint32_t(pick(0, 9));
    for (int i = 0; i < 120; ++i) {
        const auto out = stepRail(n, all, s, tick, part(once(400) ? 0 : 1, once(400) ? 101 : 100));
        ++steps;
        add(uint64_t(out.has_value()));
        if (!out) ++refused;
        else {
            for (const auto& e : out->events) ++count[2][int(e.kind)];
            for (const auto& [id, at] : out->positions) { add(uint64_t(id)); add(uint64_t(at.first)); add(at.second); }
        }
        for (const auto& [id, t] : s.trains) {
            for (const auto v : {id, int64_t(t.leg), int64_t(t.dwellUntil), t.reserved, int64_t(t.stopped), int64_t(t.waiting), int64_t(t.served)}) add(uint64_t(v));
            add(t.offset);
            add(t.speed);
        }
        for (const auto& [block, id] : s.blockOwner) { add(uint64_t(block)); add(uint64_t(id)); }
        add(uint64_t(s.lastTick) * 2 + s.initialized);
        tick += uint32_t(once(100) ? 0 : pick(1, 3));
    }
}

} // namespace

struct P { ~P() { for (auto& r : count) { for (long v : r) std::printf("%ld ", v); std::puts(""); } } } p;
int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"structures", structures}, {"wounds", wounds}, {"trains", trains}};
    for (const auto& part : all) {
        const auto start = std::chrono::steady_clock::now();
        const long before = steps, off = refused;
        for (int i = 0; i < runs; ++i) {
            state = splitMix64(seed * 1000003 + uint64_t(i));
            sum = 0;
            part.run();
            if (argc < 4) std::printf("%s %d %llx\n", part.name, i, (unsigned long long)sum);
        }
        if (argc > 3) std::printf("%s %.1f us\n", part.name, std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - start).count() / runs);
        else std::printf("%s steps %ld refused %ld\n", part.name, steps - before, refused - off);
    }
}

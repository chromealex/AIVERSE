// Traces of those who move, on the plane and on planets, switches and things of circuits, and regions on the ground (engine/fledge/trails.fdg,
// switches.fdg, region_places.fdg) against the digests of the C++ code they came from, on random numbers.
#ifndef OLD
#include "engine/fledge/InPlace.h"
#include "engine/fledge/RegionPlaces.h"
#endif
#include "nemilib/world/CircuitDevices.h"
#include "nemilib/world/EvolveSimulationLod.h"
#include "nemilib/world/EvolveSurfaceRegions.h"
#include "nemilib/world/ImprintSurfaceTrails.h"
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi;
namespace wp = nemi::lib::worldprocess;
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
        b.faceSize = int(in(3, 16));
        const int64_t small = chance(10) ? 2 : 12;
        b.radius = Real::fromInt(in(small, 200));
        s->bodies.push_back(b);
    }
    s->build();
    return s;
}
static Vec3 somewhere(const game::Surface& s) {
    const int body = int(in(0, int64_t(s.bodies.size()) - 1)), n = s.bodies[size_t(body)].faceSize;
    const int f = int(in(0, 5)), x = int(in(0, n - 1)), y = int(in(0, n - 1));
    return s.project(s.cellCenter(s.gridCell(body, f, x, y)));
}


static imprint::Cell cell() {
    imprint::Cell c;
    c.footprint = in(0, chance(5) ? 1000000 : 1000); c.scent = in(0, 1000000); c.residue = in(0, 1000000); c.enabled = !chance(4);
    if (chance(1) && chance(30)) c.scent = -1;
    return c;
}
static imprint::Tracker tracker(const std::vector<Entity>& all, const std::vector<Entity>& cells) {
    imprint::Tracker t;
    t.source = all[size_t(in(0, int64_t(all.size()) - 1))]; t.cell = cells[size_t(in(0, int64_t(cells.size()) - 1))];
    t.lastX = in(-90, 90); t.lastZ = in(-90, 90); t.currentX = in(-90, 90); t.currentZ = in(-90, 90); t.minimumDistance = in(0, 120);
    t.footprint = in(0, 100000); t.scent = in(0, 100000); t.residue = in(0, 900); t.initialized = chance(60); t.enabled = !chance(8);
    if (chance(1) && chance(30)) t.residue = 100001;
    return t;
}
static void tell(Sum& s, const World& w, const std::vector<Entity>& all) {
    for (auto e : all) {
        if (const auto* c = w.tryGetConst<imprint::Cell>(e)) { s.u(uint64_t(c->footprint)); s.u(uint64_t(c->scent)); s.u(uint64_t(c->residue)); }
        if (const auto* t = w.tryGetConst<imprint::Tracker>(e)) { s.u(uint64_t(t->lastX)); s.u(uint64_t(t->lastZ)); s.u(t->emittedTick); s.u(t->motionTick); s.u(t->initialized); }
        if (const auto* h = w.tryGetConst<imprint::SurfaceTrailHistory>(e)) { s.u(h->source.packed()); s.v(h->last); s.u(uint64_t(h->body)); s.u(h->processedTick); s.u(h->initialized); }
    }
}
static uint64_t traces() {
    Sum s;
    World w;
    std::vector<Entity> all, cells;
    const int many = int(in(1, 14));
    for (int i = 0; i < many; ++i) { all.push_back(w.create()); if (i == 0 || chance(50)) { cells.push_back(all.back()); if (!chance(2)) { const auto c = cell(); w.add<imprint::Cell>(all.back(), c); } } }
    for (auto e : all) if (chance(70)) { const auto t = tracker(all, cells); w.add<imprint::Tracker>(e, t); }
    for (uint32_t tick = 3; tick < 8; ++tick) {
        for (auto e : all) if (chance(70)) { const int64_t x = in(-90, 90), z = in(-90, 90); s.u(imprint::sampleMotion(w, e, tick, chance(1) ? 2000000 : x, z)); }
        if (chance(1)) { const Entity gone = all[size_t(in(0, many - 1))]; if (w.alive(gone)) w.destroy(gone); }
        const World before = w;
        const bool good = imprint::stampMotion(w, tick);
        s.u(good); kinds[0] += good; kinds[1] += !good;
        tell(s, w, all); tell(s, before, all);
    }
    return s.h;
}

static uint64_t ground() {
    Sum s;
    const auto g = planets();
    World w;
    std::vector<Entity> all, cells;
    std::vector<Vec3> spots;
    const int many = int(in(1, 12)), ns = int(in(1, 6));
    for (int i = 0; i < ns; ++i) spots.push_back(somewhere(*g));
    const auto near = [&] { return chance(3) ? Vec3{} : spots[size_t(in(0, ns - 1))]; };
    for (int i = 0; i < many; ++i) {
        all.push_back(w.create());
        if (!chance(4)) { Transform t; t.pos = near(); w.add<Transform>(all.back(), t); }
        if (i == 0 || chance(50)) { cells.push_back(all.back()); if (!chance(2)) { const auto c = cell(); w.add<imprint::Cell>(all.back(), c); } }
        if (chance(10)) { game::Unit u; u.flags = chance(30) ? game::kUnitOffMap : 0; w.add<game::Unit>(all.back(), u); }
        if (chance(3)) w.add<game::Transit>(all.back(), game::Transit{});
    }
    for (auto e : all) if (chance(70)) { auto t = tracker(all, cells); t.minimumDistance = chance(50) ? 0 : in(0, 9000); w.add<imprint::Tracker>(e, t); }
    for (uint32_t tick = 3; tick < 8; ++tick) {
        for (auto e : all) if (w.alive(e) && w.has<Transform>(e) && chance(40)) { const Vec3 to = near(); w.get<Transform>(e).pos = to; }
        if (chance(4)) { const Entity gone = all[size_t(in(0, many - 1))]; if (w.alive(gone)) w.destroy(gone); }
        const World before = w;
        const uint32_t at = chance(3) ? tick - 1 : tick;
        const bool good = imprint::stampSurfaceMotion(w, *g, at);
        s.u(good); kinds[2] += good; kinds[3] += !good;
        tell(s, w, all); tell(s, before, all);
    }
    for (auto e : all) if (const auto* h = std::as_const(w).tryGetConst<imprint::SurfaceTrailHistory>(e)) ++kinds[h->initialized ? 4 : 5];
    std::as_const(w).eachExistingConst<imprint::SurfaceTrailHistory>([&](Entity e, const imprint::SurfaceTrailHistory&) { s.u(e.packed()); });
    return s.h;
}

static uint64_t devices() {
    Sum s;
    World w;
    std::vector<Entity> all;
    const int many = int(in(1, 14));
    for (int i = 0; i < many; ++i) all.push_back(w.create());
    const auto any = [&] { return chance(3) ? kNullEntity : all[size_t(in(0, many - 1))]; };
    for (auto e : all) {
        if (chance(80)) { circuit::Node n; n.drive = chance(50); n.powered = chance(60); n.signal = chance(60); n.enabled = !chance(8); n.sampledTick = chance(85) ? 5 : 4; w.add<circuit::Node>(e, n); }
        if (chance(20)) { circuit::Switch k; k.node = any(); k.closed = chance(50); k.enabled = !chance(15); w.add<circuit::Switch>(e, k); }
        if (chance(60)) {
            circuit::Device d;
            d.node = any(); d.kind = circuit::DeviceKind(chance(1) && chance(30) ? 6 : in(0, 5)); d.requireSignal = chance(50); d.enabled = !chance(8); d.active = chance(50); d.valid = chance(50);
            d.sampledTick = chance(5) ? 5 : 4; d.changedTick = 2; d.transition = chance(1) ? UINT32_MAX : uint32_t(in(0, 9));
            w.add<circuit::Device>(e, d);
        }
    }
    if (chance(20)) w.destroy(all[size_t(in(0, many - 1))]);
    for (int i = 0; i < 2; ++i) { const Entity e = any(); s.u(circuit::setSwitch(w, e, chance(50))); }
    const World before = w;
    const bool driven = circuit::synchronizeSwitches(w), good = circuit::updateDevices(w, 5);
    s.u(driven); s.u(good); kinds[6] += driven; kinds[7] += !driven; kinds[8] += good; kinds[9] += !good;
    for (const World* one : {(const World*)&w, &before}) for (auto e : all) {
        if (const auto* n = one->tryGetConst<circuit::Node>(e)) s.u(n->drive);
        if (const auto* d = one->tryGetConst<circuit::Device>(e)) { s.u(d->active); s.u(d->valid); s.u(d->sampledTick); s.u(d->changedTick); s.u(d->transition); }
    }
    return s.h;
}

static evolve::Area area() {
    evolve::Area a;
    const int64_t far = chance(5) ? 100000000 : 9000;
    a.centerXcm = in(-far, far); a.centerZcm = in(-far, far); const int64_t least = chance(3) ? 45 : 50, most = chance(20) ? 50010 : 4000;
    a.halfWidthCm = in(least, most); a.halfDepthCm = in(least, most); a.enabled = !chance(8);
    return a;
}
static uint64_t work() {
    Sum s;
    World w;
    const int many = int(in(0, 9));
    for (int i = 0; i < many; ++i) {
        const Entity e = w.create(); const auto a = area(); s.u(evolve::valid(a));
        evolve::Region r; r.enabled = !chance(8); w.add<evolve::Region>(e, r);
        if (!chance(8)) w.add<evolve::Area>(e, a);
    }
    std::vector<world::Cell> eyes;
    const int n = int(in(chance(5) ? 0 : 1, 5));
    for (int i = 0; i < n; ++i) { const int64_t far = chance(3) ? 2147483647 : 40; world::Cell c; c.x = int32_t(in(-far, far)); c.y = int32_t(in(-9, 9)); c.z = int32_t(in(-far, far)); eyes.push_back(c); }
    world::SimulationLodConfig c; c.enabled = !chance(5); c.hotCells = uint32_t(in(0, 5)); c.warmCells = c.hotCells + uint32_t(in(1, 20)); c.warmTicks = uint32_t(in(1, 5)); c.coldTicks = uint32_t(in(5, 20));
    const int32_t size = int32_t(chance(3) ? 0 : in(1, 900)); const uint32_t tick = uint32_t(in(0, 99));
    const auto plan = evolve::planRegionWork(std::as_const(w), c, eyes, size, tick);
    for (const auto& r : plan.regions) { s.u(r.region.packed()); s.u(uint64_t(r.lod.tier)); s.u(r.lod.due); ++kinds[10 + int(r.lod.tier)]; }
    s.u(plan.diagnostics.hot); s.u(plan.diagnostics.executed);
    return s.h;
}

static uint64_t regions() {
    Sum s;
    const auto g = planets();
    World w;
    const int many = int(in(0, 9));
    for (int i = 0; i < many; ++i) {
        const Entity e = w.create(); w.add<evolve::Region>(e, evolve::Region{});
        auto a = area(); if (chance(95)) { a.centerXcm = in(-9000, 9000); a.centerZcm = in(-9000, 9000); }
        const Vec3 at = somewhere(*g);
        s.u(evolve::setSurfaceArea(w, *g, e, at, a));
    }
    evolve::SurfaceRegionIndex index;
    s.u(index.build(w, *g));
    for (int i = 0; i < 12; ++i) {
        const Vec3 p = somewhere(*g), q = somewhere(*g);
        index.query(w, *g, p, [&](Entity e, const evolve::Region&) { s.u(e.packed()); ++kinds[13]; });
        const auto a = wp::surfaceFrame(g.get(), p); auto b = wp::surfaceFrame(g.get(), q);
        if (chance(10)) { b = a; b->up = chance(50) ? a->up : a->up * Real::fromInt(-1); }
        const auto off = evolve::surfaceRegionOffset(*g, *a, *b);
        s.u(off.has_value());
        if (off) { s.r(off->x); s.r(off->y); ++kinds[14]; }
        const Real radius = chance(4) ? Real{} : g->bodies[size_t(a->body)].radius, x = chance(5) ? Real{} : milli(-60000, 60000), z = chance(5) ? Real{} : milli(-60000, 60000);
        const Vec3 east = chance(5) ? a->south : a->east;
        const auto way = evolve::surfaceRegionDirection(a->up, east, a->south, radius, x, z);
        s.u(way.has_value()); kinds[15] += way.has_value(); kinds[16] += !way;
        if (way) s.v(*way);
    }
    return s.h;
}

// This lies inside of the step of nutrients: the old lines are here.
#ifdef OLD
static int drift(Vec3 radial, Vec3 flow, const int32_t (&cells)[4], const Vec3 (&ways)[4], int64_t& cm) {
    int best = -1, at = -1; Real speed{};
    for (int k = 0; k < 4; ++k) {
        const int cell = cells[k];
        if (cell < 0) continue;
        const auto delta = ways[k] - radial;
        const auto tangent = delta - radial * delta.dot(radial);
        if (tangent.lengthSq() <= Real{}) continue;
        const auto along = flow.dot(fxNormalize(tangent));
        if (along > speed || (along == speed && along > Real{} && cell < best)) { speed = along; best = cell; at = k; }
    }
    cm = std::clamp<int64_t>((speed * 100).toInt(), 0, 10000);
    return at;
}
#else
static int drift(Vec3 radial, Vec3 flow, const int32_t (&cells)[4], const Vec3 (&ways)[4], int64_t& cm) {
    return fledge::waterDrift<Real>(fledge::inPlace<const Real, 3>(radial), fledge::inPlace<const Real, 3>(flow), cells, fledge::inPlace<const Real, 12>(ways), cm);
}
#endif
static uint64_t water() {
    Sum s;
    const auto g = planets();
    for (int i = 0; i < 12; ++i) {
        const auto f = wp::surfaceFrame(g.get(), somewhere(*g));
        int32_t cells[4]; Vec3 ways[4]{};
        for (int k = 0; k < 4; ++k) { cells[k] = chance(5) ? -1 : g->neighbor(f->cell, k); if (cells[k] >= 0) ways[k] = g->cellDir(cells[k]); }
        if (chance(10)) ways[1] = ways[0];
        const Vec3 flow = chance(10) ? Vec3{} : vec(chance(5) ? -300000 : -3000, 3000);
        int64_t cm = 0;
        const int to = drift(g->cellDir(f->cell), flow, cells, ways, cm);
        s.u(uint64_t(to)); if (to >= 0) s.u(uint64_t(cm));
        kinds[17] += to >= 0;
    }
    return s.h;
}

int main(int argc, char** argv) {
    constexpr int count = 6;
    const char* names[count] = {"traces", "ground", "devices", "work", "regions", "water"};
    uint64_t (*parts[count])() = {traces, ground, devices, work, regions, water};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 200;
    const uint64_t wanted[2][count] = {{0x95b96deb3cec0f9c, 0x5f89dca9d17c760e, 0xa03785fbd9cf476b, 0x1a3a29d83121c0c1, 0x97239304e35fe133, 0x17aee2eae984968b},
                                       {0x95b96deb3cec0f9c, 0x6ef9a2ae9768b536, 0xa03785fbd9cf476b, 0x1a3a29d83121c0c1, 0xcdc13cb86a0dd7ba, 0x88220141f744da05}};
    int bad = 0;
    for (int k = 0; k < count; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < cases; ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: 0x%016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "trails FAILED\n" : "trails ok\n");
    return bad;
}

// Ways and places of crowds, evidence and witnesses, the weather of regions and places on the ground of planets (engine/fledge/crowd_ways.fdg,
// forensics.fdg, climate_links.fdg, planet_sites.fdg) against the digests of the C++ code they came from, on random numbers.
#ifndef OLD
#include "engine/fledge/InPlace.h"
#include "engine/fledge/PlanetSites.h"
#endif
#include "nemilib/world/CrowdRoutes.h"
#include "nemilib/world/CrowdSurfaceSlots.h"
#include "nemilib/world/EvolvePhysisBridge.h"
#include "nemilib/world/EvolvePlanetRootClimate.h"
#include "nemilib/world/PlanetProcessGeometry.h"
#include "nemilib/world/SocietyForensics.h"
#include "nemilib/world/SurfaceGravitySupport.h"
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

static crowd::Agent person() {
    crowd::Agent a;
    a.x = in(-900, 900); a.z = in(-900, 900); a.goalX = in(-900, 900); a.goalZ = in(-900, 900); a.radius = in(0, 60); a.speed = in(0, 40); a.enabled = !chance(10);
    if (chance(2)) a.radius = 5000;
    return a;
}
static uint64_t ways() {
    Sum s;
    World w;
    std::vector<Entity> all;
    const int many = int(in(0, 12));
    for (int i = 0; i < many; ++i) {
        const Entity e = w.create();
        all.push_back(e);
        if (!chance(8)) { const auto a = person(); w.add<crowd::Agent>(e, a); }
        if (chance(10)) continue;
        std::vector<crowd::Waypoint> points;
        const int n = int(in(0, chance(3) ? 140 : 9));
        for (int k = 0; k < n; ++k) { const int64_t most = chance(1) ? 2000000 : 1000, x = in(-most, most), z = in(-most, most); points.push_back({x, z}); }
        if (chance(60)) { const int64_t least = chance(4) ? -5 : 0, most = chance(4) ? 2100 : 700, radius = in(least, most); s.u(crowd::assignRoute(w, e, points, uint32_t(in(0, 9)), radius)); }
        else {
            crowd::Route r;
            r.points = points; r.cursor = uint16_t(in(0, n)); r.arrivalRadius = in(0, 500); r.active = chance(60) && r.cursor < n;
            if (chance(3)) r.active = true;
            s.u(crowd::valid(r)); kinds[0] += crowd::valid(r); kinds[1] += !crowd::valid(r);
            if (chance(90) && !crowd::valid(r)) continue;
            w.add<crowd::Route>(e, r);
        }
    }
    if (chance(20) && many) w.destroy(all[size_t(in(0, many - 1))]);
    for (uint32_t tick = 5; tick < 11; ++tick) {
        const bool good = crowd::advanceRoutes(w, chance(10) ? tick - 1 : tick);
        s.u(good); kinds[2] += good; kinds[3] += !good;
        for (auto e : all) {
            if (const auto* r = w.tryGetConst<crowd::Route>(e)) { s.u(r->cursor); s.u(r->sampledTick); s.u(r->active); s.u(r->points.size()); s.u(r->navigationRevision); }
            if (const auto* a = w.tryGetConst<crowd::Agent>(e)) { s.u(uint64_t(a->goalX)); s.u(uint64_t(a->goalZ)); s.u(uint64_t(a->x)); s.u(a->sampledTick); }
        }
        for (auto e : all) if (w.alive(e) && w.has<crowd::Agent>(e) && chance(60)) { auto& a = w.get<crowd::Agent>(e); a.x = a.goalX; a.z = a.goalZ; }
    }
    return s.h;
}

static uint64_t places() {
    Sum s;
    const auto ground = planets();
    World w;
    std::vector<Entity> agents, slots;
    const int na = int(in(0, 14)), ns = int(in(0, 14)), np = int(in(0, 20));
    for (int i = 0; i < std::max(na, ns); ++i) {
        if (i < na) {
            const Entity e = w.create(); agents.push_back(e);
            auto a = person(); a.sampledTick = chance(1) ? 7 : 6; w.add<crowd::Agent>(e, a);
            if (!chance(5)) { Transform t; t.pos = somewhere(*ground); w.add<Transform>(e, t); }
        }
        if (i < ns) {
            const Entity e = w.create(); slots.push_back(e);
            crowd::Slot p; p.x = chance(1) ? 5000000 : 3; p.enabled = !chance(10); w.add<crowd::Slot>(e, p);
            if (!chance(5)) { Transform t; t.pos = chance(4) ? Vec3{} : somewhere(*ground); w.add<Transform>(e, t); }
        }
    }
    for (int i = 0; i < np; ++i) {
        crowd::Preference p;
        const auto any = [&] { const int k = int(in(0, na + ns)); return k < na ? agents[size_t(k)] : k < na + ns ? slots[size_t(k - na)] : kNullEntity; };
        p.agent = na && !chance(5) ? agents[size_t(in(0, na - 1))] : any();
        for (auto& o : p.options) o = ns && !chance(10) ? slots[size_t(in(0, ns - 1))] : any();
        p.enabled = !chance(10);
        w.add<crowd::Preference>(w.create(), p);
    }
    if (na && chance(10)) w.destroy(agents[size_t(in(0, na - 1))]);
    if (ns && chance(10)) w.destroy(slots[size_t(in(0, ns - 1))]);
    const uint64_t salt = rng();
    const auto fit = [&](Entity e) { return (e.index * 7 + salt) % 11 != 0; };
    const auto takes = [&](Entity e, const wp::SurfaceFrame& f) { return (e.index * 5 + uint64_t(f.cell) + salt) % 7 != 0; };
    const auto plan = crowd::planSurfaceSlots(w, *ground, 7, fit, takes);
    s.u(plan.has_value()); kinds[4] += plan.has_value(); kinds[5] += !plan;
    if (!plan) return s.h;
    for (const auto& [e, a] : plan->agents) { s.u(e.packed()); s.u(a.sampledTick); s.u(a.allocated.packed()); }
    for (const auto& i : plan->intents) { s.u(i.agent.packed()); s.u(i.slot.packed()); s.v(i.target); s.u(uint64_t(i.body)); ++kinds[6]; }
    s.u(crowd::commitSurfaceSlots(w, *plan));
    return s.h;
}

static uint64_t climates() {
    Sum s;
    World w;
    std::vector<Entity> regions, cells, links;
    for (int i = 0; i < 4; ++i) { regions.push_back(w.create()); if (!chance(1)) w.add<evolve::Region>(regions.back(), evolve::Region{}); }
    for (int i = 0; i < 6; ++i) {
        cells.push_back(w.create());
        physis::Atmosphere a; a.temperature = milli(-1500, 1500); a.rain = milli(-100, 1300);
        if (chance(5)) a.temperature = Real::fromInt(in(-1000000, 1000000)) * Real::fromInt(1000);
        physis::Surface g; g.wetness = milli(-100, 1200);
        w.add<physis::Atmosphere>(cells.back(), a);
        if (!chance(1)) w.add<physis::Surface>(cells.back(), g);
    }
    const int many = int(in(0, 9));
    for (int i = 0; i < many; ++i) {
        evolve::ClimateLink l;
        l.region = regions[size_t(in(0, 3))]; l.weatherCell = cells[size_t(in(0, 5))];
        for (auto* v : {&l.baseWear, &l.temperatureWear, &l.rainEnrichment, &l.droughtConsumption, &l.rainPurification, &l.stormPollution, &l.warmGrowth, &l.frostRegression}) *v = in(0, chance(50) ? 400 : 1000000);
        if (chance(1)) l.warmGrowth = -1;
        if (chance(1)) l.baseWear = 1000001;
        l.enabled = !chance(10);
        const Entity e = w.create(); links.push_back(e);
        s.u(evolve::valid(l));
        w.add<evolve::ClimateLink>(e, l);
        if (!chance(1)) { evolve::Pressure p; p.recovery = in(0, 50); w.add<evolve::Pressure>(e, p); }
    }
    const bool good = evolve::applyClimate(w);
    s.u(good); kinds[7] += good; kinds[8] += !good;
    for (auto e : links) if (const auto* p = w.tryGetConst<evolve::Pressure>(e))
        for (auto v : {p->wear, p->recovery, p->enrichment, p->consumption, p->contamination, p->purification, p->growth, p->regression, evolve::I(p->enabled), evolve::I(p->region.packed())}) s.u(uint64_t(v));
    return s.h;
}

static uint64_t evidence() {
    using namespace society;
    Sum s;
    ForensicFile f;
    const auto someone = [] { const uint32_t i = chance(2) ? UINT32_MAX : uint32_t(in(1, 4)), g = uint32_t(in(0, 1)); return Entity{i, g}; };
    const int moves = int(in(0, 22));
    uint64_t id = 0; uint32_t tick = 0; Entity holder = someone();
    for (int i = 0; i < moves; ++i) {
        CustodyRecord r;
        auto& e = r.event;
        e.id = chance(4) ? id : id + uint64_t(in(1, 3)); if (chance(2)) e.id = UINT64_MAX - 5;
        e.tick = chance(4) ? uint32_t(in(0, 30)) : tick + uint32_t(in(0, 3)); if (chance(1)) e.tick = UINT32_MAX;
        e.from = chance(5) ? someone() : holder; e.to = someone(); e.actor = someone(); e.cell = someone();
        e.kind = TransferKind(chance(2) ? 3 : in(0, 2));
        r.footprint = in(0, 1000000); r.scent = chance(2) ? -1 : in(0, 9); r.residue = chance(2) ? 1000001 : in(0, 9);
        const bool good = validCustody(f, r);
        s.u(good); kinds[9] += good; kinds[10] += !good;
        if (good) { f.transfers[f.transferCount++] = r; id = e.id; tick = e.tick; holder = e.to; }
    }
    for (int i = 0; i < 24; ++i) {
        WitnessClaim c;
        c.topic = chance(3) ? Mask(in(0, 9)) : Mask(1) << in(0, 63);
        c.incident = f.transferCount && !chance(5) ? f.transfers[size_t(in(0, f.transferCount - 1))].event.id : uint64_t(in(0, 5));
        c.origin = someone(); c.suspect = someone(); c.kind = ClaimKind(chance(2) ? 3 : in(0, 2));
        c.availableTicks = uint32_t(in(0, 20)); c.minimumTravelTicks = uint32_t(in(0, 20));
        const bool good = validClaim(f, c);
        s.u(good); kinds[11] += good; kinds[12] += !good;
        if (good) f.claims[f.claimCount++] = c;
    }
    World w;
    const Entity item = w.create(), viewer = w.create();
    std::vector<Entity> people;
    for (int i = 0; i < 4; ++i) people.push_back(w.create());
    for (size_t i = 0; i < f.claimCount; ++i) f.claims[i].suspect = people[size_t(in(0, 1))];
    w.add<ForensicFile>(item, f);
    Person p; p.knowledge = rng() | rng(); p.enabled = !chance(5);
    w.add<Person>(viewer, p);
    for (int i = 0; i < 6; ++i) {
        const uint64_t which = f.transferCount ? f.transfers[size_t(in(0, f.transferCount - 1))].event.id : 1;
        const auto seen = investigate(w, item, viewer, people[size_t(in(0, 1))], which);
        s.u(seen.has_value());
        if (seen) { s.u(seen->accusations); s.u(seen->contradictions); s.u(seen->supportPermille()); ++kinds[13]; }
    }
    return s.h;
}

static uint64_t support() {
    Sum s;
    for (int i = 0; i < 30; ++i) {
        wp::GravitySupportSettings r;
        if (chance(40)) { const int64_t least = chance(3) ? -5 : 0, most = chance(3) ? 2100 : 2000, little = chance(3) ? 0 : 1, much = chance(3) ? 1010 : 1000; r.groundTolerance = milli(least, most); r.minimumGravity = milli(chance(3) ? 0 : 1, 12000); r.minimumInwardCosine = milli(little, much); }
        const Vec3 pull = chance(5) ? Vec3{} : vec(chance(3) ? -205000 : -12000, 12000), out = vec(chance(2) ? -2100 : -1200, 1200);
        const Real above = milli(-200, 200);
        const auto g = wp::classifyGravitySupport(pull, out, above, r);
        s.u(g.has_value()); kinds[14] += !g;
        if (!g) continue;
        s.v(g->normal); s.v(g->tangentAcceleration); s.r(g->inwardAcceleration); s.r(g->signedClearance); s.u(uint64_t(g->status)); kinds[15] += g->supported();
    }
    return s.h;
}

static uint64_t sections() {
    Sum s;
    const auto ground = planets();
    World w;
    const Entity e = w.create();
    granular::Field f;
    f.width = uint16_t(in(1, 24)); f.height = uint16_t(in(1, 12)); f.capacity = in(1, 2000); f.sampledTick = 9;
    f.mass.clear(); f.solid.clear();
    for (int i = 0; i < f.width * f.height; ++i) { const bool solid = chance(20); f.solid.push_back(solid); f.mass.push_back(solid || chance(30) ? 0 : in(0, f.capacity)); }
    granular::SurfaceFieldPlacement at;
    at.origin = somewhere(*ground); at.cellSizeCm = int32_t(in(10, chance(10) ? 3000 : 300)); at.bottomClearanceCm = int32_t(in(0, 500));
    w.add<granular::Field>(e, f);
    Transform t; t.pos = at.origin; w.add<Transform>(e, t);
    const uint16_t x = uint16_t(in(0, f.width - 1)), y = uint16_t(in(0, f.height - 1)), cw = uint16_t(in(1, f.width - x)), ch = uint16_t(in(1, f.height - y));
    const int32_t deep = int32_t(in(10, chance(10) ? 10000 : 400));
    const auto cells = granular::sampleSurfaceGrainPatch(w, *ground, e, at, x, y, cw, ch);
    s.u(cells.has_value()); kinds[16] += !cells;
    if (cells) for (const auto& c : *cells) { s.u(uint64_t(c.surfaceCell)); s.v(c.center); s.v(c.ground); s.v(c.up); s.u(uint64_t(c.mass)); s.u(c.solid); }
    const auto tops = wp::planetGranularTops(w, *ground, e, at, deep, x, y, cw, ch, 9);
    s.u(tops.has_value()); kinds[17] += !tops;
    if (tops) for (const auto& q : *tops) { for (const auto& v : q.vertices) s.v(v); s.v(q.normal); s.u(uint64_t(q.cell)); s.u(q.column); s.u(q.row); ++kinds[18]; }
    imprint::Cell c; c.sampledTick = 9; c.footprint = 5;
    w.add<imprint::Cell>(e, c);
    const auto trace = wp::planetImprintQuad(w, *ground, e, 9, milli(0, 1000));
    s.u(trace.has_value());
    if (trace) { for (const auto& v : trace->geometry.vertices) s.v(v); s.v(trace->geometry.normal); }
    for (int i = 0; i < 6; ++i) {
        wp::PlanetProcessQuad q;
        const bool flat = chance(60);
        for (int k = 0; k < 4; ++k) { q.vertices[size_t(k)] = vec(-3000, 3000); if (flat) q.vertices[size_t(k)] = Vec3{Real::fromInt(k == 1 || k == 2 ? 2 : 0), milli(0, 300), Real::fromInt(k >= 2 ? 2 : 0)}; }
        if (chance(10)) q.vertices[1] = q.vertices[0];
        const Vec3 out = chance(5) ? Vec3{} : vec(-1000, 1000);
        const bool good = wp::orientPlanetQuad(q, out);
        s.u(good); kinds[19] += good;
        if (good) { for (const auto& v : q.vertices) s.v(v); s.v(q.normal); }
    }
    return s.h;
}

static uint64_t weather() {
    Sum s;
    const auto ground = planets();
    World w;
    physis::State state;
    const int many = int(in(1, 12));
    state.settings.width = many; state.settings.height = 1; state.tick = 3;
    std::vector<evolve::PlanetWeatherMapping> maps;
    for (int i = 0; i < many; ++i) {
        const Entity e = w.create();
        state.cells.push_back(e);
        w.add<physis::Cell>(e, physis::Cell{i, 0});
        physis::Atmosphere a; a.temperature = milli(-500, 500); a.humidity = milli(0, 1000); a.rain = milli(0, 1000); w.add<physis::Atmosphere>(e, a);
        physis::Surface g; g.wetness = milli(0, 1000); w.add<physis::Surface>(e, g);
        evolve::PlanetWeatherMapping m;
        m.cell = e; m.ground = !maps.empty() && chance(20) ? maps[size_t(in(0, int64_t(maps.size()) - 1))].ground : somewhere(*ground);
        m.bodyId = ground->bodies[size_t(wp::surfaceFrame(ground.get(), m.ground)->body)].id; m.coverage = milli(0, 300000);
        maps.push_back(m);
    }
    for (size_t i = maps.size(); i > 1; --i) std::swap(maps[i - 1], maps[size_t(in(0, int64_t(i) - 1))]);
    w.setResource<physis::State>(state);
    std::vector<evolve::PlanetRootClimateSite> sites;
    const int n = int(in(0, 9));
    for (int i = 0; i < n; ++i) {
        evolve::PlanetRootClimateSite q;
        q.ground = somewhere(*ground); q.bodyId = ground->bodies[size_t(wp::surfaceFrame(ground.get(), q.ground)->body)].id;
        q.baseline = {uint32_t(in(0, 1000)), 0, uint32_t(in(0, 1000)), uint32_t(in(0, 1000))}; q.requireWeather = chance(3); q.capWaterBySurfaceWetness = chance(50);
        sites.push_back(q);
    }
    const auto got = evolve::samplePlanetRootClimate(w, *ground, maps, sites, 3);
    s.u(got.has_value()); kinds[20] += !got;
    if (got) for (const auto& q : got->sites) { s.u(q.weather ? q.weather->cell.packed() : 77); if (q.weather) { s.r(q.weather->rain); ++kinds[21]; } s.u(q.climate.waterPermille); s.u(uint64_t(q.surfaceCell)); }
    return s.h;
}

// These lie inside of large functions of forests: the old lines are here.
#ifdef OLD
static uint32_t shade(int64_t radius, Real d, bool tree, bool above) {
    if (d >= Real::fromRatio(radius, 100)) return 0;
    const auto cm = (d * 100).toInt();
    const uint64_t r2 = uint64_t(radius) * uint64_t(radius);
    const auto closeness = uint32_t((r2 - uint64_t(cm * cm)) * 1000 / r2);
    const uint32_t strength = tree ? 650u : 300u;
    return uint32_t(uint64_t(closeness) * strength * (above ? 1000u : 300u) / 1000000ull);
}
static bool lands(const Vec3 (&f)[3], Real radius, int64_t dx, int64_t dz, Vec3& dir) {
    const auto tangent = f[1] * Real::fromRatio(dx, 100) + f[2] * Real::fromRatio(dz, 100);
    const auto length = tangent.length();
    if (length <= Real{} || radius <= Real{} || length >= radius * spatial::kFxTwoPi / 4) return false;
    const auto turns = length / (radius * spatial::kFxTwoPi);
    dir = fxNormalize(f[0] * fxCosTurns(turns) + (tangent / length) * fxSinTurns(turns));
    return true;
}
static bool spent(uint64_t first, uint64_t left, uint32_t share) { return left <= (first / 1000) * share + (first % 1000) * share / 1000; }
static void leans(Vec3 gravity, const Vec3 (&f)[3], int64_t (&out)[2]) {
    const auto tangent = gravity - f[0] * gravity.dot(f[0]);
    out[0] = out[1] = 0;
    if (tangent.lengthSq() > Real::fromRatio(1, 10000)) {
        const auto direction = fxNormalize(tangent);
        out[0] = std::clamp<int64_t>((direction.dot(f[1]) * 1000).toInt(), -1000, 1000);
        out[1] = std::clamp<int64_t>((direction.dot(f[2]) * 1000).toInt(), -1000, 1000);
    }
}
static bool trunk(Vec3 radial, Vec3 way, Vec3 (&out)[3]) {
    const auto tangent = way - radial * way.dot(radial);
    if (tangent.lengthSq() <= Real::fromRatio(1, 10000)) return false;
    const auto heading = fxNormalize(tangent);
    const auto up = fxNormalize(radial + heading * Real::fromRatio(1, 8));
    const auto forward = fxNormalize(heading - up * heading.dot(up));
    out[0] = fxNormalize(fxCross(up, forward)); out[1] = up; out[2] = forward;
    return true;
}
#else
static uint32_t shade(int64_t radius, Real d, bool tree, bool above) { return fledge::crownShade<Real>(radius, d, tree, above); }
static bool lands(const Vec3 (&f)[3], Real radius, int64_t dx, int64_t dz, Vec3& dir) { return fledge::seedLands<Real>(fledge::inPlace<const Real, 9>(f), radius, dx, dz, fledge::inPlace<Real, 3>(dir)); }
static bool spent(uint64_t first, uint64_t left, uint32_t share) { return fledge::woodSpent(first, left, share); }
static void leans(Vec3 gravity, const Vec3 (&f)[3], int64_t (&out)[2]) { fledge::treeLeans<Real>(fledge::inPlace<const Real, 3>(gravity), fledge::inPlace<const Real, 9>(f), std::span<int64_t, 2>(out)); }
static bool trunk(Vec3 radial, Vec3 way, Vec3 (&out)[3]) { return fledge::trunkFrame<Real>(fledge::inPlace<const Real, 3>(radial), fledge::inPlace<const Real, 3>(way), fledge::inPlace<Real, 9>(out)); }
#endif
static uint64_t woods() {
    Sum s;
    const auto ground = planets();
    for (int i = 0; i < 12; ++i) {
        const auto frame = wp::surfaceFrame(ground.get(), somewhere(*ground));
        const Vec3 axes[3] = {frame->up, frame->east, frame->south};
        const Real radius = ground->bodies[size_t(frame->body)].radius;
        const int64_t crown = in(1, 900); const Real far = milli(0, 11000); const bool tree = chance(50), above = chance(50);
        const auto dark = shade(crown, far, tree, above);
        s.u(dark); kinds[22] += dark > 0;
        const int64_t most = chance(10) ? 100000 : 3000, east = in(-most, most), south = chance(5) ? 0 : in(-most, most);
        Vec3 dir{};
        const bool good = lands(axes, radius, chance(3) ? 0 : east, south, dir);
        s.u(good); if (good) s.v(dir);
        const uint64_t first = chance(20) ? rng() : uint64_t(in(1, 100000)), left = chance(20) ? rng() : uint64_t(in(0, 100000));
        s.u(spent(first, left, uint32_t(in(0, 1000))));
        const Vec3 pull = chance(20) ? frame->up * Real::fromInt(-9) : vec(-12000, 12000);
        int64_t lean[2];
        leans(pull, axes, lean);
        s.u(uint64_t(lean[0])); s.u(uint64_t(lean[1]));
        Vec3 wood[3];
        const Vec3 way = chance(10) ? frame->up : vec(-1000, 1000);
        const bool falls = trunk(frame->up, way, wood);
        s.u(falls); kinds[23] += falls;
        if (falls) for (const auto& v : wood) s.v(v);
    }
    return s.h;
}

int main(int argc, char** argv) {
    constexpr int count = 8;
    const char* names[count] = {"ways", "places", "climates", "evidence", "support", "sections", "weather", "woods"};
    uint64_t (*parts[count])() = {ways, places, climates, evidence, support, sections, weather, woods};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 200;
    const uint64_t wanted[2][count] = {{0x0fdff6d5d6f74ec5, 0x2cb9fa49f49e489e, 0x96345c879c1bba46, 0x1cc656e34bc2881f, 0x9f494784b1cea005, 0x11bb869cf64ac044, 0xf7f3a50c68bcf10b, 0xb06859ddf9fd0950},
                                       {0x0fdff6d5d6f74ec5, 0xcff15da59979f7f4, 0x96345c879c1bba46, 0x1cc656e34bc2881f, 0xd65f6078b15433bd, 0x876f98e62d8cbff7, 0x737d6ece48edca97, 0xbac92bf81c12d035}};
    int bad = 0;
    for (int k = 0; k < count; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < cases; ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: 0x%016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "crowd_sites FAILED\n" : "crowd_sites ok\n");
    return bad;
}

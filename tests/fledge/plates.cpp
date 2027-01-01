// Plates that answer to shots, magazines and shots, hits that are handed on, exact transfers, tones and shadows that carry (engine/fledge/plates.fdg,
// weapon_clock.fdg, trades.fdg, resonance.fdg, umbra.fdg) against the digests of the C++ code they came from, on random numbers.
#include "engine/mechanics/EcsReactiveTargets.h"
#include "engine/mechanics/EcsTransmute.h"
#include "engine/mechanics/UmbraSupport.h"
#include "engine/world/ResonanceLinks.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <random>
#include <string>
using namespace nemi;
using namespace nemi::lib::mechanics;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
template <class S = Real> static S num(int64_t a, int64_t b) { return S::fromRatio(in(a * 4096, b * 4096), 4096); }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    template <class S> void r(S v) { double d = v.toDouble(); if (d == 0) d = 0; uint64_t b; std::memcpy(&b, &d, 8); u(d != d ? 1 : b); }
};
static std::map<std::string, uint64_t> sums;
static void show(const char* k, const Sum& s) { sums[k] = sums[k] * 1099511628211ull ^ s.h; }

struct Host {
    void (*systems)(Simulation&);
    std::string name() const { return "plates"; }
    void setup(Simulation& sim, const Json&, const Json&) { systems(sim); }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
};
static SimConfig ticks() { SimConfig c; c.tickRate = uint32_t(in(1, 3) * 30); c.recordCommands = false; return c; }

static void range() {
    Sum s;
    Simulation sim(ticks(), std::make_unique<Host>(Host{[](Simulation& to) { addReactiveRangeSystems(to, "range"); }}));
    sim.setup(Json::object(), Json::object());
    World& w = sim.world();
    std::vector<Entity> plates, firers;
    for (int i = int(in(1, 4)); i > 0; --i) {
        ReactiveTargetComponent t;
        t.base = {num(-2, 2), num(0, 1), num(4, 6)}; t.width = num(0, 2) + Real::fromRatio(1, 4); t.height = num(0, 2) + Real::fromRatio(1, 4); t.resetTicks = uint32_t(in(0, 40));
        if (chance(30)) t.ringWidth = chance(30) ? Real{} : num(0, 1); if (chance(30)) t.fallGravity = num(0, 60); if (chance(30)) t.springStiffness = num(0, 200); if (chance(20)) t.springDamping = num(0, 40);
        const Entity e = w.create(); w.add<ReactiveTargetComponent>(e, t); plates.push_back(e);
    }
    for (int i = int(in(1, 3)); i > 0; --i) {
        const Entity e = w.create(); firers.push_back(e);
        StationItemComponent item; item.stand = {num(-1, 1), Real{}, num(-1, 1)}; item.zoneMin = {num(-4, -1), num(-4, -1)}; item.zoneMax = {num(1, 4), num(1, 4)}; item.held = chance(50);
        w.add<RangeStationInputComponent>(e); w.add<StationItemComponent>(e, item);
        WeaponStateComponent weapon; weapon.ammo = int32_t(in(0, 8)); w.add<WeaponStateComponent>(e, weapon);
        if (chance(80)) { WeaponReloadComponent r; r.reserve = int32_t(in(0, 60)); r.magazineCapacity = int32_t(in(0, 9)); r.durationTicks = uint32_t(in(0, 9)); w.add<WeaponReloadComponent>(e, r); }
        if (chance(50)) { WeaponParametersComponent p; p.fireInterval = uint32_t(in(1, 5)); w.add<WeaponParametersComponent>(e, p); }
    }
    for (int k = 0; k < 120; ++k) {
        for (Entity e : firers) {
            auto& i = w.get<RangeStationInputComponent>(e);
            i.holder = {num(-3, 3), Real{}, num(-3, 3)}; if (chance(80)) i.holder = {}; i.use = chance(10); i.trigger = chance(60); i.reload = chance(10); if (chance(10)) i.maximumFraction = num(-1, 2);
            const auto& t = w.get<ReactiveTargetComponent>(plates[size_t(in(0, int64_t(plates.size()) - 1))]);
            i.origin = {t.base.x, num(0, 2), Real{}}; const Real x = num(-1, 1), y = num(0, 2); i.delta = Vec3{t.base.x + x * t.width, t.base.y + y, t.base.z} * Real::fromInt(2) - i.origin;
            i.delta = Vec3{t.base.x + x * t.width / 2, t.base.y + y * t.height, t.base.z + 1_fx} - i.origin;
        }
        sim.step();
        const auto& session = *w.resourceConst<ReactiveRangeSession>();
        s.u(session.shots); s.u(session.hits); s.u(session.knockdowns); s.u(uint64_t(int64_t(session.score))); s.u(session.nextShotId);
        for (const auto& e : session.events) { s.u(e.shotId * 8 + e.fired * 4 + e.dry * 2 + e.hit); s.u(e.target.packed()); s.r(e.localX); s.r(e.localY); s.u(uint64_t(int64_t(e.score))); s.u(uint64_t(e.reaction)); }
        for (Entity e : plates) { const auto& t = w.get<ReactiveTargetComponent>(e); s.u(uint64_t(t.phase)); s.r(t.pitch); s.r(t.pitchRate); s.r(t.yaw); s.r(t.yawRate); s.u(t.phaseTick); s.u(t.hits); s.u(reactiveTargetHittable(t)); }
        for (Entity e : firers) { s.u(uint64_t(w.get<RangeStationInputComponent>(e).lastAction)); s.u(uint64_t(int64_t(w.get<WeaponStateComponent>(e).ammo))); s.u(w.get<StationItemComponent>(e).held); }
        const auto spread = reactiveShotSpread(uint32_t(k), rng()); s.r(spread.x); s.r(spread.y);
    }
    show("range", s);
}

static void weapons() {
    Sum s;
    Simulation sim(ticks(), std::make_unique<Host>(Host{[](Simulation& to) {
        addWeaponReloadSystem(to, "reload"); addReloadFireGateSystem(to, "gate"); addWeaponLaunchSystem(to, "launch"); addHealthRegenerationSystem(to, "health");
        addEnergyRegenerationSystem(to, "energy"); addTimedExpirySystem(to, "expiry");
    }}));
    sim.setup(Json::object(), Json::object());
    World& w = sim.world();
    ProjectileSpawnQueue queue; if (chance(10)) queue.nextShotId = chance(20) ? 0 : UINT32_MAX - uint32_t(in(0, 60)); w.setResource<ProjectileSpawnQueue>(queue);
    std::vector<Entity> all;
    for (int i = 0; i < 6; ++i) {
        const Entity e = w.create(); all.push_back(e);
        WeaponParametersComponent p; p.fireInterval = uint32_t(in(1, 9)); if (chance(60)) p.firePeriod = Real::fromRatio(in(1, 9000), 65536); if (chance(5)) p.gravity = -1_fx; p.directDamage = int32_t(in(1, 90)); w.add<WeaponParametersComponent>(e, p);
        WeaponStateComponent q; q.ammo = int32_t(in(-1, 70)); q.nextFireTick = uint32_t(in(0, 20)); q.remainingCooldown = num(-1, 1); w.add<WeaponStateComponent>(e, q);
        WeaponReloadComponent r; r.reserve = int32_t(in(-1, 200)); r.magazineCapacity = int32_t(in(-1, 60)); r.durationTicks = uint32_t(chance(5) ? UINT32_MAX - 3 : in(0, 30)); w.add<WeaponReloadComponent>(e, r);
        w.add<FireIntentComponent>(e); w.add<ReloadIntentComponent>(e);
        HitPointsComponent h; h.maximum = int32_t(in(0, 90)); h.current = int32_t(in(-1, 80)); w.add<HitPointsComponent>(e, h);
        HealthRegenerationComponent g; g.pointsPerSecond = num(-1, 200); g.remainder = num(-1, 1); g.enabled = chance(90); w.add<HealthRegenerationComponent>(e, g);
        EnergyRegenerationComponent n; n.current = num(-1, 50); n.perSecond = num(-1, 90); w.add<EnergyRegenerationComponent>(e, n);
        if (chance(20)) w.add<TimedExpiryComponent>(e, TimedExpiryComponent{uint32_t(in(0, 60))});
    }
    for (int k = 0; k < 80; ++k) {
        for (Entity e : all) if (w.alive(e)) {
            auto& f = w.get<FireIntentComponent>(e); f.requested = chance(75); f.direction = chance(3) ? Vec3{} : Vec3{num(-1, 1), num(-1, 1), 1_fx};
            w.get<ReloadIntentComponent>(e).requested = chance(8); if (chance(3)) w.get<HitPointsComponent>(e).current -= 9;
        }
        sim.step();
        auto& q = *w.resource<ProjectileSpawnQueue>(); s.u(q.nextShotId);
        for (const auto& c : q.pending) { s.u(c.flight.shotId); s.u(c.flight.owner.packed()); s.r(c.flight.state.velocity.x); s.u(uint64_t(c.damage.directDamage)); }
        q.pending.clear();
        for (Entity e : all) if (w.alive(e)) {
            const auto& a = w.get<WeaponStateComponent>(e); s.u(uint64_t(int64_t(a.ammo))); s.u(a.nextFireTick); s.r(a.remainingCooldown);
            const auto& r = w.get<WeaponReloadComponent>(e); s.u(uint64_t(int64_t(r.reserve))); s.u(r.finishesAt);
            s.u(uint64_t(int64_t(w.get<HitPointsComponent>(e).current))); s.r(w.get<HealthRegenerationComponent>(e).remainder); s.r(w.get<EnergyRegenerationComponent>(e).current);
        }
    }
    show("weapons", s);
}

static void trades() {
    Sum s;
    World w;
    w.setResource<DamageQueue>(DamageQueue{});
    std::vector<Entity> all;
    for (int i = 0; i < 6; ++i) { const Entity e = w.create(); all.push_back(e); if (chance(90)) { HitPointsComponent h; h.current = int32_t(chance(8) ? 0 : 50); w.add<HitPointsComponent>(e, h); } }
    for (Entity e : all) if (chance(85)) { NexusDamageLink l; l.peer = chance(4) ? kNullEntity : all[size_t(in(0, 5))]; l.shareBps = uint16_t(chance(10) ? 10000 : chance(4) ? 10001 : in(0, 9999)); w.add<NexusDamageLink>(e, l); }
    for (int k = 0; k < 40; ++k) {
        DamageRequest hit; hit.target = all[size_t(in(0, 5))]; hit.source = all[0]; hit.shotId = uint32_t(k); hit.amount = int32_t(chance(10) ? INT32_MAX : in(-1, 300));
        s.u(nexus_detail::stageDamage(w, hit, size_t(in(0, 9))));
        auto& q = w.resource<DamageQueue>()->pending; for (const auto& p : q) { s.u(p.target.packed()); s.u(uint64_t(p.amount)); s.u(p.shotId); } q.clear();
    }
    for (int k = 0; k < 60; ++k) {
        const auto odd = [] { return chance(8) ? realFromBits(rng()) : chance(50) ? num(-200, 200) : realFromDouble(double(in(-1 << 20, 1 << 20)) * std::ldexp(1.0, int(in(-30, 12)))); };
        const Real x = odd(), y = odd(), amount = odd();
        transmute::detail::Balances b; const auto r = transmute::detail::calculate(x, y, amount, b);
        s.u(uint64_t(r)); if (r == transmute::Result::Allowed) { s.r(b.source); s.r(b.target); }
    }
    show("trades", s);
}

template <class S> static void tones(Sum& s) {
    using namespace resonance;
    BasicResonator<S> body; body.naturalHz = num<S>(0, 400); body.halfWidthHz = num<S>(0, 40); body.damping = num<S>(0, 1); body.threshold = num<S>(0, 1);
    S level = num<S>(0, 1);
    for (int k = 0; k < 40; ++k) {
        BasicDrive<S> d; d.frequencyHz = chance(80) ? body.naturalHz + num<S>(-9, 9) : num<S>(-1, 21000); d.intensity = chance(3) ? num<S>(-1, 2) : num<S>(0, 1);
        const auto r = advance(d, body, level); s.u(valid(d, body, level)); s.r(r.level); s.u(r.crossed); level = r.level; if (chance(2)) level = num<S>(-1, 2);
        BasicLink<S> l; l.incoming = num<S>(0, 1); l.retention = num<S>(0, 1); l.integrity = chance(5) ? num<S>(-1, 2) : num<S>(0, 1); l.children = uint32_t(chance(5) ? in(65534, 65537) : in(0, 9)); s.u(valid(l)); s.r(transmit(l));
    }
    show("tones", s);
}
static void pulse() {
    Sum s;
    World w;
    std::vector<Entity> all, bonds;
    const int n = int(in(1, 24));
    for (int i = 0; i < n; ++i) { const Entity e = w.create(); all.push_back(e); fracture::Member m; m.broken = chance(4); m.detached = chance(4); w.add<fracture::Member>(e, m); }
    for (int i = int(in(0, 40)); i > 0; --i) {
        fracture::Bond b; b.first = all[size_t(in(0, n - 1))]; b.second = all[size_t(in(0, n - 1))]; b.strength = int32_t(in(1, 900)); b.damage = int32_t(chance(50) ? 0 : in(0, b.strength));
        const Entity e = w.create(); w.add<fracture::Bond>(e, b);
    }
    for (int k = 0; k < 6; ++k) {
        resonance::Drive d{num(1, 400), num(0, 1)}; const Entity from = all[size_t(in(0, n - 1))]; const Real kept = num(0, 1); const uint32_t most = uint32_t(in(0, 9));
        const auto out = resonance::propagate(w, from, d, kept, most);
        s.u(out.has_value()); if (out) for (const auto& a : *out) { s.u(a.member.packed()); s.r(a.drive.intensity); s.u(a.hops); }
    }
    show("pulse", s);
}
template <class S> static void shadows(Sum& s) {
    using namespace umbra;
    for (int k = 0; k < 40; ++k) {
        const auto one = [](BasicProjection<S>& p) {
            p.source = {num<S>(-9, 9), num<S>(6, 20), num<S>(-9, 9)}; p.receiverY = num<S>(-2, 1);
            for (auto& c : p.caster) c = {num<S>(-6, 6), num<S>(1, 6), num<S>(-6, 6)};
            if (chance(4)) p.caster[1].y = num<S>(-3, 30); if (chance(3)) p.source.x = num<S>(100, 200); if (chance(3)) p.caster[2] = p.caster[1];
        };
        BasicProjection<S> p; one(p); auto q = p; for (auto& c : q.caster) { c.x += num<S>(-1, 1); c.z += num<S>(-1, 1); } if (chance(5)) one(q);
        const auto a = project(p), b = project(q);
        s.u(valid(p) * 2 + a.has_value()); if (a) for (const auto& c : *a) { s.r(c.x); s.r(c.y); }
        if (!a || !b) continue;
        BasicSupport<S> foot; foot.before = *a; foot.after = *b; foot.foot = {((*a)[0].x + (*a)[1].x + (*a)[2].x) / S::fromInt(3) + num<S>(-1, 1) / S::fromInt(4), ((*a)[0].y + (*a)[1].y + (*a)[2].y) / S::fromInt(3)};
        foot.halfWidth = chance(5) ? num<S>(-1, 20) : num<S>(0, 1);
        const auto c = carry(foot); s.u(valid(foot) * 2 + c.has_value()); if (c) { s.r(c->x); s.r(c->y); }
    }
    show("shadows", s);
}

int main(int argc, char** argv) {
    const bool print = argc > 1;
    int faults = 0;
    rng.seed(argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 20261229);
    for (int c = argc > 3 ? std::atoi(argv[3]) : 150; c > 0; --c) {
        range(); weapons(); trades(); pulse();
        Sum a; tones<Fixed>(a); tones<FloatReal>(a);
        Sum b; shadows<Fixed>(b); shadows<FloatReal>(b);
    }
    const auto check = [&](const char* name, uint64_t fixed, [[maybe_unused]] uint64_t floats) {
#if NEMI_NUMERIC_FLOAT
        const uint64_t was = floats;
#else
        const uint64_t was = fixed;
#endif
        const uint64_t is = sums[name];
        if (print) std::printf("%s %016llx\n", name, (unsigned long long)is);
        else if (is != was) { std::printf("plates: %s is %016llx\n", name, (unsigned long long)is); ++faults; }
    };
    check("range", 0xb40934382376a548, 0xf1f4be7ceef742be);
    check("weapons", 0xb5b23de26736ccd2, 0x134d2f3775c861c1);
    check("trades", 0x641908d80978245c, 0x63225a8de3a8dd1f);
    check("pulse", 0x1b5f33eb54f67fd5, 0x9596a9f85590bdc6);
    check("tones", 0xc42ca52c37fff06d, 0xc42ca52c37fff06d);
    check("shadows", 0x1b5ad5a8efc00f44, 0x1b5ad5a8efc00f44);
    if (!print && !faults) std::printf("plates ok\n");
    return faults ? 1 : 0;
}

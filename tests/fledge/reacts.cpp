// What people do once they know something, flames and layers of gas, the pull on grains and soft bodies, shots that go to their aim, things that
// roll, areas shown on the ground, and bodies on snow (engine/fledge/society.fdg, aether.fdg, local_pull.fdg, homing_shots.fdg, area_marks.fdg,
// snow_loads.fdg) against the digests of the C++ code they came from, on random numbers.
#include "engine/mechanics/EcsKinematicProjectileSystems.h"
#include "engine/mechanics/EcsProjectileSystems.h"
#include "engine/mechanics/TelegraphDecals.h"
#include "engine/physis/PhysisSnowNativeLoad.h"
#include "engine/physis/PhysisSnowContacts.h"
#ifndef OLD
#include "engine/world/SnowBoxLoads.h"
#endif
#include "nemilib/world/AetherPhysisBridge.h"
#include "nemilib/world/AetherPhysisStratification.h"
#include "nemilib/world/SocietyNpcTriggers.h"
#include "nemilib/world/WorldProcessGravity.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <random>
using namespace nemi;
namespace lm = nemi::lib::mechanics;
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
static Entity one(const std::vector<Entity>& all) { return all[size_t(in(0, int64_t(all.size()) - 1))]; }
// Some entities, of which a few are gone and their numbers used again.
static std::vector<Entity> entities(World& w, int64_t most) {
    std::vector<Entity> all;
    const int64_t n = in(1, most);
    for (int64_t i = 0; i < n; ++i) all.push_back(w.create());
    for (int64_t i = 0; i < n / 8; ++i) w.destroy(one(all));
    for (int64_t i = 0; i < n / 12; ++i) all.push_back(w.create());
    return all;
}

static uint64_t news() {
    Sum s; World w;
    const auto all = entities(w, 30);
    const uint32_t tick = uint32_t(in(1, 1000));
    for (Entity e : all) {
        if (!w.alive(e)) continue;
        if (chance(60)) {
            society::Person p; p.knowledge = uint64_t(in(0, 15)); p.enabled = !chance(10); p.sampledTick = chance(90) ? tick : tick - 1;
            w.add<society::Person>(e, p);
        }
        if (chance(60)) {
            society::NpcTrigger t; t.person = one(all); t.topics = uint64_t(in(chance(1) ? 0 : 1, 15)); t.actionId = uint32_t(in(chance(1) ? 0 : 1, 9));
            t.mode = society::TriggerMode(in(0, chance(1) ? 3 : 2)); t.enabled = !chance(10); t.once = chance(50); t.active = chance(30); t.fired = chance(30);
            t.sampledTick = chance(90) ? tick - 1 : tick; t.changedTick = uint32_t(in(0, 5)); t.transition = chance(1) ? UINT32_MAX : uint32_t(in(0, 5));
            w.add<society::NpcTrigger>(e, t);
        }
    }
    for (uint32_t k = 0; k < 3; ++k) {
        const bool good = society::updateNpcTriggers(w, tick + k);
        s.u(good); kinds[good]++;
        for (Entity e : all)
            if (const auto* t = std::as_const(w).tryGetConst<society::NpcTrigger>(e)) {
                s.u(t->active); s.u(t->fired); s.u(t->sampledTick); s.u(t->changedTick); s.u(t->transition); s.u(society::valid(*t)); kinds[2] += t->active;
            }
        w.each<society::Person>([&](Entity, society::Person& p) { p.sampledTick = tick + k + 1; p.knowledge ^= uint64_t(in(0, 15)); });
    }
    return s.h;
}

static uint64_t fires() {
    Sum s; World w;
    const auto all = entities(w, 24);
    if (!chance(3)) { physis::State st; st.tick = uint64_t(in(1, 50)); w.setResource<physis::State>(st); }
    for (Entity e : all) {
        if (!w.alive(e)) continue;
        if (chance(80)) { aether::GasCell c; const int64_t low = chance(1) ? -1 : 0, high = chance(20) ? 1000000000 : 1000; c.smoke = in(low, high); c.oxygen = in(0, chance(50) ? 1000000000 : 100); c.enabled = !chance(8); w.add<aether::GasCell>(e, c); }
        if (chance(80)) { physis::HazardCell h; const int64_t from = chance(10) ? -200 : 0, to = chance(10) ? 1500 : 1000; h.fire = milli(from, to); h.fuel = milli(0, 1000); w.add<physis::HazardCell>(e, h); }
        if (chance(80)) {
            aether::FireCoupling f; f.oxygenConsumedAtFullFire = in(0, chance(1) ? 10000001 : 100000); f.smokeProducedAtFullFire = in(0, 10000000); f.enabled = !chance(8);
            if (chance(20)) f.processedClimateTick = uint64_t(in(1, 50));
            w.add<aether::FireCoupling>(e, f);
        }
    }
    for (int k = 0; k < 2; ++k) {
        const bool good = aether::applyPhysisFire(w);
        s.u(good); kinds[3 + good]++;
        for (Entity e : all) {
            if (const auto* c = std::as_const(w).tryGetConst<aether::GasCell>(e)) { s.u(uint64_t(c->smoke)); s.u(uint64_t(c->oxygen)); }
            if (const auto* f = std::as_const(w).tryGetConst<aether::FireCoupling>(e)) s.u(f->processedClimateTick);
        }
        if (auto* st = w.resource<physis::State>(); st && chance(70)) ++st->tick;
    }
    return s.h;
}

static std::shared_ptr<game::Surface> planets() {
    auto s = std::make_shared<game::Surface>();
    for (int i = 0, many = int(in(1, 2)); i < many; ++i) {
        game::BodyDef b;
        b.id = "p" + std::to_string(i); b.faceSize = int(in(3, 8)); b.radius = Real::fromInt(in(12, 60));
        s->bodies.push_back(b);
    }
    s->build();
    return s;
}
static uint64_t layers() {
    Sum s; World w;
    const bool round = chance(30);
    const auto g = round ? planets() : nullptr;
    const auto all = entities(w, 16);
    if (chance(70))
        for (int i = 0, many = int(in(1, 3)); i < many; ++i) {
            physis::GravityField f; f.mode = physis::GravityMode(in(0, 2)); f.center = vec(-20000, 20000); f.radiusMeters = milli(1000, 90000);
            f.acceleration = vec(-20000, 20000); f.radialMagnitude = milli(0, 20000); f.priority = int(in(0, 3)); f.overrideBaseline = chance(40);
            const Entity e = w.create(); w.add<physis::GravityField>(e, f);
        }
    for (Entity e : all) {
        if (!w.alive(e)) continue;
        if (!chance(3)) {
            Transform t;
            t.pos = vec(chance(1) ? -1100000000 : -30000, 30000);
            if (g) t.pos = g->project(g->cellCenter(int(in(0, 6 * 9 - 1))) );
            if (g && g->bodies.size() > 1 && chance(4)) t.pos = g->project(g->cellCenter(g->gridCell(1, 0, 1, 1)));
            if (chance(10)) t.pos = {};
            w.add<Transform>(e, t);
        }
        if (chance(50)) { physis::Atmosphere a; a.temperature = milli(-150000, 250000); w.add<physis::Atmosphere>(e, a); }
        aether::GasCell c; c.smoke = in(0, 1000000); c.toxin = in(0, 1000000); c.oxygen = in(0, 1000000); w.add<aether::GasCell>(e, c);
    }
    for (int i = 0, many = int(in(0, 14)); i < many; ++i) {
        aether::GasDuct d; d.from = one(all); d.to = one(all); d.maximumPerTick = chance(20) ? 0 : in(1, 100000); d.oneWay = chance(30); d.enabled = !chance(8);
        const Entity e = w.create(); w.add<aether::GasDuct>(e, d);
    }
    aether::StratificationSettings set;
    for (auto& b : set.buoyancyPermille) b = int32_t(in(-1000, chance(1) ? 1010 : 1000));
    set.thermalPerDegree = int32_t(in(0, 20)); set.referenceCelsius = int32_t(in(-100, 200));
    for (uint32_t t = 1; t < 4; ++t) {
        const bool good = aether::advanceWithStratification(w, g.get(), t, set);
        s.u(good); kinds[5 + good]++;
        for (Entity e : all) if (const auto* c = std::as_const(w).tryGetConst<aether::GasCell>(e)) { s.u(uint64_t(c->smoke)); s.u(uint64_t(c->toxin)); s.u(uint64_t(c->oxygen)); }
    }
    aether::stratification_detail::Sample a, b;
    a.position = vec(-9000, 9000); b.position = vec(-9000, 9000); a.gravity = vec(-20000, 20000); b.gravity = vec(-20000, 20000); a.body = chance(50); b.body = 0;
    if (chance(70)) a.temperature = milli(-90000, 90000);
    if (chance(70)) b.temperature = milli(-90000, 90000);
    for (size_t k = 0; k < 3; ++k) { const int64_t x = in(0, 1000000), y = in(0, 1000000); const bool f = chance(50); s.u(uint64_t(aether::stratification_detail::effectiveHead(k, a, b, x, y, f, set))); }
    return s.h;
}

static uint64_t pulls() {
    Sum s;
    for (int i = 0; i < 20; ++i) {
        const int64_t far = chance(10) ? 700000 : chance(20) ? 20 : 15000;
        Vec3 v = vec(-far, far);
        if (chance(10)) v.y = chance(50) ? v.x : -v.x;
        const Real calm = chance(70) ? Real::fromRatio(1, 100) : milli(-10, 9000);
        const auto a = wp::granularGravityAxis(v, calm);
        s.u(a ? uint64_t(*a) + 1 : 0); kinds[7] += a.has_value();
        const int64_t low = chance(3) ? -10 : 0, high = chance(50) ? 1000 : chance(5) ? 1000001 : 1000000;
        const Real scale = milli(low, high);
        const Entity node = chance(3) ? kNullEntity : Entity{1, 1};
        const auto f = wp::morphGravityForce(node, v, scale);
        s.u(f.has_value()); kinds[8] += f.has_value();
        if (f) { s.u(uint64_t(f->x)); s.u(uint64_t(f->y)); s.u(uint64_t(f->z)); }
    }
    return s.h;
}

struct Log { std::vector<uint64_t> all; };
static bool asks; // whether shots ask for their aim
struct Host {
    std::string name() const { return "shots"; }
    void setup(Simulation& sim, const Json&, const Json&) {
        World& w = sim.world();
        w.setResource<Log>();
        for (int i = 0, many = int(in(1, 14)); i < many; ++i) {
            lm::KinematicProjectileComponent p;
            p.origin = vec(-9000, 9000); p.position = chance(80) ? p.origin : vec(-9000, 9000); p.destination = chance(5) ? p.position : vec(-9000, 9000);
            p.shotId = uint32_t(i); p.duration = uint32_t(in(chance(3) ? 0 : 1, 8)); p.elapsed = chance(80) ? 0 : uint32_t(in(0, 9)); p.distancePerTick = milli(chance(3) ? 0 : 200, 6000);
            p.mode = lm::KinematicMotionMode(in(0, 1)); p.alive = !chance(5); p.arrived = chance(5);
            const Entity e = w.create(); w.add<lm::KinematicProjectileComponent>(e, p);
            if (chance(10)) w.destroy(e);
        }
        const auto told = [](Simulation& now, const lm::KinematicArrivalEvent& e) {
            auto& log = now.world().resource<Log>()->all;
            Sum s; s.u(e.projectile.packed()); s.u(e.shotId); s.v(e.position); log.push_back(s.h); kinds[9]++;
        };
        const auto access = SystemAccess{}.writeResource<Log>();
        if (asks) lm::addKinematicProjectileSystem(sim, "shots", told, [](Simulation& now, const lm::KinematicProjectileComponent& p) {
            Vec3 to = p.destination; to.x += Real::fromRatio(int64_t(now.tick() % 3), 2); return to; }, access);
        else lm::addKinematicProjectileSystem(sim, "shots", told, lm::KeepKinematicDestination{}, access);
    }
    void applyCommand(Simulation&, const Command&) {}
    void hashState(Simulation&, Hasher&) {}
    int result(Simulation&) { return 0; }
};
static uint64_t shots() {
    Sum s;
    asks = chance(50);
    Simulation sim(SimConfig{51, 20, 0, true}, std::make_unique<Host>());
    sim.setup(Json::object(), Json::object());
    for (int t = 0; t < 6; ++t) {
        sim.step();
        std::as_const(sim.world()).eachExistingConst<lm::KinematicProjectileComponent>([&](Entity e, const lm::KinematicProjectileComponent& p) {
            s.u(e.packed()); s.v(p.position); s.v(p.destination); s.u(p.elapsed); s.u(p.alive); s.u(p.arrived); kinds[10]++;
        });
    }
    for (uint64_t v : sim.world().resourceConst<Log>()->all) s.u(v);
    return s.h;
}

static uint64_t rolls() {
    Sum s; world::SpatialWorld boxes;
    for (int i = 0; i < 4; ++i) { const Vec3 at = vec(-3000, 3000), half = vec(300, 2500); (void)boxes.add({uint32_t(i + 1), {at - half, at + half}}); }
    lm::BounceMotionConfig c;
    c.gravity = milli(0, 20000); c.bounceDivisor = milli(500, 4000); c.impactFractionInset = milli(0, 50);
    Vec3 at = vec(-4000, 4000), speed = vec(-20000, 20000);
    for (int i = 0; i < 12; ++i) { const Vec3 was = speed; lm::stepBouncingProjectile(at, speed, boxes, Real::fromRatio(1, 20), c); s.v(at); s.v(speed); kinds[11] += was.x != speed.x; }
    return s.h;
}

static uint64_t marks() {
    Sum s; lm::TelegraphView v;
    v.live = !chance(5); v.phase = lm::AttackPhase(in(0, 3)); v.shape = lm::AreaShape(in(0, 3)); const Vec3 at = vec(-90000, 90000); v.pose.origin = {at.x, at.z}; v.pose.yaw = milli(-1000, 1000);
    v.radius = milli(100, 9000); v.inner = milli(0, 90); v.halfAngle = milli(1, 500); v.length = milli(100, 9000); v.halfWidth = milli(100, 3000);
    v.progressMilli = chance(20) ? 0 : chance(20) ? 1000 : in(0, 1000);
    if (chance(20)) v.inner = {};
    const float y = float(in(-900, 900)) / 7.f;
    const bool own = chance(50);
    const int parts = int(in(1, 64));
    for (const auto& p : lm::telegraphDecal(v, y, own, {}, parts)) { for (float c : {p.x, p.y, p.z}) s.u(uint64_t(std::lround(c * 200.f))); s.u(p.rgba); kinds[12]++; }
    return s.h;
}

// This lies inside of a function that asks the solver of bodies: the old lines are here.
struct Touch { Vec3 normal, up; float impulse; physis::SnowContactSite site; uint64_t area; };
struct Batch { uint64_t force = 0, wanted = 0, covered = 0; std::vector<physis::SnowLoadContact> samples; };
#ifdef OLD
static bool add(const std::vector<Touch>& all, uint32_t rate, uint64_t footprint, Batch& batch) {
    using namespace physis;
    struct Bin { uint64_t impulseMicroNs = 0, area = 0; };
    std::map<SnowContactSite, Bin> bins;
    for (const auto& t : all) {
        const auto cosine = fxClamp(t.normal.dot(t.up), Real{}, 1_fx);
        if (cosine < Real::fromRatio(1, 2)) continue;
        const double impulse = double(t.impulse) * cosine.toDouble() * 1000000.0;
        constexpr uint64_t maxImpulse = snowContactMaxForceMilliN * 1000;
        if (!std::isfinite(impulse) || impulse > double(maxImpulse)) return false;
        const auto raw = uint64_t(std::llround(impulse));
        if (!raw) continue;
        auto& bin = bins[t.site];
        if ((bin.area && bin.area != t.area) || raw > maxImpulse - bin.impulseMicroNs) return false;
        bin.area = t.area; bin.impulseMicroNs += raw;
        if (bins.size() > snowNativeMaxBins) return false;
    }
    std::vector<SnowContactSite> sites;
    std::vector<NativeSnowBinLoad> loads;
    for (const auto& [key, bin] : bins) {
        uint64_t force = 0;
        if (!nativeSnowLoadFromImpulse(bin.impulseMicroNs, rate, force)) return false;
        if (force) { sites.push_back(key); loads.push_back({force, bin.area, 0}); }
    }
    if (loads.empty()) return true;
    uint64_t area = 0;
    if (!allocateNativeSnowArea(loads, footprint, area) || loads.size() > snowContactMaxSamples - batch.samples.size()) return false;
    batch.wanted += footprint; batch.covered += area;
    for (size_t i = 0; i < loads.size(); ++i) {
        batch.force += loads[i].normalLoadMilliN;
        batch.samples.push_back({sites[i], 7, loads[i].normalLoadMilliN, loads[i].coveredAreaCm2, true});
    }
    return true;
}
#else
static bool add(const std::vector<Touch>& all, uint32_t rate, uint64_t footprint, Batch& batch) {
    physics::snow_box_detail::Points p;
    for (const auto& t : all) { p.normals.push_back(t.normal); p.ups.push_back(t.up); p.impulses.push_back(t.impulse); p.sites.push_back(t.site); p.areas.push_back(t.area); }
    physics::SnowBoxContactBatch b;
    b.completedTick = 7; b.acceptedLoadMilliN = batch.force; b.requestedAreaCm2 = batch.wanted; b.coveredAreaCm2 = batch.covered; b.samples = std::move(batch.samples);
    const bool good = physics::snow_box_detail::addLoads(p, rate, footprint, b);
    batch = {b.acceptedLoadMilliN, b.requestedAreaCm2, b.coveredAreaCm2, std::move(b.samples)};
    return good;
}
#endif
static uint64_t loads() {
    Sum s; Batch batch;
    const uint32_t rate = uint32_t(in(1, 240));
    for (int body = 0; body < 3; ++body) {
        std::vector<Touch> all;
        const int side = int(in(1, chance(3) ? 60 : 6));
        for (int i = 0, many = int(in(0, side > 6 ? 900 : 24)); i < many; ++i) {
            Touch t;
            t.normal = fxNormalize(vec(-1000, 1000)); t.up = {Real{}, 1_fx, Real{}};
            if (chance(80)) { t.normal.y = fxAbs(t.normal.y); t.normal = fxNormalize(t.normal + t.up); }
            if (chance(20)) t.up = fxNormalize(vec(-100, 100) + t.up);
            const float much = float(in(1, 1000000)), less = float(in(1, 1000));
            t.impulse = chance(10) ? 1e-7f : much / less;
            if (chance(1) && chance(10)) t.impulse = 3e9f;
            const uint32_t index = uint32_t(in(1, 2)), gen = uint32_t(in(1, 2)); const uint16_t u = uint16_t(in(0, side - 1)), v = uint16_t(in(0, side - 1));
            t.site = {Entity{index, gen}, u, v};
            t.area = (chance(1) && chance(10)) ? 99 : 100 + uint64_t(t.site.u) * 7 + t.site.v;
            all.push_back(t);
        }
        const bool good = add(all, rate, uint64_t(in(1, 9000)), batch);
        s.u(good); kinds[13 + good]++;
        if (!good) break;
    }
    if (batch.samples.size()) kinds[15] += int(batch.samples.size());
    s.u(batch.force); s.u(batch.wanted); s.u(batch.covered);
    for (const auto& c : batch.samples) { s.u(c.site.column.packed()); s.u(c.site.u); s.u(c.site.v); s.u(c.completedTick); s.u(c.normalLoadMilliN); s.u(c.coveredAreaCm2); s.u(c.active); }
    return s.h;
}

int main(int argc, char** argv) {
    constexpr int count = 8;
    const char* names[count] = {"news", "fires", "layers", "pulls", "shots", "rolls", "marks", "loads"};
    uint64_t (*parts[count])() = {news, fires, layers, pulls, shots, rolls, marks, loads};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 200;
    const uint64_t wanted[2][count] = {{0x827fa1fa97e6243e, 0xd58cc582bf073608, 0x821782101975adec, 0xa9d30c6ef78c2ec1, 0x93232c7c2dff9257, 0x0a176308b375a23a, 0x2ba9c9e50d1dad13, 0xfcdae67814b93aad},
                                       {0x827fa1fa97e6243e, 0xd58cc582bf073608, 0xde0517bdc049522a, 0x775374ca5ce315ad, 0x71caeabd6ff0a3e6, 0x768c3386bc076bb1, 0x3a042dbbb580642a, 0x9b6b35a2a6f1f3be}};
    int bad = 0;
    for (int k = 0; k < count; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < cases; ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: 0x%016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "reacts FAILED\n" : "reacts ok\n");
    return bad;
}

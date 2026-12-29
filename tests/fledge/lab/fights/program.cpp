#include "engine/mechanics/EcsReactiveTargets.h"
#include "engine/mechanics/EcsKinematicProjectileSystems.h"
#include "engine/mechanics/EcsLocomotionSystems.h"
#include "nemilib/mechanics/EcsImpactQueueSystems.h"
#include "nemilib/mechanics/EcsInventorySystems.h"
#include <cstdio>
#include <cstring>
#include <functional>
#include <memory>
struct Row { const void* data; std::int64_t len; };
extern "C" { Row lab_nemi_fdg_lab_world(Row); Row lab_nemi_fdg_lab_world_float(Row); void lab_nemi_fdg_on_error(void (*)(void*, const char*), void*); }
using namespace nemi;
using namespace nemi::lib::mechanics;
namespace gp = nemi::lib::gameplay;
using Bytes = std::string;
static std::uint64_t g = 1;
static std::uint64_t next() { g += 0x9e3779b97f4a7c15ull; auto z = g; z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull; z = (z ^ (z >> 27)) * 0x94d049bb133111ebull; return z ^ (z >> 31); }
static int upto(int n) { return int(next() % std::uint64_t(n)); }
static bool one(int n) { return upto(n) == 0; }
static Real num(int lo, int hi) { return Real::fromRatio(std::int64_t(lo) * 1024 + std::int64_t(next() % (std::uint64_t(hi - lo) * 1024 + 1)), 1024); }
static Vec3 spot(int r) { const Real x = num(-r, r), y = num(-r, r), z = num(-r, r); return {x, y, z}; }
template <class T> static void w1(Archive& a, T v) { a(v); }
template <class... A> static void put(Bytes& b, A... v) { Archive a(&b); (w1(a, v), ...); }
static void bytes(Bytes& b, const Bytes& x) { put(b, std::uint32_t(x.size())); b += x; }

struct Host { std::function<void(Simulation&)> make;
    std::string name() const { return "lab"; } void setup(Simulation& s, const Json&, const Json&) { make(s); }
    void applyCommand(Simulation&, const Command&) {} void hashState(Simulation&, Hasher&) {} int result(Simulation&) { return 0; } bool serializeState(Simulation&, Archive& a) { return a.ok(); } };

// a component as the lab writes it, and a random one
static void out(Bytes& b, const HitPointsComponent& c) { put(b, c.current, c.maximum); }
static void out(Bytes& b, const ProjectileDamageComponent& c) { put(b, c.directDamage); }
static void out(Bytes& b, const NexusDamageLink& c) { put(b, c.peer, c.shareBps); }
static void out(Bytes& b, const HealthRegenerationComponent& c) { put(b, c.pointsPerSecond, c.remainder, c.enabled); }
static void out(Bytes& b, const WeaponStateComponent& c) { put(b, c.ammo, c.nextFireTick, c.remainingCooldown); }
static void out(Bytes& b, const WeaponParametersComponent& c) { put(b, c.muzzleSpeed, c.gravity, c.radius, c.firePeriod, c.lifetime, c.fireInterval, c.directDamage); }
static void out(Bytes& b, const WeaponReloadComponent& c) { put(b, c.reserve, c.magazineCapacity, c.durationTicks, c.finishesAt); }
static void out(Bytes& b, const FireIntentComponent& c) { put(b, c.origin, c.direction, c.requested); }
static void out(Bytes& b, const ReloadIntentComponent& c) { put(b, c.requested); }
static void out(Bytes& b, const ProjectileFlightComponent& c) { put(b, c.config.gravity, c.config.radius, c.config.retention, c.config.lifetime, c.config.maxBounces, c.state.position, c.state.velocity, c.state.age, c.state.bounces, c.state.alive, c.owner, c.shotId); }
static void out(Bytes& b, const EnergyRegenerationComponent& c) { put(b, c.current, c.maximum, c.perSecond, c.enabled); }
static void out(Bytes& b, const TimedExpiryComponent& c) { put(b, c.expiresAtTick); }
static void out(Bytes& b, const KinematicProjectileComponent& c) { put(b, c.origin, c.position, c.destination, c.owner, c.target, c.shotId, c.elapsed, c.duration, c.distancePerTick, c.mode == KinematicMotionMode::Pursuit, c.alive, c.arrived); }
static void out(Bytes& b, const ReactiveTargetComponent& c) { put(b, c.base, c.width, c.height, c.thickness, c.bullHeight, c.ringWidth, c.knockHeight, c.spinEdge, c.resetTicks, c.fallAngle, c.fallImpulse, c.fallGravity, c.riseSpeed, c.wobbleImpulse, c.spinImpulse, c.springStiffness, c.springDamping, std::uint8_t(c.phase), c.pitch, c.pitchRate, c.yaw, c.yawRate, c.phaseTick, c.hits); }
static void out(Bytes& b, const StationItemComponent& c) { put(b, c.stand, c.pickupRadius, c.zoneMin.x, c.zoneMin.y, c.zoneMax.x, c.zoneMax.y, c.held); }
static void out(Bytes& b, const RangeStationInputComponent& c) { put(b, c.holder, c.origin, c.delta, c.maximumFraction, c.use, c.trigger, c.reload, std::uint8_t(c.lastAction)); }
static void out(Bytes& b, const HitscanIntentComponent& c) { put(b, c.origin, c.delta, c.maximumFraction, c.shotId, c.requested); }
static void out(Bytes& b, const LocomotionParametersComponent& p) { auto& c = p.value; put(b, c.groundSpeed, c.airSpeed, c.acceleration, c.braking, c.gravity, c.jumpSpeed, c.coyoteTicks, c.bufferTicks, c.maxJumps); }
static void out(Bytes& b, const LocomotionStateComponent& p) { auto& c = p.value; put(b, c.velocity, c.lastTick, c.lastGround, c.jumpTick, c.jumps, c.initialized, c.hasGround, c.buffered); }
static void out(Bytes& b, const LocomotionInputComponent& p) { auto& c = p.value; put(b, c.wish.x, c.wish.y, c.grounded, c.jumpPressed, c.ceiling); }
static void out(Bytes& b, const LocomotionOutputComponent& p) { put(b, p.value.velocity, p.tick, p.value.jumped, p.accepted); }
static void out(Bytes& b, const NexusMotionLink& c) { put(b, c.leader); }
static void out(Bytes& b, const InventoryComponent& c) { put(b, std::int64_t(c.config.slots), c.config.maxWeight, std::uint32_t(c.items.size())); for (auto& i : c.items) put(b, i.type, i.count); }
static void out(Bytes& b, const InventoryEquipment& c) { put(b, std::uint32_t(c.slots.size())); for (auto& i : c.slots) put(b, i.slot, i.type); }

static std::vector<Entity> es;
static std::uint32_t nowTick;
static Entity who() { return one(12) ? kNullEntity : es[std::size_t(upto(int(es.size())))]; }
static Real someReal(int hi) { return one(9) ? Real{} : one(12) ? num(-hi, 0) : num(0, hi); }
template <class T> static T some();
template <> HitPointsComponent some() { return {upto(130) - 6, one(9) ? 0 : 40 + upto(100)}; }
template <> ProjectileDamageComponent some() { return {upto(60) - 5}; }
template <> NexusDamageLink some() { return {who(), std::uint16_t(one(9) ? 0 : one(9) ? 10001 + upto(100) : one(4) ? 10000 : upto(10001))}; }
template <> HealthRegenerationComponent some() { return {one(9) ? num(1000000, 1000001) : someReal(50), num(0, 1), !one(6)}; }
template <> WeaponStateComponent some() { return {upto(40) - 2, std::uint32_t(upto(int(nowTick) + 9)), one(2) ? Real{} : num(0, 1)}; }
template <> WeaponParametersComponent some() { return {one(9) ? num(0, 1001) : num(1, 60), one(2) ? Real{} : num(0, 20), one(9) ? num(0, 3) : num(0, 1), std::uint32_t(one(12) ? 0 : 1 + upto(60)), std::uint32_t(one(12) ? 0 : 1 + upto(5)), one(12) ? 0 : 1 + upto(40), one(2) ? Real{} : Real::fromRatio(1 + upto(60), 300)}; }
template <> WeaponReloadComponent some() { return {upto(60), one(9) ? 0 : upto(40), std::uint32_t(one(9) ? 0 : upto(9)), std::uint32_t(one(2) ? 0 : upto(int(nowTick) + 6))}; }
template <> FireIntentComponent some() { return {spot(12), one(9) ? Vec3{} : spot(3), !one(4)}; }
template <> ReloadIntentComponent some() { return {!one(3)}; }
template <> ProjectileFlightComponent some() { ProjectileFlightComponent f; f.config = {one(12) ? num(990, 1010) : num(0, 30), one(20) ? num(1, 3) : num(0, 1), one(20) ? num(0, 2) : num(0, 1), std::uint32_t(one(20) ? 0 : 1 + upto(30)), std::uint32_t(upto(5))};
    f.state = {spot(12), one(20) ? spot(1100) : spot(60), std::uint32_t(upto(9)), std::uint32_t(upto(4)), !one(12)}; f.owner = who(); f.shotId = std::uint32_t(next()); return f; }
template <> EnergyRegenerationComponent some() { return {num(-9, 90), one(9) ? Real{} : num(10, 90), one(9) ? num(1000000, 1000002) : someReal(30), !one(6)}; }
template <> TimedExpiryComponent some() { return {one(3) ? 0 : nowTick + std::uint32_t(upto(12))}; }
template <> KinematicProjectileComponent some() { KinematicProjectileComponent k; k.origin = spot(9); k.position = one(2) ? k.origin : spot(9); k.destination = one(9) ? k.position : spot(9); k.owner = who(); k.target = who(); k.shotId = std::uint32_t(next()); k.duration = std::uint32_t(one(20) ? 0 : one(30) ? 100001 : 1 + upto(9)); k.elapsed = std::uint32_t(upto(4)); k.distancePerTick = one(9) ? num(-1, 0) : num(0, 5); k.mode = KinematicMotionMode(upto(2)); k.alive = !one(9); k.arrived = one(5); return k; }
static Real near(int n, int d) { return Real::fromRatio(n * (50 + upto(100)), d * 100); }
template <> ReactiveTargetComponent some() { ReactiveTargetComponent t; t.base = {num(-3, 3), num(-1, 2), num(3, 9)}; if (one(2)) { t.width = near(1, 1); t.height = near(2, 1); t.bullHeight = near(1, 1); t.ringWidth = one(9) ? Real{} : near(1, 10); t.knockHeight = near(1, 2); t.spinEdge = near(3, 5); }
    t.resetTicks = std::uint32_t(upto(12)); if (one(2)) { t.fallAngle = near(3, 2); t.fallImpulse = near(5, 2); t.fallGravity = near(14, 1); t.riseSpeed = near(3, 1); t.wobbleImpulse = near(2, 1); t.spinImpulse = near(9, 1); t.springStiffness = near(90, 1); t.springDamping = near(7, 1); }
    t.phase = ReactiveTargetPhase(one(2) ? 0 : upto(6)); if (one(2)) { t.pitch = num(0, 1); t.pitchRate = num(-2, 2); t.yaw = num(-1, 1); t.yawRate = num(-9, 9); } t.phaseTick = std::uint32_t(upto(int(nowTick) + 1)); t.hits = std::uint32_t(upto(5)); return t; }
template <> StationItemComponent some() { return {{num(-1, 1), Real{}, num(-1, 1)}, num(0, 3), {num(-4, -1), num(-4, -1)}, {num(1, 4), num(1, 4)}, !one(3)}; }
template <> RangeStationInputComponent some() { RangeStationInputComponent c; c.holder = one(6) ? spot(6) : Vec3{num(-1, 1), Real{}, num(-1, 1)}; c.origin = {num(-1, 1), num(0, 2), Real{}}; c.delta = one(12) ? Vec3{} : Vec3{num(-6, 6), num(-2, 2), num(10, 20)}; c.maximumFraction = one(4) ? num(-1, 2) : Real::fromInt(1); c.use = one(5); c.trigger = !one(4); c.reload = one(6); c.lastAction = StationItemAction(upto(4)); return c; }
template <> HitscanIntentComponent some() { return {{num(-1, 1), num(0, 2), Real{}}, {num(-6, 6), num(-2, 2), num(10, 20)}, one(5) ? num(-1, 3) : Real::fromInt(1), std::uint32_t(upto(30)), !one(3)}; }
template <> LocomotionParametersComponent some() { LocomotionParametersComponent c; if (one(2)) c.value = {num(0, 9), num(0, 9), num(1, 60), num(1, 60), num(0, 40), num(0, 12), std::uint32_t(upto(9)), std::uint32_t(upto(9)), std::uint32_t(one(9) ? upto(20) : 1 + upto(3))}; return c; }
template <> LocomotionStateComponent some() { LocomotionStateComponent c; if (one(2)) c.value = {one(9) ? spot(1100) : spot(9), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(int(nowTick) + 2)), std::uint32_t(upto(4)), one(2), one(2), one(2)}; return c; }
template <> LocomotionInputComponent some() { return {{{num(-1, 1), num(-1, 1)}, one(2), one(3), one(6)}}; }
template <> LocomotionOutputComponent some() { return {{spot(5), one(2)}, std::uint32_t(upto(9)), one(2)}; }
template <> NexusMotionLink some() { return {who()}; }
static std::vector<gp::ItemStack> someItems() { std::vector<gp::ItemStack> v; for (int i = upto(5); i > 0; --i) v.push_back({upto(9) + (one(20) ? 90 : 0), one(20) ? 0 : 1 + upto(6)}); return v; }
template <> InventoryComponent some() { return {{std::size_t(one(20) ? 70000 : upto(9)), one(9) ? -1 : upto(90)}, someItems()}; }
template <> InventoryEquipment some() { InventoryEquipment e; for (int i = upto(4); i > 0; --i) e.slots.push_back({std::uint32_t(upto(66)), upto(9)}); return e; }

struct Kind { std::function<void(World&, Entity, Bytes&)> put; std::function<void(World&, Entity)> drop; std::function<void(World&, Bytes&)> tell; const char* name; };
static std::vector<Kind> kinds;
template <class T> static void kind(const char* n) {
    kinds.push_back({[](World& w, Entity e, Bytes& in) { T v = some<T>(); out(in, v); if (auto* p = w.tryGet<T>(e)) *p = v; else w.add<T>(e, v); }, [](World& w, Entity e) { if (w.tryGet<T>(e)) w.remove<T>(e); },
        [](World& w, Bytes& b) { std::uint32_t c = 0; w.eachExistingConst<T>([&](Entity, const T&) { ++c; }); put(b, c); w.eachExistingConst<T>([&](Entity e, const T& v) { put(b, e); out(b, v); }); }, n});
}
static void armKinds() { kind<HitPointsComponent>("points"); kind<ProjectileDamageComponent>("direct"); kind<NexusDamageLink>("link"); kind<HealthRegenerationComponent>("healing"); kind<WeaponStateComponent>("weapon"); kind<WeaponParametersComponent>("rules"); kind<WeaponReloadComponent>("spare"); kind<FireIntentComponent>("fire"); kind<ReloadIntentComponent>("reload"); kind<ProjectileFlightComponent>("flight"); kind<EnergyRegenerationComponent>("energy"); kind<TimedExpiryComponent>("expiry"); kind<KinematicProjectileComponent>("homing"); }

struct Mark { std::size_t at; std::string what; };
static std::vector<Mark> marks;
static std::size_t sizes[24], ticks, cases[5], total;
static Bytes in, want;
static void mark(std::string s) { marks.push_back({want.size(), std::move(s)}); }
static void tell(World& w, int t) { for (auto& k : kinds) { mark(std::string(k.name) + " @" + std::to_string(t)); k.tell(w, want); } }
static void common(World& w, Bytes& l, int op) {
    Entity e = es[std::size_t(upto(int(es.size())))];
    if (op == 3) { put(l, std::uint8_t(3), e); w.destroy(e); return; }
    const int k = upto(int(kinds.size()));
    if (op == 1 && !w.alive(e)) op = 2;
    put(l, std::uint8_t(op), e, std::uint8_t(k));
    if (op == 1) kinds[std::size_t(k)].put(w, e, l); else kinds[std::size_t(k)].drop(w, e);
}
// every pool exists from the start
static void first(World& w, Bytes& l, int& n) { for (std::size_t k = 0; k < kinds.size(); ++k) { put(l, std::uint8_t(1), es[0], std::uint8_t(k)); kinds[k].put(w, es[0], l); ++n; } }
static Bytes spoiled(Bytes b) { if (one(2)) return b; if (!b.empty()) { if (one(3)) b.resize(b.size() - 1); else if (one(3)) b.push_back('\0'); else if (one(2)) b[std::size_t(upto(int(b.size())))] ^= char(1 << upto(8)); else b[std::size_t(upto(4)) % b.size()] = char(upto(3)); } return b; }
static std::uint64_t kind64(int n) { return std::uint64_t(upto(n)); }

static std::unique_ptr<Simulation> begin(int rate, std::function<void(Simulation&)> f) { SimConfig c; c.tickRate = std::uint32_t(rate); auto s = std::make_unique<Simulation>(c, std::make_unique<Host>(Host{std::move(f)})); s->setup(Json::object(), Json::object()); return s; }
static void people(World& w, int n) { es.clear(); for (int i = 0; i < n; ++i) es.push_back(w.create()); }
struct Look { std::uint8_t nothing = 0; };

static world::Bounds someBox(int r) { Vec3 a = spot(r); return {a, a + Vec3{num(0, 4) + Real::fromRatio(1, 8), num(0, 4) + Real::fromRatio(1, 8), num(0, 4) + Real::fromRatio(1, 8)}}; }
static DamageRequest someHit() { return {who(), who(), std::uint32_t(next()), upto(90) - 4}; }

static void fight() {
    world::SpatialWorld solids(8); const bool follows = one(2);
    auto sim = begin(1 + upto(40), [&](Simulation& s) {
        auto& w = s.world(); w.setResource<DamageQueue>(); w.setResource<NexusDamageCursor>(); w.setResource<ProjectileSpawnQueue>(); w.setResource<ColliderEntityIndex>();
        s.addSystem(SystemAccess::named("lab.tick"), [](Simulation& c) { nowTick = c.tick(); });
        addWeaponReloadSystem(s, "a"); addReloadFireGateSystem(s, "b"); addWeaponLaunchSystem(s, "c"); addProjectileSpawnSystem(s, "d");
        addProjectileFlightSystem(s, "e", [&](Simulation&) -> const world::SpatialWorld& { return solids; }, [](Simulation& c, const ProjectileImpactEvent& x) {
            ++sizes[0]; sizes[1] += x.contact.bounced; put(want, x.projectile, x.owner, x.shotId, x.contact.collider, x.contact.point, x.contact.normal, x.contact.bounced); enqueueProjectileDamage(c, x); }, BallisticFlightPolicy{}, SystemAccess{});
        const auto landed = [](Simulation& c, const KinematicArrivalEvent& x) { ++sizes[2]; put(want, x.projectile, x.owner, x.target, x.shotId, x.position); c.world().resource<DamageQueue>()->pending.push_back({x.target, x.owner, x.shotId, 9}); };
        if (follows) addKinematicProjectileSystem(s, "f", landed, [](Simulation&, const KinematicProjectileComponent& k) { return k.destination + Vec3{Real::fromRatio(k.shotId % 3, 4), Real{}, Real{}}; }, SystemAccess{});
        else addKinematicProjectileSystem(s, "f", landed, KeepKinematicDestination{}, SystemAccess{});
        const auto hurt = [](Simulation& c, const DamageApplied& x) { ++sizes[3]; put(want, x.target, x.source, x.shotId, x.applied, x.remaining); if (x.applied % 5 == 0) c.world().resource<DamageQueue>()->pending.push_back({x.source, x.target, x.shotId, x.applied}); if (!x.remaining) { ++sizes[4]; c.world().destroy(x.target); } };
        if (follows) addDamageResolutionSystem(s, "g", hurt, [](Simulation&, const DamageRequest& r, const HitPointsComponent& h) { return r.amount - h.current % 7; }, SystemAccess{});
        else addDamageResolutionSystem(s, "g", hurt, DirectHitDamagePolicy{}, SystemAccess{});
        addHealthRegenerationSystem(s, "h"); addEnergyRegenerationSystem(s, "i"); addTimedExpirySystem(s, "j");
    });
    auto& w = sim->world(); armKinds(); people(w, 10 + upto(20));
    put(in, sim->dt(), follows, std::int32_t(es.size()));
    const int walls = upto(30); put(in, std::int32_t(walls));
    for (int i = 0; i < walls; ++i) {
        const std::uint32_t id = std::uint32_t(1 + i); const Entity owner = one(4) ? kNullEntity : who(); if (owner.valid()) w.resource<ColliderEntityIndex>()->byCollider[id] = owner;
        const bool tri = one(4); put(in, id, owner, tri); bool ok;
        if (tri) { world::Triangle t{spot(12), spot(12), spot(12)}; put(in, t.a, t.b, t.c); ok = solids.addTriangle(id, t); } else { const auto b = someBox(12); put(in, b.min, b.max); ok = solids.add({id, b}); }
        put(want, ok);
    }
    const int many = 12 + upto(30); put(in, std::int32_t(many));
    std::uint64_t event = 0;
    for (int t = 0; t < many; ++t) {
        int n = 0; Bytes l; if (!t) first(w, l, n);
        for (int k = t ? upto(14) : 90; k > 0; --k) {
            const int what = one(2) ? 1 : 1 + upto(9); ++n;
            if (what <= 2) common(w, l, what);
            else if (what == 3) { if (one(6)) common(w, l, 3); else common(w, l, 1); }
            else if (what == 4) { auto h = someHit(); event += kind64(3); const auto ev = one(9) ? 0 : event; const int hops = one(20) ? 9 : upto(9); put(l, std::uint8_t(4), h.target, h.source, h.shotId, h.amount, ev, std::uint8_t(hops)); const auto r = routeNexusDamage(w, h, ev, std::size_t(hops)); ++sizes[5 + int(r)]; put(want, std::uint8_t(r)); }
            else if (what == 5) { auto h = someHit(); put(l, std::uint8_t(5), h.target, h.source, h.shotId, h.amount); put(want, enqueueNexusDamage(w, h)); }
            else if (what == 6) { DamageQueue q; for (int i = upto(4); i > 0; --i) q.pending.push_back(someHit()); const auto b = spoiled(saveDamageQueue(q)); put(l, std::uint8_t(6)); bytes(l, b); const bool ok = loadDamageQueue(b, *w.resource<DamageQueue>()); sizes[8] += ok; sizes[9] += !ok; put(want, ok); }
            else if (what == 7) { Vec3 p = spot(12), v = spot(50); BounceMotionConfig c; if (one(2)) { c.gravity = num(0, 30); c.bounceDivisor = num(1, 4); } put(l, std::uint8_t(7), p, v, c.gravity, c.bounceDivisor); stepBouncingProjectile(p, v, solids, sim->dt(), c); put(want, p, v); }
            else if (what == 8) {
                Vec3 p = spot(12), d = one(9) ? Vec3{} : spot(30), h = one(3) ? Vec3{} : Vec3{num(0, 1), num(0, 1), num(0, 1)}; const Real most = one(2) ? Real::fromInt(1) : num(0, 1); std::vector<world::Bounds> bs; for (int i = upto(20); i > 0; --i) bs.push_back(bs.size() && one(4) ? bs[std::size_t(upto(int(bs.size())))] : someBox(12));
                put(l, std::uint8_t(8), p, d, h, most, std::int32_t(bs.size())); for (auto& b : bs) put(l, b.min, b.max);
                std::vector<int> ids; for (int i = 0; i < int(bs.size()); ++i) ids.push_back(i);
                const auto met = [&](const int* at, Real f, Vec3 m) { put(want, std::int32_t(at ? *at : -1)); if (at) { ++sizes[10]; put(want, f, m); } };
                const auto a = selectClosestHitscanCandidate(ids, p, d, most, [](int i) { return i % 4 != 3; }, [&](int i) { return bs[std::size_t(i)]; }); met(a.target, a.fraction, a.normal);
                const auto b = selectSweptProjectileContact(ids, p, d, h, [&](int i) { return bs[std::size_t(i)]; }, [](int x, int y) { return x % 3 < y % 3; }); met(b.target, b.fraction, b.normal); }
            else if (one(9)) { const std::uint32_t v = one(3) ? 0 : 0xffffffffu - std::uint32_t(upto(20)); put(l, std::uint8_t(9), v); w.resource<ProjectileSpawnQueue>()->nextShotId = v; }
            else --n;
        }
        const auto op = [&](int k, Entity e) { if (!w.alive(e)) return; ++n; put(l, std::uint8_t(1), e, std::uint8_t(k)); kinds[std::size_t(k)].put(w, e, l); };
        for (int k = upto(4); k > 0; --k) { ++n; put(l, std::uint8_t(10)); es[std::size_t(upto(int(es.size())))] = w.create(); const Entity e = w.alive(es[0]) ? es[0] : es[0]; (void)e; }
        for (std::size_t k = 0; k < es.size(); ++k) { const Entity e = es[k]; if (!w.alive(e)) continue; const World& r = w;
            if (!r.tryGetConst<HitPointsComponent>(e) && !one(4)) op(0, e);
            if (k % 3 == 0) { if (!r.tryGetConst<WeaponStateComponent>(e)) op(4, e); if (!r.tryGetConst<WeaponParametersComponent>(e)) op(5, e); if (one(2)) op(7, e); }
            if (k % 3 == 1 && one(3)) { op(9, e); op(1, e); }
            if (k % 3 == 2 && one(3)) op(12, e); }
        put(in, std::int32_t(n)); in += l;
        mark("tick " + std::to_string(t));
        sim->step(); ++ticks; put(in, nowTick);
        tell(w, t);
        mark("queue @" + std::to_string(t)); const auto& q = *w.resourceConst<DamageQueue>(); bytes(want, saveDamageQueue(q)); Hasher h; hashDamageQueue(h, q); put(want, h.value()); { auto c = *w.resourceConst<NexusDamageCursor>(); put(want, c); put(want, c.lastEventId); } put(want, w.resourceConst<ProjectileSpawnQueue>()->nextShotId);
    }
}
static void range() {
    const int rate = 1 + upto(60);
    auto sim = begin(rate, [&](Simulation& s) { s.addSystem(SystemAccess::named("lab.tick"), [](Simulation& c) { nowTick = c.tick(); }); addReactiveRangeSystems(s, "r"); });
    auto& w = sim->world(); armKinds(); kind<ReactiveTargetComponent>("plate"); kind<StationItemComponent>("stand"); kind<RangeStationInputComponent>("wish"); kind<HitscanIntentComponent>("ray");
    people(w, 6 + upto(12)); put(in, std::uint32_t(rate), std::int32_t(es.size())); const int many = 20 + upto(50); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) {
        int n = 0; Bytes l; if (!t) first(w, l, n);
        const auto op = [&](int k, Entity e) { if (!w.alive(e)) return; ++n; put(l, std::uint8_t(1), e, std::uint8_t(k)); kinds[std::size_t(k)].put(w, e, l); };
        if (!t) for (std::size_t i = 0; i < es.size(); ++i) { if (i % 3) op(13, es[i]); else { op(14, es[i]); op(4, es[i]); op(15, es[i]); if (one(2)) op(6, es[i]); if (one(2)) op(5, es[i]); } }
        for (std::size_t i = 0; i < es.size(); i += 3) if (!one(3)) op(15, es[i]);
        for (int k = upto(5); k > 0; --k) {
            ++n; if (one(4)) { put(l, std::uint8_t(4)); const std::uint32_t s = std::uint32_t(next()); const auto seed = next(); put(l, s, seed); const auto v = reactiveShotSpread(s, seed); put(want, v.x, v.y); } else common(w, l, one(20) ? 3 : one(6) ? 2 : 1); }
        put(in, std::int32_t(n)); in += l; mark("tick " + std::to_string(t));
        sim->step(); ++ticks; put(in, nowTick); tell(w, t); mark("session @" + std::to_string(t));
        const auto& s = *w.resourceConst<ReactiveRangeSession>(); put(want, s.shots, s.hits, s.knockdowns, s.score, s.lastScore, s.nextShotId, std::uint32_t(s.events.size()));
        for (auto& e : s.events) { ++sizes[11]; sizes[12] += e.hit; sizes[13] += e.reaction == ReactiveTargetReaction::KnockDown; put(want, e.shotId, e.firer, e.fired, e.dry, e.hit, e.target, e.point, e.localX, e.localY, e.score, std::uint8_t(e.reaction)); }
    }
}
static void impacts() {
    const auto tag = [](int n, const QueuedProjectileImpact& q, Entity e) { put(want, std::uint8_t(n), q.sequence, e); };
    auto sim = begin(20, [&](Simulation& s) {
        s.world().setResource<OrderedImpactQueue>();
        addOrderedImpactResolutionSystem(s, SystemAccess::named("q"), [=](Simulation&, const QueuedProjectileImpact& q, Entity e) { tag(1, q, e); }, [=](Simulation&, const QueuedProjectileImpact& q, Entity e) { tag(2, q, e); },
            [](Simulation&, const QueuedProjectileImpact& q, Vec3, Real, auto&& visit) { for (int k = 0; k < 5; ++k) visit(Entity{std::uint32_t((q.sequence % 11 + std::uint64_t(k) * 3) % 11), 0}); }, [](Simulation&, const QueuedProjectileImpact&, Entity e) { return e.index % 4 != 1; },
            [=](Simulation& c, const QueuedProjectileImpact& q, Entity e) { tag(3, q, e); ++sizes[14]; if (e.index % 3 == 0) put(want, enqueueOrderedImpact(c.world(), {q.impact.projectile, e, q.impact.source, q.impact.point, q.impact.splashRadius, Real{}})); });
    });
    auto& w = sim->world(); es.clear(); for (int i = 0; i < 11; ++i) es.push_back(Entity{std::uint32_t(i), std::uint32_t(upto(2))});
    const auto some = [&] { return OrderedProjectileImpact{who(), who(), who(), spot(9), num(0, 90), one(4) ? num(-1, 0) : num(0, 9)}; };
    const int many = 5 + upto(20); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) {
        int n = 0; Bytes l; auto& q = *w.resource<OrderedImpactQueue>();
        for (int k = upto(9); k > 0; --k) { ++n;
            if (one(6)) { OrderedImpactQueue r; r.nextSequence = 1 + kind64(9); for (int i = upto(4); i > 0; --i) { r.nextSequence += kind64(3); r.pending.push_back({r.nextSequence++, some()}); } const auto b = spoiled(saveOrderedImpactQueue(r)); put(l, std::uint8_t(2)); bytes(l, b); const bool ok = loadOrderedImpactQueue(b, q); sizes[15] += ok; sizes[16] += !ok; put(want, ok); }
            else if (one(30)) { q.nextSequence = one(2) ? 0 : UINT64_MAX - kind64(3); put(l, std::uint8_t(3), q.nextSequence); }
            else { auto x = some(); put(l, std::uint8_t(1), x.projectile, x.source, x.target, x.point, x.damage, x.splashRadius); put(want, enqueueOrderedImpact(w, x)); } }
        put(in, std::int32_t(n)); in += l; mark("queue @" + std::to_string(t)); bytes(want, saveOrderedImpactQueue(q)); Hasher h; hashOrderedImpactQueue(h, q); put(want, h.value());
        sim->step(); ++ticks;
    }
}
static void bags() {
    auto sim = begin(20, [&](Simulation& s) { s.world().setResource<InventoryCommandQueue>(); s.world().setResource<InventoryResultQueue>(); addInventoryTransactionSystem(s, "bags"); });
    auto& w = sim->world(); kind<InventoryComponent>("bag"); kind<InventoryEquipment>("gear"); people(w, 3 + upto(6));
    const bool known = !one(12); put(in, known); InventoryCatalog c; std::int32_t n = 0; Bytes l;
    for (int i = 0; i < 9; ++i) if (!one(6)) { gp::ItemType t{one(2) ? i : 77, one(9) ? 0 : 1 + upto(8), upto(6) - (one(9) ? 3 : 0), one(4) ? ~std::uint64_t(0) : next()}; c.byType[i] = t; ++n; put(l, std::int64_t(i), t.id, t.maxStack, t.weight, t.slots); }
    put(in, n); in += l; if (known) w.setResource<InventoryCatalog>(c);
    put(in, std::int32_t(es.size())); const int many = 8 + upto(20); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) {
        n = 0; l.clear(); int k0 = 0; if (!t) first(w, l, k0); n = k0;
        for (int k = t ? upto(12) : 30; k > 0; --k) { ++n; const int what = t && !one(3) ? 4 : one(3) ? 5 + upto(2) : 1;
            if (what == 1) common(w, l, one(20) ? 3 : one(9) ? 2 : 1);
            if (what == 4) { InventoryAction a; a.operation = InventoryOperation(upto(4)); a.source = who(); a.destination = a.operation == InventoryOperation::Transfer || one(9) ? who() : kNullEntity; a.item = {upto(9), one(3) ? 1 : upto(7)}; if (a.operation == InventoryOperation::Equip && !one(9)) a.item.count = 1; a.slot = one(20) ? std::uint32_t(next()) : std::uint32_t(upto(66)); put(l, std::uint8_t(4), std::uint8_t(a.operation), a.source, a.destination, a.item.type, a.item.count, a.slot); put(want, enqueueInventoryAction(w, a)); }
            if (what == 5) { const Entity e = es[std::size_t(upto(int(es.size())))]; put(l, std::uint8_t(5), e); Bytes b; Archive a(&b); if (auto* x = w.tryGet<InventoryEquipment>(e)) { auto y = *x; a(y); } put(want, a.ok()); if (a.ok()) bytes(want, b); }
            if (what == 6) { auto e = some<InventoryEquipment>(); Bytes b; { Archive a(&b); a(e); } b = spoiled(b); put(l, std::uint8_t(6)); bytes(l, b); InventoryEquipment r; r.slots.push_back({77, 5}); Archive a(static_cast<const Bytes&>(b)); a(r); sizes[17] += a.ok(); put(want, a.ok()); out(want, r); }
        }
        put(in, n); in += l; mark("tick " + std::to_string(t)); sim->step(); ++ticks; tell(w, t); mark("done @" + std::to_string(t));
        const auto& r = w.resourceConst<InventoryResultQueue>()->events; put(want, std::uint32_t(r.size())); for (auto& e : r) { sizes[18 + (e.decision ? 0 : 1)]++; put(want, e.id, std::uint8_t(e.operation), e.source, e.destination, std::int32_t(e.decision.reason), e.decision.subject, e.decision.required, e.decision.available); }
    }
}
static void motions() {
    auto sim = begin(1 + upto(60), [&](Simulation& s) { s.addSystem(SystemAccess::named("lab.tick"), [](Simulation& c) { nowTick = c.tick(); }); addLocomotionPolicySystem(s, "m"); });
    auto& w = sim->world(); kind<LocomotionParametersComponent>("rules"); kind<LocomotionStateComponent>("body"); kind<LocomotionInputComponent>("wish"); kind<LocomotionOutputComponent>("moved"); kind<NexusMotionLink>("follow");
    people(w, 4 + upto(12)); put(in, sim->dt(), std::int32_t(es.size())); const int many = 20 + upto(60); put(in, std::int32_t(many));
    for (int t = 0; t < many; ++t) {
        int n = 0; Bytes l; if (!t) first(w, l, n);
        const auto op = [&](int k, Entity e) { if (!w.alive(e)) return; ++n; put(l, std::uint8_t(1), e, std::uint8_t(k)); kinds[std::size_t(k)].put(w, e, l); };
        if (!t) for (auto e : es) for (int k = 0; k < 4; ++k) if (!one(12)) op(k, e);
        for (auto e : es) if (one(3)) op(2, e);
        for (int k = upto(4); k > 0; --k) { ++n; common(w, l, one(30) ? 3 : one(6) ? 2 : 1); }
        put(in, std::int32_t(n)); in += l; sim->step(); ++ticks; put(in, nowTick); tell(w, t);
        w.eachExistingConst<LocomotionOutputComponent>([&](Entity, const LocomotionOutputComponent& o) { sizes[20] += o.accepted; sizes[21] += o.accepted && o.value.jumped; sizes[22] += !o.accepted; });
    }
}
static bool run(std::uint64_t seed) {
    g = seed * 1000003; marks.clear(); kinds.clear(); in.clear(); want.clear(); nowTick = 0;
    const int what = int(seed % 5); ++cases[what]; put(in, std::uint8_t(what));
    if (what == 0) fight(); if (what == 1) range(); if (what == 2) impacts(); if (what == 3) bags(); if (what == 4) motions();
    mark("end"); put(want, true);
    const Row data{in.data(), std::int64_t(in.size())};
#if NEMI_NUMERIC_FLOAT
    auto row = lab_nemi_fdg_lab_world_float(data);
#else
    auto row = lab_nemi_fdg_lab_world(data);
#endif
    const char* got = static_cast<const char*>(row.data); const std::size_t n = std::size_t(row.len); total += want.size();
    if (n == want.size() && !std::memcmp(got, want.data(), n)) return true;
    std::size_t i = 0; while (i < n && i < want.size() && got[i] == want[i]) ++i;
    std::string where = "?"; std::size_t base = 0; for (auto& m : marks) if (m.at <= i) { where = m.what; base = m.at; }
    std::printf("seed %llu kind %d differs at %zu (%zu into %s), sizes %zu %zu\n", (unsigned long long)seed, what, i, i - base, where.c_str(), n, want.size());
    for (int s = 0; s < 2; ++s) { std::printf(s ? "  new" : "  old"); for (std::size_t q = i > base + 40 ? i - 40 : base; q < i + 24 && q < (s ? n : want.size()); ++q) std::printf("%s%02x", q == i ? " |" : "", std::uint8_t(s ? got[q] : want[q])); std::printf("\n"); }
    return false;
}
int main(int argc, char** argv) {
    lab_nemi_fdg_on_error([](void*, const char* t) { std::printf("FLEDGE %.600s\n", t); }, nullptr);
    const std::uint64_t from = std::strtoull(argv[1], nullptr, 10), many = std::strtoull(argv[2], nullptr, 10); int wrong = 0;
    for (std::uint64_t s = from; s < from + many; ++s) if (!run(s) && ++wrong >= 6) break;
    std::printf("cases %zu %zu %zu %zu %zu ticks %zu bytes %zu wrong %d\nsizes", cases[0], cases[1], cases[2], cases[3], cases[4], ticks, total, wrong); for (auto s : sizes) std::printf(" %zu", s); std::printf("\n");
    return wrong != 0;
}

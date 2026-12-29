// Kicks of weapons, projectiles, pedals, promised stocks, sightings, actions in stages, treaties of machines, rests between waves and magnets
// (engine/fledge/small_arms.fdg, vehicle.fdg, stock.fdg, sightings.fdg, stages.fdg, treaty_offers.fdg, wave_rests.fdg, magnets.fdg) against the digests of
// the C++ code they came from, on random numbers.
#include "engine/mechanics/AiTreatyPolicy.h"
#include "engine/mechanics/EncounterPacing.h"
#include "engine/mechanics/Polaris.h"
#include "engine/mechanics/VehicleDrive.h"
#include "engine/mechanics/Weapons.h"
#include "engine/toolkit/Reservations.h"
#include "nemilib/bots/SensesPerception.h"
#include "nemilib/systems/Interactions.h"
#include "nemilib/systems/Perception.h"
#include "nemilib/systems/Sequence.h"
#include <cstdio>
#include <cstring>
#include <random>
using namespace nemi;
using namespace nemi::lib;
using namespace nemi::lib::mechanics;
static std::mt19937_64 rng;
static int64_t in(int64_t a, int64_t b) { return b <= a ? a : a + int64_t(rng() % uint64_t(b - a + 1)); }
static bool chance(int p) { return in(0, 99) < p; }
template <class S = Real> static S num(int64_t a, int64_t b) { return S::fromRatio(in(a * 4096, b * 4096), 4096); }
static Vec3 point(int64_t m) { const Real x = num(-m, m), y = num(-m, m), z = num(-m, m); return {x, y, z}; }
struct Sum {
    uint64_t h = 1469598103934665603ull;
    void u(uint64_t v) { h = (h ^ v) * 1099511628211ull; h ^= h >> 29; }
    void d(double v) { if (v == 0) v = 0; uint64_t b; std::memcpy(&b, &v, 8); u(v != v ? 1 : b); }
    template <class S> void r(S v) { d(v.toDouble()); }
    template <class S> void p(BasicVec3<S> v) { r(v.x); r(v.y); r(v.z); }
};
static int kinds[24];

static uint64_t arms() {
    Sum s;
    RecoilConfig c;
    if (chance(70)) { c.maximum = num(chance(5) ? -1 : 0, 1) / 4; c.recovery = c.maximum * num(chance(5) ? -1 : 0, 1); c.yawImpulse = c.maximum * num(-1, 1); c.pitchImpulse = c.maximum * num(-1, 1); if (chance(5)) c.pitchImpulse = c.pitchImpulse * 3; }
    RecoilState aim;
    for (int i = 0; i < 20; ++i) { const bool fired = chance(40); s.u(stepRecoil(c, aim, fired)); s.r(aim.yaw); s.r(aim.pitch); }
    Random random(rng());
    for (int i = 0; i < 10; ++i) {
        const Real half = chance(10) ? Real{} : num(chance(10) ? -1 : 0, 1) / 7;
        const auto out = sampleSpread(random, half);
        s.u(out.has_value()); kinds[0] += out.has_value(); if (out) { s.r(out->x); s.r(out->y); } s.u(random.state());
    }
    return s.h;
}

static uint64_t shots() {
    Sum s;
    world::SpatialWorld world;
    if (chance(80)) world.add({9, {{-200_fx, -12_fx, -200_fx}, {200_fx, -9_fx, 200_fx}}});
    for (int i = int(in(0, 5)); i > 0; --i) { const Vec3 low = point(8), size = point(3); world.add({uint32_t(i), {low, low + Vec3{fxAbs(size.x), fxAbs(size.y), fxAbs(size.z)}}}); }
    ProjectileConfig c;
    if (chance(60)) { c.gravity = num(chance(3) ? -1 : 0, 40); const int thin = chance(3) ? 1 : 8; c.radius = num(0, 1) / thin; c.retention = num(0, 1); }
    c.lifetime = uint32_t(in(chance(3) ? 0 : 1, 80)); c.maxBounces = uint32_t(in(0, chance(3) ? 40 : 4));
    ProjectileState p; p.position = point(8); p.velocity = point(chance(5) ? 1200 : 25);
    if (chance(5)) p.position.y = num(99990, 100001);
    if (chance(5)) p.age = uint32_t(in(0, 90));
    const Real dt = chance(5) ? num(-1, 2) : Real::fromRatio(1, in(chance(10) ? 1 : 20, 60));
    for (int i = 0; i < 40; ++i) {
        const auto step = stepProjectile(c, p, world, dt);
        s.u(step.accepted); s.u(step.impact.has_value());
        if (step.impact) { s.u(step.impact->collider); s.p(step.impact->point); s.p(step.impact->normal); s.u(step.impact->bounced); ++kinds[step.impact->bounced ? 1 : 2]; }
        s.p(p.position); s.p(p.velocity); s.u(p.age); s.u(p.bounces); s.u(p.alive);
    }
    return s.h;
}

static uint64_t pedals() {
    Sum s;
    const auto see = [&](const VehicleInput& i) { s.r(i.throttle); s.r(i.brake); s.r(i.steer); s.r(i.pitch); s.r(i.roll); s.r(i.yaw); s.u(i.handbrake); };
    for (int i = 0; i < 10; ++i) {
        DriveAxes a; a.forward = num(-2, 2); a.right = num(-2, 2); a.pitch = num(-1, 1); a.handbrake = chance(50);
        see(vehicleInputFromAxes(a));
        VehicleState car; car.yaw = num(-2, 2); car.velocity = point(6);
        DriveScreenStick stick; stick.angle = num(-2, 2); stick.magnitude = chance(30) ? Real{} : num(0, 1); stick.handbrake = chance(50);
        see(vehicleInputFromStick(chance(50) ? DriveStick::Tank : DriveStick::Steer, stick, car));
    }
    return s.h;
}

static uint64_t stocks() {
    using namespace systems;
    Sum s;
    const auto amounts = [&] { Quantities q; for (int k = int(in(chance(5) ? 0 : 1, 3)); k > 0; --k) { const int64_t thing = in(chance(3) ? 0 : 1, 4), many = in(chance(3) ? 0 : 1, 9); q[thing] = many; } return q; };
    Quantities stock; for (int i = 1; i <= 4; ++i) if (chance(90)) stock[i] = in(0, 30);
    ReservationBook book;
    if (chance(20)) { const int64_t owner = in(1, 3); const int64_t ticket = in(1, 6); const Quantities kept = amounts(); book.tickets[ticket] = {owner, kept}; }
    for (int i = 0; i < 30; ++i) {
        const int64_t ticket = in(chance(3) ? 0 : 1, 6), owner = in(chance(3) ? 0 : 1, 3);
        const auto old = book.tickets.find(ticket);
        const auto asked = old != book.tickets.end() && chance(30) ? old->second.amounts : amounts();
        const int what = int(in(0, 5));
        ReserveResult r = ReserveResult::Ok;
        if (what < 3) { s.u(canReserve(book, stock, asked)); r = reserve(book, stock, ticket, owner, asked); }
        else if (what == 3) r = release(book, ticket, owner);
        else r = commit(book, stock, ticket, owner);
        s.u(uint64_t(r)); ++kinds[3 + int(r)];
        for (auto [k, v] : stock) { s.u(uint64_t(k)); s.u(uint64_t(v)); }
        for (const auto& [k, t] : book.tickets) { s.u(uint64_t(k)); s.u(uint64_t(t.owner)); for (auto [a, b] : t.amounts) { s.u(uint64_t(a)); s.u(uint64_t(b)); } }
    }
    return s.h;
}

static uint64_t minds() {
    Sum s;
    {
        using namespace systems;
        PerceptionMemory memory; MemoryConfig c; c.capacity = size_t(in(chance(5) ? 0 : 1, 6)); c.lifetime = uint64_t(in(0, 12));
        for (int i = 0; i < 40; ++i) {
            const uint64_t now = uint64_t(i);
            Observation o; o.entity = in(chance(3) ? 0 : 1, 9); o.x = in(-9, 9); o.y = in(-9, 9); o.z = in(-9, 9); o.threat = in(chance(3) ? -1 : 0, 5); o.seenAt = chance(5) ? now + 3 : now - uint64_t(in(0, std::min(i, 5)));
            const bool kept = observe(memory, c, o); s.u(kept); kinds[9] += kept;
            if (chance(20)) s.u(expire(memory, c, now));
            const auto worst = highestThreat(memory, now, c); s.u(worst ? uint64_t(worst->entity) : 0);
            for (const auto& [k, v] : memory.known) { s.u(uint64_t(k)); s.u(uint64_t(v.x)); s.u(uint64_t(v.threat)); s.u(v.seenAt); }
        }
    }
    {
        std::vector<mechanics::PerceivedTarget> list(size_t(in(0, 9)));
        std::vector<int64_t> ids{1, 2, 3, 4, 5, 6, 7, 8, 9}; std::shuffle(ids.begin(), ids.end(), rng);
        for (size_t i = 0; i < list.size(); ++i) { auto& p = list[i]; p.observer = in(1, 2); p.target = chance(10) ? 0 : ids[i]; p.level = Awareness(in(0, 3)); p.visibleNow = chance(60); p.lastKnown = point(9); }
        bots::PerceptionFilter f; if (chance(50)) { f.rememberFrom = Awareness(in(0, 3)); f.engageFrom = Awareness(in(0, 3)); }
        const auto out = bots::perceivedFromSenses(std::span<const mechanics::PerceivedTarget>(list), 1, [&](int64_t id) -> std::optional<bots::TargetFacts> {
            s.u(uint64_t(id));
            if (id % 4 == 0) return {};
            bots::TargetFacts t; t.team = id % 3; t.position = {Real::fromInt(int(id)), {}, {}}; t.healthMilli = id * 100; t.guarding = id % 2 != 0; return t;
        }, f);
        for (const auto& t : out) { s.u(uint64_t(t.id)); s.u(uint64_t(t.team)); s.u(t.visible); s.p(t.position); s.u(uint64_t(t.healthMilli)); s.u(t.guarding); ++kinds[10]; }
    }
    return s.h;
}

static uint64_t actions() {
    using namespace systems;
    Sum s;
    std::vector<ActionStage> plan(size_t(in(0, 5)));
    for (auto& p : plan) { p.action = in(chance(2) ? 0 : 1, 9); p.minimumTicks = uint64_t(in(0, 4)); p.timeoutTicks = chance(50) ? 0 : p.minimumTicks + uint64_t(in(chance(5) && p.minimumTicks ? -1 : 0, 6)); }
    SequenceState state;
    uint64_t tick = uint64_t(in(0, 3));
    for (int i = 0; i < 40; ++i) {
        const auto say = [&](int what, int64_t action) { s.u(uint64_t(what)); s.u(uint64_t(action)); };
        const int start = int(in(0, 99)), how = int(in(0, 99));
        s.u(advanceSequence(plan, state, tick, [&](int64_t a) { say(1, a); return start < 95; }, [&](int64_t a) { say(2, a); return how < 60 ? StageResult::Pending : how < 98 ? StageResult::Complete : StageResult::Failed; },
                            [&](int64_t a, bool done) { say(done ? 3 : 4, a); }));
        s.u(state.stage); s.u(state.started); s.u(state.lastTick); s.u(state.hasTick); s.u(uint64_t(state.phase));
        tick += uint64_t(in(chance(5) ? 0 : 1, 2));
        if (chance(1)) s.u(cancelSequence(std::span<const ActionStage>(plan), state, [&](int64_t a, bool) { say(5, a); }));
    }
    ++kinds[11 + int(state.phase)];
    std::vector<Interaction> menu(size_t(in(0, 8)));
    int64_t id = 0;
    for (auto& m : menu) { id += in(chance(3) ? 0 : 1, 3); m.id = id; m.priority = in(0, 3); m.targetTags = {uint64_t(in(0, 3)), uint64_t(in(0, 7)), chance(60) ? 0 : uint64_t(in(0, 7))}; }
    std::shuffle(menu.begin(), menu.end(), rng);
    for (const auto& o : interactions(std::span<const Interaction>(menu), uint64_t(in(0, 7)), [&](int64_t which) { s.u(uint64_t(which)); return gameplay::Decision{}; })) s.u(uint64_t(o.id));
    return s.h;
}

static uint64_t treaties() {
    Sum s;
    DiplomacyConfig c; if (chance(30)) { c.sharedEnemyBonus = in(-1100, 1100); c.warRelation = in(-1100, 1000); } if (chance(20)) c.rules.erase(Treaty(in(1, 5)));
    DiplomacyState d; for (int i = int(in(2, 6)); i > 0; --i) d.factions.insert(in(chance(1) ? 0 : 1, 6));
    std::map<int64_t, FactionFacts> facts;
    for (auto f : d.factions) if (chance(97)) { FactionFacts x; x.id = chance(1) ? 9 : f; x.military = in(chance(1) ? -1 : 0, 900); x.ai = chance(95); facts[f] = x; }
    for (auto a : d.factions) for (auto b : d.factions) if (a < b && chance(60)) {
        auto& p = d.pairs[{a, b}];
        for (int k = int(in(0, 3)); k > 0; --k) { Modifier m; m.key = in(0, 9); m.value = in(-400, 500); p.modifiers.push_back(m); if (chance(1)) p.modifiers.back().value = 1000001; }
        for (int k = int(in(0, 2)); k > 0; --k) p.treaties[Treaty(in(0, 6))] = uint32_t(in(0, 9));
    }
    const auto one = [&] { return chance(5) ? in(1, 6) : *std::next(d.factions.begin(), in(0, int64_t(d.factions.size()) - 1)); };
    const int64_t from = one(), to = one();
    const int64_t least = chance(50) ? 0 : 60;
    const int32_t first = int32_t(in(chance(3) ? -1 : 0, least)), second = int32_t(in(0, least));
    std::vector<AiTreatyOffer> offers(size_t(in(0, 5)));
    uint64_t id = 0;
    for (auto& o : offers) { id += uint64_t(in(chance(2) ? 0 : 1, 4)); o.id = id; o.from = chance(1) ? to : from; o.to = to; const int low = chance(3) ? 0 : 1, high = chance(3) ? 6 : 5; o.treaty = Treaty(in(low, high)); }
    std::shuffle(offers.begin(), offers.end(), rng);
    const size_t budget = size_t(in(chance(5) ? 0 : 10, 40));
    const auto out = quoteAiTreaties(d, c, facts, from, to, first, second, std::span<const AiTreatyOffer>(offers), budget, [&](const AiTreatyOffer& o) { s.u(o.id); return o.id % 5 != 0; });
    s.u(out.has_value()); kinds[16] += out.has_value();
    if (out) {
        for (const auto& p : out->parties) { s.u(p.id); s.u(uint64_t(p.minimumUtility)); }
        for (const auto& o : out->offers) { s.u(o.id); for (const auto& u : o.utilities) { s.u(u.party); s.u(uint64_t(u.value)); } ++kinds[17]; }
    }
    return s.h;
}

static uint64_t rests() {
    Sum s;
    WavePacingState w; const int low = chance(3) ? 0 : 1, high = chance(3) ? 40000 : 100; w.maxRestTicks = uint32_t(in(low, high));
    if (chance(5)) { const size_t at = size_t(in(0, 255)); const WaveRestWindow window{uint32_t(in(0, 5)), uint32_t(in(0, 200))}; w.rests[at] = window; }
    uint32_t tick = uint32_t(chance(5) ? 4294967200u : 0);
    for (int i = 0; i < 40; ++i) {
        const auto who = uint8_t(chance(80) ? in(1, 4) : in(0, 255));
        const auto ticks = uint32_t(in(0, int64_t(w.maxRestTicks) + (chance(5) ? 3 : 0)));
        const bool rests = beginWaveRest(w, who, tick, ticks); s.u(rests); kinds[18] += rests;
        s.u(validWavePacing(w)); s.u(w.rests[who].start); s.u(w.rests[who].until); s.u(waveRestActive(w, who, tick)); s.u(waveRestPendingOrActive(w, who, tick));
        tick += uint32_t(in(0, 9));
    }
    return s.h;
}

template <class S> static uint64_t magnets() {
    using namespace polaris;
    Sum s;
    const auto magnet = [&] { BasicMagnet<S> m; m.pole = Pole(in(-1, 1)); m.susceptibility = num<S>(chance(2) ? -1 : 0, 1); m.radiusM = chance(3) ? S{} : num<S>(0, 9) + S::fromRatio(1, 100); const int low = chance(2) ? -1 : 0, high = chance(10) ? 1000001 : 500; m.maxForceN = num<S>(low, high) + S::fromRatio(1, 100); return m; };
    for (int i = 0; i < 20; ++i) {
        const auto a = magnet(), b = magnet();
        const int64_t far = chance(3) ? 100000000 : 4;
        const S x = num<S>(-far, far), y = num<S>(-far, far), z = num<S>(-4, 4);
        s.u(valid(a)); s.u(valid(b));
        const auto p = polaris::detail::prepare(a, b, {x, y, z});
        s.p(p.delta); s.r(p.radius); s.r(p.signedLimit); s.r(p.responseA); s.r(p.responseB);
        const auto f = force(a, b, {x, y, z}); s.p(f); kinds[19] += f.x != S{};
    }
    return s.h;
}

int main(int argc, char** argv) {
    constexpr int count = 10;
    const char* names[count] = {"arms", "shots", "pedals", "stocks", "minds", "actions", "treaties", "rests", "magnets", "magnets_f"};
    uint64_t (*parts[count])() = {arms, shots, pedals, stocks, minds, actions, treaties, rests, magnets<Fixed>, magnets<FloatReal>};
    const bool print = argc > 1;
    const uint64_t seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 1;
    const int cases = argc > 3 ? std::atoi(argv[3]) : 300;
    const uint64_t wanted[2][count] = {{0xd6dc051c067cb2fa, 0xbd0e1ef49edc235c, 0x88c0f26aae1a7cc4, 0xd599ccb1eb933aaf, 0xb74fa0b53365fd8c, 0x63b29f843a56c336, 0x73bb76c05762aa48, 0xbb4ede681b494efb, 0xe5a1c654905211df, 0x4ef951a2b843b6e4},
                                       {0x9c5f8723b329d2ed, 0x9612ab871e772253, 0xce23093e9f33a406, 0xd599ccb1eb933aaf, 0xb74fa0b53365fd8c, 0x63b29f843a56c336, 0x73bb76c05762aa48, 0xbb4ede681b494efb, 0xe5a1c654905211df, 0x4ef951a2b843b6e4}};
    int bad = 0;
    for (int k = 0; k < count; ++k) {
        rng.seed(seed * 1000 + uint64_t(k));
        Sum s;
        for (int i = 0; i < cases; ++i) s.u(parts[k]());
        if (print) printf("%s %016llx ", names[k], (unsigned long long)s.h);
        else if (s.h != wanted[kDeterministicSimulation ? 0 : 1][k]) { printf("%s: %016llx\n", names[k], (unsigned long long)s.h); bad = 1; }
    }
    if (print) for (int n : kinds) printf("%d ", n);
    printf(print ? "\n" : bad ? "mechanics_kit FAILED\n" : "mechanics_kit ok\n");
    return bad;
}

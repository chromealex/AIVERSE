// Statuses, boss schedules, bosses and mobs over status_rules.fdg, boss_schedule.fdg, boss_brain.fdg and mobs.fdg. The digests come from the
// C++ that they took the place of.
#include "engine/mechanics/BossEncounter.h"
#include "engine/mechanics/BossSchedule.h"
#include "engine/mechanics/MobBehaviour.h"
#include "engine/mechanics/StatusEffects.h"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>

using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
long steps = 0, refused = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
bool once(int64_t in) { return pick(1, in) == 1; }
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec2 point(int64_t reach) {
    const auto x = part(-reach, reach), y = part(-reach, reach);
    return {x, y};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(std::bit_cast<uint64_t>(v)); }
void add(Vec2 v) { add(v.x); add(v.y); }
void add(const std::string& s) { for (const char c : s) add(uint64_t(uint8_t(c))); }
void add(const Random& r) { add(r.state()); add(r.inc()); }

void add(const StatusViewEvent& e) { for (const uint64_t v : {uint64_t(e.kind), e.serial, uint64_t(e.def), uint64_t(e.status), uint64_t(e.anchor), uint64_t(e.expires)}) add(v); }
void add(const StatusActorState& s) {
    for (const auto& x : s.active) for (const uint64_t v : {x.serial, uint64_t(x.def), uint64_t(x.source), uint64_t(x.applied), uint64_t(x.expires), uint64_t(x.nextTick)}) add(v);
    for (const uint64_t v : {uint64_t(s.immuneKinds), uint64_t(s.immuneDefs.size()), s.nextSerial, uint64_t(s.lastTick), uint64_t(s.initialized)}) add(v);
}
void statuses() {
    StatusSet defs;
    const auto many = pick(1, 8);
    for (int64_t i = 1; i <= many; ++i) {
        StatusEffectDef d;
        d.id = once(400) ? 0 : i;
        d.kind = StatusKind(pick(0, once(500) ? 4 : 3));
        d.duration = uint32_t(once(600) ? 0 : pick(1, 40));
        d.tickInterval = uint32_t(pick(1, 12));
        d.maxStacks = uint32_t(once(500) ? 65 : pick(1, 4));
        d.speedMilli = pick(0, once(500) ? 1001 : 1000);
        d.damagePerTick = d.kind == StatusKind::Burn || once(500) ? pick(0, 50) : 0;
        d.stacking = StatusStacking(pick(0, 2));
        d.anchor = StatusAnchor(pick(0, 1));
        defs[i] = d;
        add(uint64_t(valid(d)));
        const auto text = gameStatusRules(d, uint32_t(pick(once(20) ? 0 : 1, 60)));
        add(text.status);
        add(text.duration);
    }
    add(uint64_t(valid(defs)));
    StatusActorState s;
    if (once(3)) add(uint64_t(setStatusImmunity(s, uint32_t(pick(0, 16)), {pick(1, 8), pick(0, 8)})));
    uint32_t tick = once(20) ? 4294967200u : uint32_t(pick(0, 100));
    for (int i = 0; i < 60; ++i) {
        for (auto n = pick(0, 3); n > 0; --n) {
            const auto r = applyStatus(defs, s, tick - uint32_t(once(30)), pick(once(30) ? 0 : 1, many), pick(once(50) ? -1 : 0, 9));
            add(uint64_t(r.result));
            add(r.serial);
            if (r.view) add(*r.view);
            ++steps;
        }
        if (once(200) && !s.active.empty()) s.active[0].def = 99;
        const auto out = stepStatuses(defs, s, tick);
        add(uint64_t(out.has_value()));
        ++steps;
        if (!out) ++refused;
        else {
            for (const uint64_t v : {uint64_t(out->speedMilli), uint64_t(out->stunned), uint64_t(out->rooted)}) add(v);
            for (const auto& d : out->damage) for (const uint64_t v : {d.serial, uint64_t(d.def), uint64_t(d.source), uint64_t(d.amount)}) add(v);
            for (const auto& e : out->events) add(e);
        }
        add(s);
        if (once(40)) for (const auto& e : clearStatuses(defs, s)) add(e);
        tick += uint32_t(once(30) ? 0 : pick(1, once(6) ? 20 : 3));
    }
}

void add(const ScheduleState& s) {
    for (const uint64_t v : {uint64_t(s.next), uint64_t(s.lastTick), uint64_t(s.initialized), uint64_t(s.rotation.seenMask), uint64_t(s.rotation.last)}) add(v);
    for (const auto v : s.selected) add(uint64_t(v));
    for (const auto& r : s.requests)
        for (const uint64_t v : {uint64_t(r.window), uint64_t(r.participant), uint64_t(r.boss), uint64_t(r.entity), uint64_t(r.spawnedAt), uint64_t(r.breatherUntil), uint64_t(r.spawned), uint64_t(r.defeated), uint64_t(r.cancelled)}) add(v);
}
void schedules() {
    ScheduleDef d;
    d.personal = once(2);
    d.rotation = once(2);
    d.archetypes = uint8_t(pick(once(20) ? 0 : 1, once(60) ? 9 : 4));
    uint32_t start = 0;
    for (auto n = pick(0, 8), i = int64_t(1); i <= n; ++i) {
        EncounterWindowDef w;
        w.id = once(200) ? 1 : i;
        w.start = start += uint32_t(pick(0, 30));
        w.end = w.start + uint32_t(once(200) ? 0 : pick(1, 50));
        w.breather = uint32_t(pick(0, 40));
        w.excludePrevious = once(2);
        w.pauseWaves = !once(3);
        for (auto k = pick(once(200) ? 0 : 1, 5); k > 0; --k) w.variants.push_back({pick(once(300) ? 0 : 1, 6), uint32_t(pick(once(300) ? 0 : 1, 100)), uint8_t(pick(0, d.archetypes))});
        d.windows.push_back(w);
    }
    add(uint64_t(valid(d)));
    ScheduleState s;
    s.rotation = {uint8_t(pick(0, 15)), uint8_t(pick(0, 4))};
    for (uint8_t a = 0; a < 5; ++a) {
        add(uint64_t(rotationAllows(d, s.rotation, a)));
        auto r = s.rotation;
        rotationRecord(d, r, a);
        add(uint64_t(r.seenMask) * 256 + r.last);
    }
    Random rng(state, uint64_t(pick(1, 1000)));
    for (const auto& w : d.windows) { auto r = s.rotation; add(uint64_t(selectBossVariant(d, w, r, pick(0, 6), rng))); add(uint64_t(r.seenMask)); add(rng); }
    std::vector<int64_t> players;
    for (int64_t p = 1; p <= 5; ++p) if (!once(3)) players.push_back(p);
    uint32_t tick = uint32_t(pick(0, 20));
    int64_t entity = 100;
    for (int i = 0; i < 60; ++i) {
        if (once(20) && !players.empty()) { add(uint64_t(cancelBossRequests(s, players.back()))); players.pop_back(); }
        if (once(100)) players.insert(players.begin(), pick(0, 6));
        const auto out = stepSchedule(d, s, tick, players, rng);
        add(uint64_t(out.has_value()));
        ++steps;
        if (!out) ++refused;
        else for (const auto& e : *out) {
            for (const uint64_t v : {uint64_t(e.kind), uint64_t(e.window), uint64_t(e.participant), uint64_t(e.boss)}) add(v);
            if (e.kind == ScheduleEventKind::Pending && once(3)) add(uint64_t(markBossSpawned(s, e.window, e.participant, once(20) ? 0 : ++entity, tick)));
        }
        if (once(4)) add(uint64_t(markBossDefeated(d, s, pick(100, entity), tick)));
        if (once(9)) add(uint64_t(markBossSpawned(s, pick(1, 8), pick(0, 5), ++entity, tick)));
        const auto* r = findRequest(s, pick(1, 8), pick(0, 5));
        add(uint64_t(r ? r - s.requests.data() : -1));
        for (int64_t p = 0; p < 4; ++p) { add(uint64_t(ordinaryWavesAllowed(d, s, tick, p))); add(uint64_t(bossesDefeated(s, p))); }
        add(s);
        add(rng);
        tick += uint32_t(once(40) ? 0 : pick(1, 8));
    }
}

void bosses() {
    TelegraphSet attacks;
    for (int64_t i = 1; i <= 6; ++i) {
        TelegraphDef a;
        a.id = i;
        a.cooldown = uint32_t(pick(0, 60));
        attacks[i] = a;
    }
    BossDef b;
    b.id = once(100) ? 0 : 7;
    for (auto n = pick(once(100) ? 0 : 1, 4), i = int64_t(1); i <= n; ++i) {
        BossPhaseDef p;
        p.id = once(200) ? 1 : i;
        p.hpBelowMilli = i == 1 ? 1000 : pick(0, 1000 - i * 100);
        p.damageMilli = pick(500, 3000);
        p.speedMilli = pick(500, once(300) ? 100001 : 3000);
        p.cooldownMilli = pick(100, 2000);
        p.afterTicks = uint32_t(once(2) ? 0 : pick(1, 400));
        p.globalCooldown = uint32_t(pick(0, 20));
        p.transitionTicks = uint32_t(pick(0, 20));
        p.mode = PatternMode(pick(0, 2));
        for (auto k = pick(0, 5); k > 0; --k) {
            const auto from = part(0, 800), to = once(3) ? Real{} : from + part(once(200) ? -900 : 0, 2000);
            p.pattern.push_back({pick(1, once(300) ? 7 : 6), once(2) ? 0 : pick(1, 6), from, to, uint32_t(pick(once(200) ? 0 : 1, 90))});
        }
        for (auto k = pick(0, 3); k > 0; --k) {
            const auto from = part(0, 300), to = from + part(once(200) ? -400 : 0, 500);
            p.adds.push_back({pick(once(300) ? 0 : 1, 9), uint32_t(pick(once(300) ? 0 : 1, 6)), uint32_t(pick(0, 8)), uint32_t(once(2) ? 0 : pick(1, 60)), from, to});
        }
        add(uint64_t(valid(p, attacks, i == 1)));
        b.phases.push_back(p);
    }
    b.enrage = {uint32_t(once(2) ? 0 : pick(1, 500)), once(2) ? 0 : pick(1, 1000), pick(500, 3000), pick(500, 3000), pick(100, 2000)};
    add(uint64_t(valid(b, attacks)));
    const BossSet all{{b.id, b}};
    BossState s;
    s.boss = once(200) ? 8 : b.id;
    Random rng(state, uint64_t(pick(1, 1000)));
    uint32_t tick = once(20) ? 4294966000u : uint32_t(pick(0, 100));
    int64_t hp = 1000;
    const int64_t most = once(100) ? 900 : 1000;
    uint32_t busy = 0;
    std::vector<uint32_t> alive(size_t(pick(0, 3)));
    for (int i = 0; i < 120; ++i) {
        for (auto& v : alive) v = uint32_t(pick(0, 9));
        BossInput in;
        in.hp = hp;
        in.maxHp = most;
        if (!once(6)) in.targetDistance = part(once(300) ? -5 : 0, 2500);
        in.busy = busy > 0;
        in.aliveAdds = alive;
        const auto out = stepBoss(all, attacks, s, tick, in, rng);
        add(uint64_t(out.has_value()));
        ++steps;
        if (!out) ++refused;
        else {
            for (const uint64_t v : {uint64_t(out->attack), uint64_t(out->damageMilli), uint64_t(out->speedMilli), uint64_t(out->cooldownMilli), uint64_t(out->phase), uint64_t(out->transitioning), uint64_t(bossDamage(*out, 37))}) add(v);
            for (const auto& e : out->events) { for (const uint64_t v : {uint64_t(e.kind), uint64_t(e.value), uint64_t(e.unit), uint64_t(e.count)}) add(v); add(e.minRadius); add(e.maxRadius); }
            if (out->attack) busy = uint32_t(pick(0, 12));
        }
        for (const uint64_t v : {uint64_t(s.boss), uint64_t(s.phase), uint64_t(s.started), uint64_t(s.phaseStarted), uint64_t(s.readyAt), uint64_t(s.lastTick), uint64_t(s.cursor), uint64_t(s.pendingAttack), uint64_t(s.pendingKey), uint64_t(s.busy), uint64_t(s.enraged), uint64_t(s.defeated), uint64_t(s.initialized)}) add(v);
        for (const auto& [k, v] : s.attackReady) { add(uint64_t(k)); add(uint64_t(v)); }
        for (const auto& [k, v] : s.uses) { add(uint64_t(k)); add(uint64_t(v)); }
        for (const auto v : s.addNext) add(uint64_t(v));
        add(rng);
        if (busy) --busy;
        hp -= pick(0, 14);
        tick += uint32_t(once(60) ? 0 : pick(1, 4));
    }
}

void mobs() {
    MobBehaviourConfig c;
    c.aggroRange = part(0, 1200);
    c.loseRange = c.aggroRange + part(once(200) ? -300 : 0, 600);
    c.stopDistance = part(0, 200);
    c.switchMargin = part(0, 200);
    c.wanderMin = part(0, 300);
    c.wanderMax = c.wanderMin + part(0, 500);
    c.arriveRadius = part(once(200) ? 0 : 1, 100);
    c.leashRadius = once(2) ? Real{} : part(300, 1500);
    c.wanderDelay = uint32_t(pick(0, 10));
    c.wanderLegTicks = uint32_t(pick(once(300) ? 0 : 1, 30));
    c.wanderAttempts = uint32_t(pick(1, once(300) ? 33 : 10));
    c.fleeBelowMilli = once(2) ? 0 : pick(0, 600);
    c.fleeRecoverMilli = c.fleeBelowMilli + pick(once(300) ? -1 : 0, 400);
    c.fleeRange = part(100, 1000);
    c.fleeTicks = uint32_t(pick(0, 30));
    c.wander = !once(4);
    c.spacingMilli = pick(once(300) ? 0 : 1, 2000);
    c.correctionMilli = pick(0, 1000);
    c.lookAhead = once(5) ? Real{} : part(0, 200);
    c.maxNeighbours = uint32_t(pick(0, 12));
    add(uint64_t(valid(c)));
    MobSelf self;
    self.id = pick(1, 40);
    self.position = point(800);
    self.home = point(800);
    self.anchor = point(800);
    self.radius = part(0, 80);
    MobState s;
    Random rng(state, uint64_t(pick(1, 1000)));
    uint32_t tick = uint32_t(pick(0, 100));
    std::vector<MobCandidate> seen(size_t(pick(0, 8)));
    std::vector<MobNeighbour> near(size_t(pick(0, 20)));
    const bool down = once(2);
    for (size_t i = 0; i < seen.size(); ++i) seen[i] = {int64_t(down ? 60 - i : 50 + i), point(1200), !once(4), !once(4)};
    for (size_t i = 0; i < near.size(); ++i) { const auto id = int64_t(i + 1); const auto at = once(15) ? self.position : self.position + point(200); near[i] = {id, at, part(0, 80)}; }
    for (int i = 0; i < 60; ++i) {
        for (auto& x : seen) { if (once(3)) x.position = x.position + point(150); if (once(20)) x.targetable = !x.targetable; if (once(20)) x.hostile = !x.hostile; }
        for (auto& x : near) if (once(3)) x.position = self.position + point(200);
        if (once(300) && seen.size() > 1) seen[1].id = seen[0].id;
        self.hpMilli = std::max<int64_t>(0, std::min<int64_t>(1000, self.hpMilli + pick(-150, 100)));
        self.committed = once(8) ? pick(50, 60) : 0;
        self.priority = once(5) ? pick(50, 60) : 0;
        self.movementLocked = once(8);
        const auto out = stepMob(c, s, tick, self, seen, near, rng, [](Vec2 from, Vec2 to) { const auto d = to - from; return d.x + d.y > Real::fromRatio(-1, 2); });
        add(uint64_t(out.has_value()));
        ++steps;
        if (!out) ++refused;
        else {
            for (const uint64_t v : {uint64_t(out->mode), uint64_t(out->target), uint64_t(out->approach), uint64_t(out->switched)}) add(v);
            add(out->desired);
            add(out->goal);
            add(out->correction);
            self.position = self.position + out->desired * Real::fromRatio(1, 2);
        }
        for (const uint64_t v : {uint64_t(s.mode), uint64_t(s.target), uint64_t(s.until), uint64_t(s.lastTick), uint64_t(s.initialized)}) add(v);
        add(s.goal);
        add(s.legFrom);
        add(rng);
        add(swarmCorrection(c, self, point(100), near));
        tick += uint32_t(once(60) ? 0 : pick(1, 4));
    }
}

} // namespace

int main(int argc, char** argv) {
    const uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const int runs = std::atoi(argv[2]);
    const struct { const char* name; void (*run)(); } all[] = {{"statuses", statuses}, {"schedules", schedules}, {"bosses", bosses}, {"mobs", mobs}};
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

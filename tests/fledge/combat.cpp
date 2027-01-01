// Close combat over combat.fdg and telegraph.fdg: blows, whom they hit, guard, poise, the lock on a target and areas that are shown before
// they strike. The digests come from the C++ that they took the place of.
#include "by_order.h"
#include "engine/mechanics/Telegraphs.h"
#include <bit>
#include <cstdio>

using namespace nemi;
using namespace nemi::lib::mechanics;

namespace {

uint64_t state, sum;
int failures = 0;

int64_t pick(int64_t low, int64_t high) {
    state = splitMix64(state);
    return low + int64_t(state % uint64_t(high - low + 1));
}
// In hundredths: from low/100 to high/100.
Real part(int64_t low, int64_t high) { return Real::fromRatio(pick(low, high), 100); }
Vec3 point(int64_t reach, int64_t up) {
    const auto x = part(-reach, reach), y = part(0, up), z = part(-reach, reach);
    return {x, y, z};
}

void add(uint64_t v) { sum = splitMix64(sum ^ v); }
void add(Real v) { add(std::bit_cast<uint64_t>(v)); }

void expect(const char* what, uint64_t fixed, uint64_t floating) {
    const uint64_t want = Real::fromRatio(1, 3) * 3 == Real::fromInt(1) ? floating : fixed;
    if (sum != want) {
        std::printf("%s: 0x%llx, not 0x%llx\n", what, (unsigned long long)sum, (unsigned long long)want);
        ++failures;
    }
    sum = 0;
}

CombatShape shape() {
    CombatShape s;
    s.kind = ShapeKind(pick(0, 2));
    s.a = point(120, 200);
    s.b = point(120, 200);
    if (s.kind == ShapeKind::Box) s.half = {part(1, 90), part(1, 90), part(1, 90)};
    else s.radius = part(1, 60);
    s.yaw = part(-100, 100);
    return s;
}
CombatPose pose(int64_t reach) {
    CombatPose p;
    p.position = point(reach, 0);
    p.yaw = part(-100, 100);
    return p;
}

void shapes() {
    for (int i = 0; i < 3000; ++i) {
        const auto a = toWorld(shape(), pose(80)), b = toWorld(shape(), pose(80));
        add(overlaps(a, b)); add(a.a.x); add(a.b.z); add(b.yaw);
    }
}

AttackSet blows() {
    AttackSet all;
    for (int64_t id = 1; id <= 5; ++id) {
        AttackDef d;
        d.id = id; d.windup = uint32_t(pick(0, 5)); d.active = uint32_t(pick(1, 6)); d.recovery = uint32_t(pick(0, 8));
        d.cancelFrom = uint32_t(pick(0, d.windup + d.active)); d.bufferTicks = uint32_t(pick(0, 12)); d.combos = {pick(1, 5), pick(1, 5)};
        all[id] = d;
    }
    return all;
}
CombatBody body(int64_t id) {
    CombatBody b;
    b.id = id; b.team = pick(0, 3); b.pose = pose(id == 100 ? 20 : 250);
    for (int64_t i = 1, n = pick(1, 3); i <= n; ++i) b.hurtboxes.push_back({i, shape()});
    return b;
}

void fights() {
    for (int round = 0; round < 60; ++round) {
        const auto all = blows();
        HitboxSet boxes;
        for (const auto& [id, d] : all)
            for (int64_t i = 1; i <= 2; ++i) boxes[id].push_back({i, d.windup, uint32_t(pick(d.windup + 1, d.windup + d.active)), shape()});
        const auto me = body(100);
        std::vector<CombatBody> others;
        for (int64_t i = 0; i < 12; ++i) others.push_back(body(round % 2 ? 40 - i : i + 1));
        std::vector<LockCandidate> seen;
        for (const auto& o : others) seen.push_back({o.id, o.pose.position, pick(0, 5) != 0});
        MeleeState blow; GuardState guard; PoiseState poise; LockOnState lock; DodgeState dodge;
        for (uint32_t tick = 1; tick <= 80; ++tick) {
            add(stepMelee(all, blow, tick, pick(0, 3) ? 0 : pick(1, 5), [](int64_t) { return pick(0, 4) != 0; }));
            if (const auto hits = collectMeleeHits(all, boxes, blow, tick, me, others))
                for (const auto& h : *hits) { add(uint64_t(h.target)); add(uint64_t(h.hitbox)); add(uint64_t(h.hurtbox)); }
            else ++failures;
            add(uint64_t(blow.attack)); add(uint64_t(blow.queued)); add(blow.started);
            if (!stepDodge({}, dodge, tick, pick(0, 9) == 0, [] { return true; }) || !stepGuard({}, guard, tick, pick(0, 2) != 0) || !stepPoise({}, poise, tick)) ++failures;
            const auto from = point(200, 0);
            const auto contact = resolveCombatContact({}, dodge, {}, guard, me.pose, from, tick);
            const auto harm = applyPoiseHit({}, poise, tick, pick(0, 30000), contact);
            if (harm) { add(uint64_t(harm->poiseDamage)); add(harm->broke); add(harm->stunUntil); } else ++failures;
            LockCommand command;
            command.toggle = pick(0, 9) == 0; command.switchDirection = int(pick(-1, 1));
            if (const auto held = stepLockOn({}, lock, tick, me.pose, seen, command)) { add(uint64_t(held->target)); add(held->broken); } else ++failures;
        }
    }
}

void areas() {
    for (int round = 0; round < 200; ++round) {
        TelegraphDef d;
        d.id = 1;
        d.area = {AreaShape(round % 4), part(200, 600), part(0, 150), part(3, 50), part(200, 900), part(20, 200)};
        d.anchor = AreaAnchor(pick(0, 1)); d.offset.x = part(-90, 90); d.offset.y = part(-90, 90);
        d.windup = uint32_t(pick(0, 9)); d.active = uint32_t(pick(1, 9)); d.recovery = uint32_t(pick(0, 5)); d.interval = uint32_t(pick(0, d.active));
        d.damage = pick(100, 5000); d.damageMin = pick(0, 100); d.falloff = pick(0, 1); d.oncePerTarget = pick(0, 1); d.trackAim = pick(0, 1);
        d.sweep = d.area.shape == AreaShape::Line && pick(0, 1);
        const TelegraphSet all{{1, d}};
        CasterPose who; who.position.x = part(-300, 300); who.position.y = part(-300, 300); who.yaw = part(-100, 100);
        Vec2 aim; aim.x = part(-900, 900); aim.y = part(-900, 900);
        auto run = beginTelegraph(all, 1, 1, 10, 7, 1, who, aim);
        if (!run) { ++failures; continue; }
        std::vector<TelegraphTarget> targets;
        for (int64_t i = 0; i < 30; ++i) {
            TelegraphTarget t; t.id = round % 2 ? 60 - i : i + 10; t.team = pick(0, 2); t.position.x = part(-900, 900); t.position.y = part(-900, 900); t.radius = part(0, 90);
            targets.push_back(t);
        }
        for (uint32_t tick = 10; run->live && tick < 40; ++tick) {
            aim.x += part(-50, 50);
            const auto step = stepTelegraph(all, *run, tick, who, aim, targets);
            if (!step) { ++failures; break; }
            for (const auto e : step->events) add(uint64_t(e));
            for (const auto& h : step->hits) { add(uint64_t(h.target)); add(uint64_t(h.damage)); add(uint64_t(h.falloffMilli)); }
            add(step->view.pose.yaw); add(step->view.pose.origin.x); add(uint64_t(step->view.progressMilli)); add(uint64_t(step->view.activeMilli));
        }
    }
}

} // namespace

int main() {
    state = 1; shapes(); expect("shapes", BY_ORDER(0x71e9863fe7f3c02a, 0xe33bead0ddab807a), 0xbc9ab9985bae221c);
    state = 2; fights(); expect("fights", 0xc5e6d815e2431e0e, 0xc5e6d815e2431e0e);
    state = 3; areas(); expect("areas", 0xf205992c3e23fb2d, 0xab1c9306f37f7893);
    if (!failures) std::puts("Combat over Fledge: PASS");
    return failures != 0;
}

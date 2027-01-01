// Bunker Wars computer player: per-skill casters (AISkills/AISkill*.cs, AISkillAssistant, AIHeatmap). Each caster
// waits for its slot's delay (profile skillSlotAwait), then aims the player ability with its BW heuristic (fledge/skills.fdg) and
// casts it through kCmdPlayerAbility, like a player clicking. Abilities without a BW caster fall back to the
// engine's smart targeting. Which caster an ability gets: rules ai.bw.skills, else inferred from its effects.
#include "BwAIFledge.h"

namespace nemi::game {

using fledge::detail::BunkerWarsMemory;
using fledge::detail::copiedAs;
using fledge::detail::value;

namespace {
constexpr Real kOne = Real::fromInt(1);

const char* const kSkillNames[] = {
    "None", "Generic", "AverageMorale", "BreakAllMagic", "Downgrade", "FireRing", "FogOfWar", "Freeze", "Hypnosis", "IgnoreDefence",
    "IllusionWave", "IncreaseDefence", "IncreaseMorale", "IncreaseProductionX2", "IncreaseUnitsSpeed", "Invisibility", "Landing", "Lock",
    "Plague", "Rage", "Reverse", "Sabotage", "Shield", "Spy", "Teleport", "WarChains", "GoHome", "Victim", "Panic", "Reaver", "Invulnerability",
    "Slowdown", "BetrayalGarden2", "EnhanceWeapon", "ChickenCoop", "BFG9000", "Fortification"};
static_assert(sizeof(kSkillNames) / sizeof(kSkillNames[0]) == size_t(BwSkill::Count));

// what the ability does, read from its effects (and the payloads its areas / projectiles deliver)
struct Info { Real range{}, duration{}, percent{}, amount{}; int levelDelta = 0; int toType = -1; const EffectDef* first = nullptr; };
void scanEffects(const Rules& R, const std::vector<EffectDef>& effs, Info& in, int depth) {
    for (auto& e : effs) {
        if (!in.first && e.kind != EffectKind::Area && e.kind != EffectKind::Projectile && e.kind != EffectKind::Cast) in.first = &e;
        in.range = fxMax(in.range, e.radius);
        if (e.duration > Real{} && in.duration == Real{}) in.duration = e.duration;
        if (e.percent > Real{} && in.percent == Real{}) in.percent = e.percent;
        if (e.kind == EffectKind::Status && e.status >= 0 && size_t(e.status) < R.statuses.size() &&
            (R.statuses[size_t(e.status)].flags & kStHypnotised) && in.percent == Real{}) in.percent = R.statuses[size_t(e.status)].sendShare;
        if (e.amount != Real{} && in.amount == Real{}) in.amount = e.amount;
        if (e.levelDelta && !in.levelDelta) in.levelDelta = e.levelDelta;
        if (e.toType != 0xFFFF && in.toType < 0) in.toType = e.toType;
        if (e.kind == EffectKind::Area && e.delivery.lifetime > Real{} && in.duration == Real{}) in.duration = e.delivery.lifetime;
        if (e.payload >= 0 && depth < 4 && size_t(e.payload) < R.payloads.size()) scanEffects(R, R.payloads[size_t(e.payload)], in, depth + 1);
    }
}
Info infoOf(BwAI::Ctx& c, int ability) {
    Info in;
    const PlayerAbilityDef& a = c.m.playerAbilityFor(c.sim, c.me(), ability);
    scanEffects(c.R, a.effects, in, 0);
    return in;
}

BwSkill infer(const Rules& R, const PlayerAbilityDef& a) {
    Info in;
    scanEffects(R, a.effects, in, 0);
    if (!in.first) return BwSkill::Generic;
    const EffectDef& e = *in.first;
    switch (e.kind) {
        case EffectKind::GarrisonConvert: return BwSkill::Hypnosis;
        case EffectKind::GarrisonKill: return a.target == TargetKind::Structure ? BwSkill::Plague : BwSkill::FireRing;
        case EffectKind::GarrisonAdd: return BwSkill::Landing;
        case EffectKind::GarrisonPanic: return BwSkill::Panic;
        case EffectKind::Level: return e.levelDelta < 0 ? BwSkill::Downgrade : BwSkill::Generic;
        case EffectKind::Transform: return BwSkill::Fortification;
        case EffectKind::SendBack: return e.mode == 0 ? BwSkill::GoHome : BwSkill::Reverse;
        case EffectKind::Teleport: case EffectKind::TeleportGroup: return BwSkill::Teleport;
        case EffectKind::Clone: return BwSkill::IllusionWave;
        case EffectKind::Dispel: return BwSkill::BreakAllMagic;
        case EffectKind::EqualizeResource: return BwSkill::AverageMorale;
        case EffectKind::Stun: return BwSkill::Freeze;
        case EffectKind::Kill: case EffectKind::Damage: return BwSkill::FireRing;
        case EffectKind::Resource:
            for (uint16_t r : R.perUnitResources) if (e.resource == int(r) && e.amount > Real{}) return BwSkill::IncreaseMorale;
            return BwSkill::Generic;
        case EffectKind::Status: {
            if (e.status < 0 || size_t(e.status) >= R.statuses.size()) return BwSkill::Generic;
            const StatusDef& s = R.statuses[size_t(e.status)];
            if (s.flags & kStHypnotised) return BwSkill::Hypnosis;
            if (s.flags & kStInvulnerable) return BwSkill::Invulnerability;
            if (s.flags & kStStun) return BwSkill::Freeze;
            if (s.flags & kStIgnoreDefense) return BwSkill::IgnoreDefence;
            if (s.flags & kStSpreads) return BwSkill::Plague;
            if (s.flags & kStLock) return BwSkill::Sabotage;
            if (s.flags & kStInvisible) return BwSkill::Invisibility;
            if (s.shield > Real{}) return BwSkill::IncreaseDefence;
            for (auto& m : s.mods) {
                if (m.stat == Stat::ProductionSpeed && m.mul > kOne) return BwSkill::IncreaseProductionX2;
                if (m.stat == Stat::Defense && m.mul > kOne) return BwSkill::IncreaseDefence;
                if (m.stat == Stat::Damage && m.mul > kOne) return BwSkill::Rage;
                if (m.stat == Stat::Speed) return m.mul > kOne ? BwSkill::IncreaseUnitsSpeed : BwSkill::Slowdown;
            }
            return BwSkill::Generic;
        }
        default: return BwSkill::Generic;
    }
}

// BwSpell, BwAim of fledge/skills.fdg
struct Spell { Real range, duration, percent, amount, castTime, towerRange, mapWidth, mapHeight, viewX, viewZ, viewWidth, viewHeight, luckX, luckZ; int32_t skill, levels, role, level, mostMorale, spare; };
struct Aim { Real x, height, z; int32_t point, other; };

struct Caster {
    BwAI::Ctx& c;
    BwAI::Caster& k;
    BwWorld& W() { return c.world(); }

    bool use(Vec3 p, Entity target = kNullEntity) {
        if (!target.valid() && c.m.playerAbilityFor(c.sim, c.me(), k.ability).target == TargetKind::Structure) {   // castPlayerAbility resolves the rest
            const int i = bwAsk(c, BW_CALL(clicked), value(p.x), value(p.z));
            if (i >= 0) target = W().pts[size_t(i)].e;
        }
        return c.m.onScreen(c.sim, p) && c.cast(k.ability, p, target);   // UseSkill: only inside the screen
    }
    bool usePoint(int i) { return i >= 0 && use(W().pts[size_t(i)].pos, W().pts[size_t(i)].e); }

    void gather() {
        switch (k.kind) {   // the others do not look at units
        case BwSkill::AverageMorale: case BwSkill::Downgrade: case BwSkill::FogOfWar: case BwSkill::Hypnosis: case BwSkill::IgnoreDefence:
        case BwSkill::IllusionWave: case BwSkill::IncreaseDefence: case BwSkill::IncreaseMorale: case BwSkill::IncreaseProductionX2:
        case BwSkill::Invulnerability: case BwSkill::Landing: case BwSkill::Panic: case BwSkill::Plague: case BwSkill::Reaver:
        case BwSkill::Sabotage: case BwSkill::Teleport: case BwSkill::Victim: case BwSkill::WarChains: return;
        default: break;
        }
        BwRows& r = c.rowsToFill();
        if (!r.firstUnit.empty()) return;   // another caster has looked at them in this tick
        for (auto& g : W().groups) {
            r.firstUnit.push_back(int32_t(r.units.size()));
            const size_t before = r.units.size();
            r.units.resize(before + g.units.size());
            for (size_t i = 0; i < g.units.size(); ++i) r.units[before + i] = {g.units[i].x, g.units[i].z};
        }
        r.firstUnit.push_back(int32_t(r.units.size()));
    }

    // Good spells on an entity less the bad ones, as the player sees it
    int charms(Entity e, uint8_t owner, uint64_t buff, uint64_t debuff) {
        int count = 0;
        if (auto* st = c.sim.world().tryGet<Statuses>(e))
            for (auto& in : st->list) {
                const uint64_t t = c.R.statuses[in.def].tags;
                count += (t & buff) ? 1 : (t & debuff) ? -1 : 0;
            }
        return c.ally(c.me(), owner) ? count : -count;
    }
    bool aimsAtEnemy(Entity tower) {
        auto& w = c.sim.world();
        auto* cb = w.tryGet<Combat>(tower);
        return cb && w.alive(cb->target) && w.has<Owner>(cb->target) && c.enemy(w.get<Owner>(cb->target).player, c.me());
    }

    std::vector<Aim> aims(const Info& in) {
        BwWorld& w = W();
        const BwAI& ai = c.ai;
        std::vector<int32_t> charmed, marks;
        if (k.kind == BwSkill::BreakAllMagic) {
            uint64_t buff = 0, debuff = 0;
            for (size_t i = 0; i < c.R.tagNames.size(); ++i) { if (c.R.tagNames[i] == "buff") buff |= uint64_t(1) << i; if (c.R.tagNames[i] == "debuff") debuff |= uint64_t(1) << i; }
            if (!(buff | debuff)) return {};   // no spell counts
            for (auto& p : w.pts) marks.push_back(charms(p.e, p.owner, buff, debuff));
            for (auto& g : w.groups) for (Entity e : g.ents) charmed.push_back(charms(e, g.owner, buff, debuff));
        } else if (k.kind == BwSkill::Downgrade) {
            for (auto& p : w.pts) marks.push_back(p.role == BwRole::House ? p.produced : p.kills * 2);
        } else if (k.kind == BwSkill::Reaver) {
            for (auto& p : w.pts) marks.push_back(aimsAtEnemy(p.e));
        }
        gather();
        Random luck = ai.rng_;
        Vec3 middle{}; Vec2 view{Real::fromInt(-2), Real::fromInt(-2)};
        c.m.screenView(c.sim, middle, view);
        Spell s{in.range, in.duration, in.percent, in.amount, c.m.playerAbilityFor(c.sim, c.me(), k.ability).castTime, Real{}, w.mapW, w.mapH, middle.x, middle.z, view.x / 2, view.y / 2, luck.unit(), Real{},
                int32_t(k.kind), in.levelDelta, -1, 0, 0, 0};
        s.luckZ = luck.unit();
        if (in.toType >= 0) {
            const UnitType& type = c.R.types[size_t(in.toType)];
            if (!type.weapons.empty()) s.towerRange = type.weapons[0].range;
            s.role = int32_t(bwRoleOf(c.R, c.cfg, uint16_t(in.toType)));
            s.level = type.level;
        }
        for (uint16_t r : c.R.perUnitResources) s.mostMorale += int(c.R.resources[r].storage.floorInt());
        const bool known = ai.ms_.size() == w.pts.size() && ai.msTimes_.size() == w.pts.size();   // not before the first think
        const std::vector<BwAI::PS> noStates(known ? 0 : w.pts.size());
        const std::vector<BwAI::PSTimes> noTimes(known ? 0 : w.pts.size());
        int32_t drawn = 0;
        auto found = copiedAs<Aim>(bwAsk(c, BW_CALL(aim), value(s), bwList(known ? ai.ms_ : noStates), bwList(known ? ai.msTimes_ : noTimes), bwList(c.rows().units), bwList(c.rows().firstUnit),
                                         bwList(charmed), bwList(marks), fledge::detail::items(std::span(&k.heat, 1)), fledge::detail::items(std::span(&drawn, 1))));
        if (drawn) c.ai.rng_ = luck;
        return found;
    }

    bool tryUse() {
        BwWorld& w = W();
        switch (k.kind) {
        case BwSkill::Lock: case BwSkill::Spy: case BwSkill::None: return false;   // BW: disabled casters
        case BwSkill::IncreaseUnitsSpeed: return false;   // BW AISkillIncreaseUnitsSpeed only adds negative weights: it never fires (kept)
        case BwSkill::EnhanceWeapon: case BwSkill::ChickenCoop: return usePoint(w.pointOf(k.a));
        case BwSkill::BFG9000: {
            const int p = w.pointOf(k.a);
            k.a = kNullEntity;
            return usePoint(p);
        }
        case BwSkill::Generic: {
            const PlayerAbilityDef& a = c.m.playerAbilityFor(c.sim, c.me(), k.ability);
            Vec3 pt; Entity tg;
            return c.m.smartTarget(c.sim, c.me(), a.payload, a.target, a.smart, pt, tg) && use(pt, tg);
        }
        default: break;
        }
        const Info in = infoOf(c, k.ability);
        for (const Aim& a : aims(in)) {
            if (!(a.point >= 0 ? usePoint(a.point) : use({a.x, a.height, a.z}))) continue;
            if (k.kind == BwSkill::IllusionWave) {   // the illusions follow next tick
                k.a = w.pts[size_t(a.point)].e; k.b = w.pts[size_t(a.other)].e;
            } else if (k.kind == BwSkill::Hypnosis) {
                const BwPoint& p = w.pts[size_t(a.point)];
                c.ai.moveTasks_.push_back({p.e, p.owner, Real::fromRatio(1, 5), Real::fromRatio(1, 5), fxMin(in.percent, kOne)});
            } else if (k.kind == BwSkill::Teleport) {
                c.sendPercent(a.point, a.other, kOne);
            }
            return true;
        }
        return false;
    }
};
} // namespace

BwSkill bwSkillByName(const std::string& s) {
    for (size_t i = 0; i < size_t(BwSkill::Count); ++i) if (s == kSkillNames[i]) return BwSkill(i);
    if (s == "IncreaseDefense") return BwSkill::IncreaseDefence;
    return BwSkill::Count;
}
const char* bwSkillName(BwSkill k) { return size_t(k) < size_t(BwSkill::Count) ? kSkillNames[size_t(k)] : "?"; }

void BwImpl::initCasters(Ctx& c) {
    BwAI& ai = c.ai;
    ai.casters_.clear();
    if (c.me() >= game::sideCount<game::SideAbilities>(c.sim.world())) return;
    int slot = 0;
    for (size_t k = 0; k < c.R.playerAbilities.size() && k < game::sideOf<game::SideAbilities>(c.sim.world(), c.me()).list.size(); ++k) {
        if (!game::sideOf<game::SideAbilities>(c.sim.world(), c.me()).list[k].owned) continue;
        const PlayerAbilityDef& a = c.m.playerAbilityFor(c.sim, c.me(), int(k));
        if (a.passive || a.autoEvery > Real{}) continue;
        BwAI::Caster cs;
        cs.ability = int(k); cs.slot = slot++;
        cs.kind = BwSkill::None;
        for (auto& [id, sk] : c.cfg.skills) if (id == int(k)) cs.kind = sk;
        if (cs.kind == BwSkill::None) cs.kind = infer(c.R, a);
        cs.timer = c.prof.skillSlotAwait[std::min(cs.slot, 3)];
        ai.casters_.push_back(cs);
    }
}

// AISkillAssistant.PrepareToSendUnits (BFG9000 aims at the source when the road bends or an enemy point is closer)
void BwImpl::prepareToSend(Ctx& c, int from, int to) {
    for (auto& k : c.ai.casters_) {
        if (k.kind != BwSkill::BFG9000) continue;
        k.a = kNullEntity;
        if (k.timer > Real{} || !c.m.canUsePlayerAbility(c.sim, c.me(), k.ability)) continue;
        if (bwAsk(c, BW_CALL(worth_a_gun), from, to)) k.a = c.world().pts[size_t(from)].e;
    }
}

void BwImpl::skills(Ctx& c) {
    BwAI& ai = c.ai;
    if (ai.casters_.empty() && ai.moveTasks_.empty()) return;
    const BunkerWarsMemory memory;
    BwWorld& W = c.world();
    if (W.players[c.me()].units <= 0) return;   // owner.hasAnyUnits
    // OnGroupStarted: new groups since the last tick (EnhanceWeapon / ChickenCoop candidates)
    for (auto& k : ai.casters_) {
        if (k.kind != BwSkill::EnhanceWeapon && k.kind != BwSkill::ChickenCoop) continue;
        int32_t best[2] = {k.n, -1};
        bwAsk(c, BW_CALL(started), int32_t(k.kind), int32_t(ai.lastGroupId_), fledge::detail::items(std::span(best)));
        if (best[1] >= 0) { k.n = best[0]; k.a = W.pts[size_t(best[1])].e; }
    }
    for (auto& g : W.groups) if (g.from >= 0) ai.lastGroupId_ = std::max(ai.lastGroupId_, g.id);
    // Update: follow-ups (AISkillHypnosis.MoveUnitsTask: the hypnotised garrison is sent where it hurts its owner)
    for (auto& t : ai.moveTasks_) {
        t.timer -= c.dt;
        if (t.timer > Real{}) continue;
        const int s = W.pointOf(t.from);
        if (s < 0 || W.pts[size_t(s)].owner != t.owner) { t.timer = Real::fromInt(-1000); continue; }   // the point changed hands
        bool hyp = false;   // the hypnosis is still on (cast resolved, not used yet)
        if (auto* st = c.sim.world().tryGet<Statuses>(t.from))
            for (auto& in : st->list) if ((c.R.statuses[in.def].flags & kStHypnotised) && in.owner == c.me() && in.until > c.sim.tick()) hyp = true;
        if (!hyp) { t.timer = Real::fromInt(-1000); continue; }
        const int count = int((Real::fromInt(W.pts[size_t(s)].value) * t.percent).floorInt());
        const int to = bwAsk(c, BW_CALL(lead_away), bwList(ai.routes_.geo), s, int32_t(t.owner), count, value(c.px(200)));   // at least 200 px away
        if (to < 0) { t.timer = t.duration; continue; }
        c.sendPercent(s, to, t.percent);
        t.timer = Real::fromInt(-1000);
    }
    ai.moveTasks_.erase(std::remove_if(ai.moveTasks_.begin(), ai.moveTasks_.end(), [](const BwAI::MoveTask& t) { return t.timer <= Real::fromInt(-1000); }), ai.moveTasks_.end());
    for (auto& k : ai.casters_)
        if (k.kind == BwSkill::IllusionWave && k.a.valid()) {
            const int s = W.pointOf(k.a), t = W.pointOf(k.b);
            if (s >= 0 && t >= 0 && W.pts[size_t(s)].owner == c.me()) c.sendPercent(s, t, kOne);
            k.a = k.b = kNullEntity;
        }
    // UpdateTick (BW walks the slots backwards)
    for (int i = int(ai.casters_.size()) - 1; i >= 0; --i) {
        BwAI::Caster& k = ai.casters_[size_t(i)];
        const bool candidate = k.kind == BwSkill::EnhanceWeapon || k.kind == BwSkill::ChickenCoop;
        if (!c.m.canUsePlayerAbility(c.sim, c.me(), k.ability)) {
            k.heat = Real{};
        } else {
            k.timer -= c.dt;
            if (k.timer <= Real{}) {
                k.timer = Real{};
                Caster cs{c, k};
                if (cs.tryUse()) k.timer = c.prof.skillSlotAwait[std::min(k.slot, 3)];
            }
        }
        if (candidate) { k.a = kNullEntity; k.n = 0; }
    }
}

} // namespace nemi::game

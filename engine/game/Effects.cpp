#include "engine/game/MapZone.h"
#include "engine/game/fledge/MatchSession.h"
#include "ProjectileEvents.h"
// Effect engine: applies payloads (lists of effects) with target filters and shapes, runs statuses
// (DoT/HoT, shields, flags, stacking, expiry with reverts and follow-up payloads), ground areas
// (delayed strikes, fields, moving hazards, mines, portals, reveals, soul traps), ability projectiles
// (homing / ballistic / colliding) and chains. Garrison, group and player effects: Skills.cpp.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
constexpr int kMaxDepth = 8;
uint32_t fxTicks(Real s, uint32_t rate) { return s <= Real{} ? 0 : uint32_t((s * int64_t(rate)).toInt()); }
} // namespace

const AbilityDef& GameCore::abilityFor(Simulation& sim, Entity e, int index) const {
    World& w = sim.world();
    const AbilityDef& base = rules_->types[w.get<Unit>(e).type].abilities[size_t(index)];
    int level = 1;
    if (auto* h = w.tryGet<Hero>(e)) level = rules_->heroes.skills ? std::max<int>(1, h->skill[index & 7]) : h->level;   // learned skill level
    if (level >= 2 && !base.levels.empty()) return base.levels[size_t(std::min<int>(level - 2, int(base.levels.size()) - 1))];
    return base;
}

uint32_t GameCore::statusFlags(Simulation& sim, Entity e) const {
    const World& w = sim.world();   // const reads: also called from worker lanes (sysTargeting)
    uint32_t f = 0;
    if (auto* st = w.tryGetConst<Statuses>(e)) f = st->flags;
    if (auto* b = w.tryGetConst<Buffs>(e); b && b->stunUntil > sim.tick()) f |= kStStun;
    return f;
}

bool GameCore::isStunned(Simulation& sim, Entity e) const { return (statusFlags(sim, e) & kStStun) != 0; }

// ================================================================= targets

bool GameCore::filterOk(Simulation& sim, const TargetFilter& f, Entity e, uint8_t owner, Entity caster) const {
    World& w = sim.world();
    auto* u = w.tryGet<Unit>(e);
    if (!u || u->hp <= Real{} || (u->flags & kUnitOffMap)) return false;
    const UnitType& t = rules_->types[u->type];
    const uint8_t so = w.get<Owner>(e).player;
    const bool self = e == caster;
    const bool enemy = hostile(sim, owner, so);
    const bool ally = !enemy && so != 0 && (so == owner || (owner != 0 && so != kHostileNeutral && owner != kHostileNeutral && sim.allied(so, owner)));
    if (!((self && f.self) || (enemy && f.enemies) || (ally && f.allies && (!self || f.self || !f.enemies)) || (so == 0 && f.neutral))) return false;
    if (!(t.layer & f.layers) && !(t.structure && (f.layers & kLayerGround))) return false;
    if (t.structure ? !f.structures : !f.units) return false;
    if (f.garrisons && !w.has<Garrison>(e)) return false;
    if (f.inTransit) {
        auto* ord = w.tryGet<Orders>(e);
        if (!w.has<GroupTag>(e) || !ord || ord->queue.empty() || ord->queue.front().type != OrderType::Enter) return false;
    }
    if (!targetTagsMatch(t.tags, f.tags, f.ignoreTags)) return false;
    if (f.type != kNoType && f.type != u->type) return false;
    if (t.level < f.minLevel || t.level > f.maxLevel) return false;
    if (enemy) {
        uint32_t fl = statusFlags(sim, e);
        if ((fl & kStInvisible) && !(fl & kStRevealed) && !(rules_->mech.detection && detected(sim, e, owner))) return false;
    }
    if (rules_->advancedEffects && !self && !t.structure && (statusFlags(sim, e) & kStSkillImmune)) return false;   // ignoreSkillUnitsFilter
    if (!f.area.empty()) {
        int a = triggers_->findArea(f.area);
        if (a < 0 || !mapZone(w, size_t(a)).bounds.contains(w.get<Transform>(e).pos)) return false;
    }
    return true;
}

// ================================================================= statuses

void GameCore::addStatus(Simulation& sim, Entity target, int def, Real duration, const EffectCtx& ctx) {
    World& w = sim.world();
    auto* st = w.tryGet<Statuses>(target);
    if (!st || def < 0) return;
    const StatusDef& d = rules_->statuses[size_t(def)];
    const uint32_t tick = sim.tick();
    const uint32_t until = duration > Real{} ? tick + std::max<uint32_t>(1, fxTicks(duration, sim.tickRate())) : UINT32_MAX;
    if (d.stacking != Stacking::Independent)
        for (auto& in : st->list) {
            if (in.def != def) continue;
            if (d.stacking == Stacking::Keep) return;
            in.until = std::max(in.until, until);
            in.shield = fxMax(in.shield, d.shield * ctx.scale);
            if (d.stacking == Stacking::Stack && in.stacks < d.maxStacks) ++in.stacks;
            return;
        }
    StatusInst in;
    in.def = uint16_t(def);
    in.owner = ctx.owner;
    in.source = ctx.caster;
    in.sourceType = ctx.sourceType;
    in.until = until;
    in.nextTick = tick + std::max<uint32_t>(1, fxTicks(d.tickInterval, sim.tickRate()));
    in.shield = d.shield * ctx.scale;
    st->list.push_back(in);
    st->flags |= d.flags;
    if (d.flags & (kStStun | kStRoot)) stopMoving(sim, target);
    sim.emit({kEvStatusStart, w.get<Owner>(target).player, target, ctx.caster, def, w.get<Transform>(target).pos});
}

void GameCore::addPlayerStatus(Simulation& sim, uint8_t player, int def, Real duration, const EffectCtx& ctx) {
    if (player == 0 || player >= sideEconomySlots(sim.world()) || def < 0) return;
    auto& list = sideEconomy(sim.world(), player).statuses;
    const StatusDef& d = rules_->statuses[size_t(def)];
    const uint32_t until = duration > Real{} ? sim.tick() + std::max<uint32_t>(1, fxTicks(duration, sim.tickRate())) : UINT32_MAX;
    for (auto& in : list)
        if (in.def == def && d.stacking != Stacking::Independent) {
            in.until = std::max(in.until, until);
            if (d.stacking == Stacking::Stack && in.stacks < d.maxStacks) ++in.stacks;
            return;
        }
    StatusInst in;
    in.def = uint16_t(def); in.owner = ctx.owner; in.source = ctx.caster; in.until = until;
    list.push_back(in);
    sideEconomy(sim.world(), player).statusFlags |= d.flags;
    sim.emit({kEvStatusStart, player, kNullEntity, ctx.caster, def, {}});
}

namespace detail {
void changeUnitType(GameCore& m, Simulation& sim, Entity e, uint16_t type) {
    World& w = sim.world();
    GameState& gs = m.state(sim);
    Unit& u = w.get<Unit>(e);
    if (u.type == type) return;
    const UnitType& ot = m.rules().types[u.type];
    const UnitType& nt = m.rules().types[type];
    uint8_t owner = w.get<Owner>(e).player;
    Real frac = u.hp / fxMax(ot.maxHp, Real::fromInt(1));
    if (owner < sideEconomySlots(w) && !sideEconomy(w, owner).typeCountAll.empty()) {
        if (sideEconomy(w, owner).typeCountAll[u.type] > 0) sideEconomy(w, owner).typeCountAll[u.type]--;
        sideEconomy(w, owner).typeCountAll[type]++;
    }
    if (auto* f = w.tryGet<Footprint>(e); f && (f->w != nt.footprintW || f->h != nt.footprintH) && nt.structure) {
        gs.grid.block(f->x, f->y, f->w, f->h, -1);
        GameCore::footprintAt(nt, w.get<Transform>(e).pos, f->x, f->y);
        f->w = nt.footprintW; f->h = nt.footprintH;
        gs.grid.block(f->x, f->y, f->w, f->h, +1);
    }
    u.type = type;
    u.hp = fxMax(Real::fromInt(1), nt.maxHp * frac);
    if (!nt.weapons.empty() && !w.has<Combat>(e)) w.add<Combat>(e, Combat{});
    if ((nt.garrisonMax > 0 || nt.spawnUnit != kNoType) && !w.has<Garrison>(e)) w.add<Garrison>(e);
    if (!nt.abilities.empty() && !w.has<AbilityState>(e)) w.add<AbilityState>(e);
    if ((!nt.produces.empty() || !nt.researches.empty() || !nt.upgrades.empty()) && !w.has<Production>(e)) w.add<Production>(e);
    sim.emit({kEvUpgraded, owner, e, kNullEntity, type, w.get<Transform>(e).pos});
}
} // namespace

// ================================================================= payloads

void GameCore::applyPayload(Simulation& sim, int payload, const EffectCtx& ctx) {
    callMatch(sim, MatchCall::ApplyPayload, MatchArgs().add(int64_t(payload)).add(ctx.caster).add(int64_t(ctx.owner)).add(int64_t(ctx.sourceType)).add(ctx.target)
        .add(ctx.point).add(ctx.origin).add(ctx.scale).add(int64_t(ctx.depth)).add(int64_t(ctx.group)).add(ctx.budgetEnt).add(int64_t(ctx.budgetDef)).add(ctx.areaRadius));
}

// ================================================================= areas

// ================================================================= projectiles

// ================================================================= the system

void GameCore::hashEffects(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    GameState& gs = state(sim);
    w.each<Statuses>([&](Entity e, Statuses& st) {
        if (st.list.empty()) return;
        h.u64(e.packed());
        for (auto& in : st.list) { h.u32(in.def); h.u32(in.until); h.u32(in.stacks); h.fx(in.shield); h.u32(in.owner); h.fx(in.acc); }
    });
    w.each<Area, Transform>([&](Entity e, Area& a, Transform& t) { h.u64(e.packed()); h.v3(t.pos); h.u32(a.nextAt); h.u32(a.endAt); h.i32(a.triggers); });
    w.each<Channel>([&](Entity e, Channel& c) { h.u64(e.packed()); h.u32(c.nextAt); h.u32(c.endAt); });
    w.each<GroupTag>([&](Entity e, GroupTag& g) { h.u64(e.packed()); h.u32(g.id); });
    for (auto& p : sideEconomies(sim.world())) for (auto& in : p.statuses) { h.u32(in.def); h.u32(in.until); h.u32(in.stacks); }
    for (size_t p = 0; p < sideCount<SideAbilities>(w); ++p) for (auto& st : sideOf<SideAbilities>(w, p).list) { h.u32(st.owned); h.u32(st.level); h.u32(st.pendingAt); h.u32(st.stolenUntil); h.u32(st.nextAuto); }
    h.u32(gs.nextGroupId);
    hashSkillObjects(sim, h);
}

} // namespace nemi::game

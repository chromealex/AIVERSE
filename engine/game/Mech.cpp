// agent-mech mechanics, part 1: stances, retreat, transports and garrisoned infantry.
// - Stance: aggressive (default), defensive (chases at most rules.stances.defendRadius from where it
//   stood), hold (never moves on its own), passive (never attacks on its own).
// - Retreat: units run to the nearest own retreatPoint, faster and taking less damage, without fighting.
// - Transport: passengers board (Board order), ride off the map (kUnitInCargo) at the carrier's position,
//   the first `fireFrom` of them shoot from inside, `damagePerCargo` strengthens the carrier's own
//   weapons, they unload one by one, and share `killOnDeath` of the carrier's fate.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
} // namespace

// ================================================================= commands

// ================================================================= transports

namespace {
} // namespace

// ================================================================= retreat / stances

void GameCore::mechStatMod(Simulation& sim, Entity e, Stat s, Real& add, Real& mul) const {
    World& w = sim.world();
    if (rules_->mech.battle()) mechBattleStat(sim, e, s, mul);   // stage 4: morale, fatigue, charge, supply
    if (rules_->mech.turns) mechTurnStat(sim, e, s, mul);
    if (s == Stat::Speed && w.has<Retreating>(e)) mul = mul * rules_->mech.retreatSpeed;
    if (s == Stat::Damage) {
        if (auto* tp = w.tryGet<Transport>(e)) {
            const Real per = rules_->types[w.get<Unit>(e).type].mech.transport.damagePerCargo;
            if (per > Real{}) mul = mul * (kOne + per * int64_t(tp->cargo.size()));
        }
    }
    if (auto* sp = w.tryGet<Suppression>(e); sp && sp->value >= rules_->mech.supSuppressed) {   // suppressed / pinned
        if (s == Stat::Speed) mul = sp->value >= rules_->mech.supPinned ? Real{} : mul * rules_->mech.supSpeed;
        if (s == Stat::AttackSpeed) mul = mul * rules_->mech.supAttack;
    }
    if (rules_->mech.staffing && (s == Stat::ProductionSpeed || s == Stat::GatherRate) && rules_->types[w.get<Unit>(e).type].mech.staff > 0)
        mul = mul * staffFraction(sim, e);
    if (auto* inv = w.tryGet<ItemBag>(e))   // items carried
        for (int16_t it : inv->items) {
            if (it < 0) continue;
            for (auto& pl : rules_->mech.items[size_t(it)].mods) if (pl.stat == s) { add += pl.add; mul = mul * pl.mul; }
        }
    if (s == Stat::Speed) if (auto* fm = w.tryGet<Formation>(e)) {   // a marching formation keeps the pace of its slowest member
        auto* ord = w.tryGet<Orders>(e);
        const Real own = rules_->types[w.get<Unit>(e).type].speed;
        if (ord && !ord->queue.empty() && (ord->queue.front().type == OrderType::Move || ord->queue.front().type == OrderType::AttackMove) && own > Real{})
            for (auto& [g, sp] : w.resource<GameState>()->mech.groupSpeed) if (g == fm->group && sp < own) mul = mul * (sp / own);
    }
    if (auto* v = w.tryGet<Veteran>(e); v && v->level > 1) {
        const MechType& mt = rules_->types[w.get<Unit>(e).type].mech;
        const VeterancyTable& tab = mt.veterancy == 1 ? mt.vetTable : rules_->mech.vet;
        for (auto& pl : tab.perLevel)
            if (pl.stat == s) { add += pl.add * (v->level - 1); for (int k = 1; k < v->level; ++k) mul = mul * pl.mul; }
    }
}

Real GameCore::mechDamageTaken(Simulation& sim, Entity e, Entity source) const {
    World& w = sim.world();
    Real mul = w.has<Retreating>(e) ? rules_->mech.retreatDamageTaken : kOne;
    const UnitType& t = rules_->types[w.get<Unit>(e).type];
    const MechRules& M = rules_->mech;
    // cover: the cell's level, or a structure that gives cover next to it
    if (!M.coverLevels.empty() && !t.structure && (!M.coverTags || (t.tags & M.coverTags))) {
        const GameState& gs = *w.resource<GameState>();
        const Vec3 p = w.get<Transform>(e).pos;
        int x, y; gs.grid.cellXY(p, x, y);
        int lv = 0;
        if (gs.grid.inside(x, y) && size_t(gs.grid.index(x, y)) < gs.mech.cover.size()) lv = gs.mech.cover[size_t(gs.grid.index(x, y))];
        gs.hash.query(p, Real::fromInt(2), [&](Entity s) {
            if (!w.has<Unit>(s)) return;
            const UnitType& st = rules_->types[w.get<Unit>(s).type];
            if (st.mech.givesCover > lv && dist2D(w.get<Transform>(s).pos, p) <= Real::fromRatio(st.footprintW + 3, 2)) lv = st.mech.givesCover;
        });
        if (lv > 0 && size_t(lv) < M.coverLevels.size()) mul = mul * M.coverLevels[size_t(lv)];
    }
    // a charging attacker hits harder on the first blow (stage 4)
    if (rules_->mech.charge && w.alive(source))
        if (auto* sm = w.tryGet<Morale>(source); sm && sm->chargeTick == sim.tick() && sm->chargeTick != 0)
            mul = mul * rules_->types[w.get<Unit>(source).type].mech.chargeBonus;
    // directional armor: hits from the side / rear (by the target's facing)
    if (t.mech.arcs && w.alive(source) && w.has<Transform>(source)) {
        Vec3 d = flat(w.get<Transform>(source).pos - w.get<Transform>(e).pos);
        Real len = d.length();
        if (len > Real{}) {
            const Real c = (d / len).dot(w.get<Unit>(e).facing);   // 1 = from the front
            if (c < -Real::fromRatio(1, 2)) mul = mul * t.mech.arcRear;
            else if (c < Real::fromRatio(1, 2)) mul = mul * t.mech.arcSide;
        }
    }
    return mul;
}

// ================================================================= system

void GameCore::hashMech(Simulation& sim, Hasher& h, Entity e) {
    World& w = sim.world();
    if (auto* st = w.tryGet<Stance>(e)) { h.u32(0x57A1); h.u32(st->mode); h.v3(st->home); }
    if (auto* rt = w.tryGet<Retreating>(e)) { h.u32(0x4E7E); h.u64(rt->to.packed()); }
    if (auto* tp = w.tryGet<Transport>(e)) { h.u32(0x7A45); h.u32(uint32_t(tp->cargo.size())); h.u32(uint32_t(tp->used)); h.u32(tp->unloading); }
    if (auto* b = w.tryGet<Boarded>(e)) { h.u32(0xB0A7); h.u64(b->carrier.packed()); h.u32(b->fires); }
    if (auto* v = w.tryGet<Veteran>(e)) { h.u32(0x7E7E); h.i32(v->level); h.fx(v->xp); }
    if (auto* rp = w.tryGet<RallyPath>(e)) { h.u32(0x9A11); h.u32(uint32_t(rp->points.size())); }
    if (auto* fm = w.tryGet<Formation>(e)) { h.u32(0xF0A3); h.u32(fm->group); h.v3(fm->offset); }
    if (auto* am = w.tryGet<Ammo>(e)) { h.u32(0xA330); for (int k = 0; k < 4; ++k) h.i32(am->left[k]); }
    if (auto* tr = w.tryGet<Trader>(e)) { h.u32(0x7DE4); h.u64(tr->dest.packed()); h.u32(tr->loaded); }
    if (auto* inv = w.tryGet<ItemBag>(e)) { h.u32(0x1A7E); for (size_t k = 0; k < inv->items.size(); ++k) { h.i32(inv->items[k]); h.i32(inv->charges[k]); } }
    if (auto* mg = w.tryGet<Merging>(e)) { h.u32(0x3E26); h.u64(mg->partner.packed()); }
    if (auto* sp = w.tryGet<Suppression>(e)) { h.u32(0x5A99); h.fx(sp->value); }
    if (auto* bl = w.tryGet<BridgeLaid>(e); bl && !bl->laid) h.u32(0x10CC);   // locked gate
    if (auto* al = w.tryGet<Altitude>(e)) { h.u32(0xA171); h.fx(al->target); h.fx(al->y); }
    if (auto* tb = w.tryGet<TurnBudget>(e)) { h.u32(0x7B7B); h.fx(tb->move); h.i32(tb->shots); h.u32(tb->turn); }
    if (auto* b = w.tryGet<Belt>(e)) { h.u32(0xBE17); h.u32(b->dir); }
    if (auto* c = w.tryGet<Crafter>(e)) { h.u32(0xC4AF); for (auto& v : c->in) h.fx(v); for (auto& v : c->out) h.fx(v); h.fx(c->timer); h.fx(c->outTimer); }
    if (auto* mo = w.tryGet<Morale>(e)) { h.u32(0x303A); h.fx(mo->value); h.fx(mo->fatigue); h.fx(mo->run); h.u32(mo->state); h.u32(mo->outOfSupply); h.u32(mo->lastCharge); }
}

} // namespace nemi::game

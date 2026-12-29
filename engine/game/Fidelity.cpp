// Foundations, traps, group teleports and charge effects:
//   foundation  concrete slabs pave cells for their owner and go away; a structure not standing on its owner's
//               concrete starts damaged and weathers down to a floor, scaled by the share of bare cells
//   traps       hidden structures that fire a payload at enemies stepping near, with charges and a rearm time
//               and is visible for a moment after firing
//   teleport    teleportGroup moves the units around one end (point / caster) to the other (point / caster /
//               the second point of a pointPair player ability), keeping their formation; units with killTags
//               die instead, and with a duration they come back (Chronosphere, Mass Teleport, Strategic Recall)
//   charges     addCharges gives a structure larva charges beyond its cap (inject larvae)
// Everything runs only when the rules use one of these blocks (Rules::fidelity), so other games keep their
// exact checksums.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
uint32_t ticksFor(Real s, uint32_t rate) {
    const int64_t t = (s * int64_t(rate)).toInt();
    return t > 0 ? uint32_t(t) : 0;
}
} // namespace

// ================================================================= foundations

int GameCore::bareCells(Simulation& sim, uint8_t player, int x0, int y0, int fw, int fh) const {
    const MapGrid& g = sim.world().resource<GameState>()->grid;
    int bare = 0;
    for (int y = y0; y < y0 + fh; ++y)
        for (int x = x0; x < x0 + fw; ++x)
            if (!g.inside(x, y) || g.foundation.size() != g.flags.size() || g.foundation[size_t(g.index(x, y))] != player) ++bare;
    return bare;
}

namespace {
// Concrete under a structure: hp cap of a finished structure with this bare share.
Real bareCap(const FoundationRules& fr, Real maxHp, Real bare) {
    return maxHp * (Real::fromInt(1) - bare * (Real::fromInt(1) - fr.startHp));
}
} // namespace

void GameCore::spawnFidelity(Simulation& sim, Entity e, bool underConstruction) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    Unit& u = w.get<Unit>(e);
    const UnitType& t = rules_->types[u.type];
    const uint8_t owner = w.get<Owner>(e).player;
    if (t.trap >= 0) {
        const TrapDef& d = rules_->traps[size_t(t.trap)];
        w.add<TrapState>(e, TrapState{d.charges, sim.tick() + ticksFor(d.armTime, sim.tickRate())});
        if (d.hidden && rules_->stTrapHidden >= 0) {
            EffectCtx ctx; ctx.owner = owner; ctx.caster = e; ctx.sourceType = u.type;
            addStatus(sim, e, rules_->stTrapHidden, Real{}, ctx);
        }
    }
    if (!rules_->foundation.enabled || gs.grid.surf) return;   // flat maps only
    if (g.foundation.size() != g.flags.size()) g.foundation.assign(g.flags.size(), 0);
    auto* f = w.tryGet<Footprint>(e);
    if (!f) return;
    if (t.foundation) {
        if (underConstruction) return;
        builtFidelity(sim, e);   // paves at once
        return;
    }
    if (owner == 0 || owner == kHostileNeutral || !t.weathers) return;
    if (sim.tick() == 0) {   // the starting base of a map stands on concrete
        for (int y = f->y; y < f->y + f->h; ++y)
            for (int x = f->x; x < f->x + f->w; ++x)
                if (g.inside(x, y)) g.foundation[size_t(g.index(x, y))] = owner;
        return;
    }
    const int bare = bareCells(sim, owner, f->x, f->y, f->w, f->h);
    if (bare == 0) return;
    const Real share = Real::fromInt(bare) / Real::fromInt(std::max(1, f->w * f->h));
    w.add<Weathering>(e, Weathering{share});
    if (!underConstruction) u.hp = fxMin(u.hp, bareCap(rules_->foundation, t.maxHp, share));
}

void GameCore::builtFidelity(Simulation& sim, Entity e) {
    World& w = sim.world();
    GameState& gs = state(sim);
    MapGrid& g = gs.grid;
    Unit& u = w.get<Unit>(e);
    const UnitType& t = rules_->types[u.type];
    if (t.trap >= 0) if (auto* ts = w.tryGet<TrapState>(e)) ts->readyAt = sim.tick() + ticksFor(rules_->traps[size_t(t.trap)].armTime, sim.tickRate());
    if (!rules_->foundation.enabled || gs.grid.surf) return;
    if (t.foundation) {
        auto* f = w.tryGet<Footprint>(e);
        const uint8_t owner = w.get<Owner>(e).player;
        if (!f || owner == 0) return;
        if (g.foundation.size() != g.flags.size()) g.foundation.assign(g.flags.size(), 0);
        int n = 0;
        for (int y = f->y; y < f->y + f->h; ++y)
            for (int x = f->x; x < f->x + f->w; ++x)
                if (g.inside(x, y) && g.foundation[size_t(g.index(x, y))] != owner) { g.foundation[size_t(g.index(x, y))] = owner; ++n; }
        u.hp = Real{};
        u.flags |= kUnitSilent;   // the slab is now ground: removed without a death
        sim.emit({kEvPaved, owner, e, kNullEntity, n, w.get<Transform>(e).pos});
        return;
    }
    if (auto* wt = w.tryGet<Weathering>(e)) u.hp = fxMin(u.hp, bareCap(rules_->foundation, t.maxHp, wt->bare));
}

Real GameCore::spotScoreFidelity(Simulation& sim, uint8_t player, uint16_t type, int x0, int y0, Vec2 d, Vec2 away) {
    const UnitType& t = rules_->types[type];
    const MapGrid& g = state(sim).grid;
    if (t.trap >= 0) {
        // traps go to the front of the base (toward the enemy), not next to another own trap
        Real s = d.dot(away) * Real::fromRatio(3, 2);
        const Vec3 c = g.cellCenter(x0, y0);
        bool crowded = false;
        sim.world().each<TrapState, Owner, Transform>([&](Entity, TrapState&, Owner& o, Transform& tr) {
            if (o.player == player && dist2D(tr.pos, c) < Real::fromInt(3)) crowded = true;
        });
        return crowded ? s + Real::fromInt(8) : s;
    }
    if (!rules_->foundation.enabled || g.foundation.size() != g.flags.size()) return Real{};
    const int bare = bareCells(sim, player, x0, y0, t.footprintW, t.footprintH);
    if (t.foundation) {
        if (bare == 0) return Real::fromInt(1 << 19);   // already paved
        int adj = 0;   // grow pads: next to own concrete
        for (int y = y0 - 1; y <= y0 + t.footprintH; ++y)
            for (int x = x0 - 1; x <= x0 + t.footprintW; ++x)
                if (g.inside(x, y) && (x < x0 || y < y0 || x >= x0 + t.footprintW || y >= y0 + t.footprintH) &&
                    g.foundation[size_t(g.index(x, y))] == player && !g.blocked[size_t(g.index(x, y))]) ++adj;
        return -Real::fromInt(adj) / 2;
    }
    if (!t.weathers) return Real{};
    return Real::fromInt(bare * 3);   // concrete pads first
}

// ================================================================= effects

int64_t GameCore::packPoint2(Vec3 p) {
    const int64_t x = std::clamp<int64_t>((p.x * 16).toInt(), 0, 0xFFFF), y = std::clamp<int64_t>((p.z * 16).toInt(), 0, 0xFFFF);
    return (x << 16) | (y << 32) | (int64_t(1) << 48);
}

bool GameCore::pairTarget(Simulation& sim, uint8_t player, int payload, Vec3& from, Vec3& to) {
    World& w = sim.world();
    const EffectDef* tp = nullptr;
    if (payload >= 0 && size_t(payload) < rules_->payloads.size())
        for (auto& e : rules_->payloads[size_t(payload)]) if (e.kind == EffectKind::TeleportGroup && e.tpFrom == 0 && e.tpTo == 2) { tp = &e; break; }
    if (!tp) return false;
    // the own group with most units the effect takes, not already near an enemy structure
    std::vector<std::pair<Entity, Vec3>> mine;
    w.each<Unit, Owner, Transform, Mobile>([&](Entity c, Unit& u, Owner& o, Transform& t, Mobile&) {
        if (o.player != player || rules_->types[u.type].worker || rules_->types[u.type].weapons.empty()) return;
        if (!filterOk(sim, tp->filter, c, player, kNullEntity)) return;
        if (tp->killTags && (rules_->types[u.type].tags & tp->killTags)) return;
        if (mine.size() < 150) mine.push_back({c, flat(t.pos)});
    });
    if (mine.empty()) return false;
    size_t best = 0; int bestN = -1;
    for (size_t i = 0; i < mine.size(); ++i) {
        int n = 0;
        for (auto& [c, p] : mine) if (dist2D(p, mine[i].second) <= tp->radius) ++n;
        if (n > bestN) { bestN = n; best = i; }
    }
    from = mine[best].second;
    // the nearest enemy structure; land a few cells short of it, toward the group
    Real bd{}; bool found = false; Vec3 target{};
    w.each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& t) {
        const UnitType& ut = rules_->types[u.type];
        if (!ut.structure || ut.resourceNode >= 0 || o.player == 0 || o.player == kHostileNeutral || !hostile(sim, player, o.player) || u.hp <= Real{}) return;
        Real d = dist2D(t.pos, from);
        if (!found || d < bd) { bd = d; target = flat(t.pos); found = true; }
    });
    if (!found || bd < Real::fromInt(12)) return false;   // already there
    Vec3 dir = from - target;
    const Real dl = dir.length();
    to = dl > Real{} ? target + dir * (Real::fromInt(5) / dl) : target;
    return true;
}

// ================================================================= system

void GameCore::hashFidelity(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    GameState& gs = state(sim);
    const MapGrid& g = gs.grid;
    if (!g.foundation.empty()) {
        uint32_t acc = 0, n = 0;
        for (size_t i = 0; i < g.foundation.size(); ++i) if (g.foundation[i]) { acc = acc * 31u + uint32_t(i) * 7u + g.foundation[i]; ++n; }
        h.u32(n); h.u32(acc);
    }
    for (auto& p : sideEconomies(sim.world())) h.v3(p.point2);
    w.each<Weathering>([&](Entity e, Weathering& wt) { h.u64(e.packed()); h.fx(wt.bare); });
    w.each<TrapState>([&](Entity e, TrapState& ts) { h.u64(e.packed()); h.i32(ts.charges); h.u32(ts.readyAt); });
    w.each<TeleportBack>([&](Entity e, TeleportBack& tb) { h.u64(e.packed()); h.v3(tb.home); h.u32(tb.at); });
}

} // namespace nemi::game

// Skill objects: things a skill turns units into or sends across the map, as generic delivery keys
// (docs/game-format.md "Skill objects"). Used for rolling stones (spline walkers),
// jumping heads (line walkers), mines left by units (standing objects), souls flying into a structure,
// magnets pulling groups into a structure and death traps that collect the dead.
//
//  - `origins` (filter) + `consume`: one area / projectile per chosen unit, starting where it stands; a lane area
//    continues the unit's own lane from its position and direction; consumed units die silently.
//  - `goal`: the structure (or point) a moving area / projectile heads for; areas stop there and apply `onArrive`.
//  - `onExpire`: lifetime ran out before arriving or being used up (mine self-destruction).
//  - `onDeath`: every unit dying inside an area (souls collector), target = the followed object.
//  - `pull`: units fly straight into the goal structure, velocity += accel * dt, clamped (magnet, worm).
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
} // namespace

// ================================================================= magnets

// ================================================================= death traps (souls)

void GameCore::hashSkillObjects(Simulation& sim, Hasher& h) {
    World& w = sim.world();
    w.each<Pulled>([&](Entity e, Pulled& p) { h.u64(e.packed()); h.u64(p.target.packed()); h.fx(p.way); h.fx(p.vel); h.u32(p.done); });
    w.each<Area>([&](Entity e, Area& a) { if (a.goal.valid() || a.arrived || a.deaths || a.spent) { h.u64(e.packed()); h.u64(a.goal.packed()); h.u32(a.arrived); h.i32(a.deaths); h.i32(a.spent); } });
    w.each<Transfer>([&](Entity e, Transfer& t) { h.u64(e.packed()); h.fx(t.collected); h.fx(t.toGrab); h.fx(t.grabLeft); h.fx(t.wait); h.fx(t.fillLeft); h.fx(t.acc); });
    w.each<Statuses>([&](Entity e, Statuses& st) { for (auto& in : st.list) if (in.spent || in.group) { h.u64(e.packed()); h.u32(in.def); h.i32(in.spent); h.u32(in.group); } });
}

} // namespace nemi::game

// ================================================================= stage 2: behaviours as generic keys

namespace nemi::game {
using namespace detail;

namespace {
} // namespace

bool abilitySilenced(const World& w, uint32_t tick, uint8_t player, int index) {
    const Rules& rules = *gameRules(w);
    if (player >= sideEconomySlots(w)) return false;
    const int slot = player < game::sideCount<game::SideAbilities>(w) && size_t(index) < game::sideOf<game::SideAbilities>(w, player).list.size() ? game::sideOf<game::SideAbilities>(w, player).list[size_t(index)].slot : -1;
    for (auto& in : sideEconomy(w, player).statuses) {
        const StatusDef& d = rules.statuses[in.def];
        if (!(d.flags & kStSilence) || in.until <= tick) continue;
        if (!d.slots || (slot >= 0 && (d.slots >> slot) & 1u)) return true;   // PlayersSilence slotIndexes
    }
    return false;
}


namespace detail {
void changeUnitType(GameCore& m, Simulation& sim, Entity e, uint16_t type);   // Effects.cpp
} // namespace detail

} // namespace nemi::game

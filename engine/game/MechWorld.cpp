// agent-mech stage 2, world: gates (own side walks through, enemies are stopped and attack them), bridges
// (walkable ground over water while they stand), hazards (fields / areas that hurt), cycles (day/night,
// seasons: a player status per phase), ammo and docks (aircraft rearm), tunnel networks (nydus).
#include "engine/game/MapZone.h"
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
} // namespace

void GameCore::hashMechGlobal(Simulation& sim, Hasher& h) {
    const MechState& m = state(sim).mech;
    if (rules_->mech.conveyors) hashLogistics(sim, h);
    if (rules_->mech.turns) { h.u32(0x7E5A); h.u32(m.turnPlayer); h.u32(m.turnIndex); h.u32(m.turnStart); }
    for (auto& p : m.prices) h.fx(p);
    h.u32(uint32_t(m.groundItems.size()));
    for (auto& gi : m.groundItems) { h.v3(gi.pos); h.u32(gi.item); h.i32(gi.charges); }
    for (size_t s = 0; s < sideCount<SideDeck>(sim.world()); ++s) for (int x : sideOf<SideDeck>(static_cast<const World&>(sim.world()), s).abilities) h.i32(x);
    for (size_t s = 0; s < sideCount<SideAllyRequests>(sim.world()); ++s) for (auto x : sideOf<SideAllyRequests>(static_cast<const World&>(sim.world()), s).to) h.u32(x);
    for (int p : m.cyclePhase) h.i32(p);
    h.u32(m.nextGroup);
    for (auto& o : m.objectives) { h.str(o.id); h.u32(o.state); }
    h.i32(m.missionResult);
    h.u32(uint32_t(m.bounties.size())); h.u32(m.roundPhase); h.i32(m.roundIndex); h.u32(m.phaseEnd);
    for (size_t i = 0; i < m.cover.size(); i += 7) h.u32(m.cover[i]);
}

} // namespace nemi::game

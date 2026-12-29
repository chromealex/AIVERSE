// agent-mech mechanics, part 2: detection and toggled abilities (cloak, burrow, siege mode),
// veterancy of ordinary units, guard / follow orders, rally waypoints and wave routes.
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

// ================================================================= detection

bool GameCore::detected(Simulation& sim, Entity e, uint8_t viewer) const {
    if (!rules_->mech.detection || viewer == 0) return false;
    World& w = sim.world();
    GameState& gs = *w.resource<GameState>();
    const Vec3 p = w.get<Transform>(e).pos;
    bool found = false;
    gs.hash.query(p, rules_->mech.maxDetect, [&](Entity d) {
        if (found || !w.has<Unit>(d)) return;
        const Unit& du = w.get<Unit>(d);
        const Real r = rules_->types[du.type].mech.detects;
        if (r <= Real{} || du.hp <= Real{} || (du.flags & (kUnitUnderConstruction | kUnitOffMap | kUnitDisabled))) return;
        const uint8_t o = w.get<Owner>(d).player;
        if (o != viewer && !(o != 0 && o != kHostileNeutral && sim.allied(o, viewer))) return;
        if (dist2D(w.get<Transform>(d).pos, p) <= r) found = true;
    });
    return found;
}

bool GameCore::canSee(Simulation& sim, Entity e, uint8_t viewer) const {
    World& w = sim.world();
    if (!w.alive(e) || !w.has<Unit>(e)) return false;
    if (w.get<Unit>(e).flags & kUnitInCargo) return false;
    const uint8_t o = w.get<Owner>(e).player;
    if (o == viewer || (o != 0 && o != kHostileNeutral && sim.allied(o, viewer))) return true;
    if (!rules_->advancedEffects) return true;
    const uint32_t fl = statusFlags(sim, e);
    return !(fl & kStInvisible) || (fl & kStRevealed) || detected(sim, e, viewer);
}

// ================================================================= toggles

// ================================================================= veterancy

// ================================================================= follow / guard, rally waypoints, wave routes

void GameCore::mechWaveRoute(Simulation& sim, Entity e, const std::vector<Vec3>& route) {
    World& w = sim.world();
    auto* ord = w.tryGet<Orders>(e);
    if (!ord) return;
    std::vector<Order> after = ord->queue;   // the wave's attack on the objective comes last
    ord->queue.clear();
    stopMoving(sim, e);
    for (auto& p : route) {
        Order o;
        o.type = OrderType::AttackMove;
        o.point = flat(p);
        o.param = 4;
        ord->queue.push_back(o);
    }
    for (auto& o : after) ord->queue.push_back(o);
}

// ================================================================= per tick

} // namespace nemi::game

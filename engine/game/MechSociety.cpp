// agent-mech stage 3, society: buildings run by their staff (workers inside), population growth, power fields
// (pylons), autonomous heroes and bounties (Majesty), rounds (auto-battlers: prepare / fight / reset).
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

Real GameCore::staffFraction(Simulation& sim, Entity e) const {
    World& w = sim.world();
    const int need = rules_->types[w.get<Unit>(e).type].mech.staff;
    if (need <= 0) return kOne;
    auto* tp = w.tryGet<Transport>(e);
    const int have = tp ? int(tp->cargo.size()) : 0;
    return Real::fromInt(std::min(have, need)) / need;
}

bool GameCore::mechPowered(Simulation& sim, uint8_t player, Vec3 at) const {
    World& w = sim.world();
    bool ok = false;
    w.each<Unit, Owner, Transform>([&](Entity, Unit& u, Owner& o, Transform& t) {
        if (ok || o.player != player || u.hp <= Real{} || (u.flags & kUnitUnderConstruction)) return;
        const Real r = rules_->types[u.type].mech.powerField;
        if (r > Real{} && dist2D(t.pos, at) <= r) ok = true;
    });
    return ok;
}

bool GameCore::mechSwitchedOff(Simulation& sim, Entity e) const {
    World& w = sim.world();
    const MechType& mt = rules_->types[w.get<Unit>(e).type].mech;
    if (mt.needsPower && !mechPowered(sim, w.get<Owner>(e).player, w.get<Transform>(e).pos)) return true;
    if (mt.staff > 0 && staffFraction(sim, e) == Real{}) return true;
    return false;
}

} // namespace nemi::game

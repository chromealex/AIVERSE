// agent-mech stage 4, field battles: morale with flank / rear hits, deaths nearby and
// generals; wavering and rout (routing units flee and do not fight until they rally); fatigue from running and
// fighting; charge bonus after a run-up; supply lines (units away from own depots lose hp and are slower).
#include "Internal.h"
#include <algorithm>

namespace nemi::game {
using namespace detail;

namespace {
} // namespace

void GameCore::mechBattleStat(Simulation& sim, Entity e, Stat s, Real& mul) const {
    const auto* mo = sim.world().tryGet<Morale>(e);
    if (!mo) return;
    const MechRules& M = rules_->mech;
    if (s == Stat::Speed) {
        if (mo->state == uint8_t(MoraleMode::Routing)) mul = mul * M.routSpeed;
        if (mo->outOfSupply) mul = mul * M.supplySpeed;
    }
    if (s == Stat::AttackSpeed) {
        if (mo->state == uint8_t(MoraleMode::Wavering)) mul = mul * M.waverAttack;
        if (mo->outOfSupply) mul = mul * M.supplyAttack;
    }
    if ((s == Stat::Speed || s == Stat::AttackSpeed) && M.fatigue) {
        if (mo->fatigue >= M.exhaustedAt) mul = mul * M.exhaustedMul;
        else if (mo->fatigue >= M.tiredAt) mul = mul * M.tiredMul;
    }
}

} // namespace nemi::game

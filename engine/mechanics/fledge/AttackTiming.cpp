// Windups, recoveries and cooldowns of attacks: weapon_clock.fdg.
#include "engine/fledge/Call.h"
#include "engine/mechanics/AttackTiming.h"
#include <array>
#include <bit>

namespace nemi::lib::mechanics {

using namespace fledge::detail;

#define CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

AttackPhaseStep consumeAttackPhase(AttackTimingState& state, Real elapsed) {
    const auto [left, unused] = std::bit_cast<std::array<Real, 2>>(CALL(attack_waited)(value(state.remaining), value(elapsed)));
    state.remaining = left;
    return {left == Real{}, unused};
}

AttackRestStep consumeAttackRest(AttackTimingState& state, Real& cooldown, Real elapsed) {
    const bool recovering = state.phase == WeaponAttackPhase::Recovery;
    std::array<Real, 2> clocks{cooldown, recovering ? state.remaining : Real{}};
    const Real available = std::bit_cast<Real>(CALL(attack_rested)(items(std::span(clocks)), value(elapsed)));
    cooldown = clocks[0];
    const bool completed = recovering && clocks[1] == Real{};
    if (completed) state = {};
    else if (recovering) state.remaining = clocks[1];
    return {available, completed};
}

} // namespace nemi::lib::mechanics

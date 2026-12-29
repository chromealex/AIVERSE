#pragma once
#include "engine/core/ECS.h"
#include "engine/core/Fixed.h"
#include <cstdint>

namespace nemi::lib::mechanics {

enum class WeaponAttackPhase : uint8_t { Idle, Windup, Recovery };
struct AttackTimingState {
    WeaponAttackPhase phase = WeaponAttackPhase::Idle;
    Entity target = kNullEntity;
    Real remaining{};
};

inline void beginAttackWindup(AttackTimingState& state, Entity target, Real duration) {
    state = {WeaponAttackPhase::Windup, target, duration};
}
// The rules of what is left of a wait are in Fledge (engine/fledge/weapon_clock.fdg).
struct AttackPhaseStep { bool complete; Real unused; };
AttackPhaseStep consumeAttackPhase(AttackTimingState& state, Real elapsed);
inline bool advanceAttackPhase(AttackTimingState& state, Real elapsed) {
    return consumeAttackPhase(state, elapsed).complete;
}
struct AttackRestStep { Real available; bool recoveryCompleted; };
// Cooldown and recovery run concurrently after release. A subsequent windup
// starts only after both end; elapsed time is consumed exactly once.
AttackRestStep consumeAttackRest(AttackTimingState& state, Real& cooldown, Real elapsed);
inline bool cancelAttackWindup(AttackTimingState& state) {
    if (state.phase != WeaponAttackPhase::Windup) return false;
    state = {};
    return true;
}
inline void commitAttackRelease(AttackTimingState& state, Real backswing) {
    state = backswing > Real{} ? AttackTimingState{WeaponAttackPhase::Recovery, state.target, backswing} : AttackTimingState{};
}

} // namespace nemi::lib::mechanics

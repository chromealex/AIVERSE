#include "engine/spatial/fledge/Foresight.h"
#include "engine/fledge/Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

Turned unitTurn(const Turned& turn) {
    const ThreadMemory memory;
    return std::bit_cast<Turned>(nemi_fdg_foresee_unit(value(turn)));
}

render::float3 turnSpeed(const Turned& from, const Turned& to, float seconds) {
    const ThreadMemory memory;
    return std::bit_cast<render::float3>(nemi_fdg_foresee_spin(value(from), value(to), seconds));
}

Stand onward(const Stand& now, render::float3 speed, render::float3 turning, float seconds) {
    const ThreadMemory memory;
    return std::bit_cast<Stand>(nemi_fdg_foresee_onward(value(now), value(speed), value(turning), seconds));
}

Bulk bodyBulk(int shape, render::float3 size, float density) {
    const ThreadMemory memory;
    return std::bit_cast<Bulk>(nemi_fdg_foresee_bulk(shape, value(size), density));
}

Steps guessedSteps(render::float3 speed, float yaw, float walk, float run) {
    const ThreadMemory memory;
    return std::bit_cast<Steps>(nemi_fdg_foresee_steps(value(speed), yaw, walk, run));
}

float guessedTurn(float yaw, float before, int ticks) {
    const ThreadMemory memory;
    return nemi_fdg_foresee_turns(yaw, before, ticks);
}

Slip slipped(const Stand& off, const Stand& before, const Stand& now) {
    const ThreadMemory memory;
    return std::bit_cast<Slip>(nemi_fdg_foresee_slipped(value(off), value(before), value(now)));
}

Stand slipFaded(const Stand& off, float ms) {
    const ThreadMemory memory;
    return std::bit_cast<Stand>(nemi_fdg_foresee_faded(value(off), ms));
}

Sight bodySight(const Stand& told, const Stand& body, const Stand& off, render::float3 centre, float reach) {
    const ThreadMemory memory;
    return std::bit_cast<Sight>(nemi_fdg_foresee_sight(value(told), value(body), value(off), value(centre), reach));
}

Shove shoveFrom(render::float3 at, float yaw, float reach, float height) {
    const ThreadMemory memory;
    return std::bit_cast<Shove>(nemi_fdg_foresee_shove(value(at), yaw, reach, height));
}

render::float3 liftAt(render::float3 start, render::float3 way, float period, uint64_t tick, float dt) {
    const ThreadMemory memory;
    return std::bit_cast<render::float3>(nemi_fdg_foresee_lift(value(start), value(way), period, int64_t(tick), dt));
}
} // namespace nemi::fledge

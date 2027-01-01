#include "Locomotion.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define RULES items(r.motion.numbers), items(r.numbers), items(r.motion.ticks), items(r.ticks), items(r.marks), items(r.strength)
#define BODY items(b.motion.velocity), items(b.numbers), items(b.motion.ticks), items(b.ticks), items(b.motion.marks), items(b.marks), items(b.longs)

template <class S> bool soundMotion(const MotionRules<S>& r) {
    return CALL(motion_sound)(items(r.numbers), items(r.ticks));
}
template <class S> int32_t stepMotion(const MotionRules<S>& r, const MotionBody<S>& b, const MotionGiven<S>& g, uint32_t tick, S dt) {
    return CALL(motion_step)(items(r.numbers), items(r.ticks), items(b.velocity), items(b.ticks), items(b.marks), value(g.x), value(g.z), g.grounded, g.pressed, g.ceiling,
                             int64_t(tick), value(dt));
}
template <class S> std::string locomotionWrong(const LocomotionRules<S>& r) {
    return detail::text(CALL(locomotion_wrong)(RULES));
}
template <class S> bool soundLocomotion(const LocomotionBody<S>& b) {
    return CALL(locomotion_sound_state)(BODY);
}
template <class S> int64_t stepLocomotion(const LocomotionRules<S>& r, const LocomotionBody<S>& b, const LocomotionGiven<S>& g, uint32_t tick, S dt, int32_t owner) {
    const SmallMemory memory;
    return CALL(locomotion_step)(RULES, BODY, items(g.wish), items(g.around), g.flags, g.wall, int64_t(tick), value(dt), owner);
}

#define BOTH(S) \
    template bool soundMotion(const MotionRules<S>&); \
    template int32_t stepMotion(const MotionRules<S>&, const MotionBody<S>&, const MotionGiven<S>&, uint32_t, S); \
    template std::string locomotionWrong(const LocomotionRules<S>&); \
    template bool soundLocomotion(const LocomotionBody<S>&); \
    template int64_t stepLocomotion(const LocomotionRules<S>&, const LocomotionBody<S>&, const LocomotionGiven<S>&, uint32_t, S, int32_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

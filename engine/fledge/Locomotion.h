// How a character moves, in Fledge (locomotion.fdg, which says what each number is), for Fixed and for FloatReal.
#pragma once
#include <cstdint>
#include <span>
#include <string>

namespace nemi::fledge {

inline constexpr size_t kMotionNumbers = 6, kMotionTicks = 3;
template <class S> struct MotionRules {
    std::span<const S, kMotionNumbers> numbers;
    std::span<const uint32_t, kMotionTicks> ticks;
};
// The motion on the ground and in the air: the last tick, that of the ground and of the jump, how many jumps; then 1 or 0: begun, was on the
// ground, waits to jump.
template <class S> struct MotionBody {
    std::span<S, 3> velocity;
    std::span<uint32_t, 4> ticks;
    std::span<uint8_t, 3> marks;
};
template <class S> struct MotionGiven {
    S x, z;
    bool grounded = false, pressed = false, ceiling = false;
};
template <class S> bool soundMotion(const MotionRules<S>& rules);
// 1 if the body jumps, 0 if not, or -1, and nothing changed, if something given is not sound.
template <class S> int32_t stepMotion(const MotionRules<S>& rules, const MotionBody<S>& body, const MotionGiven<S>& given, uint32_t tick, S dt);

template <class S> struct LocomotionRules {
    MotionRules<S> motion;
    std::span<const S, 38> numbers;
    std::span<const uint32_t, 13> ticks;
    std::span<const uint8_t, 8> marks;
    std::span<const int64_t, 3> strength;
};
template <class S> struct LocomotionBody {
    MotionBody<S> motion;
    std::span<S, 10> numbers;
    std::span<uint32_t, 13> ticks;
    std::span<uint8_t, 7> marks;
    std::span<int64_t, 2> longs;
};
template <class S> struct LocomotionGiven {
    std::span<const S, 5> wish;
    std::span<const S, 25> around;
    int32_t flags = 0;
    int64_t wall = 0;
};
inline constexpr int64_t kLocomotionWrong = -1, kLocomotionAsks = -2, kLocomotionJumped = int64_t(1) << 40, kLocomotionThrough = int64_t(1) << 41;
// What is wrong with the settings, or nothing.
template <class S> std::string locomotionWrong(const LocomotionRules<S>& rules);
template <class S> bool soundLocomotion(const LocomotionBody<S>& body);
// What happened, or one of the two negative numbers, and then the body is spoiled: the caller keeps its own. `owner` of the strength for
// climbing: 0 the body, 1 somebody else who was not asked yet, 2 who paid, 3 who refused.
template <class S> int64_t stepLocomotion(const LocomotionRules<S>& rules, const LocomotionBody<S>& body, const LocomotionGiven<S>& given, uint32_t tick, S dt, int32_t owner);

} // namespace nemi::fledge

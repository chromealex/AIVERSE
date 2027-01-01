// Blows on an area that are shown before they land, in Fledge (telegraph.fdg, which says what each number is), for Fixed and for FloatReal.
#pragma once
#include <cstdint>
#include <span>

namespace nemi::fledge {

template <class S> struct AttackRows {
    int32_t kind = 0;
    std::span<const S, 10> numbers;    // six of the area, the offset, the least and the most range
    std::span<const int64_t, 15> words; // number, harm, harm at the edge; five ticks; seven marks
    std::span<const int64_t> statuses;
};
template <class S> struct AttackRun {
    std::span<S, 5> place;
    std::span<int64_t, 7> state; // started, last tick, age at the last strike; lives, stepped, released, struck
    int64_t source = 0, team = 0;
};
template <class S> struct AttackGiven {
    std::span<const S, 5> who; // x, z, yaw, then the new aim
    bool alive = true, aims = false;
    const void* targets = nullptr; // 48 bytes each: number, team, x, z, radius, 1 if it can be hit
    size_t count = 0;
    std::span<const int64_t> hit; // before, in rising order
};
inline constexpr int32_t kTelegraphBegan = 1, kTelegraphReleased = 2, kTelegraphStrikes = 4, kTelegraphEnded = 8, kTelegraphCancelled = 16;

// The phase, and in thousandths how much of the warning and of the strike is over.
int32_t telegraphShown(uint32_t windup, uint32_t active, uint32_t recovery, int64_t age, std::span<int64_t, 2> out);
template <class S> bool soundArea(int32_t kind, std::span<const S, 6> area);
template <class S> bool areaTouches(int32_t kind, std::span<const S, 6> area, std::span<const S, 3> place, S x, S z, S radius, S reach);
template <class S> int64_t areaEdge(int32_t kind, std::span<const S, 6> area, std::span<const S, 3> place, S x, S z);
template <class S> bool soundAttack(const AttackRows<S>& attack);
template <class S> bool beginAttack(const AttackRows<S>& attack, uint32_t tick, std::span<const S, 3> who, std::span<const S, 2> aim, std::span<S, 3> place);
// What happened, or -1, and then the run is spoiled: the caller keeps its own. `out` has room for 4 numbers of each target,
// `view` gets how many are hit, the phase and what `telegraphShown` tells.
template <class S> int32_t stepAttack(const AttackRows<S>& attack, const AttackRun<S>& run, uint32_t tick, const AttackGiven<S>& given, std::span<int64_t> out, std::span<int64_t, 4> view);

} // namespace nemi::fledge

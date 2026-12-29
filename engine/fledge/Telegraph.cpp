#include "Telegraph.h"
#include "Call.h"
#include "engine/core/Fixed.h"

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::value;

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define ATTACK(a) (a).kind, items((a).numbers), items((a).words), items((a).statuses)

namespace {
template <class T, class S> Items words(const AttackGiven<S>& g) { return {const_cast<void*>(g.targets), g.count * 48 / sizeof(T), sizeof(T)}; }
}

int32_t telegraphShown(uint32_t windup, uint32_t active, uint32_t recovery, int64_t age, std::span<int64_t, 2> out) {
    return nemi_fdg_telegraph_shown(int64_t(windup), int64_t(active), int64_t(recovery), age, items(out));
}
template <class S> bool soundArea(int32_t kind, std::span<const S, 6> area) {
    return CALL(telegraph_sound_area)(kind, items(area));
}
template <class S> bool areaTouches(int32_t kind, std::span<const S, 6> area, std::span<const S, 3> place, S x, S z, S radius, S reach) {
    return CALL(telegraph_touches)(kind, items(area), items(place), value(x), value(z), value(radius), value(reach));
}
template <class S> int64_t areaEdge(int32_t kind, std::span<const S, 6> area, std::span<const S, 3> place, S x, S z) {
    return CALL(telegraph_edge)(kind, items(area), items(place), value(x), value(z));
}
template <class S> bool soundAttack(const AttackRows<S>& a) {
    return CALL(telegraph_sound)(ATTACK(a));
}
template <class S> bool beginAttack(const AttackRows<S>& a, uint32_t tick, std::span<const S, 3> who, std::span<const S, 2> aim, std::span<S, 3> place) {
    return CALL(telegraph_begin)(ATTACK(a), int64_t(tick), items(who), items(aim), items(place));
}
template <class S> int32_t stepAttack(const AttackRows<S>& a, const AttackRun<S>& run, uint32_t tick, const AttackGiven<S>& g, std::span<int64_t> out, std::span<int64_t, 4> view) {
    return CALL(telegraph_step)(ATTACK(a), items(run.place), items(run.state), run.source, run.team, int64_t(tick), items(g.who), g.alive, g.aims,
                                words<int64_t>(g), words<S>(g), words<uint8_t>(g), int32_t(g.count), items(g.hit), items(out), items(view));
}

#define BOTH(S) \
    template bool soundArea(int32_t, std::span<const S, 6>); \
    template bool areaTouches(int32_t, std::span<const S, 6>, std::span<const S, 3>, S, S, S, S); \
    template int64_t areaEdge(int32_t, std::span<const S, 6>, std::span<const S, 3>, S, S); \
    template bool soundAttack(const AttackRows<S>&); \
    template bool beginAttack(const AttackRows<S>&, uint32_t, std::span<const S, 3>, std::span<const S, 2>, std::span<S, 3>); \
    template int32_t stepAttack(const AttackRows<S>&, const AttackRun<S>&, uint32_t, const AttackGiven<S>&, std::span<int64_t>, std::span<int64_t, 4>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

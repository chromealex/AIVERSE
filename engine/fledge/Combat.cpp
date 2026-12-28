#include "Combat.h"
#include "Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using detail::Items;
using detail::items;
using detail::pick;
using detail::SmallMemory;
using detail::value;

namespace {
template <class T> Items list(const std::vector<T>& from) { return items(std::span<const T>(from)); }
// Memory of `n` words of 8 bytes, seen as a list of T.
template <class T> Items seen(const void* at, size_t n) { return {const_cast<void*>(at), int64_t(n * 8 / sizeof(T)), sizeof(T)}; }
}

#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define STRIKER(r) list((r).blows), list((r).groups), list((r).starts), list((r).shapes), seen<S>((r).shapes.data(), (r).shapes.size()), \
        seen<uint8_t>((r).shapes.data(), (r).shapes.size()), seen<uint32_t>((r).shapes.data(), (r).shapes.size())
#define SHAPES(at, n) seen<int64_t>(at, n), seen<S>(at, n), seen<uint8_t>(at, n)
#define CROWD(r) SHAPES((r).candidates, (r).count * 5), int32_t((r).count)
#define POISE(r) items((r).rules), items((r).stuns), items((r).poise), items((r).ticks), items((r).marks)

bool soundBlows(const BlowRows& b) {
    return nemi_fdg_combat_sound_blows(list(b));
}
int32_t strike(const BlowRows& b, bool known, std::span<int64_t, 2> state, std::span<uint32_t, 3> ticks, std::span<uint8_t, 1> begun, uint32_t tick, int64_t wanted, int32_t asked, int64_t& who) {
    return nemi_fdg_combat_strike(list(b), known, items(state), items(ticks), items(begun), int64_t(tick), wanted, asked, items(std::span(&who, 1)));
}
int32_t risingSlot(std::span<const int64_t> from, int64_t id) {
    return nemi_fdg_combat_slot(items(from), id);
}
int32_t dodge(std::span<const uint32_t, 4> rules, std::span<uint32_t, 3> ticks, std::span<uint8_t, 2> marks, uint32_t tick, bool wanted, int32_t asked) {
    return nemi_fdg_combat_dodge(items(rules), items(ticks), items(marks), int64_t(tick), wanted, asked);
}
bool steadyPoise(const PoiseRows& r, uint32_t tick) {
    return nemi_fdg_combat_steady(POISE(r), int64_t(tick));
}
int64_t shakePoise(const PoiseRows& r, uint32_t tick, int64_t harm, int32_t contact) {
    return nemi_fdg_combat_shake(POISE(r), int64_t(tick), harm, contact);
}
bool parryStun(const PoiseRows& r, uint32_t tick) {
    return nemi_fdg_combat_parried(items(r.rules), items(r.stuns), items(r.ticks), items(r.marks), int64_t(tick));
}

template <class S> bool soundShape(std::span<const S, 12> shape, int32_t kind) {
    return CALL(combat_sound_shape)(items(shape), kind);
}
template <class S> void placeShape(std::span<const S, 12> shape, std::span<const S, 4> pose, std::span<S, 12> out) {
    CALL(combat_place)(items(shape), items(pose), items(out));
}
template <class S> bool shapesOverlap(std::span<const S, 12> a, int32_t aKind, std::span<const S, 12> b, int32_t bKind) {
    return CALL(combat_overlap)(items(a), aKind, items(b), bKind);
}
template <class S> bool soundStrikes(const StrikerRows& r) {
    return CALL(combat_sound_strikes)(STRIKER(r));
}
template <class S> void strikeBodies(const StrikerRows& r, const Struck& s, std::vector<int32_t>& out) {
    const SmallMemory memory;
    const auto found = CALL(combat_hits)(STRIKER(r), s.blow, s.age, seen<int64_t>(s.attacker, 6), seen<S>(s.attacker, 6), SHAPES(s.own, s.owns * kStruckShapeWords), int32_t(s.owns),
                                         seen<int64_t>(s.bodies, s.many * s.step), seen<S>(s.bodies, s.many * s.step), int32_t(s.step), int32_t(s.many), items(s.starts),
                                         SHAPES(s.shapes.data(), s.shapes.size()), items(s.hit), s.friends);
    out.assign(found.ptr, found.ptr + found.len);
}
template <class S> bool stepGuard(S arc, std::span<const uint32_t, 2> rules, std::span<uint32_t, 2> ticks, std::span<uint8_t, 4> marks, uint32_t tick, bool held) {
    return CALL(combat_guard)(value(arc), items(rules), items(ticks), items(marks), int64_t(tick), held);
}
template <class S> bool guardCovers(S arc, S dx, S dz, S yaw) {
    return CALL(combat_covers)(value(arc), value(dx), value(dz), value(yaw));
}
template <class S> int64_t bestTarget(const LockRows<S>& r) {
    return CALL(combat_best)(items(r.rules), items(r.weights), items(r.eye), CROWD(r));
}
template <class S> S lockScore(const LockRows<S>& r) {
    return std::bit_cast<S>(CALL(combat_score)(items(r.rules), items(r.weights), items(r.eye), CROWD(r)));
}
template <class S> int32_t holdTarget(const LockRows<S>& r, std::span<int64_t, 1> target, std::span<uint32_t, 1> last, std::span<uint8_t, 1> begun, uint32_t tick, bool toggle, int32_t way) {
    return CALL(combat_hold)(items(r.rules), items(r.weights), items(target), items(last), items(begun), int64_t(tick), items(r.eye), CROWD(r), toggle, way);
}

#define BOTH(S) \
    template bool soundShape(std::span<const S, 12>, int32_t); \
    template void placeShape(std::span<const S, 12>, std::span<const S, 4>, std::span<S, 12>); \
    template bool shapesOverlap(std::span<const S, 12>, int32_t, std::span<const S, 12>, int32_t); \
    template bool soundStrikes<S>(const StrikerRows&); \
    template void strikeBodies<S>(const StrikerRows&, const Struck&, std::vector<int32_t>&); \
    template bool stepGuard(S, std::span<const uint32_t, 2>, std::span<uint32_t, 2>, std::span<uint8_t, 4>, uint32_t, bool); \
    template bool guardCovers(S, S, S, S); \
    template int64_t bestTarget(const LockRows<S>&); \
    template S lockScore(const LockRows<S>&); \
    template int32_t holdTarget(const LockRows<S>&, std::span<int64_t, 1>, std::span<uint32_t, 1>, std::span<uint8_t, 1>, uint32_t, bool, int32_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

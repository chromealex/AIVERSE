// The C++ side of carrying.fdg, pushing.fdg, ropes.fdg, door_moves.fdg, platforms.fdg, breaking_things.fdg and boats.fdg.
#include "engine/mechanics/fledge/Hands.h"
#include "engine/fledge/Call.h"

namespace nemi::fledge {
namespace {

using namespace detail;

template <class T> Items list(const std::vector<T>& row) { return items(std::span<const T>(row)); }
Items list(LifeWords row) { return items(row); }

#define LAWS items(std::span(laws.numbers)), items(std::span(laws.counts))
#define ROWS(r) list((r).words), list((r).numbers)
#define WORLD items(std::span(world.ask)), {world.look, world.world}
#define TOLD list(told.words), list(told.places), items(std::span(count))
#define BOTH(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)

template <class S> bool counted(HandTold<S>& told, const std::array<int32_t, 1>& count, bool ok) {
    told.many = size_t(count[0]);
    return ok;
}

} // namespace

template <class S> std::string handFault(const HandLaws<S>& laws) {
    const SmallMemory memory;
    return text(BOTH(hands_fault)(LAWS));
}

template <class S> bool soundCarried(std::span<const int64_t, 4> words, std::span<const S, 4> numbers) { return BOTH(carry_sound_thing)(items(words), items(numbers)); }
template <class S> void holdPlace(const HandLaws<S>& laws, std::span<S, 5> who) { BOTH(carry_hold)(items(std::span(laws.numbers)), items(who)); }
template <class S> int64_t carrySpeed(const HandLaws<S>& laws, S mass) { return BOTH(carry_speed)(items(std::span(laws.counts)), value(mass)); }
int64_t carryCharge(std::span<const int64_t, 7> counts, bool charging, int64_t since, int64_t tick) { return nemi_fdg_carry_charged(items(counts), charging, since, tick); }
template <class S> S throwForce(const HandLaws<S>& laws, int64_t charge) { return value(BOTH(carry_force)(items(std::span(laws.numbers)), charge)); }
template <class S> void throwSpeed(const HandLaws<S>& laws, std::span<S, 6> who, int64_t charge) { BOTH(carry_thrown)(items(std::span(laws.numbers)), items(who), charge); }
template <class S> size_t foreseeThrow(const HandLaws<S>& laws, std::span<const int64_t, 4> thing, std::span<const S, 4> numbers, std::span<int64_t, 4> flight, std::span<S, 6> flies, HandWorld<S>& world, S dt, std::span<S> places, std::span<int64_t, 2> told) {
    return size_t(BOTH(carry_foresee)(LAWS, items(thing), items(numbers), items(flight), items(flies), WORLD, value(dt), int64_t(places.size() / 3), items(places), items(told)));
}
template <class S> bool stepCarried(const HandLaws<S>& laws, const HandRows<S>& things, const HandRows<S>& held, const HandRows<S>& flying, std::array<int32_t, 2>& many, int64_t last, int64_t tick, S dt, const HandRows<S>& who, const HandRows<S>& free, HandWorld<S>& world, const HandRows<S>& does, HandTold<S>& told) {
    std::array<int32_t, 1> count{};
    return counted(told, count, BOTH(carry_step)(LAWS, ROWS(things), ROWS(held), ROWS(flying), items(std::span(many)), last, tick, value(dt), ROWS(who), ROWS(free), WORLD, ROWS(does), TOLD));
}

template <class S> bool soundPushed(std::span<const int64_t, 6> words, std::span<const S, 5> numbers) { return BOTH(push_sound_thing)(items(words), items(numbers)); }
template <class S> S pushedBack(const HandLaws<S>& laws, S mass, int64_t friction) { return value(BOTH(push_resistance)(items(std::span(laws.numbers)), value(mass), friction)); }
template <class S> bool stepPushed(const HandLaws<S>& laws, const HandRows<S>& things, const HandRows<S>& now, int64_t last, int64_t tick, S dt, const HandRows<S>& who, HandWorld<S>& world, HandTold<S>& told) {
    std::array<int32_t, 1> count{};
    return counted(told, count, BOTH(push_step)(LAWS, ROWS(things), ROWS(now), last, tick, value(dt), ROWS(who), WORLD, TOLD));
}

template <class S> bool soundRope(std::span<const int64_t, 7> words, std::span<const S, 12> numbers) { return BOTH(rope_sound)(items(words), items(numbers)); }
template <class S> bool hangRope(std::span<const int64_t, 7> words, std::span<const S, 12> numbers, std::span<const S, 6> ends, std::span<S> beads) { return BOTH(rope_hang)(items(words), items(numbers), items(ends), items(beads)); }
template <class S> bool stepRopeRows(const HandLaws<S>& laws, const HandRows<S>& ropes, const HandRows<S>& now, std::vector<S>& beads, std::vector<S>& speeds, S dt, const HandRows<S>& who, const HandRows<S>& change, std::vector<S>& shown, HandTold<S>& told) {
    std::array<int32_t, 1> count{};
    return counted(told, count, BOTH(rope_step)(LAWS, ROWS(ropes), ROWS(now), list(beads), list(speeds), value(dt), ROWS(who), ROWS(change), list(shown), TOLD));
}

template <class S> bool soundDoor(std::span<const int64_t, 10> words, std::span<const S, 13> numbers) { return BOTH(door_sound)(items(words), items(numbers)); }
template <class S> std::array<S, 6> doorBox(std::span<const int64_t, 10> words, std::span<const S, 13> numbers, int64_t open) {
    std::array<S, 6> out;
    BOTH(door_box)(items(words), items(numbers), open, items(std::span(out)));
    return out;
}
template <class S> int doorSideOf(std::span<const S, 13> numbers, std::span<const S, 3> place) { return BOTH(door_side)(items(numbers), items(place)); }
template <class S> bool stepDoorRows(const HandLaws<S>& laws, const HandRows<S>& doors, LifeRow& now, int64_t last, int64_t tick, const HandRows<S>& orders, LifeWords keys, HandWorld<S>& world, LifeRow& shown, std::vector<S>& boxes, HandTold<S>& told) {
    std::array<int32_t, 1> count{};
    return counted(told, count, BOTH(door_step)(LAWS, ROWS(doors), list(now), last, tick, ROWS(orders), list(keys), WORLD, list(shown), list(boxes), TOLD));
}

template <class S> bool soundPlatform(const PlatformRows<S>& p) { return BOTH(platform_sound)(ROWS(p), list(p.places), list(p.waits)); }
template <class S> bool stepPlatformRows(const HandLaws<S>& laws, const PlatformRows<S>& p, const HandRows<S>& now, LifeWords riders, int64_t tick, S dt, LifeWords orders, LifeWords stands, LifeRow& aboard, HandTold<S>& told) {
    std::array<int32_t, 1> count{};
    return counted(told, count, BOTH(platform_step)(LAWS, ROWS(p), list(p.places), list(p.waits), ROWS(now), list(riders), tick, value(dt), list(orders), list(stands), list(aboard), TOLD));
}

bool soundBreaking(const BreakRows& t) { return nemi_fdg_break_sound(list(t.things), list(t.rules), list(t.steps), list(t.pieces)); }
int64_t harmDone(LifeWords thing, LifeWords rules, int64_t kind, int64_t amount) { return nemi_fdg_break_scaled(list(thing), list(rules), kind, amount); }
int64_t harmNeeded(LifeWords thing, LifeWords rules, int64_t kind) { return nemi_fdg_break_threshold(list(thing), list(rules), kind); }
bool stepBreaking(const BreakRows& t, LifeRow& now, LifeWords blows, LifeRow& events, LifeRow& falls) {
    const SmallMemory memory;
    std::array<int32_t, 1> ok{};
    const fl_arr_long out = nemi_fdg_break_step(list(t.things), list(t.rules), list(t.steps), list(t.pieces), list(now), list(blows), items(std::span(ok)));
    events.assign(out.ptr + 1, out.ptr + out.ptr[0]);
    falls.assign(out.ptr + out.ptr[0], out.ptr + out.len);
    return ok[0] != 0;
}

template <class S> int hullOf(std::span<const S> blocks, std::span<S, 5> out, std::vector<S>& points) { return BOTH(boat_hull)(items(blocks), items(out), list(points)); }
template <class S> void turnedBy(std::span<S, 6> way) { BOTH(boat_turned)(items(way)); }
template <class S> int stepBoatRows(std::span<const S, 9> laws, std::span<const S, 5> frame, std::span<const S> points, std::span<S, 12> now, S throttle, S rudder, S dt, std::span<S, 4> ask, bool (*water)(void*, int32_t), void* world, std::span<S, 2> told) {
    return BOTH(boat_step)(items(laws), items(frame), items(points), items(now), value(throttle), value(rudder), value(dt), items(ask), {water, world}, items(told));
}
template <class S> int stepAircraftRows(std::span<const S, 13> laws, std::span<S, 9> now, std::span<const S, 7> does, S dt, std::span<S, 4> told) { return BOTH(aircraft_step)(items(laws), items(now), items(does), value(dt), items(told)); }

#define OF(S)                                                                                                                                                                                                                        \
    template std::string handFault(const HandLaws<S>&);                                                                                                                                                                              \
    template bool soundCarried(std::span<const int64_t, 4>, std::span<const S, 4>);                                                                                                                                                  \
    template void holdPlace(const HandLaws<S>&, std::span<S, 5>);                                                                                                                                                                    \
    template int64_t carrySpeed(const HandLaws<S>&, S);                                                                                                                                                                              \
    template S throwForce(const HandLaws<S>&, int64_t);                                                                                                                                                                              \
    template void throwSpeed(const HandLaws<S>&, std::span<S, 6>, int64_t);                                                                                                                                                          \
    template size_t foreseeThrow(const HandLaws<S>&, std::span<const int64_t, 4>, std::span<const S, 4>, std::span<int64_t, 4>, std::span<S, 6>, HandWorld<S>&, S, std::span<S>, std::span<int64_t, 2>);                               \
    template bool stepCarried(const HandLaws<S>&, const HandRows<S>&, const HandRows<S>&, const HandRows<S>&, std::array<int32_t, 2>&, int64_t, int64_t, S, const HandRows<S>&, const HandRows<S>&, HandWorld<S>&, const HandRows<S>&, HandTold<S>&); \
    template bool soundPushed(std::span<const int64_t, 6>, std::span<const S, 5>);                                                                                                                                                   \
    template S pushedBack(const HandLaws<S>&, S, int64_t);                                                                                                                                                                           \
    template bool stepPushed(const HandLaws<S>&, const HandRows<S>&, const HandRows<S>&, int64_t, int64_t, S, const HandRows<S>&, HandWorld<S>&, HandTold<S>&);                                                                      \
    template bool soundRope(std::span<const int64_t, 7>, std::span<const S, 12>);                                                                                                                                                    \
    template bool hangRope(std::span<const int64_t, 7>, std::span<const S, 12>, std::span<const S, 6>, std::span<S>);                                                                                                                \
    template bool stepRopeRows(const HandLaws<S>&, const HandRows<S>&, const HandRows<S>&, std::vector<S>&, std::vector<S>&, S, const HandRows<S>&, const HandRows<S>&, std::vector<S>&, HandTold<S>&);                               \
    template bool soundDoor(std::span<const int64_t, 10>, std::span<const S, 13>);                                                                                                                                                   \
    template std::array<S, 6> doorBox(std::span<const int64_t, 10>, std::span<const S, 13>, int64_t);                                                                                                                                \
    template int doorSideOf(std::span<const S, 13>, std::span<const S, 3>);                                                                                                                                                          \
    template bool stepDoorRows(const HandLaws<S>&, const HandRows<S>&, LifeRow&, int64_t, int64_t, const HandRows<S>&, LifeWords, HandWorld<S>&, LifeRow&, std::vector<S>&, HandTold<S>&);                                           \
    template bool soundPlatform(const PlatformRows<S>&);                                                                                                                                                                             \
    template bool stepPlatformRows(const HandLaws<S>&, const PlatformRows<S>&, const HandRows<S>&, LifeWords, int64_t, S, LifeWords, LifeWords, LifeRow&, HandTold<S>&);                                                             \
    template int hullOf(std::span<const S>, std::span<S, 5>, std::vector<S>&);                                                                                                                                                       \
    template void turnedBy(std::span<S, 6>);                                                                                                                                                                                         \
    template int stepBoatRows(std::span<const S, 9>, std::span<const S, 5>, std::span<const S>, std::span<S, 12>, S, S, S, std::span<S, 4>, bool (*)(void*, int32_t), void*, std::span<S, 2>);                                       \
    template int stepAircraftRows(std::span<const S, 13>, std::span<S, 9>, std::span<const S, 7>, S, std::span<S, 4>);
OF(Fixed)
OF(FloatReal)

} // namespace nemi::fledge

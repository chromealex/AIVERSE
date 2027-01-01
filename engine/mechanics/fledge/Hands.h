#pragma once
// Things that are carried, thrown and pushed, ropes, doors, platforms, things that break, boats and aircraft: rows of numbers for carrying.fdg, pushing.fdg,
// ropes.fdg, door_moves.fdg, platforms.fdg, breaking_things.fdg and boats.fdg, which say what stands where.
#include "engine/mechanics/fledge/Life.h"

namespace nemi::fledge {

// The settings of nemilib/mechanics/InteractionConfig.h in their order.
template <class S> struct HandLaws {
    std::array<S, 11> numbers;
    std::array<int64_t, 7> counts;
};
template <class S> struct HandRows {
    LifeRow& words;
    std::vector<S>& numbers;
};
// The memory of one call: `row()` for words, `places()` for numbers, `rows()` for both.
template <class S> struct HandRoom {
    LifeRoom words;
    LifePlaces<S> numbers;
    LifeRow& row() { return words.row(); }
    std::vector<S>& places() { return numbers.row(); }
    HandRows<S> rows() { return {words.row(), numbers.row()}; }
};
// The world as handling.fdg asks it: the question stands in `ask`, `look` gets the bodies not to look at.
template <class S> struct HandWorld {
    std::array<S, 13> ask{};
    int64_t (*look)(void*, int64_t, int64_t) = nullptr;
    void* world = nullptr;
};
// What happened: five words and a place each.
template <class S> struct HandTold {
    LifeRow& words;
    std::vector<S>& places;
    size_t many = 0;
    void room(size_t most) {
        words.resize(5 * most);
        places.resize(3 * most);
    }
};

template <class S> std::string handFault(const HandLaws<S>& laws);

template <class S> bool soundCarried(std::span<const int64_t, 4> words, std::span<const S, 4> numbers);
template <class S> void holdPlace(const HandLaws<S>& laws, std::span<S, 5> who);
template <class S> int64_t carrySpeed(const HandLaws<S>& laws, S mass);
int64_t carryCharge(std::span<const int64_t, 7> counts, bool charging, int64_t since, int64_t tick);
template <class S> S throwForce(const HandLaws<S>& laws, int64_t charge);
template <class S> void throwSpeed(const HandLaws<S>& laws, std::span<S, 6> who, int64_t charge);
// Gives how many places there are; `told` gets 1 for landed and what it hit.
template <class S> size_t foreseeThrow(const HandLaws<S>& laws, std::span<const int64_t, 4> thing, std::span<const S, 4> numbers, std::span<int64_t, 4> flight, std::span<S, 6> flies, HandWorld<S>& world, S dt, std::span<S> places, std::span<int64_t, 2> told);
// `held` and `flying` have room for as many as may come; `many` says how many there are, before and after.
template <class S> bool stepCarried(const HandLaws<S>& laws, const HandRows<S>& things, const HandRows<S>& held, const HandRows<S>& flying, std::array<int32_t, 2>& many, int64_t last, int64_t tick, S dt, const HandRows<S>& who, const HandRows<S>& free, HandWorld<S>& world, const HandRows<S>& does, HandTold<S>& told);

template <class S> bool soundPushed(std::span<const int64_t, 6> words, std::span<const S, 5> numbers);
template <class S> S pushedBack(const HandLaws<S>& laws, S mass, int64_t friction);
template <class S> bool stepPushed(const HandLaws<S>& laws, const HandRows<S>& things, const HandRows<S>& now, int64_t last, int64_t tick, S dt, const HandRows<S>& who, HandWorld<S>& world, HandTold<S>& told);

template <class S> bool soundRope(std::span<const int64_t, 7> words, std::span<const S, 12> numbers);
template <class S> bool hangRope(std::span<const int64_t, 7> words, std::span<const S, 12> numbers, std::span<const S, 6> ends, std::span<S> beads);
template <class S> bool stepRopeRows(const HandLaws<S>& laws, const HandRows<S>& ropes, const HandRows<S>& now, std::vector<S>& beads, std::vector<S>& speeds, S dt, const HandRows<S>& who, const HandRows<S>& change, std::vector<S>& shown, HandTold<S>& told);

template <class S> bool soundDoor(std::span<const int64_t, 10> words, std::span<const S, 13> numbers);
template <class S> std::array<S, 6> doorBox(std::span<const int64_t, 10> words, std::span<const S, 13> numbers, int64_t open);
template <class S> int doorSideOf(std::span<const S, 13> numbers, std::span<const S, 3> place);
template <class S> bool stepDoorRows(const HandLaws<S>& laws, const HandRows<S>& doors, LifeRow& now, int64_t last, int64_t tick, const HandRows<S>& orders, LifeWords keys, HandWorld<S>& world, LifeRow& shown, std::vector<S>& boxes, HandTold<S>& told);

template <class S> struct PlatformRows {
    LifeRow& words;
    std::vector<S>&numbers, &places;
    LifeRow& waits;
};
template <class S> bool soundPlatform(const PlatformRows<S>& platform);
template <class S> bool stepPlatformRows(const HandLaws<S>& laws, const PlatformRows<S>& platforms, const HandRows<S>& now, LifeWords riders, int64_t tick, S dt, LifeWords orders, LifeWords stands, LifeRow& aboard, HandTold<S>& told);

struct BreakRows {
    LifeRow &things, &rules, &steps, &pieces;
};
bool soundBreaking(const BreakRows& thing);
int64_t harmDone(LifeWords thing, LifeWords rules, int64_t kind, int64_t amount);
int64_t harmNeeded(LifeWords thing, LifeWords rules, int64_t kind);
bool stepBreaking(const BreakRows& things, LifeRow& now, LifeWords blows, LifeRow& events, LifeRow& falls);

// Gives how many blocks displace water, -1 if something is wrong.
template <class S> int hullOf(std::span<const S> blocks, std::span<S, 5> out, std::vector<S>& points);
template <class S> void turnedBy(std::span<S, 6> way);
template <class S> int stepBoatRows(std::span<const S, 9> laws, std::span<const S, 5> frame, std::span<const S> points, std::span<S, 12> now, S throttle, S rudder, S dt, std::span<S, 4> ask, bool (*water)(void*, int32_t), void* world, std::span<S, 2> told);
template <class S> int stepAircraftRows(std::span<const S, 13> laws, std::span<S, 9> now, std::span<const S, 7> does, S dt, std::span<S, 4> told);

} // namespace nemi::fledge

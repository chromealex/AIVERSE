#pragma once
// Doors, gates and lifts of a house that move in the world, and the order of its work in one tick: engine/fledge/house_doors.fdg, house_orders.fdg.
#include "engine/buildings/BuildingRules.h"
#include <map>

namespace nemi::building::rules {
enum class Moved : int32_t { Done, Lost, Refused, Broken, Blocked, Busy, Idle, There, Nobody };
enum LeafAsk : int32_t { LeafOurs, LeafTake, LeafPut, LeafStands, LeafChange };

struct Opening {
    int64_t share, open, moves, goal, changed, owners;
};
// All openings of a house. `box`: both leaves before a step, both after it, the ways of both, all together.
struct Openings {
    int64_t broken = 0, waits = 0, number = 0, at = 0;
    std::vector<Opening> rows;
    std::vector<world::Bounds> shut;
    std::vector<uint8_t> rises;
    std::array<world::Bounds, 7> box{};
};
Moved beginOpening(Openings&, int32_t at, bool open, uint32_t owners, uint32_t known);
Moved advanceOpening(Openings&, int32_t leaves, uint32_t step, Asker);
Moved setOpening(Openings&, int32_t at, bool open, uint32_t owners, uint32_t known, Asker);
int32_t openingsFault(const Openings&, std::span<const int64_t> ids, std::span<const int64_t> saved);
struct SavedOpening {
    int64_t at, changed, owners, goal, moves;
};
bool resumeOpenings(Openings&, std::span<const SavedOpening>, uint32_t known);

Moved swapLeaves(int32_t leaves, bool was, bool will, Asker);
int32_t leavesAgree(std::span<const uint8_t> held, Asker);
int32_t holdLeaves(std::span<const uint8_t> open, int32_t leaves, Asker);
bool swapLandings(std::span<const uint8_t> open, std::span<const uint8_t> now, Asker);
// Is this box in the world, or, with nullptr, none of that number?
inline bool isInWorld(const world::SpatialWorld& spatial, uint32_t id, const world::Bounds* want) {
    const auto it = spatial.colliders().find(id);
    if (it == spatial.colliders().end() || !want) return it == spatial.colliders().end() && !want;
    return it->second.bounds.min == want->min && it->second.bounds.max == want->max;
}
// Answers for leaves in the world: id(leaf), box(leaf, after), and `other` for what is not about their boxes.
template <class Id, class Box, class Other> auto inWorld(world::SpatialWorld& spatial, Id id, Box box, Other other) {
    return [&spatial, id, box, other](int32_t what, int32_t a, int32_t b) -> int64_t {
        switch (what) {
        case LeafOurs: {
            if (b == 0) return isInWorld(spatial, id(a), nullptr);
            const world::Bounds want = box(a, 0);
            return isInWorld(spatial, id(a), &want);
        }
        case LeafTake: return spatial.remove(id(a)), 1;
        case LeafPut: return spatial.add({id(a), box(a, b)});
        default: return other(what, a, b);
        }
    };
}

world::Bounds openingsReach(std::span<const world::Bounds> shut, const world::Bounds* more);
// The ground: where it starts, how large a cell is, how high somebody is who stands there.
struct Ground {
    Real x, z, cell, tall;
};
void groundStays(const Ground&, int32_t x, int32_t z, std::span<const Real> heights, std::span<const world::Bounds>, std::span<uint8_t> marks);
bool groundBetween(const Ground&, const std::array<int32_t, 4>& cells, std::span<const Real> here, std::span<const Real> there, uint32_t i, uint32_t j,
    std::span<const world::Bounds>, std::array<int32_t, 2>& which);

bool ridersFit(std::span<const world::Bounds> now, std::span<const world::Bounds> then, std::span<const uint64_t> whose, std::span<const uint64_t> riders, Real rise);
bool feetOver(Vec3 feet, Vec3 one, Vec3 other, Real level, Real rim, Real loose);
int32_t riderLifted(uint64_t last, uint64_t number, int64_t from, int64_t to, int64_t most);

// The order of one tick. All give 0 or what went wrong.
enum OrderAsk : int32_t {
    OrderWaiting, OrderRetry, OrderMoving, OrderAdvance, OrderNext, OrderAlive, OrderGuard, OrderLate, OrderKnown, OrderToggles, OrderOpens, OrderQuick,
    OrderMay, OrderBegin, OrderSet, OrderSay, OrderSettle
};
enum OrderAnswer : int32_t { AnswerGood, AnswerOwn, AnswerRetired, AnswerOwner, AnswerReordered, AnswerUnknown, AnswerSpeed, AnswerFar };
enum OrderWrong : int32_t { OrderPending = 1, OrderStuck, OrderUnderway, OrderQueued, OrderUntold, OrderUnheard };
int32_t slabsTick(bool stepped, Asker);
int32_t leavesTick(Asker);
int32_t mayEnqueue(bool good, uint64_t last, uint64_t actor, uint64_t number, std::span<const uint64_t> waiting, size_t most);

enum LiftAsk : int32_t { LiftOwned, LiftShuts, LiftStands, LiftTry, LiftSpent, LiftGo, LiftRiders, LiftCheck, LiftPublish, LiftCommit };
int32_t rideAuthored(uint32_t spendMs, uint32_t doorsMs, Asker);
enum LiftsAsk : int32_t { LiftsShuts = 1, LiftsStands, LiftsReopen, LiftsAdvance, LiftsDoors, LiftsFloor, LiftsShow, LiftsOff };
int32_t liftsTick(size_t lifts, bool doors, bool sensor, Asker);
enum RetireAsk : int32_t { RetireHere, RetireLives, RetireMarked, RetireBound, RetireLanded, RetireLater, RetireGone, RetireOld };
int32_t retire(size_t many, Asker);
int32_t newerFrame(uint64_t tick, uint64_t last, bool some, std::span<const uint64_t> now, std::span<const uint64_t> before);
} // namespace nemi::building::rules

// The C++ side of engine/buildings/BuildingDoorRules.h.
#include "engine/buildings/BuildingDoorRules.h"
#include "engine/buildings/fledge/Asked.h"
#include <algorithm>

namespace nemi::building::rules {
using namespace fledge::detail;

namespace {
std::span<const Real> reals(std::span<const world::Bounds> list) { return {list.empty() ? nullptr : &list.data()->min.x, 6 * list.size()}; }
std::span<const Real> reals(const Vec3& v) { return {&v.x, 3}; }
static_assert(sizeof(world::Bounds) == 6 * sizeof(Real) && sizeof(Opening) == 6 * sizeof(int64_t) && sizeof(SavedOpening) == 5 * sizeof(int64_t));
std::span<int64_t> known(Openings& o) { return {&o.broken, 4}; }
std::span<int64_t> rows(Openings& o) { return {o.rows.empty() ? nullptr : &o.rows.data()->share, 6 * o.rows.size()}; }
std::span<Real> boxes(Openings& o) { return {&o.box[0].min.x, 6 * o.box.size()}; }
}

#define NEMI_REAL_CALL(name) pick<Real>(nemi_fdg_##name, nemi_fdg_##name##_float)

Moved beginOpening(Openings& o, int32_t at, bool open, uint32_t owners, uint32_t all) {
    const SmallMemory memory;
    return Moved(nemi_fdg_leaf_begin(items(known(o)), items(rows(o)), at, open, int64_t(owners), int64_t(all)));
}
Moved advanceOpening(Openings& o, int32_t leaves, uint32_t step, Asker ask) {
    return Moved(asked(ask, [&](auto at, auto user) {
        return NEMI_REAL_CALL(leaf_advance)(items(known(o)), items(rows(o)), items(reals(o.shut)), items(std::span<const uint8_t>(o.rises)), leaves,
            int32_t(std::min(step, 1000u)), items(boxes(o)), {at, user});
    }));
}
Moved setOpening(Openings& o, int32_t at, bool open, uint32_t owners, uint32_t all, Asker ask) {
    return Moved(asked(ask, [&](auto to, auto user) {
        return NEMI_REAL_CALL(leaf_set)(items(known(o)), items(rows(o)), items(reals(o.shut)), at, open, int64_t(owners), int64_t(all), items(boxes(o)),
            {to, user});
    }));
}
int32_t openingsFault(const Openings& o, std::span<const int64_t> ids, std::span<const int64_t> saved) {
    const SmallMemory memory;
    const std::span<const int64_t> all(o.rows.empty() ? nullptr : &o.rows.data()->share, 6 * o.rows.size());
    return NEMI_REAL_CALL(leaf_fault)(items(all), items(ids), items(reals(o.shut)), items(saved));
}
bool resumeOpenings(Openings& o, std::span<const SavedOpening> saved, uint32_t all) {
    const SmallMemory memory;
    const std::span<const int64_t> list(saved.empty() ? nullptr : &saved.data()->at, 5 * saved.size());
    return nemi_fdg_leaf_resume(items(known(o)), items(rows(o)), items(list), int64_t(all));
}

Moved swapLeaves(int32_t leaves, bool was, bool will, Asker ask) {
    return Moved(asked(ask, [&](auto at, auto user) { return nemi_fdg_leaf_swap(0, leaves, was, will, {at, user}); }));
}
int32_t leavesAgree(std::span<const uint8_t> held, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_leaf_agree(items(held), {at, user}); });
}
int32_t holdLeaves(std::span<const uint8_t> open, int32_t leaves, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_leaf_hold(items(open), leaves, {at, user}); });
}
bool swapLandings(std::span<const uint8_t> open, std::span<const uint8_t> now, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_leaf_landings(items(open), items(now), {at, user}); });
}

world::Bounds openingsReach(std::span<const world::Bounds> shut, const world::Bounds* more) {
    const SmallMemory memory;
    world::Bounds out = more ? *more : world::Bounds{};
    NEMI_REAL_CALL(leaf_reach)(items(reals(shut)), more != nullptr, items(std::span<Real>(&out.min.x, 6)));
    return out;
}
void groundStays(const Ground& g, int32_t x, int32_t z, std::span<const Real> heights, std::span<const world::Bounds> list, std::span<uint8_t> marks) {
    const SmallMemory memory;
    NEMI_REAL_CALL(leaf_stays)(items(std::span<const Real>(&g.x, 4)), x, z, items(heights), items(reals(list)), items(marks));
}
bool groundBetween(const Ground& g, const std::array<int32_t, 4>& cells, std::span<const Real> here, std::span<const Real> there, uint32_t i, uint32_t j,
    std::span<const world::Bounds> list, std::array<int32_t, 2>& which) {
    if (i >= here.size() || j >= there.size()) return false;
    const SmallMemory memory;
    return NEMI_REAL_CALL(leaf_between)(items(std::span<const Real>(&g.x, 4)), items(std::span(cells)), items(here), items(there), int32_t(i), int32_t(j),
        items(reals(list)), items(std::span(which)));
}

bool ridersFit(std::span<const world::Bounds> now, std::span<const world::Bounds> then, std::span<const uint64_t> whose, std::span<const uint64_t> riders, Real rise) {
    const ThreadMemory memory;
    return NEMI_REAL_CALL(lift_riders_fit)(items(reals(now)), items(reals(then)), items(whose), items(riders), items(std::span<const Real>(&rise, 1)));
}
bool feetOver(Vec3 feet, Vec3 one, Vec3 other, Real level, Real rim, Real loose) {
    const SmallMemory memory;
    const std::array<Real, 3> n{level, rim, loose};
    return NEMI_REAL_CALL(lift_over)(items(reals(feet)), items(reals(one)), items(reals(other)), items(std::span(n)));
}
int32_t riderLifted(uint64_t last, uint64_t number, int64_t from, int64_t to, int64_t most) {
    const SmallMemory memory;
    return nemi_fdg_lift_lifted(last, number, from, to, most);
}

int32_t slabsTick(bool stepped, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_order_slabs(stepped, {at, user}); });
}
int32_t leavesTick(Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_order_leaves({at, user}); });
}
int32_t mayEnqueue(bool good, uint64_t last, uint64_t actor, uint64_t number, std::span<const uint64_t> waiting, size_t most) {
    const SmallMemory memory;
    return nemi_fdg_order_enqueue(good, last, actor, number, items(waiting), int32_t(most));
}
int32_t rideAuthored(uint32_t spendMs, uint32_t doorsMs, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_order_ride(int64_t(spendMs), int64_t(doorsMs), {at, user}); });
}
int32_t liftsTick(size_t lifts, bool doors, bool sensor, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_order_lifts(int32_t(lifts), doors, sensor, {at, user}); });
}
int32_t retire(size_t many, Asker ask) {
    return asked(ask, [&](auto at, auto user) { return nemi_fdg_order_retire(int32_t(many), {at, user}); });
}
int32_t newerFrame(uint64_t tick, uint64_t last, bool some, std::span<const uint64_t> now, std::span<const uint64_t> before) {
    const SmallMemory memory;
    return nemi_fdg_order_newer(tick, last, some, items(now), items(before));
}
} // namespace nemi::building::rules

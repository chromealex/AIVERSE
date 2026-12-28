#include "CircleWays.h"
#include "Call.h"

namespace nemi::fledge {
using namespace detail;
namespace {

#define CALL(name) pick<S>(nemi_fdg_circles_##name, nemi_fdg_circles_##name##_float)

template <class T> Items list(const std::vector<T>& from) { return items(std::span<const T>(from)); }
fl_arr_int numbers(const std::vector<uint32_t>& from) { return view(std::span<const uint32_t>(from)); }

} // namespace

template <class S> void CircleWayTables<S>::clear() {
    pos.assign(nodeCount(), {});
    angle.assign(nodeCount(), {});
    circle.assign(nodeCount(), kCircleNone);
    valid.assign(nodeCount(), 0);
    segCost.assign(segCount(), 0);
    arcNext.assign(nodeCount(), kCircleNone);
    arcCost.assign(nodeCount(), 0);
    block.assign(size_t(n) * n * 2, {});
    blockValid.assign(size_t(n) * n, 0);
}

template <class S> void fillCircleTables(CircleWayTables<S>& t, S skin) {
    t.clear();
    const ThreadMemory memory;
    CALL(fill)(list(t.circles), list(t.points), list(t.pos), list(t.angle), list(t.block), numbers(t.circle), numbers(t.segCost),
               numbers(t.arcNext), numbers(t.arcCost), list(t.valid), list(t.blockValid), value(skin));
}

template <class S> RoundWay circleWay(const CircleWayTables<S>& t, std::span<const RoundLink> links, uint32_t most) {
    if (t.m != links.size() * 2 + 2) return {};
    const ThreadMemory memory;
    const auto found = CALL(way)(int32_t(t.n), int32_t(t.m), list(t.pos), numbers(t.circle), numbers(t.segCost), numbers(t.arcNext),
                                 numbers(t.arcCost), list(t.valid), items(links), most);
    static_assert(sizeof(*found.ptr) == sizeof(RoundStep));
    RoundWay out{copiedAs<RoundStep>(found)};
    const int32_t cost = out.steps.back().from;
    out.steps.pop_back();
    if (cost >= 0) out.cost = uint32_t(cost), out.reached = true;
    return out;
}

#define BOTH(S) \
    template struct CircleWayTables<S>; \
    template void fillCircleTables(CircleWayTables<S>&, S); \
    template RoundWay circleWay(const CircleWayTables<S>&, std::span<const RoundLink>, uint32_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

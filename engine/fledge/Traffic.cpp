#include "Traffic.h"
#include "Call.h"
#include "engine/core/Fixed.h"
#include <bit>

namespace nemi::fledge {
using detail::SmallMemory;
using detail::copiedAs;
using detail::items;
using detail::pick;
using detail::value;

namespace {
template <class S> detail::Items flat(std::span<const BasicVec2<S>> list) {
    static_assert(sizeof(BasicVec2<S>) == 2 * sizeof(S));
    return {const_cast<BasicVec2<S>*>(list.data()), list.size() * 2, sizeof(S)};
}
template <class S, class List> std::vector<BasicVec2<S>> places(const List& list) {
    std::vector<BasicVec2<S>> out(size_t(list.len) / 2);
    if (!out.empty()) std::memcpy(static_cast<void*>(out.data()), list.ptr, out.size() * sizeof(BasicVec2<S>));
    return out;
}
} // namespace
#define CALL(name) pick<S>(nemi_fdg_##name, nemi_fdg_##name##_float)
#define PLACE(call) std::bit_cast<BasicVec2<S>>(call)
#define LINE(r) flat(r.line), items(r.at)

template <class S> std::vector<int32_t> streets(int32_t wide, int32_t high, std::span<const uint8_t> road, S lane, int32_t parking, int32_t widest, std::span<int32_t> roadAt, std::span<int32_t> junctionAt) {
    const SmallMemory memory;
    return copiedAs<int32_t>(CALL(traffic_net)(wide, high, items(road), value(lane), parking, widest, items(roadAt), items(junctionAt)));
}
template <class S> BasicVec2<S> roadHeading(const RoadLine<S>& r, S along) {
    const SmallMemory memory;
    return PLACE(CALL(traffic_heading)(LINE(r), value(along)));
}
template <class S> BasicVec2<S> roadMiddle(const RoadLine<S>& r, S along) {
    const SmallMemory memory;
    return PLACE(CALL(traffic_middle)(LINE(r), value(r.size), value(along)));
}
template <class S> BasicVec2<S> roadPlace(const RoadLine<S>& r, S along, S across) {
    const SmallMemory memory;
    return PLACE(CALL(traffic_place)(LINE(r), value(r.size), value(along), value(across)));
}
template <class S> BasicVec2<S> nearestOnRoad(const RoadLine<S>& r, BasicVec2<S> p) {
    const SmallMemory memory;
    return PLACE(CALL(traffic_nearest)(LINE(r), value(p)));
}
template <class S> std::vector<BasicVec2<S>> laneLine(const RoadLine<S>& r, S across, S from, S to, int32_t way) {
    const SmallMemory memory;
    return places<S>(CALL(traffic_lane_line)(LINE(r), value(r.size), value(across), value(from), value(to), way));
}
template <class S> bool driveTo(DriverDoes<S>& out, const DriverHow<S>& how, S yaw, S speed, BasicVec2<S> from, BasicVec2<S> to, S wanted) {
    const SmallMemory memory;
    return CALL(traffic_drive)(detail::Items{&out, 3, sizeof(S)}, value(how.steer), value(how.throttle), value(how.brake), value(how.dead), value(yaw), value(speed), value(from), value(to), value(wanted));
}
template <class S> BasicVec2<S> pursue(BasicVec2<S> p, std::span<const BasicVec2<S>> points, S ahead) {
    const SmallMemory memory;
    return PLACE(CALL(traffic_pursue)(value(p), flat(points), value(ahead)));
}
template <class S> std::vector<BasicVec2<S>> roadBend(BasicVec2<S> a, BasicVec2<S> b, BasicVec2<S> c, int32_t steps) {
    const SmallMemory memory;
    return places<S>(CALL(traffic_bend)(value(a), value(b), value(c), steps));
}

void walkField(int32_t wide, int32_t high, std::span<const uint8_t> walk, int32_t start, std::span<int32_t> steps, std::span<int32_t> before, int32_t most) {
    const SmallMemory memory;
    nemi_fdg_traffic_walk_field(wide, high, items(walk), start, items(steps), items(before), most);
}
std::vector<int32_t> walkWay(int32_t wide, int32_t high, std::span<const uint8_t> walk, int32_t start, int32_t goal, std::span<int32_t> seen, int32_t stamp, std::span<int32_t> steps, std::span<int32_t> before, int32_t most) {
    const SmallMemory memory;
    return copiedAs<int32_t>(nemi_fdg_traffic_walk_way(wide, high, items(walk), start, goal, items(seen), stamp, items(steps), items(before), most));
}

int32_t wideExit(std::span<const DetourRoad> roads, int32_t junctions, std::span<const int32_t> sides, int32_t here, int32_t entered, int32_t from, int32_t destination, int32_t usual) {
    static_assert(sizeof(DetourRoad) == sizeof(::DetourRoad));
    const detail::ThreadMemory memory;
    return nemi_fdg_traffic_wide_exit(items(roads), junctions, items(sides), here, entered, from, destination, usual);
}
template <class S> std::vector<BasicVec2<S>> roadAround(BasicVec2<S> start, BasicVec2<S> goal, const RoadAround<std::type_identity_t<S>>& how, bool (*clear)(void*, std::type_identity_t<S>, std::type_identity_t<S>), void* asked) {
    struct Asked {
        bool (*clear)(void*, S, S);
        void* owner;
    } who{clear, asked};
    const auto ask = [](void* to, int64_t x, int64_t y) { return static_cast<Asked*>(to)->clear(static_cast<Asked*>(to)->owner, std::bit_cast<S>(x), std::bit_cast<S>(y)); };
    const detail::ThreadMemory memory;
    return places<S>(CALL(traffic_around)(value(start), value(goal), value(how.step), value(how.near), value(how.leg), how.radius, how.looks, {ask, &who}));
}

#define BOTH(S) \
    template std::vector<BasicVec2<S>> roadAround(BasicVec2<S>, BasicVec2<S>, const RoadAround<S>&, bool (*)(void*, S, S), void*); \
    template std::vector<int32_t> streets(int32_t, int32_t, std::span<const uint8_t>, S, int32_t, int32_t, std::span<int32_t>, std::span<int32_t>); \
    template BasicVec2<S> roadHeading(const RoadLine<S>&, S); \
    template BasicVec2<S> roadMiddle(const RoadLine<S>&, S); \
    template BasicVec2<S> roadPlace(const RoadLine<S>&, S, S); \
    template BasicVec2<S> nearestOnRoad(const RoadLine<S>&, BasicVec2<S>); \
    template std::vector<BasicVec2<S>> laneLine(const RoadLine<S>&, S, S, S, int32_t); \
    template bool driveTo(DriverDoes<S>&, const DriverHow<S>&, S, S, BasicVec2<S>, BasicVec2<S>, S); \
    template BasicVec2<S> pursue(BasicVec2<S>, std::span<const BasicVec2<S>>, S); \
    template std::vector<BasicVec2<S>> roadBend(BasicVec2<S>, BasicVec2<S>, BasicVec2<S>, int32_t);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

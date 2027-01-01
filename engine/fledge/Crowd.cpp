#include "Crowd.h"
#include "Call.h"
#include <array>
#include <stdexcept>

namespace nemi::fledge {
using namespace detail;
namespace {

#define CALL(name) pick<S>(nemi_fdg_crowd_##name, nemi_fdg_crowd_##name##_float)

template <class S, class T> Items row(const T* from, size_t count) {
    static_assert(sizeof(T) % sizeof(S) == 0);
    return {const_cast<T*>(from), count * (sizeof(T) / sizeof(S)), sizeof(S)};
}
template <class S> Items flat(std::span<const BasicVec3<S>> list) { return row<S>(list.data(), list.size()); }

template <class S, class List> std::vector<BasicVec3<S>> threes(const List& list) {
    const S* from = reinterpret_cast<const S*>(list.ptr);
    std::vector<BasicVec3<S>> out;
    for (int64_t i = 0; i + 2 < list.len; i += 3) out.push_back({from[i], from[i + 1], from[i + 2]});
    return out;
}

} // namespace

template <class S> BasicVec2<S> keepClear(const CrowdBody<S>& body, std::span<const CrowdOther<S>> others, S ahead, S step) {
    std::array<S, 10> me{body.place.x, body.place.y, body.velocity.x, body.velocity.y, body.wish.x, body.wish.y, body.radius, body.speed};
    const ThreadMemory memory;
    CALL(avoid)(row<S>(me.data(), me.size()), row<S>(others.data(), others.size()), value(ahead), value(step));
    return {me[8], me[9]};
}

template <class S> std::vector<BasicVec3<S>> flock(const FlockRules<S>& rules, std::span<const FlockBird<S>> birds,
                                                   std::span<const BasicVec3<S>> goals, std::span<const BasicVec3<S>> pushes) {
    if (goals.size() > birds.size() || (!pushes.empty() && pushes.size() != goals.size())) throw std::invalid_argument("flock: wrong count of goals or pushes");
    std::vector<int64_t> ids;
    std::vector<BasicVec3<S>> rows;
    for (const auto& b : birds) {
        ids.push_back(b.id);
        rows.push_back(b.position);
        rows.push_back(b.velocity);
    }
    const std::vector<BasicVec3<S>> still(pushes.empty() ? goals.size() : 0);
    const ThreadMemory memory;
    return threes<S>(CALL(flock)(row<S>(&rules, 1), items(std::span(ids)), flat(std::span<const BasicVec3<S>>(rows)), flat(goals),
                                              flat(pushes.empty() ? std::span<const BasicVec3<S>>(still) : pushes)));
}

template <class S> std::vector<BasicVec3<S>> formation(Formation shape, int32_t members, S space) {
    const ThreadMemory memory;
    return threes<S>(CALL(formation)(int32_t(shape), members, value(space)));
}

template <class S> std::vector<BasicVec3<S>> formationSlots(BasicVec3<S> target, BasicVec3<S> way, std::span<const BasicVec3<S>> offsets) {
    const ThreadMemory memory;
    return threes<S>(CALL(slots)(row<S>(&target, 1), row<S>(&way, 1), flat(offsets)));
}

template <class S> BasicVec3<S> formationSlot3D(BasicVec3<S> leader, S yaw, S pitch, BasicVec3<S> offset) {
    const ThreadMemory memory;
    CALL(beside)(row<S>(&leader, 1), row<S>(&offset, 1), value(yaw), value(pitch));
    return leader;
}

#define BOTH(S) \
    template BasicVec2<S> keepClear(const CrowdBody<S>&, std::span<const CrowdOther<S>>, S, S); \
    template std::vector<BasicVec3<S>> flock(const FlockRules<S>&, std::span<const FlockBird<S>>, std::span<const BasicVec3<S>>, std::span<const BasicVec3<S>>); \
    template std::vector<BasicVec3<S>> formation(Formation, int32_t, S); \
    template std::vector<BasicVec3<S>> formationSlots(BasicVec3<S>, BasicVec3<S>, std::span<const BasicVec3<S>>); \
    template BasicVec3<S> formationSlot3D(BasicVec3<S>, S, S, BasicVec3<S>);
BOTH(Fixed)
BOTH(FloatReal)

} // namespace nemi::fledge

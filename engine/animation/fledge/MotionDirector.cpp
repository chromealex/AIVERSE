#include "engine/animation/fledge/MotionDirector.h"
#include "engine/fledge/Call.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;

namespace {
Items rows(const render::Pose& p) { return items(std::span(p)); }
Items rows(const MotionRows& r) { return {r.data, r.count, r.size}; }
template <class T> Items list(const std::vector<T>& v) { return items(std::span(v)); }
template <class T> T back(const auto& from) {
    static_assert(sizeof(T) == sizeof(from));
    T out;
    std::memcpy(static_cast<void*>(&out), &from, sizeof out);
    return out;
}
static_assert(sizeof(MotionRootRules) == sizeof(::RootRules) && sizeof(MotionGoalTrack) == sizeof(::GoalTrack) && sizeof(MotionUnderClip) == sizeof(::UnderClip) &&
              sizeof(MotionGoalBone) == sizeof(::GoalBone) && sizeof(MotionPoseWish) == sizeof(::PoseWish) && sizeof(MotionBoneTurn) == sizeof(::BoneTurn) &&
              sizeof(MotionMiss) == sizeof(::Miss));
}

#define WAY(w) items((w).points), items((w).lengths), (w).smooth, (w).closed
#define ROOT(r) WAY((r).way), items((r).timing), value((r).rules)

bool measureWay(const MotionWay& w, std::span<float> to) {
    const ThreadMemory memory;
    return nemi_fdg_motion_way_measure(items(w.points), w.smooth, w.closed, items(to));
}
render::float3 wayPlace(const MotionWay& w, float u) {
    const SmallMemory memory;
    return back<render::float3>(nemi_fdg_motion_way_place(items(w.points), w.smooth, w.closed, u));
}
render::float3 wayDirection(const MotionWay& w, float u) {
    const SmallMemory memory;
    return back<render::float3>(nemi_fdg_motion_way_direction(items(w.points), w.smooth, w.closed, u));
}
float wayAfter(const MotionWay& w, float distance) {
    const SmallMemory memory;
    return nemi_fdg_motion_way_after(int(w.points.size()), w.closed, items(w.lengths), distance);
}
render::float3 wayPlaceAfter(const MotionWay& w, float distance) {
    const SmallMemory memory;
    return back<render::float3>(nemi_fdg_motion_way_place_after(items(w.points), w.smooth, w.closed, items(w.lengths), distance));
}
render::float3 wayDirectionAfter(const MotionWay& w, float distance) {
    const SmallMemory memory;
    return back<render::float3>(nemi_fdg_motion_way_direction_after(items(w.points), w.smooth, w.closed, items(w.lengths), distance));
}

void motionRoot(const MotionRoot& r, float t, std::span<float, 8> to) {
    const SmallMemory memory;
    const auto out = nemi_fdg_motion_root(ROOT(r), t);
    static_assert(sizeof out == 8 * sizeof(float));
    std::memcpy(to.data(), &out, sizeof out);
}
float motionFar(const MotionRoot& r, float t) {
    const SmallMemory memory;
    return nemi_fdg_motion_far(ROOT(r), t);
}
MotionGoalKey motionGoal(const MotionGoalTrack& track, std::span<const MotionGoalKey> keys, float t) {
    const SmallMemory memory;
    return back<MotionGoalKey>(nemi_fdg_motion_goal(value(track), items(keys), t));
}
MotionPoseMix motionPoses(std::span<const float> times, float t) {
    const SmallMemory memory;
    return back<MotionPoseMix>(nemi_fdg_motion_poses(items(times), t));
}
void motionPlan(const MotionRoot& r, float fps, std::span<const MotionUnderClip> clips, std::span<const float> times, std::span<const MotionGoalTrack> tracks,
                std::span<const MotionGoalKey> keys, MotionRows frames, std::span<float> plays, MotionRows goals) {
    const ThreadMemory memory;
    nemi_fdg_motion_plan(ROOT(r), fps, items(clips), items(times), items(tracks), items(keys), rows(frames), items(plays), rows(goals));
}

void motionFrame(render::Pose& pose, std::vector<render::mat4>& world, std::span<const int> parents, std::span<const int> order, const void* frame, MotionRows first,
                 MotionRows second, int root, render::float3 still, std::span<const MotionGoalBone> bones, MotionRows goals) {
    const SmallMemory memory;
    world.resize(pose.size());
    nemi_fdg_motion_frame(rows(pose), list(world), items(parents), items(order), Value{frame, sizeof(::FrameNow)}, rows(first), rows(second), root, value(still),
                          items(bones), rows(goals));
}

std::span<const MotionMiss> motionMisses(const MotionAsked& a, const render::Pose& pose, std::span<const render::mat4> world, const void* root, int frame, float t, float fps,
                                         std::vector<MotionMiss>& room) {
    const SmallMemory memory;
    room.resize(std::max(room.size(), a.keys.size() + a.poses.size() + 1));
    const int many = nemi_fdg_motion_misses(list(a.tracks), list(a.keys), list(a.bones), list(a.poses), list(a.turns), a.root, value(a.still), a.rootFree, rows(pose),
                                            items(world), Value{root, sizeof(::RootSpot)}, frame, t, fps, list(room));
    return std::span(room).first(size_t(many));
}

std::vector<float> motionBake(const render::Pose& still, std::span<const float> numbers, int frames, std::span<uint8_t> which) {
    const ThreadMemory memory;
    return copiedAs<float>(nemi_fdg_motion_bake(rows(still), items(numbers), frames, items(which)));
}

} // namespace nemi::fledge

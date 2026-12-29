// Guided motion in Fledge: motion_path.fdg and motion_director.fdg say what each number is.
#pragma once
#include "engine/render/Animation.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::fledge {

struct MotionWay {
    std::span<const render::float3> points;
    std::span<const float> lengths; // how far each measured place is from the start
    bool smooth = false, closed = false;
};
bool measureWay(const MotionWay& w, std::span<float> to);
render::float3 wayPlace(const MotionWay& w, float u);
render::float3 wayDirection(const MotionWay& w, float u);
float wayAfter(const MotionWay& w, float distance);
render::float3 wayPlaceAfter(const MotionWay& w, float distance);
render::float3 wayDirectionAfter(const MotionWay& w, float distance);

struct MotionRootRules {
    float seconds = 0, more = 0, fixed = 0;
    render::float3 look{};
    int32_t facing = 0;
    bool on = false;
};
struct MotionRoot {
    MotionWay way;
    std::span<const float> timing; // pairs of a time and a distance
    MotionRootRules rules;
};
struct MotionGoalTrack {
    int32_t first = 0, count = 0;
    float fade = 0;
    int32_t byRoot = 0;
};
struct MotionGoalKey {
    float time = 0, weight = 0;
    render::float3 place{};
    render::quat turn{};
    int32_t turned = 0, planted = 0;
};
struct MotionPoseMix {
    int32_t a = -1, b = -1;
    float part = 0;
};
struct MotionUnderClip {
    float start = 0, offset = 0, speed = 1, weight = 1, lasts = 0, known = 0;
    int32_t loop = 0;
};

// `to` is the memory of eight numbers: place, direction in radians, distance, the way.
void motionRoot(const MotionRoot& r, float t, std::span<float, 8> to);
float motionFar(const MotionRoot& r, float t);
MotionGoalKey motionGoal(const MotionGoalTrack& track, std::span<const MotionGoalKey> keys, float t);
MotionPoseMix motionPoses(std::span<const float> times, float t); // pairs of a time and for how long

// Memory of the caller that Fledge fills, `size` bytes for each of `count`.
struct MotionRows {
    void* data;
    size_t count, size;
};
template <class T> MotionRows motionRows(std::vector<T>& list) { return {list.data(), list.size(), sizeof(T)}; }
void motionPlan(const MotionRoot& r, float fps, std::span<const MotionUnderClip> clips, std::span<const float> times, std::span<const MotionGoalTrack> tracks,
                std::span<const MotionGoalKey> keys, MotionRows frames, std::span<float> plays, MotionRows goals);

struct MotionGoalBone {
    int32_t bone = -1, middle = -1, top = -1, how = 2;
};
void motionFrame(render::Pose& pose, std::vector<render::mat4>& world, std::span<const int> parents, std::span<const int> order, const void* frame, MotionRows first,
                 MotionRows second, int root, render::float3 still, std::span<const MotionGoalBone> bones, MotionRows goals);

struct MotionPoseWish {
    int32_t first = 0, count = 0;
    float time = 0;
};
struct MotionBoneTurn {
    int32_t node = -1;
    render::quat turn{};
};
struct MotionAsked {
    std::vector<MotionGoalTrack> tracks;
    std::vector<MotionGoalKey> keys;
    std::vector<MotionGoalBone> bones; // one for each track
    std::vector<MotionPoseWish> poses;
    std::vector<MotionBoneTurn> turns;
    int root = -1;
    render::float3 still{};
    bool rootFree = false;
};
struct MotionMiss {
    int32_t kind = 0, which = 0; // 0: of a track, 1: of a key pose, 2: of the root
    float time = 0, off = 0;
    int32_t met = 0;
};
// `room` keeps the memory between calls.
std::span<const MotionMiss> motionMisses(const MotionAsked& a, const render::Pose& pose, std::span<const render::mat4> world, const void* root, int frame, float t, float fps,
                                         std::vector<MotionMiss>& room);

// `numbers`: ten of each node in each frame, all frames of a node together. `which`: what moves for each node.
std::vector<float> motionBake(const render::Pose& still, std::span<const float> numbers, int frames, std::span<uint8_t> which);

} // namespace nemi::fledge

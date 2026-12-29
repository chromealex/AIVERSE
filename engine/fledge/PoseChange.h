#pragma once
// Changes of whole poses for what is seen: pose_change.fdg, pose_other.fdg, root_motion.fdg and work_shares.fdg.
#include "engine/render/Animation.h"
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::fledge {

inline constexpr size_t kLeftNumbers = 146; // LEFT in pose_change.fdg

// The speeds are 73 numbers for each node or nothing. `left` has kLeftNumbers for each node.
void leavePose(const render::Pose& old, const render::Pose& now, std::span<const float> oldSpeeds, std::span<const float> speeds, std::span<float> left);
void settlePose(std::span<const float> left, float time, float all, render::Pose& pose);
bool physicalPose(render::Pose& pose, const render::Pose& other, std::span<const float> parts, float part);

struct PoseMap {
    std::span<const int> nodes, bends;
    float scale = 1;
};
struct PoseMapReport {
    int fault = 0, node = 0, mapped = 0, unbound = 0;
};
struct PoseStep { // pose_other.Step
    render::quat turn, back;
    render::float3 place, size, fromPlace, fromSize;
    int source = -1, first = 0, count = 0;
};
PoseMapReport checkPoseMap(const render::Model& source, const render::Model& visual, const PoseMap& map);
// Only if the map has no fault: what followPose needs for each pose.
PoseMapReport makePoseSteps(const render::Model& source, const render::Model& visual, const PoseMap& map, std::vector<PoseStep>& steps, std::vector<int>& shapes);
bool followPose(std::span<const PoseStep> steps, std::span<const int> bends, float scale, std::span<const render::NodePose> from, render::Pose& to);
bool shapesByName(const std::vector<std::string>& source, const std::vector<std::string>& visual, std::span<int> to);
int shapesOf(const render::Model& model, size_t node);

struct RootSpot {
    render::float3 place{};
    render::quat turn{};
};
RootSpot rootThen(const RootSpot& a, const RootSpot& b);
RootSpot rootUndone(const RootSpot& a);
RootSpot rootTimes(const RootSpot& a, uint64_t count);
RootSpot rootMoved(const RootSpot& first, const RootSpot& last, int64_t before, const RootSpot& from, int64_t rounds, const RootSpot& to);
RootSpot rootLed(const RootSpot& now, const RootSpot& last, const RootSpot& target, float progress, float begin, float end);

struct PassedMark {
    double time;
    int64_t cycle;
    int32_t key;
};
// -1: a time cannot be used, or they are more than `most`.
int passedMarks(std::span<const float> times, float whole, double from, double to, bool loop, int most, std::vector<PassedMark>& out);

struct WorkShare {
    int64_t begin, end, cost;
};
int workShares(std::span<const uint32_t> costs, int64_t wanted, int64_t least, std::span<WorkShare> to);
struct WorkFigure {
    int64_t id;
    float matters;
    int32_t always, pace, at;
};
void workPaces(std::span<WorkFigure> list, int64_t full, int64_t medium);

} // namespace nemi::fledge

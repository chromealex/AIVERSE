#include "engine/animation/fledge/PoseChange.h"
#include "engine/render/PoseCalls.h"
#include <algorithm>

namespace nemi::fledge {
using namespace detail;
using render::numbers;
using render::rows;

namespace {
template <class T> T back(const auto& from) {
    static_assert(sizeof(T) == sizeof(from));
    T out;
    std::memcpy(static_cast<void*>(&out), &from, sizeof out);
    return out;
}
static_assert(sizeof(PoseStep) == sizeof(::FollowStep) && offsetof(PoseStep, source) == offsetof(::FollowStep, source) && offsetof(PoseStep, place) == offsetof(::FollowStep, place));
static_assert(sizeof(RootSpot) == sizeof(::RootPlace) && offsetof(RootSpot, turn) == offsetof(::RootPlace, turn));
static_assert(sizeof(PassedMark) == sizeof(::PassedMark) && offsetof(PassedMark, key) == offsetof(::PassedMark, key));
static_assert(sizeof(WorkShare) == sizeof(::WorkShare) && sizeof(WorkFigure) == sizeof(::WorkFigure) && offsetof(WorkFigure, pace) == offsetof(::WorkFigure, pace));

struct Rest {
    render::Pose pose;
    std::vector<int> parents, shapes;
    explicit Rest(const render::Model& m) : pose(m.nodes.size()) {
        parents.reserve(pose.size()), shapes.reserve(pose.size());
        for (size_t i = 0; i < m.nodes.size(); ++i) {
            pose[i].t = m.nodes[i].t, pose[i].r = m.nodes[i].r, pose[i].s = m.nodes[i].s;
            parents.push_back(m.nodes[i].parent);
            shapes.push_back(shapesOf(m, i));
        }
    }
};
}

int shapesOf(const render::Model& model, size_t node) {
    int most = 0;
    const int mesh = model.nodes[node].mesh;
    if (mesh >= 0 && size_t(mesh) < model.meshes.size())
        for (const auto& part : model.meshes[size_t(mesh)].primitives) most = std::max(most, part.morphTargets);
    return most;
}

void leavePose(const render::Pose& old, const render::Pose& now, std::span<const float> oldSpeeds, std::span<const float> speeds, std::span<float> left) {
    const SmallMemory memory;
    nemi_fdg_change_leave(rows(old), numbers(old), rows(now), numbers(now), view(oldSpeeds), view(speeds), items(left));
}
void settlePose(std::span<const float> left, float time, float all, render::Pose& pose) {
    const SmallMemory memory;
    nemi_fdg_change_settle(view(left), time, all, rows(pose), numbers(pose));
}
bool physicalPose(render::Pose& pose, const render::Pose& other, std::span<const float> parts, float part) {
    const SmallMemory memory;
    return nemi_fdg_change_physical(rows(pose), numbers(pose), rows(other), numbers(other), view(parts), part);
}

namespace {
PoseMapReport checked(const Rest& a, const Rest& b, const PoseMap& map) {
    const auto r = nemi_fdg_other_check(rows(a.pose), render::whole(a.parents), render::whole(a.shapes), rows(b.pose), render::whole(b.parents), render::whole(b.shapes),
                                        render::whole(map.nodes), render::whole(map.bends), map.scale);
    return {int(r.fault), r.node, r.mapped, r.unbound};
}
}
PoseMapReport checkPoseMap(const render::Model& source, const render::Model& visual, const PoseMap& map) {
    const ThreadMemory memory;
    return checked(Rest(source), Rest(visual), map);
}
PoseMapReport makePoseSteps(const render::Model& source, const render::Model& visual, const PoseMap& map, std::vector<PoseStep>& steps, std::vector<int>& shapes) {
    const ThreadMemory memory;
    const Rest a(source), b(visual);
    const PoseMapReport report = checked(a, b, map);
    if (report.fault) return report;
    steps.resize(visual.nodes.size());
    shapes = copiedAs<int>(nemi_fdg_other_steps(rows(a.pose), rows(b.pose), render::whole(map.nodes), render::whole(map.bends), items(std::span(steps))));
    return report;
}
bool followPose(std::span<const PoseStep> steps, std::span<const int> bends, float scale, std::span<const render::NodePose> from, render::Pose& to) {
    const SmallMemory memory;
    return nemi_fdg_other_follow(items(steps), render::whole(bends), scale, rows(from), numbers(from), rows(to), numbers(to));
}
bool shapesByName(const std::vector<std::string>& source, const std::vector<std::string>& visual, std::span<int> to) {
    const ThreadMemory memory;
    GivenTexts a(source), b(visual);
    return nemi_fdg_other_by_name(a, b, items(to));
}

RootSpot rootThen(const RootSpot& a, const RootSpot& b) {
    const SmallMemory memory;
    return back<RootSpot>(nemi_fdg_root_then(value(a), value(b)));
}
RootSpot rootUndone(const RootSpot& a) {
    const SmallMemory memory;
    return back<RootSpot>(nemi_fdg_root_undone(value(a)));
}
RootSpot rootTimes(const RootSpot& a, uint64_t count) {
    const SmallMemory memory;
    return back<RootSpot>(nemi_fdg_root_times(value(a), int64_t(count)));
}
RootSpot rootMoved(const RootSpot& first, const RootSpot& last, int64_t before, const RootSpot& from, int64_t rounds, const RootSpot& to) {
    const SmallMemory memory;
    return back<RootSpot>(nemi_fdg_root_moved(value(first), value(last), before, value(from), rounds, value(to)));
}
RootSpot rootLed(const RootSpot& now, const RootSpot& last, const RootSpot& target, float progress, float begin, float end) {
    const SmallMemory memory;
    return back<RootSpot>(nemi_fdg_root_led(value(now), value(last), value(target), progress, begin, end));
}

int passedMarks(std::span<const float> times, float whole, double from, double to, bool loop, int most, std::vector<PassedMark>& out) {
    const SmallMemory memory;
    int many = nemi_fdg_marks_passed(view(times), whole, from, to, loop, most, items(std::span(out)));
    if (many > int(out.size())) {
        out.resize(size_t(many));
        many = nemi_fdg_marks_passed(view(times), whole, from, to, loop, most, items(std::span(out)));
    }
    return many;
}

int workShares(std::span<const uint32_t> costs, int64_t wanted, int64_t least, std::span<WorkShare> to) {
    const SmallMemory memory;
    return nemi_fdg_work_shares(items(costs), wanted, least, items(to));
}
void workPaces(std::span<WorkFigure> list, int64_t full, int64_t medium) {
    const ThreadMemory memory;
    nemi_fdg_work_paces(items(list), full, medium);
}

} // namespace nemi::fledge

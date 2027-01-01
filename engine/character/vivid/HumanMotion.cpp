#include "HumanMotion.h"

#include "engine/render/PoseCalls.h"
#include <span>
#include <stdexcept>

namespace nemi::vivid {
using namespace fledge::detail;
namespace {
std::vector<fl_str> names(const render::Model& model) {
    std::vector<fl_str> out;
    out.reserve(model.nodes.size());
    for (const auto& node : model.nodes) out.push_back(given(node.name));
    return out;
}
std::vector<int> parents(const render::Model& model) {
    std::vector<int> out;
    out.reserve(model.nodes.size());
    for (const auto& node : model.nodes) out.push_back(node.parent);
    return out;
}
} // namespace

std::string humanBoneSemantic(const std::string& name) {
    const SmallMemory memory;
    return text(nemi_fdg_people_joint(given(name)));
}

render::AnimClip humanPreviewClip(const render::Model& model, int poseIndex, bool faceIdle) {
    if (poseIndex < 0 || poseIndex >= 4) throw std::invalid_argument("Invalid pose index");
    // A model that was put together by hand and never finished has no places of its joints: then it is bones without a length.
    std::vector<render::mat4> unfinished(model.bindWorld.size() == model.nodes.size() ? 0 : model.nodes.size());
    const auto world = unfinished.empty() ? std::span(model.bindWorld) : std::span<const render::mat4>(unfinished);
    render::AnimClip clip;
    clip.name = "__vivid_preview_" + std::to_string(poseIndex) + (faceIdle ? "_face" : "_body");
    clip.duration = 6;
    render::Pose bind;
    render::bindPose(model, bind);
    auto called = names(model);
    const auto up = parents(model);
    std::vector<fl_str> shapes;
    std::vector<int> counts;
    for (const auto& node : model.nodes) {
        const auto* list = node.mesh < 0 ? nullptr : &model.meshes.at(std::size_t(node.mesh)).morphTargetNames;
        const std::size_t many = list ? std::min(list->size(), std::size_t(render::kMaxMorphTargets)) : 0;
        counts.push_back(int(many));
        for (std::size_t k = 0; k < many; ++k) shapes.push_back(given((*list)[k]));
    }
    std::vector<MotionTrack> tracks(model.nodes.size() * 9);
    std::int32_t count[1] = {0};
    const ThreadMemory memory;
    const auto made = nemi_fdg_people_preview({called.data(), std::int64_t(called.size())}, render::rows(bind), render::numbers(bind), render::whole(up),
                                              render::whole(model.order), items(world), {shapes.data(), std::int64_t(shapes.size())},
                                              render::whole(counts), std::max(.1f, model.boundsMax.y - model.boundsMin.y), poseIndex, faceIdle,
                                              items(std::span(tracks)), items(std::span(count)));
    for (std::size_t i = 0; i < std::min(tracks.size(), std::size_t(count[0])); ++i) {
        const MotionTrack& t = tracks[i];
        render::AnimChannel c;
        c.node = t.node;
        c.path = t.path == 0 ? render::AnimChannel::Translation : t.path == 1 ? render::AnimChannel::Rotation : render::AnimChannel::Weights;
        c.comps = std::uint8_t(t.width);
        const float* from = made.ptr + t.first;
        c.times.assign(from, from + t.keys);
        c.values.assign(from + t.keys, from + t.keys * (t.width + 1));
        clip.channels.push_back(std::move(c));
    }
    return clip;
}

HumanRigFollow HumanRigFollow::build(const render::Model& model) {
    HumanRigFollow f;
    const std::size_t n = model.nodes.size();
    if (model.bindWorld.size() != n) return f;
    auto called = names(model);
    f.parents_ = parents(model);
    std::vector<int> with(n, -1), after(n), counts(3);
    std::vector<render::mat4> offsets(n);
    const ThreadMemory memory;
    f.reference = nemi_fdg_people_follow({called.data(), std::int64_t(called.size())}, render::whole(f.parents_), items(std::span(model.bindWorld)),
                                         items(std::span(with)), items(std::span(offsets)), items(std::span(after)), items(std::span(counts)));
    if (f.reference < 0) return f;
    after.resize(std::size_t(counts[0]));
    f.order = std::move(after);
    f.counterpart = std::move(with);
    f.offset = std::move(offsets);
    f.followers = counts[1];
    f.joints = counts[2];
    return f;
}

void HumanRigFollow::apply(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world) const {
    if (order.empty() || parents_.size() != model.nodes.size() || pose.size() != model.nodes.size()) return render::worldMatrices(model, pose, world);
    world.resize(pose.size());
    const SmallMemory memory;
    nemi_fdg_people_keep(render::rows(pose), render::whole(parents_), render::whole(model.order), render::whole(order), render::whole(counterpart),
                         items(std::span(offset)), items(std::span(world)));
}

} // namespace nemi::vivid

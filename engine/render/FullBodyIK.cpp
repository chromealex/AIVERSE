#include "RigParts.h"
#include <algorithm>

// Bodies that reach are in Fledge: engine/fledge/reach_body.fdg.
namespace nemi::render {
std::shared_ptr<const FullBodyIK> FullBodyIK::compile(const Model& m, const Json& j, const AnimationParameters& p) {
    Json unit = j, units = Json::array();
    unit.set("op", Json::string("fullBodyIK"));
    units.push(unit);
    return std::make_shared<FullBodyIK>(readRig(m, skeletonOf(m), units, p, false).front().body);
}

FullBodyIK::FullBodyIK(std::shared_ptr<const BodyParts> parts) : parts_(std::move(parts)) {
    if (parts_->touches) contacts_ = std::make_shared<AnimationContacts>(parts_->touches);
}

FullBodyIK::Result FullBodyIK::solve(const Model& m, const AnimationParameters& p, Pose& pose, float weight, AnimationContactState* persistent) const {
    AnimationContactState temporary;
    AnimationContactState& state = persistent ? *persistent : temporary;
    if (pose.size() != m.nodes.size() || parts_->skeleton->parents.size() != pose.size() || !std::isfinite(weight) || weight <= 0) {
        state.reset();
        return {};
    }
    std::vector<BodyWish> wishes = parts_->wishes;
    for (size_t i = 0; i < wishes.size(); ++i) {
        const BodyParts::Names& names = parts_->names[i];
        const auto w = p.values.find(names.weight);
        if (w != p.values.end() && std::isfinite(w->second)) wishes[i].weight = std::clamp(w->second, 0.f, 1.f);
        const float3* target = vectorOf(p, names.target);
        wishes[i].aimed = target != nullptr;
        if (target) wishes[i].target = given(*target);
        wishes[i].angles = vectorOf(p, names.angles, {});
    }
    static const TouchParts nothing;
    const TouchParts& touches = parts_->touches ? *parts_->touches : nothing;
    std::vector<float> plants;
    for (const std::string& name : touches.plants) plants.push_back(valueOf(p, name, 1));
    if (parts_->touches) {
        state.active = true;
        state.feet.resize(touches.feet.size());
    }
    const TouchCalls calls(p);
    const std::vector<TouchThing> things = thingsOf(touches, p);
    std::vector<mat4> world(pose.size());
    const SmallMemory memory;
    const BodyReport done = nemi_fdg_body_solve(
        parts_->rules, items(std::span(parts_->joints)), items(std::span(wishes)), whole(parts_->skeleton->parents), whole(parts_->skeleton->order),
        parts_->touches != nullptr, touches.rules, items(std::span(touches.feet)), view(plants), items(std::span(touches.rods)),
        items(std::span(things)), items(std::span(touches.masses)), calls.host(), calls.ray(), calls.ball(), calls.surface(), rows(pose),
        items(std::span(world)), items(std::span(state.feet)), weight);
    Result out{done.rounds, done.error, done.done, {}};
    if (parts_->touches) out.contacts = state.report = value(done.touch);
    return out;
}
} // namespace nemi::render

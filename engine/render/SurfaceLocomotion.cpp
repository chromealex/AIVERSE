#include "RigParts.h"

// Walking on surfaces is in Fledge: engine/fledge/surface_walk.fdg.
namespace nemi::render {
using State = SurfaceLocomotionState;
static_assert(sizeof(State::Leg) == sizeof(WalkStep) && offsetof(State::Leg, localTargetNormal) == offsetof(WalkStep, own_target_normal) &&
              offsetof(State::Leg, targetFramed) == offsetof(WalkStep, target_framed));
static_assert(sizeof(State::Body) == sizeof(WalkNow) && offsetof(State::Body, host) == offsetof(WalkNow, host) &&
              offsetof(State::Body, report) == offsetof(WalkNow, report) && offsetof(State::Body, supportFramed) == offsetof(WalkNow, support_framed));
static_assert(sizeof(SurfaceLocomotionReport) == sizeof(WalkReport) && offsetof(SurfaceLocomotionReport, attached) == offsetof(WalkReport, attached));

std::shared_ptr<const SurfaceLocomotion> SurfaceLocomotion::compile(const Model& m, const Json& j, const AnimationParameters& p) {
    return std::make_shared<SurfaceLocomotion>(readRig(m, skeletonOf(m), j, p, true).front().walk);
}

void SurfaceLocomotion::solve(const Model& m, const AnimationParameters& p, Pose& pose, float dt, State& s, float weight) const {
    const WalkParts& parts = *parts_;
    if (pose.size() != m.nodes.size() || parts.skeleton->parents.size() != pose.size()) {
        s.reset();
        return;
    }
    s.legs.resize(parts.legs.size());
    std::vector<WalkLeg> legs = parts.legs;
    for (size_t i = 0; i < legs.size(); ++i) legs[i].on = parts.on[i].empty() || finiteValueOf(p, parts.on[i], 1) > 0;
    const WalkWish wish{vectorOf(p, parts.velocity, {}), vectorOf(p, parts.tilt, {}), finiteValueOf(p, parts.holds, 1), finiteValueOf(p, parts.again, 0),
                        finiteValueOf(p, parts.height, 1), dt, weight};
    static const BodyParts nothing;
    static const TouchParts untouched;
    const BodyParts& body = parts.body ? *parts.body : nothing;
    const TouchParts& touches = parts.body ? *parts.body->touches : untouched;
    const TouchCalls calls(p);
    const std::vector<TouchThing> things = thingsOf(parts.touches, p);
    std::vector<mat4> world(pose.size());
    const SmallMemory memory;
    nemi_fdg_walk_solve(parts.rules, items(std::span(legs)), whole(parts.skeleton->parents), whole(parts.skeleton->order), parts.touches.rules,
                        items(std::span(things)), calls.host(), calls.ray(), calls.ball(), calls.surface(), parts.body != nullptr, body.rules,
                        items(std::span(body.joints)), touches.rules, items(std::span(touches.rods)), wish, rows(pose), items(std::span(world)),
                        items(std::span(&s.body, 1)), items(std::span(s.legs)));
    s.report = s.body.report;
}
} // namespace nemi::render

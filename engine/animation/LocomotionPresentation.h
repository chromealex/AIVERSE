// Presentation locomotion helpers for any rigged character (no game-specific, no gameplay authority):
//  * RootMotionRoute: a looping script of graph states ("walk 2 s", "stop", "idle", "turn")
//    whose host transform advances by the ROOT MOTION of the matching clip (extractClipRootDelta),
//    while the AnimationGraph plays the in-place variants and crossfades between them (engine/fledge/clip_rules.fdg).
//  * adaptLegsToGround (engine/fledge/figure_map.fdg): ground-adaptive two-bone foot IK (steps, kerbs) with pelvis drop.
// The host owns the AnimationGraphInstance, the Pose and the transform; nothing here writes
// simulation state. Root deltas are visual unless the host forwards them to its own motor.
#pragma once
#include "engine/animation/AnimationPlayback.h"
#include "engine/animation/fledge/ClipRules.h"
#include "engine/animation/fledge/Figures.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

namespace nemi::lib::animation {

struct RootMotionRouteStep {
    std::string parameter;   // graph parameter set to 1 during the step (all other step parameters 0)
    int clip = -1;           // clip whose root motion moves the host (-1: stand still)
    float duration = 1.0f;   // seconds; looping clips repeat, one-shot clips clamp at their end
    bool loop = true;
};

struct RootMotionHost {
    render::float3 position{};
    float yaw = 0;           // radians about +Y; model +Z faces (sin yaw, 0, cos yaw)
    render::mat4 matrix() const { return render::mat4::trs(position, render::quat::axisAngle({0, 1, 0}, yaw), {1, 1, 1}); }
};

class RootMotionRoute {
public:
    RootMotionRoute() = default;
    RootMotionRoute(const render::Model& model, int rootBone, std::vector<RootMotionRouteStep> steps)
        : model_(&model), root_(rootBone), steps_(std::move(steps)) {
        if (rootBone < 0 || size_t(rootBone) >= model.nodes.size()) throw std::invalid_argument("root motion route: invalid root bone");
        if (steps_.empty()) throw std::invalid_argument("root motion route: no steps");
        for (const auto& s : steps_) {
            if (s.parameter.empty() || !std::isfinite(s.duration) || s.duration <= 0)
                throw std::invalid_argument("root motion route: invalid step");
            if (s.clip >= int(model.clips.size())) throw std::invalid_argument("root motion route: invalid clip");
            rules_.push_back({s.duration, s.clip < 0 ? -1.f : model.clips[size_t(s.clip)].duration, s.loop});
        }
    }
    size_t step() const { return size_t(now_.step); }
    float stepTime() const { return now_.time; }
    const std::vector<RootMotionRouteStep>& steps() const { return steps_; }
    // 1 for the active step's parameter, 0 for every other one.
    template <class Parameters> void writeParameters(Parameters& p) const {
        for (size_t i = 0; i < steps_.size(); ++i) p.set(steps_[i].parameter, 0.f);
        p.set(steps_[step()].parameter, 1.f);
    }
    // Advances by dt (any size: crosses as many steps as needed) and moves the host.
    void advance(float dt, RootMotionHost& host) {
        if (!model_) return;
        for (const auto& p : fledge::goRoute(rules_, now_, dt)) {
            const auto& s = steps_[size_t(p.step)];
            const auto delta = extractClipRootDelta(*model_, model_->clips[size_t(s.clip)], root_, p.from, p.to, s.loop);
            if (!delta) continue;
            const auto to = fledge::walked({host.position, host.yaw}, {delta->position, delta->rotation});
            host = {to.place, to.yaw};
        }
    }
    uint64_t completedSteps() const { return uint64_t(now_.done); }

private:
    const render::Model* model_ = nullptr;
    int root_ = -1;
    std::vector<RootMotionRouteStep> steps_;
    std::vector<fledge::RouteStep> rules_;
    fledge::RouteNow now_;
};

using LegChain = fledge::FigureLeg; // hip, knee, foot

struct GroundAdaptSettings {
    float maxRaise = 0.35f;   // largest step up a foot follows (metres)
    float maxDrop = 0.25f;    // largest step down (pelvis lowers by the deeper foot)
};

struct GroundAdaptResult { float pelvisOffset = 0; float footOffset[2]{0, 0}; };

// `pose`/`world` are the evaluated model-space pose of a character drawn at `host` whose
// feet were animated on a flat floor at host.position.y. `ground(x, z)` returns the world
// floor height. Lowers the pelvis for the deeper foot, then reaches every ankle to its
// animated height above its own floor with two-bone IK (knee pole in front of the leg).
inline GroundAdaptResult adaptLegsToGround(const render::Model& model, render::Pose& pose, std::vector<render::mat4>& world,
                                           int pelvis, std::span<const LegChain> legs, const RootMotionHost& host,
                                           const std::function<float(float, float)>& ground,
                                           const GroundAdaptSettings& settings = {}) {
    GroundAdaptResult result;
    if (pelvis < 0 || size_t(pelvis) >= pose.size() || legs.size() > 2 || !ground) return result;
    const render::mat4 xf = host.matrix();
    for (size_t i = 0; i < legs.size(); ++i) {
        const auto& m = world[size_t(legs[i].foot)];
        const render::float3 w = xf.transformPoint({m.at(0, 3), m.at(1, 3), m.at(2, 3)});
        result.footOffset[i] = ground(w.x, w.z) - host.position.y;
    }
    result.pelvisOffset = fledge::standFigure(model, pose, world, pelvis, legs, std::span(result.footOffset).first(legs.size()), settings.maxRaise, settings.maxDrop);
    return result;
}

} // namespace nemi::lib::animation

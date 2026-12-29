// Layered state-machine controller with Mecanim semantics (Unity AnimatorController imported by
// tools/importers/unity_anim): layers (override / additive, weighted node masks), states with
// speed / time / cycle-offset parameters, blend trees (1D, 2D directional / cartesian, direct)
// with one shared normalized clock, transitions (conditions, exit time, fixed / normalized
// duration, offset, any state, exit to default, interruption) and latched triggers.
// Presentation only: floats, never read by the simulation. Used as AnimationGraph node
// {kind:"controller"}; the graph owns parameters, this player owns layer state. The code is engine/fledge/controller.fdg.
#pragma once
#include "Animation.h"
#include "../data/Json.h"
#include <memory>
#include <string>
#include <vector>

namespace nemi::render {
struct AnimationParameters;

class AnimationController {
public:
    // The lists of the controller as the library has them (AnimationController.cpp).
    struct Parts;
    AnimationController(const Model& model, std::shared_ptr<const Parts> parts) : model_(&model), parts_(std::move(parts)) {}
    // `parameters` are the graph defaults; every referenced scalar must be declared there. Throws std::runtime_error.
    static std::shared_ptr<const AnimationController> compile(const Model& model, const Json& definition, const AnimationParameters& parameters);
    const Model* model() const { return model_; }
    const Parts& parts() const { return *parts_; }
    const std::vector<std::string>& layerNames() const;

private:
    const Model* model_;
    std::shared_ptr<const Parts> parts_;
};

struct ControllerPlayback {
    // The order of the fields of these two is that of ControlPlay and ControlNow in engine/fledge/controller.fdg.
    struct Play { double time = 0; int state = -1; float speed = 1; }; // time: normalized
    struct Layer {
        Play current, next, cutCurrent, cutNext; // next.state >= 0 while a transition runs
        float fade = 0, fadeDuration = 0, cutFade = 0, cutDuration = 0, coverage = 0;
        bool frozen = false; // interrupted: the source is the kept pose
    };
    // Diagnostics: state name / normalized time of a layer, transition progress (-1: none).
    const std::string& state(size_t layer) const;
    float normalizedTime(size_t layer) const;
    float transition(size_t layer) const;
    bool triggerLatched(const std::string& name) const;

private:
    friend class AnimationControllerPlayer;
    struct Kept { Pose pose, reference; };
    std::shared_ptr<const AnimationController> controller_;
    std::vector<Layer> layers_;
    std::vector<Kept> kept_; // per layer, once one was interrupted
    std::vector<float> lastTrigger_;
    std::vector<uint8_t> latched_;
    Pose bind_;
    mutable std::vector<float> values_;
    mutable std::vector<Pose> places_;
};

class AnimationControllerPlayer {
public:
    static void reset(ControllerPlayback&, std::shared_ptr<const AnimationController> controller);
    // Advances clocks and transitions. Triggers latch on a change to a non-zero value and are
    // consumed by the transition that uses them.
    static void update(ControllerPlayback&, float dt, AnimationParameters& parameters);
    // Evaluates every layer over `pose` (bind pose for the base layer). Does not advance time.
    static void evaluate(const ControllerPlayback&, Pose& pose, const AnimationParameters& parameters);
private:
    static void read(const ControllerPlayback&, const AnimationParameters& parameters);
    // Makes the pose of now in `pose`, or with a layer that was cut its pose in the places 1 and 2. How much that covers.
    static float make(const ControllerPlayback&, Pose* pose, int cut);
};
} // namespace nemi::render

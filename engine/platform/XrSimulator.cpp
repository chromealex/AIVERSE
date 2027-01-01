// The host side of engine/fledge/sim_headset.fdg.
#include "XrSimulator.h"
#include "EnhancedInputPresets.h"

#include "engine/fledge/Call.h"

#include <algorithm>
#include <cstddef>
#include <limits>

namespace nemi::platform {
namespace fl = lib::gameplay::inputflow;
using namespace fledge::detail;

namespace {

static_assert(sizeof(XrSimulator::State) == sizeof(SimHeadset) && offsetof(XrSimulator::State, bare) == offsetof(SimHeadset, bare) &&
              offsetof(XrSimulator::State, hands) == offsetof(SimHeadset, left_x) && offsetof(XrSimulator::State, yaw) == offsetof(SimHeadset, yaw));
static_assert(sizeof(XrSimulatorOptions) == sizeof(SimRules) && offsetof(XrSimulatorOptions, lookRadiansPerPixel) == offsetof(SimRules, look));
static_assert(sizeof(fl::XrPose) == sizeof(XrStand) && offsetof(fl::XrPose, valid) == offsetof(XrStand, valid));
static_assert(sizeof(fl::XrJoint) == sizeof(XrKnot) && offsetof(fl::XrJoint, radius) == offsetof(XrKnot, radius));

constexpr std::size_t kButtons = std::size_t(fl::XrButton::Count), kAxes = std::size_t(fl::XrAxis::Count), kJoints = std::size_t(fl::XrHandJoint::Count);

} // namespace

XrSimulator::XrSimulator(XrSimulatorOptions options) : options_(options) {
    for (const auto& action : enhanced_presets::xrSimulator().actions) flow_.defineAction(action);
    flow_.registerContext(defaultContext());
    flow_.activateContext("XR.Simulator", 0);
}

fl::MappingContext XrSimulator::defaultContext() { return enhanced_presets::xrSimulator().contexts.at(0).context; }

fl::XrFrame XrSimulator::step(float dt) {
    if (!(dt >= 0 && dt <= std::numeric_limits<float>::max())) dt = 0;
    SimKeys k{};
    k.seconds = dt;
    for (const auto& e : flow_.update(dt)) {
        if (e.phase != fl::Phase::Triggered) continue;
        if (e.action == "SimNextHand") ++k.next_hand;
        if (e.action == "SimToggleHands") ++k.other_kind;
    }
    const auto value = [&](const char* name) { const auto* s = flow_.state(name); return s ? s->value : fl::Value{}; };
    const auto down = [&](const char* name) { const auto* s = flow_.state(name); return s && s->active; };
    const fl::Value move = value("SimMove"), hand = value("SimHandMove"), look = value("SimLook"), stick = value("SimStick");
    k.move_x = move.x; k.move_y = move.y; k.move_z = move.z;
    k.hand_x = hand.x; k.hand_y = hand.y; k.hand_z = hand.z;
    k.look_x = look.x; k.look_y = look.y;
    k.stick_x = stick.x; k.stick_y = stick.y;
    k.looks = down("SimLookHold");
    k.trigger = down("SimTrigger");
    k.grip = down("SimGrip");
    k.point = down("SimPoint");
    k.primary = down("SimPrimary");
    k.secondary = down("SimSecondary");
    k.menu = down("SimMenu");

    std::array<fl::XrPose, 5> stands{};
    std::array<float, 2 * (kButtons + kAxes)> pads{};
    std::array<fl::XrJoint, 2 * kJoints> joints{};
    nemi_fdg_sim_headset(items(std::span(&state_, 1)), k, fledge::detail::value(options_), items(std::span(stands)), items(std::span(pads)), items(std::span(joints)));

    fl::XrFrame frame;
    frame.time = state_.time;
    frame.head = stands[0];
    for (std::size_t h = 0; h < 2; ++h) {
        if (state_.bare) {
            frame.hands[h].tracked = true;
            std::copy_n(joints.begin() + std::ptrdiff_t(h * kJoints), kJoints, frame.hands[h].joints.begin());
            continue;
        }
        auto& pad = frame.controllers[h];
        pad.active = true;
        pad.profile = "/interaction_profiles/nemi/simulator";
        pad.grip = stands[1 + h * 2];
        pad.aim = stands[2 + h * 2];
        const auto from = pads.begin() + std::ptrdiff_t(h * (kButtons + kAxes));
        std::copy_n(from, kButtons, pad.buttons.begin());
        std::copy_n(from + kButtons, kAxes, pad.axes.begin());
    }
    return frame;
}

fl::XrHandSkeleton XrSimulator::syntheticHand(const fl::XrPose& palm, bool right, float pinch, float grab, float point) {
    fl::XrHandSkeleton s;
    s.tracked = palm.valid;
    nemi_fdg_sim_hand(fledge::detail::value(palm), right, pinch, grab, point, items(std::span(s.joints)));
    return s;
}

} // namespace nemi::platform

// Nemi XR · rig (roadmap xr-ar, stage X3).
//
// Split by authority, as for every input in Nemi:
//  * Simulation (ECS, authoritative): an entity with Transform + XrRig is the player's tracking origin on the floor.
//    It only moves through XrRigCommand, applied by applyXrRigCommands() inside the tick. Commands are validated
//    (speed limit, finite values) and quantised at the boundary (xrReal), so deterministic projects stay bit exact.
//  * Presentation (client): XrRigDriver reads InputFlow actions and XrInput tracking every frame, builds commands
//    (move relative to where the head looks, snap or smooth turn), keeps the head/hand poses in rig space, applies
//    recentering and reports a comfort vignette strength for the post stack. Poses never enter the simulation.
// Coordinates: Nemi right-handed, +Y up, −Z forward, metres; Transform::yaw is in turns [0,1), positive = left
// (counter-clockwise seen from above), matching a rotation about +Y.
//
// GPU-TWIN: exempt — one rig per local player, a handful of commands per tick; control code.
// The numbers are in Fledge: engine/fledge/xr_sim.fdg for the tick, xr_rig.fdg for the frame.
#pragma once

#include "engine/core/ECS.h"
#include "engine/core/Fixed.h"
#include "engine/platform/input/InputFlowCore.h"
#include "engine/sim/CommonComponents.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <span>
#include <string>

namespace nemi::xr {

enum class XrTurnMode : std::uint8_t { Snap, Smooth, Off };

// Simulation component on the rig entity (with Transform). Tuning lives here so saves, replays and the server see it.
struct XrRig {
    Real moveSpeed = Real::fromRatio(2, 1);              // m/s, also the server-side speed limit
    Real snapTurn = Real::fromRatio(30, 360);             // turns per snap
    Real smoothTurnSpeed = Real::fromRatio(90, 360);      // turns per second
    XrTurnMode turnMode = XrTurnMode::Snap;
    std::uint8_t localUser = 0;
    constexpr bool operator==(const XrRig&) const = default;
};

// One validated request from a client for one tick.
struct XrRigCommand {
    Entity rig = kNullEntity;
    Vec3 move{};        // world-space displacement on the floor plane this tick, metres (y ignored)
    Real turn{};        // turns, positive = left
};

// Quantise a presentation float at the command boundary: identical bits in both numeric modes for the same input.
inline Real xrReal(float v) {
    if (!std::isfinite(v)) return {};
    return Real::fromRatio(std::llround(double(std::clamp(v, -1.0e6f, 1.0e6f)) * 65536.0), 65536);
}

// Apply this tick's commands. Invalid or foreign commands are ignored; displacement is clamped to
// moveSpeed × tickSeconds (+5 %), turn to one snap or smoothTurnSpeed × tickSeconds, whichever is larger.
void applyXrRigCommands(World& world, std::span<const XrRigCommand> commands, Real tickSeconds);

// ---- Presentation --------------------------------------------------------------------------------------
enum class XrNode : std::uint8_t { Head, LeftGrip, RightGrip, LeftAim, RightAim, Count };

struct XrRigDriverOptions {
    std::string moveAction = "Move", turnAction = "Turn";  // names from inputflow_presets::xrReference()
    float snapThreshold = 0.6f, snapRearm = 0.3f;           // Turn axis hysteresis for snap turns
    float vignetteMove = 0.35f, vignetteTurn = 0.6f;        // comfort vignette at full speed / full smooth turn
    float vignetteFade = 6.0f;                              // 1/s
};

// Rig-space pose (relative to the rig entity's floor origin and yaw), after recentering.
using lib::gameplay::enhanced::XrPose;

class XrRigDriver {
public:
    explicit XrRigDriver(Entity rig, XrRigDriverOptions options = {}) : rig_(rig), options_(std::move(options)) {}

    // Call once per frame after InputFlow::update(). `rig` is the client's view of the simulation component and
    // `rigYawTurns` the rig's current presentation yaw (interpolated Transform::yaw). Returns this frame's command.
    XrRigCommand update(const lib::gameplay::enhanced::InputFlow& input, const lib::gameplay::enhanced::XrInput& xr,
                        const XrRig& rig, float rigYawTurns, float dt);

    // Make the current head position the rig origin and its heading the rig forward (floor height untouched).
    void recenter(const lib::gameplay::enhanced::XrInput& xr);
    void resetRecenter() { state_.yaw = state_.x = state_.z = 0; }

    const XrPose& pose(XrNode n) const { return poses_[std::size_t(n)]; }
    // World pose of a node for rendering, given the rig's presentation position and yaw.
    XrPose worldPose(XrNode n, lib::gameplay::enhanced::XrVec3 rigPosition, float rigYawTurns) const;
    float vignette() const { return state_.vignette; }
    Entity rig() const { return rig_; }

    // Heading of the pose's −Z axis projected on the floor; 0 = looking along −Z, positive = turned left.
    static float yawOf(const XrPose& p);

private:
    struct State {
        float yaw = 0, x = 0, z = 0;  // set by recenter()
        float vignette = 0;
        bool armed = true;            // the stick was back in the middle since the last snap turn
    };

    Entity rig_;
    XrRigDriverOptions options_;
    std::array<XrPose, std::size_t(XrNode::Count)> poses_{};
    State state_{};
};

} // namespace nemi::xr

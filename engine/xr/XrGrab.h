// Nemi XR · grab and throw (roadmap xr-ar, stage X4).
//
//  * Simulation (ECS, authoritative): entities with Transform + XrGrabbable can be held. XrGrabCommand (Grab, Hold,
//    Release) is validated in the tick by applyXrGrabCommands(): reach from the hand and from the rig, ownership by
//    one rig, optional two-handed holding, clamped target and throw speeds. Held entities carry XrHeld with the
//    target pose; releasing returns XrThrow events (linear and angular velocity) for the physics owner.
//  * Physics bridge: driveHeldBodies() / applyXrThrows() steer dynamic bodies by velocity toward the held target
//    (collisions stay physical, nothing is teleported) and launch thrown bodies. Templated on the scene type so the
//    engine's Box3D physics::Scene and test doubles share it.
//  * Presentation: XrGrabDriver turns GrabLeft / GrabRight actions and hand poses into commands, using near and ray
//    queries supplied by the game; XrThrowEstimator fits release velocity over the last ~0.1 s of motion.
// All command values are quantised with xrReal() at the boundary; both numeric modes are supported.
//
// GPU-TWIN: exempt — at most two held objects per player and a 16-sample velocity fit per hand; control code.
// The numbers are in Fledge: engine/fledge/xr_sim.fdg for the tick, xr_rig.fdg for the frame.
#pragma once

#include "engine/xr/XrRig.h"

#include <array>
#include <cmath>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace nemi::xr {

struct XrRealQuat {
    Real x{}, y{}, z{}, w = Real::fromInt(1);
    constexpr bool operator==(const XrRealQuat&) const = default;
};

// Simulation component: tuning per grabbable entity.
struct XrGrabbable {
    Real nearDistance = Real::fromRatio(15, 100);   // hand ↔ object centre for a direct grab, metres
    Real remoteDistance = Real::fromInt(8);         // ray grab range when allowRemote
    Real maxHoldDistance = Real::fromRatio(25, 10); // held target ↔ rig origin
    Real maxThrowSpeed = Real::fromInt(20);         // m/s
    Real maxThrowSpin = Real::fromInt(30);          // rad/s
    bool allowRemote = false;
    bool twoHanded = false;
    constexpr bool operator==(const XrGrabbable&) const = default;
};

// Simulation component present while held.
struct XrHeld {
    Entity rig = kNullEntity;
    std::uint8_t hands = 0;          // bit 0 left, bit 1 right
    Vec3 targetPosition{};
    XrRealQuat targetOrientation{};
    constexpr bool operator==(const XrHeld&) const = default;
};

enum class XrGrabOp : std::uint8_t { Grab, Hold, Release };

struct XrGrabCommand {
    Entity rig = kNullEntity;
    Entity target = kNullEntity;
    std::uint8_t hand = 0;           // 0 left, 1 right
    XrGrabOp op = XrGrabOp::Hold;
    bool remote = false;             // Grab through a ray instead of touching
    Vec3 handPosition{};             // world, for reach checks
    Vec3 position{};                 // Hold: target pose of the object
    XrRealQuat orientation{};
    Vec3 velocity{};                 // Release: estimated throw
    Vec3 angularVelocity{};
};

struct XrThrow {
    Entity target = kNullEntity;
    Vec3 velocity{}, angularVelocity{};
};

// Apply this tick's grab commands; returns throws for the physics owner (applyXrThrows).
std::vector<XrThrow> applyXrGrabCommands(World& world, std::span<const XrGrabCommand> commands);

// ---- Physics bridge ------------------------------------------------------------------------------------
namespace detail {
// Box3D b3Quat is {v, s}; test scenes may use {x, y, z, w}.
template <class Q> lib::gameplay::enhanced::XrQuat quatParts(const Q& q) {
    if constexpr (requires { q.v.x; q.s; }) return {q.v.x, q.v.y, q.v.z, q.s};
    else return {q.x, q.y, q.z, q.w};
}
struct XrMotion { lib::gameplay::enhanced::XrVec3 velocity{}, spin{}; };
// The speeds that bring a body from one pose to the other in `seconds`, at most `maxSpeed`.
XrMotion heldMotion(const XrPose& from, const XrPose& to, float seconds, float maxSpeed);
} // namespace detail
// Scene needs position(h), rotation(h) (b3Quat {v, s} or {x, y, z, w}), setLinearVelocity(h, {x,y,z}), setAngularVelocity(h, {x,y,z});
// bodyOf(Entity) returns std::optional<handle>. engine/physics/Scene.h satisfies it.
template <class Scene, class BodyOf>
void driveHeldBodies(Scene& scene, World& world, BodyOf&& bodyOf, float tickSeconds, float maxSpeed = 30.0f) {
    if (!(tickSeconds > 0)) return;
    world.each<XrHeld>([&](Entity e, XrHeld& h) {
        const auto body = bodyOf(e);
        if (!body) return;
        const auto p = scene.position(*body);
        const auto n = [](Real v) { return float(v.toDouble()); };
        const auto m = detail::heldMotion({{p.x, p.y, p.z}, detail::quatParts(scene.rotation(*body)), true},
            {{n(h.targetPosition.x), n(h.targetPosition.y), n(h.targetPosition.z)},
             {n(h.targetOrientation.x), n(h.targetOrientation.y), n(h.targetOrientation.z), n(h.targetOrientation.w)}, true},
            tickSeconds, maxSpeed);
        scene.setLinearVelocity(*body, {m.velocity.x, m.velocity.y, m.velocity.z});
        scene.setAngularVelocity(*body, {m.spin.x, m.spin.y, m.spin.z});
    });
}

template <class Scene, class BodyOf>
void applyXrThrows(Scene& scene, std::span<const XrThrow> throws, BodyOf&& bodyOf) {
    for (const auto& t : throws) {
        const auto body = bodyOf(t.target);
        if (!body) continue;
        scene.setLinearVelocity(*body, {float(t.velocity.x.toDouble()), float(t.velocity.y.toDouble()), float(t.velocity.z.toDouble())});
        scene.setAngularVelocity(*body, {float(t.angularVelocity.x.toDouble()), float(t.angularVelocity.y.toDouble()),
                                         float(t.angularVelocity.z.toDouble())});
    }
}

// ---- Presentation --------------------------------------------------------------------------------------
using lib::gameplay::enhanced::XrQuat;
using lib::gameplay::enhanced::XrVec3;

// Least-squares velocity over the last `window` seconds of samples; angular velocity from the orientation change.
class XrThrowEstimator {
public:
    static constexpr std::size_t kSamples = 16;
    void clear() { count_ = 0; }
    void add(double time, XrVec3 p, XrQuat q) {
        samples_[head_] = {time, {p, q, true}};
        head_ = (head_ + 1) % kSamples;
        count_ = std::min(count_ + 1, kSamples);
    }
    // Returns {linear, angular}; zero with fewer than two samples inside the window.
    std::pair<XrVec3, XrVec3> estimate(double window = 0.1) const;

private:
    struct Sample { double time = 0; XrPose pose{}; };
    std::array<Sample, kSamples> samples_{};
    std::size_t head_ = 0, count_ = 0;
};

struct XrGrabDriverOptions {
    std::array<std::string, 2> grabActions{"GrabLeft", "GrabRight"};
    float nearRadius = 0.15f;
    float rayDistance = 8.0f;
    bool remote = true;  // try a ray grab when nothing is in reach (the simulation still checks allowRemote)
};

class XrGrabDriver {
public:
    using NearQuery = std::function<Entity(XrVec3 centre, float radius)>;
    using RayQuery = std::function<Entity(XrVec3 origin, XrVec3 direction, float distance)>;
    using PoseOf = std::function<lib::gameplay::enhanced::XrPose(Entity)>;

    XrGrabDriver(Entity rig, NearQuery nearQuery, RayQuery rayQuery, PoseOf poseOf, XrGrabDriverOptions options = {})
        : rig_(rig), near_(std::move(nearQuery)), ray_(std::move(rayQuery)), poseOf_(std::move(poseOf)),
          options_(std::move(options)) {}

    // hands / aims: world poses (XrRigDriver::worldPose). Call once per frame after InputFlow::update().
    std::vector<XrGrabCommand> update(const lib::gameplay::enhanced::InputFlow& input,
                                      const std::array<lib::gameplay::enhanced::XrPose, 2>& hands,
                                      const std::array<lib::gameplay::enhanced::XrPose, 2>& aims, double time);
    // Focus loss: drop holds without throwing (caller sends the returned releases).
    std::vector<XrGrabCommand> releaseAll();
    Entity held(lib::gameplay::enhanced::XrHand h) const { return hand_[std::size_t(h)].target; }
    // True on the frame a hand grabbed: a good moment for a short vibration (OpenXrInput::vibrate).
    bool grabbedThisFrame(lib::gameplay::enhanced::XrHand h) const { return grabbed_[std::size_t(h)]; }

private:
    struct Hand {
        Entity target = kNullEntity;
        XrPose offset{};  // the object as the hand sees it
        XrThrowEstimator estimator;
        bool wasDown = false;
    };
    XrGrabCommand base(int h, XrGrabOp op, const lib::gameplay::enhanced::XrPose& hp) const;
    Entity rig_;
    NearQuery near_;
    RayQuery ray_;
    PoseOf poseOf_;
    XrGrabDriverOptions options_;
    std::array<Hand, 2> hand_{};
    std::array<bool, 2> grabbed_{};
};

} // namespace nemi::xr

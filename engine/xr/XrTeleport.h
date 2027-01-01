// Nemi XR · teleport (roadmap xr-ar, stage X5).
//
//  * Presentation (client): XrTeleportDriver reads the TeleportAim action (inputflow_presets::xrReference()) and the
//    aim pose of one hand, casts a parabolic arc with computeTeleportArc() through a ray callback supplied by the game
//    (physics, terrain or a test double), checks the landing point (slope, range, optional navigation snap) and runs
//    a fade-out → jump → fade-in sequence. The arc points and the fade value are exposed for drawing; nothing here
//    touches the simulation directly.
//  * Simulation (ECS, authoritative): the jump arrives as an XrTeleportCommand and is validated in the tick by
//    applyXrTeleportCommands(): finite values, range from the current rig position (XrTeleporter::maxDistance),
//    cooldown, and an optional server-side target check (for example the game's navigation query). Accepted jumps
//    move Transform::pos and set prevPos to the same value, so the renderer does not interpolate a streak.
//  * Physics bridge: physicsArcRay() adapts the engine's Box3D physics::Scene::raycast (templated, any scene with the
//    same raycast signature works).
// Navigation is a callback on purpose: NavMesh, VoxelNav, cave navigation or a game rule can all decide where a
// player may stand, and the engine does not pick one.
//
// GPU-TWIN: exempt — one arc of at most a few hundred ray segments per local player per frame; control code.
// The numbers are in Fledge: engine/fledge/xr_sim.fdg for the tick, xr_rig.fdg for the arc.
#pragma once

#include "engine/xr/XrRig.h"

#include <algorithm>
#include <cmath>
#include <functional>
#include <optional>
#include <span>
#include <vector>

namespace nemi::xr {

using lib::gameplay::enhanced::XrVec3;

// ---- Simulation -----------------------------------------------------------------------------------------
// Simulation component on the rig entity (with XrRig + Transform): teleport limits the server enforces.
struct XrTeleporter {
    Real maxDistance = Real::fromInt(15);            // metres from the current rig position (floor plane and height)
    Real cooldownSeconds = Real::fromRatio(25, 100); // between accepted jumps
    Real cooldownLeft{};                             // runtime, counts down per tick
    constexpr bool operator==(const XrTeleporter&) const = default;
};

struct XrTeleportCommand {
    Entity rig = kNullEntity;
    Vec3 target{};   // new rig floor origin, world metres
    Real turn{};     // optional yaw change applied with the jump, turns (clamped to ±0.5)
};

enum class XrTeleportReject : std::uint8_t { None, NoRig, NotFinite, TooFar, Cooldown, Refused };

struct XrTeleportResult {
    Entity rig = kNullEntity;
    XrTeleportReject reject = XrTeleportReject::None;
    bool accepted() const { return reject == XrTeleportReject::None; }
};

// Server-side target check: return false to refuse the landing point (e.g. not on the navigation mesh).
using XrTeleportValidator = std::function<bool(Entity rig, const Vec3& target)>;

namespace detail {
/// A turn brought into the half circle to each side of forward.
Real wrapTurns(Real turns);
}

// Count cooldowns down and apply this tick's jumps. Returns one result per command, in order.
std::vector<XrTeleportResult> applyXrTeleportCommands(World& world, std::span<const XrTeleportCommand> commands,
                                                      Real tickSeconds, const XrTeleportValidator& validate = {});

// ---- Arc ------------------------------------------------------------------------------------------------
struct XrArcHit {
    XrVec3 point{}, normal{0, 1, 0};
    bool walkable = true;  // the ray source may mark surfaces players must not stand on (water, props, ...)
};
// Segment query: first hit between `from` and `to`, or nullopt.
using XrArcRay = std::function<std::optional<XrArcHit>(const XrVec3& from, const XrVec3& to)>;
// Navigation snap: the nearest standable point for a landing point, or nullopt when there is none close enough.
using XrArcNav = std::function<std::optional<XrVec3>(const XrVec3& point)>;

struct XrTeleportArcOptions {
    float launchSpeed = 7.0f;      // m/s along the aim direction
    float gravity = 9.81f;         // m/s²
    float timeStep = 0.025f;       // seconds per arc segment
    int maxSegments = 120;
    float maxSlopeDegrees = 35.0f; // steeper landing surfaces are refused
    float maxDistance = 15.0f;     // horizontal, from the aim origin; keep ≤ XrTeleporter::maxDistance
    float minDropBelowOrigin = -50.0f; // stop the arc once it falls this far (negative = below the aim origin)
};

enum class XrArcStatus : std::uint8_t { NoHit, Invalid, TooSteep, TooFar, OffNav, Valid };

struct XrTeleportArc {
    std::vector<XrVec3> points;  // polyline for drawing, ends at the hit when there is one
    XrArcStatus status = XrArcStatus::NoHit;
    XrVec3 hitPoint{}, hitNormal{0, 1, 0};
    XrVec3 target{};             // landing point after the navigation snap (valid only when status == Valid)
    bool valid() const { return status == XrArcStatus::Valid; }
};

// Cast a ballistic arc from an aim pose (forward = −Z of the orientation).
XrTeleportArc computeTeleportArc(const lib::gameplay::enhanced::XrPose& aim, const XrArcRay& ray,
                                 const XrArcNav& nav = {}, const XrTeleportArcOptions& o = {});

// Adapter for the engine's physics::Scene (or anything with raycast(origin, translation, filter) returning
// {body, point, normal, fraction}); the filter type is the scene's own.
template <class Scene, class Filter>
XrArcRay physicsArcRay(const Scene& scene, Filter filter) {
    return [&scene, filter](const XrVec3& from, const XrVec3& to) -> std::optional<XrArcHit> {
        const auto hit = scene.raycast({from.x, from.y, from.z}, {to.x - from.x, to.y - from.y, to.z - from.z}, filter);
        if (!(hit.fraction < 1.0f)) return std::nullopt;
        return XrArcHit{{hit.point.x, hit.point.y, hit.point.z}, {hit.normal.x, hit.normal.y, hit.normal.z}, true};
    };
}

// ---- Presentation driver --------------------------------------------------------------------------------
enum class XrTeleportPhase : std::uint8_t { Idle, Aiming, FadingOut, FadingIn };

struct XrTeleportDriverOptions {
    std::string aimAction = "TeleportAim";
    lib::gameplay::enhanced::XrHand hand = lib::gameplay::enhanced::XrHand::Right;
    float fadeOutSeconds = 0.12f, fadeInSeconds = 0.18f;  // 0 = instant
    XrTeleportArcOptions arc{};
};

class XrTeleportDriver {
public:
    explicit XrTeleportDriver(Entity rig, XrTeleportDriverOptions options = {}) : rig_(rig), options_(std::move(options)) {}

    // Call once per frame after InputFlow::update(). `aimWorld` is the aiming hand's world pose (XrRigDriver::worldPose
    // of LeftAim/RightAim) and `headOffsetWorld` head − rig origin in
    // world axes (so the player's head, not the rig origin, lands on the target). Returns the jump on the frame the
    // screen is fully faded out.
    std::optional<XrTeleportCommand> update(const lib::gameplay::enhanced::InputFlow& input,
                                            const lib::gameplay::enhanced::XrPose& aimWorld, XrVec3 headOffsetWorld,
                                            float dt, const XrArcRay& ray, const XrArcNav& nav = {});

    // Focus or tracking lost: drop the aim, finish any fade without jumping.
    void cancel();

    XrTeleportPhase phase() const { return phase_; }
    const XrTeleportArc& arc() const { return arc_; }  // draw while phase() == Aiming; colour by arc().valid()
    float fade() const { return fade_; }               // 0..1 black overlay strength for the post stack
    Entity rig() const { return rig_; }

private:
    Entity rig_;
    XrTeleportDriverOptions options_;
    XrTeleportPhase phase_ = XrTeleportPhase::Idle;
    XrTeleportArc arc_;
    XrTeleportCommand pending_;
    float fade_ = 0;
};

} // namespace nemi::xr

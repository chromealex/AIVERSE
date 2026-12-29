// Game-independent ECS reactive targets: hinged plates that react to instant hits by where
// they are struck (upper face: knocked down, outer edge: spin on the post, lower face: wobble),
// score by rings, and stand back up after a delay. Plus a station-held tool policy (pick up a
// handheld tool at its stand, put it back, auto-return when the holder leaves the zone) and a
// trigger gate that reuses the shared weapon ammo/reload/cadence components.
//
// Usable by any project (training grounds, carnival games, puzzle switches, tutorial ranges).
// Every value is Fixed and every system runs in the Simulation tick; presentation reads the
// component state (angles) and the per-tick ReactiveRangeSession::events.
//
// Frame: "range space" is any host frame in which targets face -Z (towards the firers) and
// +Y is up. The host converts its rays into this frame; obstruction (walls, backstop) is the
// host's job and enters as RangeStationInputComponent::maximumFraction.
// In Fledge: engine/fledge/plates.fdg.
#pragma once
#include "engine/mechanics/Namespace.h"
#include "engine/mechanics/EcsHitscanResolutionSystems.h"
#include "engine/mechanics/EcsTimedMechanics.h"
#include <algorithm>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace nemi::lib::mechanics {

enum class ReactiveTargetPhase : uint8_t { Ready, Wobble, Spin, Falling, Down, Rising };
enum class ReactiveTargetReaction : uint8_t { None, Wobble, Spin, KnockDown };

struct ReactiveTargetComponent {
    // Shape (range space): bottom centre of the plate on its hinge; the plate is width x height,
    // thickness deep, facing -Z.
    Vec3 base{};
    Real width = Real::fromRatio(1, 2), height = Real::fromRatio(7, 10), thickness = Real::fromRatio(1, 40);
    Real bullHeight = Real::fromRatio(45, 100);   // ring centre above base
    Real ringWidth = Real::fromRatio(5, 100);     // 10 points inside the first ring, -1 per ring, at least 1
    Real knockHeight = Real::fromRatio(55, 100);  // fraction of height: hits above knock the plate down
    Real spinEdge = Real::fromRatio(70, 100);     // fraction of the half width: hits outside spin the plate
    uint32_t resetTicks = 180;                      // time lying down before it rises
    // Reaction tuning (radians, radians per second).
    Real fallAngle = Real::fromRatio(145, 100);   // ~83 degrees backwards
    Real fallImpulse = Real::fromRatio(25, 10), fallGravity = 14_fx;
    Real riseSpeed = Real::fromRatio(16, 10);
    Real wobbleImpulse = Real::fromRatio(18, 10), spinImpulse = 9_fx;
    Real springStiffness = 90_fx, springDamping = 7_fx;
    // State.
    ReactiveTargetPhase phase = ReactiveTargetPhase::Ready;
    Real pitch{}, pitchRate{};   // about the hinge (+X axis): positive falls away from the firers
    Real yaw{}, yawRate{};       // about the post (+Y axis)
    uint32_t phaseTick = 0;
    uint32_t hits = 0;
};

// One accepted (or refused) trigger pull this tick.
struct ReactiveShotEvent {
    uint32_t shotId = 0;
    Entity firer = kNullEntity;
    bool fired = false;            // a round left the weapon
    bool dry = false;              // trigger pulled with an empty magazine
    bool hit = false;              // a reactive target took it
    Entity target = kNullEntity;
    Vec3 point{};                  // range space
    Real localX{}, localY{};      // hit point on the plate: across from its centre, up from its base
    int32_t score = 0;
    ReactiveTargetReaction reaction = ReactiveTargetReaction::None;
};

struct ReactiveRangeSession {
    uint32_t shots = 0, hits = 0, knockdowns = 0;
    int32_t score = 0, lastScore = 0;
    uint32_t nextShotId = 1;
    std::vector<ReactiveShotEvent> events;   // this tick only (cleared at the start of each tick)
};

// Station-held tool (the weapon on its stand): pick up near the stand, put back with the same
// key, automatically returned when the holder leaves the zone. Zone is an XZ rectangle.
struct StationItemComponent {
    Vec3 stand{};
    Real pickupRadius = Real::fromRatio(15, 10);
    Vec2 zoneMin{}, zoneMax{};
    bool held = false;
};
enum class StationItemAction : uint8_t { None, PickedUp, PutBack, AutoReturned };

bool insideStationZone(const StationItemComponent& item, Vec3 holder);
StationItemAction stepStationItem(StationItemComponent& item, Vec3 holder, bool usePressed);
// Shots only while the tool is held inside its zone: the rest of the world stays a walk.
bool stationFireAllowed(const StationItemComponent& item, Vec3 holder);

// Host input for one firer, written before each Simulation::step and consumed by it.
struct RangeStationInputComponent {
    Vec3 holder{};                 // feet position, range space
    Vec3 origin{}, delta{};        // shot ray (muzzle/eye to max distance), range space
    Real maximumFraction = 1_fx;  // host obstruction (wall/backstop hit) along delta
    bool use = false, trigger = false, reload = false;   // one-shot presses
    StationItemAction lastAction = StationItemAction::None;   // written by the system
};

int32_t reactiveTargetScore(const ReactiveTargetComponent& t, Real localX, Real localY);
bool reactiveTargetHittable(const ReactiveTargetComponent& t);
// Upright plate box (a spinning plate is only hittable while nearly square to the line).
inline world::Bounds reactiveTargetBounds(const ReactiveTargetComponent& t) {
    const Real hw = t.width / 2, ht = t.thickness / 2;
    return {{t.base.x - hw, t.base.y, t.base.z - ht}, {t.base.x + hw, t.base.y + t.height, t.base.z + ht}};
}

// Applies one hit at plate-local (x across, y up). Returns the reaction.
ReactiveTargetReaction applyReactiveHit(ReactiveTargetComponent& t, Real localX, Real localY, uint32_t tick);

// One fixed tick of target motion.
void stepReactiveTarget(ReactiveTargetComponent& t, uint32_t tick, Real dt);

// Snapshot of hittable targets used as the hitscan candidate range (rebuilt each tick).
struct ReactiveTargetCandidate { Entity entity = kNullEntity; world::Bounds box{}; };
struct ReactiveTargetCandidates { std::vector<ReactiveTargetCandidate> items; };

// Registers, in order: station/trigger gate (reuses WeaponState/WeaponReload accounting),
// shared weapon reload, candidate snapshot, shared hitscan resolution, target motion.
// Firers: RangeStationInputComponent + StationItemComponent + WeaponStateComponent +
// WeaponReloadComponent (+ WeaponParametersComponent::fireInterval for cadence, optional).
void addReactiveRangeSystems(Simulation& sim, const std::string& prefix);

// Deterministic spread in [-1, 1] x [-1, 1] for a shot id (no RNG stream is consumed).
Vec2 reactiveShotSpread(uint32_t shotId, uint64_t seed);

} // namespace nemi::lib::mechanics

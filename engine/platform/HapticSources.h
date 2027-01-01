// Haptic event sources: turn the presentation copies the existing owners already publish into haptic events
// (name + magnitude) for haptics::System::trigger. Nothing here owns physics, vehicles or PHYSIS, and nothing
// writes back: the inputs are the events / telemetry those owners hand to presentation.
//
//   physics::Scene (engine/physics/Scene.h)  contactBegins() + body velocities  -> physics.contact (closing m/s)
//   lib::mechanics::VehicleTelemetry          springs, wheel contact, slip       -> vehicle.road / kerb / landing /
//                                                                                   surface / skid
//   physis::QuakeEvent                         magnitude, radius, ticks           -> quake (falloff at the listener)
//   hosts' damage / shots                      health lost, a shot                -> damage / weapon.fire / explosion
//
// The rules are Fledge (engine/fledge/haptics.fdg). The functions are templates over those types so this header pulls in neither Box3D nor the vehicle or
// PHYSIS headers. Floats only: presentation math, never fed into a tick.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace nemi::platform::haptics {

struct SourceEvent {
    std::string event;
    float magnitude = 0;
};

namespace sources {
template <class T> float f(const T& v) {
    if constexpr (requires { v.toDouble(); }) return float(v.toDouble());
    else return float(v);
}
float closing(const float (&a)[3], const float (&b)[3], const float (&normal)[3]);
float quake(float magnitude, float dx, float dz, float radius);
} // namespace sources

// Physics contacts: closing speed along the contact normal. `focus(handle)` limits the events to bodies the
// player feels (their character, their vehicle); pass a lambda returning true for all.
template <class SceneT, class Focus>
void physicsContacts(const SceneT& scene, Focus&& focus, std::vector<SourceEvent>& out) {
    for (const auto& c : scene.contactBegins()) {
        if (!focus(c.a) && !focus(c.b)) continue;
        const auto va = scene.linearVelocity(c.a);
        const auto vb = scene.linearVelocity(c.b);
        const float closing = sources::closing({va.x, va.y, va.z}, {vb.x, vb.y, vb.z}, {c.normal.x, c.normal.y, c.normal.z});
        if (std::isfinite(closing) && closing > 0) out.push_back({"physics.contact", closing});
    }
}

// Vehicle telemetry (lib::mechanics::VehicleTelemetry): spring activity, kerb strikes, landings, surface
// changes and skids. Keeps the previous step per wheel; one tracker per watched vehicle.
class VehicleTracker {
public:
    static constexpr int kWheels = 16;
    float kerbRate = 0.4f;          // spring compression rate (m/s) that counts as a strike

    template <class Telemetry>
    void update(const Telemetry& t, float dt, std::vector<SourceEvent>& out) {
        using sources::f;
        std::array<Wheel, kWheels> now;
        const size_t n = size_t(std::clamp(int(t.wheelCount), 0, kWheels));
        for (size_t i = 0; i < n; ++i) {
            const auto& w = t.wheels[i];
            now[i] = {int64_t(w.surface), f(w.compression), bool(w.grounded), w.slipping || w.locked};
        }
        step(std::span(now).first(n), f(t.speed), f(t.body.heaveRate), dt, out);
    }
    void reset() { *this = VehicleTracker{}; }

    struct Wheel { int64_t surface; float compression; bool grounded, slips; };   // HapWheel of haptics.fdg
    struct Ride { float road, kerb, landing, surface, skid; int32_t given; bool seen, airborne; };   // HapRide

private:
    void step(std::span<Wheel> now, float speed, float heave, float dt, std::vector<SourceEvent>& out);
    std::array<Wheel, kWheels> before_{};
    Ride ride_{};
};

// PHYSIS quake (physis::QuakeEvent: centerX/Z cells, radiusCells, magnitude, startTick, durationTicks) felt at
// a listener position in metres; 0 outside the radius or the active ticks. Linear falloff to the radius.
template <class Quake>
float quakeMagnitude(const Quake& q, uint64_t tick, float listenerX, float listenerZ, float cellSize = 1) {
    using sources::f;
    if (tick < q.startTick || tick >= q.startTick + q.durationTicks || !(cellSize > 0)) return 0;
    const float r = f(q.radiusCells) * cellSize;
    const float dx = listenerX - (float(q.centerX) + 0.5f) * cellSize, dz = listenerZ - (float(q.centerZ) + 0.5f) * cellSize;
    return sources::quake(f(q.magnitude), dx, dz, r);
}

// Local player damage / shots from per-frame counters (health and shot count of the viewer's character).
class PlayerTracker {
public:
    void update(int64_t health, uint64_t shots, uint64_t life, std::vector<SourceEvent>& out);
    void reset() { body_[0].seen = false; }

    struct Body { int64_t health, shots, life; bool seen; };   // HapBody of haptics.fdg

private:
    std::array<Body, 1> body_{};
};

} // namespace nemi::platform::haptics

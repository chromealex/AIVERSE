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
// The functions are templates over those types so this header pulls in neither Box3D nor the vehicle or
// PHYSIS headers. Floats only: presentation math, never fed into a tick.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>

namespace aiverse::platform::haptics {

struct SourceEvent {
    std::string event;
    float magnitude = 0;
};

namespace sources {
template <class T> float f(const T& v) {
    if constexpr (requires { v.toDouble(); }) return float(v.toDouble());
    else return float(v);
}
} // namespace sources

// Physics contacts: closing speed along the contact normal. `focus(handle)` limits the events to bodies the
// player feels (their character, their vehicle); pass a lambda returning true for all.
template <class SceneT, class Focus>
void physicsContacts(const SceneT& scene, Focus&& focus, std::vector<SourceEvent>& out) {
    for (const auto& c : scene.contactBegins()) {
        if (!focus(c.a) && !focus(c.b)) continue;
        const auto va = scene.linearVelocity(c.a);
        const auto vb = scene.linearVelocity(c.b);
        const float closing = std::fabs((vb.x - va.x) * c.normal.x + (vb.y - va.y) * c.normal.y + (vb.z - va.z) * c.normal.z);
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
        if (!(dt > 0) || !std::isfinite(dt)) return;
        const int n = std::min<int>(int(t.wheelCount), kWheels);
        const float speed = std::fabs(f(t.speed));
        float activity = 0, strike = 0;
        int grounded = 0, slipping = 0;
        bool landed = false, surfaceChanged = false;
        for (int i = 0; i < n; ++i) {
            const auto& w = t.wheels[size_t(i)];
            const float c = f(w.compression);
            if (w.grounded) {
                ++grounded;
                if (seen_) {
                    const float rate = std::fabs(c - compression_[size_t(i)]) / dt;
                    activity += rate;
                    strike = std::max(strike, rate);
                    if (!wasGrounded_[size_t(i)]) landed = true;
                    if (surface_[size_t(i)] != int64_t(w.surface) && wasGrounded_[size_t(i)]) surfaceChanged = true;
                }
                if (w.slipping || w.locked) ++slipping;
            }
            compression_[size_t(i)] = c;
            wasGrounded_[size_t(i)] = w.grounded;
            surface_[size_t(i)] = int64_t(w.surface);
        }
        const float heaveRate = std::fabs(f(t.body.heaveRate));
        if (seen_ && grounded > 0) {
            out.push_back({"vehicle.road", activity / float(grounded)});
            if (strike >= kerbRate) out.push_back({"vehicle.kerb", strike});
            if (landed && airborne_) out.push_back({"vehicle.landing", std::max(heaveRate, strike)});
            if (surfaceChanged) out.push_back({"vehicle.surface", speed});
            const float slip = float(slipping) / float(grounded) * std::min(1.f, speed / 10.f);
            if (slip > 0) out.push_back({"vehicle.skid", slip});
        }
        airborne_ = n > 0 && grounded == 0;
        seen_ = n > 0;
    }
    void reset() { *this = VehicleTracker{}; }

private:
    std::array<float, kWheels> compression_{};
    std::array<bool, kWheels> wasGrounded_{};
    std::array<int64_t, kWheels> surface_{};
    bool seen_ = false, airborne_ = false;
};

// PHYSIS quake (physis::QuakeEvent: centerX/Z cells, radiusCells, magnitude, startTick, durationTicks) felt at
// a listener position in metres; 0 outside the radius or the active ticks. Linear falloff to the radius.
template <class Quake>
float quakeMagnitude(const Quake& q, uint64_t tick, float listenerX, float listenerZ, float cellSize = 1) {
    using sources::f;
    if (tick < q.startTick || tick >= q.startTick + q.durationTicks || !(cellSize > 0)) return 0;
    const float r = f(q.radiusCells) * cellSize;
    if (!(r > 0)) return 0;
    const float dx = listenerX - (float(q.centerX) + 0.5f) * cellSize, dz = listenerZ - (float(q.centerZ) + 0.5f) * cellSize;
    const float d = std::sqrt(dx * dx + dz * dz);
    if (d >= r) return 0;
    return std::max(0.f, f(q.magnitude)) * (1.f - d / r);
}

// Local player damage / shots from per-frame counters (health and shot count of the viewer's character).
class PlayerTracker {
public:
    void update(int64_t health, uint64_t shots, uint64_t life, std::vector<SourceEvent>& out) {
        if (seen_ && life == life_) {
            if (health < health_) out.push_back({"damage", float(health_ - health)});
            if (shots > shots_) out.push_back({"weapon.fire", float(shots - shots_)});
        }
        seen_ = true; health_ = health; shots_ = shots; life_ = life;
    }
    void reset() { seen_ = false; }

private:
    bool seen_ = false;
    int64_t health_ = 0;
    uint64_t shots_ = 0, life_ = 0;
};

} // namespace aiverse::platform::haptics

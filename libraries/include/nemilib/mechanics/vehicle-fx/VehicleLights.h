#pragma once
#include "engine/mechanics/Namespace.h"
// vehicle-fx: lamp channels of a vehicle for its look. Headlights / tail lamps, brake lamps that stay lit for a
// moment after hard deceleration, reverse lamps, indicators and hazards that blink, emergency beacons with a
// double-flash strobe (left and right out of phase), a roof sign ("available"). The model names its emissive
// parts by channel; the view asks level(channel, side, time) every frame. Presentation only (float, wall or
// scene time): drive it from simulation state, never write back.
#include "engine/fledge/CarLights.h"
#include <string_view>

namespace nemi::lib::mechanics {

enum class VehicleLamp { None, Headlight, Tail, Brake, Reverse, Indicator, Beacon, RoofSign, Destination };

// Channel names used by models: "headlight", "tail", "brake", "reverse", "indicator*", "beacon*" / "strobe",
// "roof_sign" (alias "taxi_available"), "destination" (bus destination board: lit with the headlights).
inline VehicleLamp vehicleLampOf(std::string_view channel) { return VehicleLamp(fledge::lampOf(channel)); }

struct VehicleLightsConfig {
    double blinkPeriod = 0.75, blinkOn = 0.375;      // indicators / hazards, seconds
    double brakeHold = 0.35;                         // brake lamps stay lit after a hard deceleration
    float brakeDecel = 1.5f, brakeMinSpeed = 0.4f;   // speed units per second / speed units
    float reverseSpeed = 0.25f;                      // signed speed below -this lights the reverse lamps
    double strobePeriod = 0.8, strobeRightOffset = 0.4;
    double flash1 = 0.12, flash2From = 0.19, flash2To = 0.31;   // double flash inside one strobe period
    operator fledge::LampTimes() const {
        return {blinkPeriod, blinkOn, brakeHold, strobePeriod, strobeRightOffset, flash1, flash2From, flash2To, brakeDecel, brakeMinSpeed, reverseSpeed};
    }
};

struct VehicleLights {
    bool headlights = true, left = false, right = false, hazards = false, beacons = false, siren = false;
    bool roofSign = true, braking = false, reversing = false;
    double brakeUntil = 0;
    operator fledge::LampState() const { return {brakeUntil, headlights, left, right, hazards, beacons, siren, roofSign, braking, reversing}; }

    // Once per frame with the speed before and after (absolute), the signed speed and whether the brake pedal is down.
    void motion(float oldSpeed, float speed, float signedSpeed, double dt, double now, bool pedal,
                const VehicleLightsConfig& c = {}) {
        const auto next = fledge::lampsMoved(*this, c, oldSpeed, speed, signedSpeed, dt, now, pedal);
        brakeUntil = next.brakeUntil;
        braking = next.braking;
        reversing = next.reversing;
    }
    // Turn signals from the steering: indicators on while the steer is past `threshold` (-1..1, right positive).
    void indicateFromSteer(float steer, float threshold = 0.35f) { left = steer < -threshold; right = steer > threshold; }

    bool blinkPhase(double time, const VehicleLightsConfig& c = {}) const { return fledge::lampsBlink(c, time); }
    bool strobePhase(bool leftSide, double time, const VehicleLightsConfig& c = {}) const { return fledge::lampsFlash(c, leftSide, time); }
    float level(VehicleLamp lamp, bool leftSide, double time, const VehicleLightsConfig& c = {}) const {
        return fledge::lampLit(*this, c, int32_t(lamp), leftSide, time) ? 1.f : 0.f;
    }
    float level(std::string_view channel, bool leftSide, double time, const VehicleLightsConfig& c = {}) const {
        return level(vehicleLampOf(channel), leftSide, time, c);
    }
};

} // namespace nemi::lib::mechanics

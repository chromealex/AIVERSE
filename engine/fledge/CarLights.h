#pragma once
// Lamps and tyre marks of a vehicle, for the picture: car_lights.fdg.
#include <array>
#include <cstdint>
#include <string_view>

namespace nemi::fledge {

struct LampTimes {
    double blinkEvery, blinkOn, brakeHold, strobeEvery, rightLater, flash, secondFrom, secondTo;
    float slowing, leastSpeed, reverseSpeed;
};
struct LampState {
    double brakeUntil;
    bool head, left, right, hazards, beacons, siren, roof, braking, reversing;
};
int32_t lampOf(std::string_view name);
LampState lampsMoved(const LampState& s, const LampTimes& c, float before, float speed, float ahead, double step, double now, bool pedal);
bool lampsBlink(const LampTimes& c, double time);
bool lampsFlash(const LampTimes& c, bool left, double time);
bool lampLit(const LampState& s, const LampTimes& c, int32_t lamp, bool left, double time);

struct SkidRules {
    int64_t most;
    double lasts, fades;
    float leastStep, mostStep, mostRise, speed, side, steer;
};
enum class SkidStep { Stay, Start, Mark };
bool wheelSlips(const SkidRules& c, float speed, float turns, float steer, bool grounded, bool drifts, bool spins);
SkidStep skidStep(const SkidRules& c, std::array<float, 3> from, bool marked, std::array<float, 3> to, bool marks);
float skidLeft(const SkidRules& c, double age);
std::array<float, 3> wheelPlace(std::array<float, 3> at, float aheadX, float aheadZ, float halfTrack, float halfBase, int32_t wheel, float lift);

} // namespace nemi::fledge

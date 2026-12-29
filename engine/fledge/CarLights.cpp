#include "CarLights.h"
#include "Call.h"
#include <bit>

namespace nemi::fledge {
using namespace detail;

namespace {
::vec3 spot(std::array<float, 3> p) { return {p[0], p[1], p[2]}; }
}

int32_t lampOf(std::string_view name) {
    const SmallMemory memory;
    return nemi_fdg_lamp_of(given(name));
}
LampState lampsMoved(const LampState& s, const LampTimes& c, float before, float speed, float ahead, double step, double now, bool pedal) {
    const SmallMemory memory;
    return std::bit_cast<LampState>(nemi_fdg_lamps_moved(value(s), value(c), before, speed, ahead, step, now, pedal));
}
bool lampsBlink(const LampTimes& c, double time) {
    const SmallMemory memory;
    return nemi_fdg_lamps_blink(value(c), time);
}
bool lampsFlash(const LampTimes& c, bool left, double time) {
    const SmallMemory memory;
    return nemi_fdg_lamps_flash(value(c), left, time);
}
bool lampLit(const LampState& s, const LampTimes& c, int32_t lamp, bool left, double time) {
    const SmallMemory memory;
    return nemi_fdg_lamps_lit(value(s), value(c), lamp, left, time);
}
bool wheelSlips(const SkidRules& c, float speed, float turns, float steer, bool grounded, bool drifts, bool spins) {
    const SmallMemory memory;
    return nemi_fdg_skid_slips(value(c), speed, turns, steer, grounded, drifts, spins);
}
SkidStep skidStep(const SkidRules& c, std::array<float, 3> from, bool marked, std::array<float, 3> to, bool marks) {
    const SmallMemory memory;
    return SkidStep(nemi_fdg_skid_step(value(c), spot(from), marked, spot(to), marks));
}
float skidLeft(const SkidRules& c, double age) {
    const SmallMemory memory;
    return nemi_fdg_skid_left(value(c), age);
}
std::array<float, 3> wheelPlace(std::array<float, 3> at, float aheadX, float aheadZ, float halfTrack, float halfBase, int32_t wheel, float lift) {
    const SmallMemory memory;
    const auto p = nemi_fdg_skid_contact(spot(at), aheadX, aheadZ, halfTrack, halfBase, wheel, lift);
    return {p.x, p.y, p.z};
}

} // namespace nemi::fledge

#pragma once
#include "Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render {
// The authored direction is the reference at noon. Elevation is the signed
// day-cycle sine, shared with sky and ambient intensity calculations.
inline float3 sunDirectionAtTime(float3 b, float t, float elev) {
    // Direction: the sun (moon at night) swings around the base azimuth and never goes low enough
    // to stretch shadows across the whole map. Periodic in t, so the day wraps without a jump.
    constexpr float kTau = 6.28318530718f;
    const float horiz = std::sqrt(b.x * b.x + b.z * b.z);
    const float az0 = std::atan2(b.z, b.x), az = az0 + 0.75f * std::sin(kTau * (t - 0.5f));
    const float up = 0.45f + 0.55f * std::fabs(elev);
    return normalize(float3{std::cos(az) * std::max(horiz, 0.3f), up * std::max(b.y, 0.5f), std::sin(az) * std::max(horiz, 0.3f)});
}
} // namespace aiverse::render

#pragma once
// Picking on a map with relief: where a view ray meets the drawn ground instead of the plane y = 0.
// Input picking, not a computational algorithm. GPU-TWIN: exempt — one ray per input event.
// SIMD: exempt — each step depends on the one before.
#include <algorithm>
#include "engine/render/Math3D.h"

namespace aiverse {

// plane: where the ray meets y = 0. heightAt(x, z): height of the drawn ground. Relief that never rises above y = 0
// gives the plane point back.
template <class HeightAt>
inline render::float3 pickGround(const render::float3& origin, const render::float3& dir, const render::float3& plane, HeightAt&& heightAt) {
    if (dir.y > -1e-4f) return plane;
    float top = 0;                                    // start the march where the ray drops below the highest ground
    for (int i = 0; i < 64; ++i) {
        const float k = float(i) / 63.0f;
        top = std::max(top, heightAt(origin.x + (plane.x - origin.x) * k, origin.z + (plane.z - origin.z) * k));
    }
    if (top <= 1e-3f) return plane;
    const float t0 = std::max(0.0f, (top + 0.01f - origin.y) / dir.y), t1 = -origin.y / dir.y;
    const auto above = [&](float t) { const render::float3 p = origin + dir * t; return p.y > heightAt(p.x, p.z); };
    const float step = std::max(0.05f, (t1 - t0) / 2048.0f);   // a ray near the horizon: bounded work
    float prev = t0;
    for (float t = t0; t <= t1 + step; t += step) {
        if (!above(t)) {                              // crossed the ground between prev and t: refine
            float a = prev, b = t;
            for (int i = 0; i < 16; ++i) { const float m = (a + b) * 0.5f; if (above(m)) a = m; else b = m; }
            return origin + dir * b;
        }
        prev = t;
    }
    return plane;
}

} // namespace aiverse

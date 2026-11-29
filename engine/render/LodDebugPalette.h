#pragma once
// Shared LOD-levels debug palette (linear RGB): 0 green (finest), 1 yellow, 2 orange, 3 red,
// 4+ magenta; fractional levels blend neighbours (STRATA mean cluster coarseness). Negative = the
// draw has no LOD chain at all: neutral grey, so "no LOD" is not mistaken for "LOD0". Used by the
// renderer's LOD-levels view (Renderer3D::kStudioDebugLodLevels) and its legends.
#include "Math3D.h"
#include <cmath>

namespace aiverse::render {
inline float3 lodDebugPaletteColor(float level) {
    constexpr float3 palette[5] = {
        {0.10f, 0.80f, 0.20f}, {0.95f, 0.85f, 0.10f}, {1.00f, 0.45f, 0.05f},
        {0.90f, 0.08f, 0.08f}, {0.75f, 0.10f, 0.85f}};
    if (level < 0.0f) return {0.50f, 0.50f, 0.53f};
    if (!std::isfinite(level) || level <= 0.0f) return palette[0];
    if (level >= 4.0f) return palette[4];
    const int lo = int(level);
    const float t = level - float(lo);
    const float3 a = palette[lo], b = palette[lo + 1];
    return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t, a.z + (b.z - a.z) * t};
}
} // namespace aiverse::render

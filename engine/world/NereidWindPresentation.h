// NEREID visual wind from an external weather/PHYSIS owner.
// The host supplies an immutable sampled wind velocity each frame. This
// presentation-only struct has no dependency on PHYSIS internals or games.
#pragma once
#include "engine/render/Math3D.h"
#include "engine/world/nereid/NereidWater.h"
#include <algorithm>
#include <cmath>

namespace nemi::world {

struct NereidVisualWind {
    float east=0.f;      // horizontal world X velocity (m/s)
    float north=0.f;     // horizontal world Z velocity (m/s)
    float gust=0.f;      // 0..1 strength of momentary gusts
    float coupling=1.f;  // 0..1 water response to external wind
    render::float4 shaderUniform()const {
        return {east,north,gust,coupling};
    }
};
// Into the bounds above; what is no number becomes the least. Fledge: engine/fledge/water_scene.fdg.
NereidVisualWind normalizeNereidWind(NereidVisualWind in);
// Adapter for PHYSIS and any other weather/physics implementation which
// produces a deterministic Fixed Vec3 wind and gust. Rendering converts
// to float only after the host's ECS read barrier.
inline NereidVisualWind nereidVisualWindFromSample(
        Vec3 worldWind,Real gust,Real coupling=1_fx) {
    return normalizeNereidWind({
        float(worldWind.x.toDouble()),
        float(worldWind.z.toDouble()),
        float(gust.toDouble()),
        float(coupling.toDouble())});
}
} // namespace nemi::world

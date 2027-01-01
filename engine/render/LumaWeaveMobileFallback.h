// Explicit low-end/mobile fallback through existing LightSystem's raster map.
// Uses its one-fetch indirect ground light map and optional eight detailed
// pixel lights. Does NOT attempt GPU ray tracing or pretend to retain all 4096
// in a 1024-light legacy path. Omitted visible source count and potential
// energy share are explicit diagnostics, never silently hidden.
// Host must choose either this fallback OR LumaWeave Metal direct for one view.
// The code is Fledge: engine/fledge/luma_lights.fdg.
#pragma once
#include "LumaWeaveLights.h"
#include "Lights.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::render {

struct LumaMobilePlan {
    std::vector<PointLight> selected;
    size_t totalRegistered=0,candidates=0,dropped=0;
    double consideredWeight=0,selectedWeight=0;
    float retainedImportanceFraction=1;
    bool lossy=false;
};

class LumaWeaveMobileFallback {
public:
    static LumaMobilePlan plan(const LumaWeaveRegistry& sources,
                               float3 focus,float visibleRadius,
                               size_t maxLegacyLights=LightSystem::kMaxLights);

    // Only call BETWEEN legacy.begin() and Renderer3D::render().
    // Enqueue checks remaining capacity; no implicit LightSystem::begin(),
    // no rendering pass and no mutation if the active light map is already full.
    static bool enqueue(LightSystem& legacy,const LumaMobilePlan& plan) {
        // Luma and the existing LightSystem must not both own direct
        // dynamic lighting in the same scene. Refuse an already-populated
        // legacy map rather than accidentally double-counting the sources.
        if(legacy.count()!=0 || legacy.staticPointLightsActive())
            return false;
        if(plan.selected.size()>LightSystem::kMaxLights)
            return false;
        if(legacy.quality()==LightQuality::Off)return false;
        for(const auto& light:plan.selected)legacy.add(light);
        return true;
    }
};

} // namespace nemi::render

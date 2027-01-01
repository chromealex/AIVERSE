#pragma once
// Stage 20O4: pure bounded site schedule and per-view completed-GPU pressure
// governor. No GPU objects, queries, CPU timing or unbounded allocation.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace nemi::render::macro {
inline constexpr uint64_t maxSurfaceRayPlanarSchedulePixels=1920ull*1080;
inline constexpr uint32_t maxSurfaceRayPlanarResolveSites=2048; // legacy fixed ceiling
inline constexpr uint32_t minSurfaceRayPlanarAdaptiveSites=512;
inline constexpr uint32_t maxSurfaceRayPlanarAdaptiveSites=8192;

struct SurfaceRayPlanarSchedule {
    uint32_t stride=0,phaseCode=0,sites=0; // 0 legacy; 1..stride rotating residue + 1
};
SurfaceRayPlanarSchedule makeSurfaceRayPlanarSchedule(uint32_t w,uint32_t h,
        uint32_t cap,uint64_t ordinal=0,bool rotating=false)noexcept;
bool surfaceRayPlanarScheduledSite(uint32_t x,uint32_t y,uint32_t w,uint32_t h,
        uint32_t stride,uint32_t phaseCode)noexcept;
struct SurfaceRayPlanarBudgetGovernor {
    uint64_t lastSequence=0,ordinal=0; // SiteCap of Fledge
    double targetMs=0.;
    uint32_t cap=maxSurfaceRayPlanarResolveSites,low=0;
    bool configured=false,judged=false;
    // First observation baselines existing timing, so pre-enable queries
    // cannot increase the cap. A new valid completed sample is consumed once.
    bool observe(uint64_t seq,double ms,uint64_t fence,uint64_t completed,double target)noexcept;
    void encoded()noexcept{++ordinal;} // advance only after an encoded paired resolve
};
} // namespace nemi::render::macro

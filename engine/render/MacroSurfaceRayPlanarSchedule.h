#pragma once
// Stage 20O4: pure bounded site schedule and per-view completed-GPU pressure
// governor. No GPU objects, queries, CPU timing or unbounded allocation.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aiverse::render::macro {
inline constexpr uint64_t maxSurfaceRayPlanarSchedulePixels=1920ull*1080;
inline constexpr uint32_t maxSurfaceRayPlanarResolveSites=2048; // legacy fixed ceiling
inline constexpr uint32_t minSurfaceRayPlanarAdaptiveSites=512;
inline constexpr uint32_t maxSurfaceRayPlanarAdaptiveSites=8192;

struct SurfaceRayPlanarSchedule {
    uint32_t stride=0,phaseCode=0,sites=0; // 0 legacy; 1..stride rotating residue + 1
};
inline SurfaceRayPlanarSchedule makeSurfaceRayPlanarSchedule(uint32_t w,uint32_t h,
        uint32_t cap,uint64_t ordinal=0,bool rotating=false)noexcept{
    const uint64_t n=uint64_t(w)*h;
    if(!n||n>maxSurfaceRayPlanarSchedulePixels||!cap||cap>maxSurfaceRayPlanarAdaptiveSites)return {};
    const uint32_t stride=uint32_t((n+cap-1u)/cap);
    const uint32_t phase=rotating?uint32_t(ordinal%stride):0u;
    return {stride,rotating?phase+1u:0u,uint32_t((n-1u-phase)/stride+1u)};
}
inline bool surfaceRayPlanarScheduledSite(uint32_t x,uint32_t y,uint32_t w,uint32_t h,
        uint32_t stride,uint32_t phaseCode)noexcept{
    const uint64_t n=uint64_t(w)*h;
    if(!n||n>maxSurfaceRayPlanarSchedulePixels||x>=w||y>=h||!stride||stride>n||phaseCode>stride)return false;
    // A row-wise cyclic shear is bijective. It avoids column-only sampling
    // when width and stride share factors. Rotate the residue, not the rays.
    const uint32_t sx=phaseCode?uint32_t((uint64_t(x)+uint64_t(y)*13u)%w):x;
    return (uint64_t(y)*w+sx)%stride==(phaseCode?phaseCode-1u:0u);
}
struct SurfaceRayPlanarBudgetGovernor {
    uint32_t cap=maxSurfaceRayPlanarResolveSites;
    uint64_t lastSequence=0,ordinal=0;
    double targetMs=0.;
    uint8_t low=0;
    bool configured=false;
    // First observation baselines existing timing, so pre-enable queries
    // cannot increase the cap. A new valid completed sample is consumed once.
    bool observe(uint64_t seq,double ms,uint64_t fence,uint64_t completed,double target)noexcept{
        if(!std::isfinite(target)||target<=0.){
            *this={};return false;
        }
        if(!configured||target!=targetMs){
            *this={};configured=true;targetMs=target;lastSequence=seq;return false;
        }
        const bool fresh=seq&&fence&&completed>=fence&&completed-fence<=8&&
            std::isfinite(ms)&&ms>0.&&ms<=250.;
        if(!fresh){
            // No speculative growth without current measurements; retain a
            // previously reduced cap, but revoke above-baseline headroom.
            cap=std::min(cap,maxSurfaceRayPlanarResolveSites);low=0;return false;
        }
        if(seq<=lastSequence)return false;
        lastSequence=seq;
        if(ms>targetMs*1.05){
            cap=std::max(minSurfaceRayPlanarAdaptiveSites,cap/2u);low=0;
        }else if(ms<=targetMs*.75){
            if(++low>=3){
                cap=std::min(maxSurfaceRayPlanarAdaptiveSites,cap*2u);low=0;
            }
        }else low=0;
        return true;
    }
    void encoded()noexcept{++ordinal;} // advance only after an encoded paired resolve
};
} // namespace aiverse::render::macro

#pragma once
// MACRO screen-scale admission for the existing native material permutations.
// Calculated in engine/fledge/screen_needs.fdg. No new geometry, resource allocation, persistent IDs or camera state.
#include "MacroAnalytic.h"

namespace nemi::render::macro {
constexpr uint8_t screenDetailColour=1u,screenDetailHeight=2u,screenDetailGrains=4u;
constexpr uint8_t screenDetailAll=screenDetailColour|screenDetailHeight|screenDetailGrains;

// Upper estimate of screen pixels per WORLD metre over an affine source
// primitive's bounds. For perspective, bound each projection derivative
// |d(x/w)| <= (|grad x| + max|x/w|*|grad w|)/min(w).
// Positive homogeneous w makes the extrema of x/w and y/w occur at the
// corners. Invalid/eye-crossing bounds retain the authored detail instead
// of accidentally suppressing a close surface. A margin covers the shader's
// local metric tolerance and ordinary float transform roundoff.
double projectedDetailPixelsPerMetre(const mat4& viewProjection,const mat4& world,
        float3 lo,float3 hi,int width,int height) noexcept;

// Screen scale is a work-admission estimate, not the fragment footprint.
// Thresholds match the zero-contribution side of the actual shader filters:
// colour band >2 px, continuous chart pitch >1 px, grain diameter >2 px.
// The existing derivative filters still fade each actual sample smoothly.
// A caller opting in certifies the authored world-metric UV chart. Unknown
// projected scale or height extent retains that possible route; native
// resource/physical-chart/shader admission still decides what can draw.
uint8_t projectedDetailMask(const MaterialProfile& p,double pixelsPerMetre,
        int heightWidth,int heightHeight) noexcept;

// A GPU ICB material may intentionally reach Base during auto retreat.
// This differs from a shader/resource failure that unexpectedly returns
// Base while an authored detail route is still requested.
constexpr bool gpuIcbScreenModeAllowed(bool fused,bool automatic,uint8_t mask,uint8_t mode) noexcept {
    if(mode>4)return false;
    if(!fused)return mode==0;
    if(!mode)return automatic&&!(mask&screenDetailAll);
    const uint8_t required=mode==1?screenDetailColour:mode==2?screenDetailGrains:
        mode==3?screenDetailHeight:uint8_t(screenDetailHeight|screenDetailGrains);
    return (mask&required)==required;
}

// Renderer permutation numbering is historical and is NOT tier order.
constexpr uint8_t logicalScreenDetail(uint8_t permutation) noexcept {
    return permutation==3?2u:(permutation==2||permutation==4)?3u:permutation==1?1u:0u;
}
} // namespace nemi::render::macro

#pragma once
// Presentation-only, same-source-chart transition. No persistent LOD
// history, random screen mask, mesh changes or additional GPU resources.
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
// The zero endpoint is outside the graph's physical morphology fade
// (1..3 resolved feature pixels). CPU admission begins conservatively
// earlier, at 0.5 pixels using the projected upper bound.
inline constexpr float surfaceRayBlendStartPixels=1.f,surfaceRayBlendEndPixels=3.f;
inline constexpr float surfaceRayBlendStartCosine=.6f,surfaceRayBlendEndCosine=.8f;
inline constexpr float surfaceRayAdmissionPixels=.5f;
inline float surfaceRayBlendSmooth(float lo,float hi,float x)noexcept{
    const float t=std::clamp((x-lo)/(hi-lo),0.f,1.f);
    return t*t*(3.f-2.f*t);
}
// CPU oracle for the shader's continuous transition weight. Positive
// constant closure survives footprint filtering; only its angle fades.
// Invalid input never claims a certified direct intersection.
inline float surfaceRayBlendWeight(float footprint,float feature,bool positiveBaseline,float cosine)noexcept{
    if(!std::isfinite(footprint)||footprint<0.f||!std::isfinite(feature)||feature<0.f||
       !std::isfinite(cosine))return 0.f;
    const float angle=surfaceRayBlendSmooth(surfaceRayBlendStartCosine,surfaceRayBlendEndCosine,cosine);
    if(!(angle>0.f))return 0.f;
    const float scale=positiveBaseline?1.f:!(feature>0.f)?0.f:footprint==0.f?1.f:
        surfaceRayBlendSmooth(surfaceRayBlendStartPixels,surfaceRayBlendEndPixels,feature/footprint);
    return angle*scale;
}
// Presentation interpolation along ONE original camera ray, not a new
// intersection of an interpolated physical field. A certified miss has
// distance zero. Call only with valid endpoint results. Keep exact ends.
inline float surfaceRayBlendDistance(float baked,float direct,float weight)noexcept{
    if(!std::isfinite(baked)||!std::isfinite(direct)||baked<0.f||direct<0.f||
       !std::isfinite(weight)||weight<=0.f)return baked;
    if(weight>=1.f)return direct;
    return std::clamp(baked+(direct-baked)*weight,std::min(baked,direct),std::max(baked,direct));
}
} // namespace aiverse::render::macro

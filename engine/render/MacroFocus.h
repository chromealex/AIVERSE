#pragma once
// Presentation-only, depth-aware macro lens policy. No geometry, LOD,
// visibility or temporal history ownership. World units are metres.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace aiverse::render::macro {
struct MacroFocusFrame {
    uint8_t tier=0; // highest actually submitted logical MACRO tier
    float targetDistanceMetres=0,projectionY=0;
    bool orthographic=false,valid=false;
};
enum class MacroBokehMode : uint8_t { LegacyRings=0, UniformDisk=1, AdaptiveDisk=2 };
struct MacroFocusSettings {
    bool enabled=true,autofocus=true;
    float strength=1.f;
    float maxBlurPixels=18.f;
    float fullBlurHalfHeightMetres=.02f;
    float sharpRangeFraction=.20f;
    float minSharpRangeMetres=.002f;
    float focusDistanceMetres=0.f; // positive fixes focus, otherwise centre depth / target
    float responseSeconds=.15f; // GPU autofocus time constant; zero = stateless
    float autofocusSpotPixels=3.f; // native pixel spacing of 3x3 meter; zero = centre only
    MacroBokehMode bokehMode=MacroBokehMode::AdaptiveDisk; // bounded deterministic disk gather
};
inline MacroFocusSettings sanitizeMacroFocusSettings(MacroFocusSettings s) noexcept {
    const auto safe=[](float v,float lo,float hi,float fallback){
        return std::isfinite(v)?std::clamp(v,lo,hi):fallback;
    };
    s.strength=safe(s.strength,0.f,1.f,1.f);
    s.maxBlurPixels=safe(s.maxBlurPixels,0.f,24.f,18.f);
    s.fullBlurHalfHeightMetres=safe(s.fullBlurHalfHeightMetres,.0001f,1000.f,.02f);
    s.sharpRangeFraction=safe(s.sharpRangeFraction,.02f,1.f,.20f);
    s.minSharpRangeMetres=safe(s.minSharpRangeMetres,.00025f,1000.f,.002f);
    s.focusDistanceMetres=safe(s.focusDistanceMetres,0.f,1e8f,0.f);
    s.responseSeconds=safe(s.responseSeconds,0.f,2.f,.15f);
    s.autofocusSpotPixels=std::round(safe(s.autofocusSpotPixels,0.f,8.f,3.f));
    if(uint8_t(s.bokehMode)>uint8_t(MacroBokehMode::AdaptiveDisk))s.bokehMode=MacroBokehMode::AdaptiveDisk;
    return s;
}
struct MacroFocusPlan {
    bool valid=false,autofocus=false,orthographic=false;
    uint8_t tier=0;
    float focusDistance=0,projectionY=0,radiusCapPixels=0;
    float fullBlurHalfHeight=0,sharpFraction=0,minSharpRange=0;
    float referenceRadiusPixels=0,referenceSharpRange=0;
};
struct MacroFocusAtDistance {
    float radiusPixels=0,sharpRange=0;
};
inline MacroFocusAtDistance macroFocusAtDistance(const MacroFocusPlan& plan,float focusDistance) noexcept {
    if(!plan.valid||!std::isfinite(focusDistance)||
       (!plan.orthographic&&focusDistance<=0.f))return {};
    const double halfHeight=(plan.orthographic?1.:double(focusDistance))/plan.projectionY;
    if(!std::isfinite(halfHeight)||!(halfHeight>0.))return {};
    const double zoom=std::sqrt(std::clamp(double(plan.fullBlurHalfHeight)/halfHeight,0.,1.));
    const double range=std::clamp(2.*halfHeight*plan.sharpFraction,
        double(plan.minSharpRange),1e8);
    return {float(plan.radiusCapPixels*zoom),float(range)};
}
inline MacroFocusPlan planMacroFocus(const MacroFocusFrame& frame,MacroFocusSettings settings,
        float depthNear,float depthFar) noexcept {
    settings=sanitizeMacroFocusSettings(settings);
    if(!settings.enabled||!frame.valid||!frame.tier||frame.tier>3||
       !std::isfinite(frame.projectionY)||frame.projectionY<=0.f||
       !std::isfinite(depthNear)||!std::isfinite(depthFar)||depthFar<=depthNear||
       (!frame.orthographic&&depthNear<=0.f))return {};
    const float distance=settings.focusDistanceMetres>0.f?settings.focusDistanceMetres:frame.targetDistanceMetres;
    if(!std::isfinite(distance)||distance<depthNear||distance>depthFar||
       (!frame.orthographic&&distance<=0.f))return {};
    constexpr float tierWeights[4]={0.f,.25f,.60f,1.f};
    MacroFocusPlan p;
    p.valid=true;p.tier=frame.tier;p.orthographic=frame.orthographic;
    p.autofocus=settings.autofocus&&settings.focusDistanceMetres==0.f;
    p.focusDistance=distance;p.projectionY=frame.projectionY;
    p.radiusCapPixels=settings.maxBlurPixels*settings.strength*tierWeights[frame.tier];
    p.fullBlurHalfHeight=settings.fullBlurHalfHeightMetres;
    p.sharpFraction=settings.sharpRangeFraction;p.minSharpRange=settings.minSharpRangeMetres;
    if(!(p.radiusCapPixels>0.f))return {};
    const auto reference=macroFocusAtDistance(p,distance);
    if(!(reference.sharpRange>0.f))return {};
    p.referenceRadiusPixels=reference.radiusPixels;p.referenceSharpRange=reference.sharpRange;
    return p;
}
// Shared CPU reference for the deterministic two-group equal-area disk.
inline uint8_t macroFocusBokehTapLimit(MacroBokehMode mode) noexcept {
    return mode==MacroBokehMode::AdaptiveDisk?48:24;
}
inline std::array<float,2> macroFocusDiskTap(unsigned i) noexcept {
    i=std::min(i,47u);
    const unsigned site=i%24u;
    const float r=std::sqrt((float(site)+.5f)/24.f);
    const float angle=float(site)*2.39996323f+float(i/24u)*1.199981615f;
    return {r*std::cos(angle),r*std::sin(angle)};
}
inline float macroFocusBokehExtraWeight(float radius,MacroBokehMode mode) noexcept {
    if(mode!=MacroBokehMode::AdaptiveDisk||!std::isfinite(radius))return 0.f;
    const float t=std::clamp((radius-8.f)/8.f,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
inline float macroFocusBokehMix(float radius) noexcept {
    if(!std::isfinite(radius))return 0.f;
    const float t=std::clamp(radius-.25f,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
// Limit integer spacing to distinct native pixels even for tiny targets.
inline float macroFocusSpotRadius(MacroFocusSettings settings,int width,int height) noexcept {
    if(width<=2||height<=2)return 0.f;
    settings=sanitizeMacroFocusSettings(settings);
    return std::min(settings.autofocusSpotPixels,float((std::min(width,height)-1)/2));
}
// Exact CPU reference for the nine D32 probes, centre at index 4.
// A valid centre is intentional; a nearer off-centre object needs >=2
// samples. Sky/invalid samples cannot win. 1 = use camera target fallback.
inline float macroFocusSpotDepth(const std::array<float,9>& depth,bool spotEnabled=true) noexcept {
    const auto valid=[](float d){return d>=0.f&&d<1.f;};
    const float center=valid(depth[4])?depth[4]:1.f;
    if(!spotEnabled)return center;
    float first=1.f,second=1.f;
    for(float d:depth)if(valid(d)){
        if(d<first){second=first;first=d;}
        else if(d<second)second=d;
    }
    return std::min(center,second);
}
// GPU autofocus is seeded on first frame/cut. Time-based response rather
// than a frame-count average; bound large frame steps and reject idle history.
inline bool macroFocusHistoryContinuous(double elapsed) noexcept {
    return std::isfinite(elapsed)&&elapsed>=0.&&elapsed<=2.;
}
inline float macroFocusResponseAlpha(double elapsed,float responseSeconds) noexcept {
    if(!macroFocusHistoryContinuous(elapsed)||!std::isfinite(responseSeconds)||responseSeconds<=0.f)return 1.f;
    return float(-std::expm1(-std::min(elapsed,.1)/double(responseSeconds)));
}
struct MacroFocusTemporalSample {float filteredDistance,rawDistance,radiusCap;};
inline MacroFocusTemporalSample filterMacroFocusSample(float raw,float cap,
        MacroFocusTemporalSample previous,float alpha,bool useHistory) noexcept {
    if(!useHistory||!std::isfinite(previous.filteredDistance)||!std::isfinite(previous.radiusCap))return {raw,raw,cap};
    alpha=std::isfinite(alpha)?std::clamp(alpha,0.f,1.f):1.f;
    return {previous.filteredDistance+(raw-previous.filteredDistance)*alpha,raw,
        std::min(cap,previous.radiusCap+(cap-previous.radiusCap)*alpha)};
}
inline float macroFocusProtectionDistance(MacroFocusTemporalSample s) noexcept {
    return std::max(s.filteredDistance,s.rawDistance);
}
// Scalar CPU oracle for the shader's smooth far-only defocus.
// Every depth on or in front of the sharp interval remains unchanged.
inline float macroFarDefocus(float distance,float focusDistance,float sharpRange) noexcept {
    if(!std::isfinite(distance)||!std::isfinite(focusDistance)||
       !std::isfinite(sharpRange)||sharpRange<=0.f)return 0.f;
    const float t=std::clamp((distance-focusDistance)/sharpRange-.5f,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
} // namespace aiverse::render::macro

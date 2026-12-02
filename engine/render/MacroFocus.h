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
enum class MacroBokehBudget : uint8_t { Automatic=0, MaximumQuality=1, Economy=2 };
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
    MacroBokehBudget bokehBudget=MacroBokehBudget::Automatic;
    float bokehTargetGpuMs=16.67f; // completed scoped whole-view GPU time; 0 disables timing adaptation
    // dz/dy of the focal plane in camera space. Zero preserves frontoparallel focus.
    float focalPlaneSlope=0.f;
    float fadeEndHalfHeightMetres=0.f; // zero keeps the authored range unrestricted
    bool gradualFarDefocus=false; // approach the aperture limit over a metric depth interval
};
inline MacroFocusSettings automaticMacroFocusSettings() noexcept {
    MacroFocusSettings s;
    s.focalPlaneSlope=-.65f;
    s.gradualFarDefocus=true;
    s.sharpRangeFraction=.14f;
    s.fadeEndHalfHeightMetres=.18f;
    s.minSharpRangeMetres=.00025f;
    return s;
}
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
    if(uint8_t(s.bokehBudget)>uint8_t(MacroBokehBudget::Economy))s.bokehBudget=MacroBokehBudget::Automatic;
    s.bokehTargetGpuMs=std::isfinite(s.bokehTargetGpuMs)?
        (s.bokehTargetGpuMs<=0.f?0.f:std::clamp(s.bokehTargetGpuMs,4.f,50.f)):16.67f;
    s.focalPlaneSlope=safe(s.focalPlaneSlope,-1.f,1.f,0.f);
    s.fadeEndHalfHeightMetres=safe(s.fadeEndHalfHeightMetres,0.f,1000.f,0.f);
    return s;
}
struct MacroFocusPlan {
    bool valid=false,autofocus=false,orthographic=false;
    uint8_t tier=0;
    float focusDistance=0,projectionY=0,radiusCapPixels=0;
    float fullBlurHalfHeight=0,sharpFraction=0,minSharpRange=0;
    float referenceRadiusPixels=0,referenceSharpRange=0;
    float fadeEndHalfHeightMetres=0;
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
    const double t=plan.fadeEndHalfHeightMetres>0.f ?
        std::clamp((plan.fadeEndHalfHeightMetres-halfHeight)/(.5*plan.fadeEndHalfHeightMetres),0.,1.):1.;
    return {float(plan.radiusCapPixels*zoom*t*t*(3.-2.*t)),float(range)};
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
    p.fadeEndHalfHeightMetres=settings.fadeEndHalfHeightMetres;
    const auto reference=macroFocusAtDistance(p,distance);
    if(!(reference.sharpRange>0.f))return {};
    p.referenceRadiusPixels=reference.radiusPixels;p.referenceSharpRange=reference.sharpRange;
    return p;
}
// Shared CPU reference for the deterministic two-group equal-area disk.
inline uint8_t macroFocusBokehTapLimit(MacroBokehMode mode) noexcept {
    return mode==MacroBokehMode::AdaptiveDisk?48:24;
}
// The same generated decimal coordinates are used in GLSL/MSL; avoid
// evaluating sqrt/sin/cos for every far pixel and aperture tap.
inline constexpr std::array<std::array<float,2>,48> kMacroFocusDiskTaps{{
    {0.144337567f,0.000000000f},
    {-0.184342220f,0.168872574f},
    {0.028216531f,-0.321512821f},
    {0.232351428f,0.303061293f},
    {-0.426393447f,-0.075422997f},
    {0.403917096f,-0.256938993f},
    {-0.135102365f,0.502574059f},
    {-0.257654859f,-0.496098754f},
    {0.559007984f,0.204148820f},
    {-0.581554660f,0.240057308f},
    {0.280347776f,-0.599086909f},
    {0.207169872f,0.660490205f},
    {-0.624412405f,-0.361859755f},
    {0.732506831f,-0.161039569f},
    {-0.447037518f,0.635864863f},
    {-0.103276014f,-0.796973901f},
    {0.634013451f,0.534347213f},
    {-0.853183369f,0.035281807f},
    {0.622331776f,-0.619303232f},
    {-0.041636411f,0.900425682f},
    {-0.592150676f,-0.709594422f},
    {0.938032059f,0.126210892f},
    {-0.794792670f,0.552996032f},
    {0.217183078f,-0.965400527f},
    {0.052304310f,0.134527293f},
    {-0.224195706f,-0.110617745f},
    {0.309885336f,-0.090209451f},
    {-0.198264628f,0.326380867f},
    {-0.084217599f,-0.424743918f},
    {0.385844886f,0.283355591f},
    {-0.517373023f,0.056200435f},
    {0.369012473f,-0.419916414f},
    {0.012297137f,0.594991972f},
    {-0.434482000f,-0.455037059f},
    {0.659959418f,0.044199164f},
    {-0.540525127f,0.432434103f},
    {0.110993648f,-0.713101496f},
    {0.415536182f,0.624363421f},
    {-0.754641841f,-0.186232002f},
    {0.705380882f,-0.385059924f},
    {-0.268278373f,0.784555106f},
    {-0.342056017f,-0.782409322f},
    {0.802728102f,0.355613453f},
    {-0.854313921f,0.287485172f},
    {0.446784473f,-0.809042831f},
    {0.222286620f,0.920011952f},
    {-0.803423138f,-0.540380663f},
    {0.978486287f,-0.147415239f}
}};
inline std::array<float,2> macroFocusDiskTap(unsigned i) noexcept {
    return kMacroFocusDiskTaps[std::min(i,47u)];
}
struct MacroBokehPlan {
    uint8_t tapLimit=0;
    bool compactSmallRadius=false;
};
// Deterministic native pixel-area/quality ceiling; a separate per-view
// governor may reduce Automatic below this ceiling. Legacy/uniform retain 24.
inline MacroBokehPlan planMacroBokeh(MacroFocusSettings settings,int width,int height,bool highQuality) noexcept {
    if(width<=0||height<=0)return {};
    settings=sanitizeMacroFocusSettings(settings);
    if(settings.bokehMode!=MacroBokehMode::AdaptiveDisk)return {24,false};
    if(settings.bokehBudget==MacroBokehBudget::MaximumQuality)return {48,false};
    if(settings.bokehBudget==MacroBokehBudget::Economy)return {12,true};
    const uint64_t area=uint64_t(width)*uint64_t(height);
    const uint64_t fhd=1920ull*1080ull,uhd=3840ull*2160ull;
    if(area>uhd||(!highQuality&&area>fhd))return {12,true};
    if(area>fhd||!highQuality)return {24,true};
    return {48,true};
}
// Only accept fresh completed per-view timing samples, never CPU/FPS or
// a whole-frame fallback. The host fence is the fence at sample readout,
// not an assertion that the underlying query was submitted at that fence.
inline bool macroBokehTimingFresh(uint64_t sequence,uint64_t readFence,uint64_t completedFence) noexcept {
    return sequence&&readFence&&completedFence>=readFence&&completedFence-readFence<=8;
}
struct MacroBokehGovernor {
    uint8_t cap=0,ceiling=0;
    float targetGpuMs=0.f;
    uint64_t lastSequence=0;
    unsigned slowSamples=0,fastSamples=0,cooldown=0;
    void reset(uint8_t allowed,float target,uint64_t sequence) noexcept {
        cap=ceiling=allowed;targetGpuMs=target;lastSequence=sequence;
        slowSamples=fastSamples=cooldown=0;
    }
    // Returns whether a distinct fresh timing was consumed, not whether
    // the cap changed. On missing/stale input keep the last proven cap.
    bool observe(uint64_t sequence,double gpuMs,bool fresh) noexcept {
        if(!fresh||!std::isfinite(gpuMs)||gpuMs<=0.||gpuMs>250.){
            lastSequence=std::max(lastSequence,sequence);
            slowSamples=fastSamples=0;
            return false;
        }
        if(!sequence||sequence<=lastSequence||!std::isfinite(targetGpuMs)||
           targetGpuMs<4.f||targetGpuMs>50.f||
           (ceiling!=12&&ceiling!=24&&ceiling!=48))return false;
        // A missing query interval cannot supply consecutive evidence.
        if(sequence-lastSequence>1)slowSamples=fastSamples=0;
        lastSequence=sequence;
        if(cooldown){--cooldown;return true;}
        if(gpuMs>double(targetGpuMs)*1.15){
            fastSamples=0;
            if(++slowSamples>=3){
                slowSamples=0;
                if(cap>12){cap=uint8_t(cap/2);cooldown=4;}
            }
        }else if(gpuMs<double(targetGpuMs)*.80){
            slowSamples=0;
            if(++fastSamples>=12){
                fastSamples=0;
                if(cap<ceiling){cap=std::min(ceiling,uint8_t(cap*2));cooldown=4;}
            }
        }else slowSamples=fastSamples=0;
        return true;
    }
};
inline bool macroBokehTimingAdaptive(const MacroFocusSettings& settings,MacroBokehPlan plan) noexcept {
    return settings.bokehMode==MacroBokehMode::AdaptiveDisk&&
        settings.bokehBudget==MacroBokehBudget::Automatic&&
        settings.bokehTargetGpuMs>0.f&&plan.tapLimit>12;
}
// Even/odd sites individually cover all radii. The odd group blends
// in gradually at 3..6 px; the 48-tap group retains its 8..16 px ramp.
inline float macroFocusBokehMiddleWeight(float radius,MacroBokehPlan p) noexcept {
    if(p.tapLimit<24||!std::isfinite(radius))return 0.f;
    if(!p.compactSmallRadius)return 1.f;
    const float t=std::clamp((radius-3.f)/3.f,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
inline uint8_t macroFocusBokehPixelTapLimit(float radius,MacroBokehPlan p,MacroBokehMode mode) noexcept {
    if(!p.tapLimit||!std::isfinite(radius)||radius<.25f)return 0;
    if(mode!=MacroBokehMode::AdaptiveDisk)return p.tapLimit;
    if(p.tapLimit>=48&&radius>8.f)return 48;
    if(p.compactSmallRadius&&(p.tapLimit==12||radius<=3.f))return 12;
    return 24;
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
inline float macroFarDefocus(float distance,float focusDistance,float sharpRange,
        float gradualRange=0.f) noexcept {
    if(!std::isfinite(distance)||!std::isfinite(focusDistance)||
       !std::isfinite(sharpRange)||sharpRange<=0.f)return 0.f;
    const float gap=std::max(0.f,distance-focusDistance-.5f*sharpRange);
    const float t=gradualRange>0.f?gap/(gap+gradualRange):std::clamp(gap/sharpRange,0.f,1.f);
    return t*t*(3.f-2.f*t);
}
} // namespace aiverse::render::macro

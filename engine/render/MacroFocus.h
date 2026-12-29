#pragma once
// Presentation-only, depth-aware macro lens policy: engine/fledge/lens_focus.fdg. No geometry, LOD,
// visibility or temporal history ownership. World units are metres. Structs keep the order of fields of Fledge.
#include <array>
#include <cstdint>

namespace nemi::render::macro {
struct MacroFocusFrame {
    float targetDistanceMetres=0,projectionY=0;
    uint8_t tier=0; // highest actually submitted logical MACRO tier
    bool orthographic=false,valid=false;
};
enum class MacroBokehMode : uint8_t { LegacyRings=0, UniformDisk=1, AdaptiveDisk=2 };
enum class MacroBokehBudget : uint8_t { Automatic=0, MaximumQuality=1, Economy=2 };
struct MacroFocusSettings {
    float strength=1.f;
    float maxBlurPixels=18.f;
    float fullBlurHalfHeightMetres=.02f;
    float sharpRangeFraction=.20f;
    float minSharpRangeMetres=.002f;
    float focusDistanceMetres=0.f; // positive fixes focus, otherwise centre depth / target
    float responseSeconds=.15f; // GPU autofocus time constant; zero = stateless
    float autofocusSpotPixels=3.f; // native pixel spacing of 3x3 meter; zero = centre only
    float bokehTargetGpuMs=16.67f; // completed scoped whole-view GPU time; 0 disables timing adaptation
    // dz/dy of the focal plane in camera space. Zero preserves frontoparallel focus.
    float focalPlaneSlope=0.f;
    float fadeEndHalfHeightMetres=0.f; // zero keeps the authored range unrestricted
    MacroBokehMode bokehMode=MacroBokehMode::AdaptiveDisk; // bounded deterministic disk gather
    MacroBokehBudget bokehBudget=MacroBokehBudget::Automatic;
    bool enabled=true,autofocus=true;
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
MacroFocusSettings sanitizeMacroFocusSettings(MacroFocusSettings s) noexcept;
struct MacroFocusPlan {
    float focusDistance=0,projectionY=0,radiusCapPixels=0;
    float fullBlurHalfHeight=0,sharpFraction=0,minSharpRange=0;
    float referenceRadiusPixels=0,referenceSharpRange=0;
    float fadeEndHalfHeightMetres=0;
    bool valid=false,autofocus=false,orthographic=false;
    uint8_t tier=0;
};
struct MacroFocusAtDistance {
    float radiusPixels=0,sharpRange=0;
};
MacroFocusAtDistance macroFocusAtDistance(const MacroFocusPlan& plan,float focusDistance) noexcept;
MacroFocusPlan planMacroFocus(const MacroFocusFrame& frame,MacroFocusSettings settings,float depthNear,float depthFar) noexcept;
// Shared CPU reference for the deterministic two-group equal-area disk.
inline uint8_t macroFocusBokehTapLimit(MacroBokehMode mode) noexcept {
    return mode==MacroBokehMode::AdaptiveDisk?48:24;
}
// The decimal coordinates that GLSL and MSL have as numbers.
std::array<float,2> macroFocusDiskTap(unsigned i) noexcept;
struct MacroBokehPlan {
    uint8_t tapLimit=0;
    bool compactSmallRadius=false;
};
// Deterministic native pixel-area/quality ceiling; a separate per-view
// governor may reduce Automatic below this ceiling. Legacy/uniform retain 24.
MacroBokehPlan planMacroBokeh(MacroFocusSettings settings,int width,int height,bool highQuality) noexcept;
// Only accept fresh completed per-view timing samples, never CPU/FPS or
// a whole-frame fallback. The host fence is the fence at sample readout,
// not an assertion that the underlying query was submitted at that fence.
bool macroBokehTimingFresh(uint64_t sequence,uint64_t readFence,uint64_t completedFence) noexcept;
struct MacroBokehGovernor {
    uint64_t lastSequence=0;
    float targetGpuMs=0.f;
    int slowSamples=0,fastSamples=0,cooldown=0;
    uint8_t cap=0,ceiling=0;
    void reset(uint8_t allowed,float target,uint64_t sequence) noexcept;
    // Returns whether a distinct fresh timing was consumed, not whether
    // the cap changed. On missing/stale input keep the last proven cap.
    bool observe(uint64_t sequence,double gpuMs,bool fresh) noexcept;
};
bool macroBokehTimingAdaptive(const MacroFocusSettings& settings,MacroBokehPlan plan) noexcept;
// Even/odd sites individually cover all radii. The odd group blends
// in gradually at 3..6 px; the 48-tap group retains its 8..16 px ramp.
float macroFocusBokehMiddleWeight(float radius,MacroBokehPlan p) noexcept;
uint8_t macroFocusBokehPixelTapLimit(float radius,MacroBokehPlan p,MacroBokehMode mode) noexcept;
float macroFocusBokehExtraWeight(float radius,MacroBokehMode mode) noexcept;
float macroFocusBokehMix(float radius) noexcept;
// Limit integer spacing to distinct native pixels even for tiny targets.
float macroFocusSpotRadius(MacroFocusSettings settings,int width,int height) noexcept;
// Exact CPU reference for the nine D32 probes, centre at index 4.
// A valid centre is intentional; a nearer off-centre object needs >=2
// samples. Sky/invalid samples cannot win. 1 = use camera target fallback.
float macroFocusSpotDepth(const std::array<float,9>& depth,bool spotEnabled=true) noexcept;
// GPU autofocus is seeded on first frame/cut. Time-based response rather
// than a frame-count average; bound large frame steps and reject idle history.
inline bool macroFocusHistoryContinuous(double elapsed) noexcept { return elapsed>=0.&&elapsed<=2.; }
float macroFocusResponseAlpha(double elapsed,float responseSeconds) noexcept;
struct MacroFocusTemporalSample {float filteredDistance,rawDistance,radiusCap;};
MacroFocusTemporalSample filterMacroFocusSample(float raw,float cap,MacroFocusTemporalSample previous,float alpha,bool useHistory) noexcept;
inline float macroFocusProtectionDistance(MacroFocusTemporalSample s) noexcept {
    return s.filteredDistance<s.rawDistance?s.rawDistance:s.filteredDistance;
}
// Scalar CPU oracle for the shader's smooth far-only defocus.
// Every depth on or in front of the sharp interval remains unchanged.
float macroFarDefocus(float distance,float focusDistance,float sharpRange,float gradualRange=0.f) noexcept;
} // namespace nemi::render::macro

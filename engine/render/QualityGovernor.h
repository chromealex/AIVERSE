// Adaptive graphics quality: steps shadow / light / material tiers down when frames are consistently too slow,
// so one GPU list can't strand a weak phone at 15 fps. Pure logic (no GPU): the client feeds frame
// times and applies the tiers it returns.
//
// Slow = a frame longer than 1.35x the best frame seen (the display's refresh, e.g. 16.7 ms) and
// over 18 ms, or a frame longer than absoluteSlowMs() whatever the best frame was: the frame time of the
// minimum frame rate (setMinFps, default 30 fps) plus 10 % for display jitter, 36.7 ms. A device that is capped
// at 30 fps from the start keeps its tiers (33.3 ms is neither); a device that is slow from its first frame
// (40 or 68 ms) still steps down. A step needs most frames of two 2 s windows slow.
// Steps, cheapest loss first: lights High->Medium, optional VSM page budget 32->16->8 while High shadows,
// shadows High->Medium, materials High->Medium,
// shadows ->Low, materials ->Low, lights ->Low; none goes below Low. Materials take part only when reset()
// gets a material tier (render::MaterialQuality 0 low .. 2 high; it also selects the terrain shader tier).
// A single ineffective step never stops the ladder. Above the target FPS, an exhausted ladder with no
// measurable overall gain for 70 seconds is restored one rung at a time; relative-only adaptation is then
// held until the workload materially changes. Absolute overload always overrides the hold. After a long
// fast period steps are given back in reverse order; a failed recovery requires additional headroom.
// Frames of 250 ms or longer (the platform frame clock clamps dt there) are loading / pauses only while
// they are isolated: from the third in a row they count as slow (a weak phone that never gets under
// 250 ms must still step down).
// Resolution (setResolutionSteps, host opt-in, e.g. Android): when every tier is at its floor and frames are still
// slow, the render resolution steps down (kResolutionScales, relative to the platform default; the host applies
// resolutionScale(), platform::setRenderScaleFactor). It is the last step down and the first given back. A window
// at least 1.4x over the absolute bound may take the resolution step after one slow window instead of two, and
// jumps to the level whose pixel count brings the mean under the bound (fill-bound estimate), so a weak phone in a
// heavy scene settles within seconds.
// A manual choice by the player (lock()) stops it. NEMI_ADAPTIVE=off disables it,
// NEMI_ADAPTIVE_FAKE_MS=<ms> adds load to every frame, NEMI_ADAPTIVE_MIN_FPS=<fps> overrides setMinFps
// (0 = no absolute bound; testing).
#pragma once
#include "../gfx/GpuTier.h"
#include <cstdint>
#include <string>

namespace nemi::render {

// Native VSM reference work bound, not an atlas size or shadow quality tier.
inline constexpr int kSunVsmMaxPageJobs=32;
inline constexpr int kSunVsmMinAdaptivePageJobs=8;
inline constexpr int clampSunVsmPageJobs(int jobs) noexcept {
    return jobs<0?0:jobs>kSunVsmMaxPageJobs?kSunVsmMaxPageJobs:jobs;
}

class QualityGovernor {
public:
    // Minimum frame rate the ladder defends: a frame longer than 1000 / minFps * kFrameJitter ms is slow even when
    // the best frame seen was as long. 30 fps -> 36.7 ms, so a steady 30 fps display cap (33.3 ms) never steps.
    static constexpr float kDefaultMinFps = 30.0f;
    static constexpr float kFrameJitter = 1.1f;
    // Kept across reset(); 0 turns the absolute bound off (only the relative one stays). Clamped to 0..120.
    void setMinFps(float fps);
    // Resolution levels the ladder may use after the tiers (0 = none, default; at most kResolutionLevels - 1).
    static constexpr int kResolutionLevels = 3;
    static constexpr float kResolutionScales[kResolutionLevels] = {1.0f, 0.8f, 2.0f / 3.0f};
    void setResolutionSteps(int steps);
    int resolutionSteps() const { return state_.levels; }
    int resolutionLevel() const { return state_.level; }
    float resolutionScale() const { return kResolutionScales[state_.level]; }
    float minFps() const { return minFps_; }
    float absoluteSlowMs() const { return state_.longest; }   // 0 when off
    // tiers as ints: ShadowQuality / LightQuality (0 off .. 3 high), MaterialQuality (0 low .. 2 high);
    // materials < 0: the host keeps the material tier out of the ladder.
    // sunVsmPageJobs < 0: no VSM budget rung (legacy behavior). Opt in only
    // for a host that actually requests certified VSM and consumes the cap.
    // 0 is an authored no-new-jobs cap, not a request to enable VSM.
    void reset(int shadows, int lights, int materials = -1, int sunVsmPageJobs = -1);
    bool managesSunVsmPageJobs() const { return state_.firstPages>=0; }
    // Unmanaged callers retain the reference cap; the host still chooses
    // whether to request VSM. Below High the renderer refuses VSM anyway.
    int sunVsmPageJobs() const { return managesSunVsmPageJobs()?state_.pages:kSunVsmMaxPageJobs; }
    // Feed frame time (seconds); true when a tier, page cap or resolution changed.
    bool update(double dt);
    void lock() { state_.locked = true; }
    bool locked() const { return state_.locked; }
    int shadows() const { return state_.shadows; }
    int lights() const { return state_.lights; }
    int materials() const { return state_.materials; }   // -1 when not managed
    int stepsDown() const { return state_.downs; }
    int stepsUp() const { return state_.ups; }
    int netStepsDown() const { return state_.downs - state_.ups; }   // steps currently applied
    // VSM page-work changes must not implicitly reduce unrelated post effects.
    int sunVsmPageStepsDown() const {
        return int(state_.firstPages>16&&state_.pages<=16)+
               int(state_.firstPages>kSunVsmMinAdaptivePageJobs&&state_.pages<=kSunVsmMinAdaptivePageJobs);
    }
    int netNonVsmStepsDown() const { return netStepsDown()-sunVsmPageStepsDown(); }
    bool lastChangeDown() const { return state_.lastDown; }
    float bestFrameMs() const { return state_.best; }
    // Mean frame time of the last complete 2 s window (ms, 0 before the first one).
    float windowMeanMs() const { return state_.mean; }
    // Diagnostics: mean frame time of the first settled window after the last step down against the window
    // that triggered it, in percent (positive = faster); valid when hasStepGain().
    float lastStepGainPct() const { return state_.gain; }
    bool hasStepGain() const { return state_.gainKnown; }

private:
    // The same fields in the same order as QualityState of engine/fledge/quality_steps.fdg.
    struct State {
        double windowTime = 0, windowMs = 0, sinceChange = 0, shortTime = 0, noGainTime = 0, noGainSum = 0;
        float longest = 1000.0f / kDefaultMinFps * kFrameJitter, added = 0, best = 1e9f, mean = 0, beforeStep = 0, gain = 0;
        float baseline = 0, held = 0, beforeUp = 0, slow[3] = {};
        int shadows = 2, lights = 2, materials = -1, pages = -1, firstShadows = 2, firstLights = 2, firstMaterials = -1, firstPages = -1;
        int downs = 0, ups = 0, level = 0, levels = 0;
        int frames = 0, windowFrames = 0, windowSlow = 0, slowWindows = 0, longRun = 0, missWindows = 0, gainWindows = 0;
        bool locked = false, disabled = false, gainWanted = false, gainKnown = false, lastDown = false, restoring = false;
    } state_;
    float minFps_ = kDefaultMinFps, envMinFps_ = -1;
    // At most six quality and two resolution rungs: ms at which a step up from this many steps down did not last.
    float failed_[9]{};
};

// Ray-traced reflections under load (PRISMA rayTracedReflections, rt/shading-complete). Pure logic like
// QualityGovernor: the host / PRISMA feeds completed GPU timings (ms; GpuTimingRouter / Prisma::acceptViewGpuTiming,
// never CPU frame time) with a budget and applies the settings it returns. Ladder (each step keeps the earlier ones,
// cheapest visual loss first; steps that change nothing are skipped):
//   0 authored  1 bounces 1  2 denoise iterations <= 2, 1 sample per pixel  3 resolutionScale x0.75 (>= 0.25)
//   4 maxRoughness <= 0.35, no shadow rays  5 full -> hybrid  6 resolutionScale 0.25  7 off (SSR / raster)
// Hysteresis without flicker: the smoothed time (EMA 0.15) must stay above the budget for 20 samples to step down,
// and below 65 % of it for 120 samples to step up (x2 after every step up that had to be taken back, up to x64);
// at least 20 samples between changes. The device ceiling (gfx::rayTracingTierFor) caps the tier: Hybrid keeps
// full mode off, Off keeps the effect off. lock() freezes the current level.
struct RtReflectionSettings {
    float resolutionScale = 0.5f;
    int bounces = 1, denoiseIterations = 3, samplesPerPixel = 1;
    float maxRoughness = 0.5f;
    bool full = false;
    bool shadowRays = false;
    bool operator==(const RtReflectionSettings&) const = default;
};
class RtQualityGovernor {
public:
    static constexpr int kLevels = 8;          // 0 authored .. 7 off
    void reset(const RtReflectionSettings& authored, gfx::RayTracingTier ceiling);
    // One completed GPU timing (ms) against the budget (ms). True when the applied level changed.
    bool update(double gpuMs, double budgetMs);
    int level() const { return state_.level; }
    gfx::RayTracingTier tier() const;          // tier of the applied settings
    const RtReflectionSettings& applied() const { return state_.applied; }
    const RtReflectionSettings& authored() const { return state_.authored; }
    gfx::RayTracingTier ceiling() const { return state_.ceiling; }
    void lock() { state_.locked = true; }
    bool locked() const { return state_.locked; }
    double smoothedMs() const { return state_.smooth; }
    int changes() const { return state_.changes; }
    // Settings of a ladder level (capped by the ceiling); level 7 / ceiling Off -> tier Off.
    RtReflectionSettings settingsAt(int level) const;
    bool offAt(int level) const { return level >= kLevels - 1 || state_.ceiling == gfx::RayTracingTier::Off; }
    // The same fields in the same order as RayState of engine/fledge/quality_steps.fdg.
    struct State {
        double smooth = 0;
        RtReflectionSettings authored{}, applied{};
        int level = 0, slow = 0, quick = 0, sinceChange = 0, penalty = 1, changes = 0, lastUp = -1;
        gfx::RayTracingTier ceiling = gfx::RayTracingTier::Full;
        bool started = false, locked = false;
    };
private:
    State state_;
};

} // namespace nemi::render

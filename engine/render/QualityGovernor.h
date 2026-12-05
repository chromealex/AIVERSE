// Adaptive graphics quality: steps shadow / light tiers down when frames are consistently too slow,
// so one GPU list can't strand a weak phone at 15 fps. Pure logic (no GPU): the client feeds frame
// times and applies the tiers it returns.
//
// Slow = a frame longer than 1.35x the best frame seen (the display's refresh, e.g. 16.7 ms) and
// over 18 ms. A device that is capped at 30 fps from the start keeps its tiers (it is not slowing
// down). Steps, cheapest loss first: lights High->Medium, shadows High->Medium, shadows ->Low,
// lights ->Low; neither shadows nor lights go below Low. After a long fast period steps are given back (each
// next one after twice as long).
// Frames of 250 ms or longer (the platform frame clock clamps dt there) are loading / pauses only while
// they are isolated: from the third in a row they count as slow (a weak phone that never gets under
// 250 ms must still step down).
// A manual choice by the player (lock()) stops it. AIVERSE_ADAPTIVE=off disables it,
// AIVERSE_ADAPTIVE_FAKE_MS=<ms> adds load to every frame (testing).
#pragma once
#include "../gfx/GpuTier.h"
#include <cstdint>
#include <string>

namespace aiverse::render {

class QualityGovernor {
public:
    // tiers as ints: ShadowQuality / LightQuality (0 off .. 3 high)
    void reset(int shadows, int lights);
    // Feed the frame time (seconds); true when the tiers changed (read shadows()/lights()).
    bool update(double dt);
    void lock() { locked_ = true; }
    bool locked() const { return locked_; }
    int shadows() const { return shadows_; }
    int lights() const { return lights_; }
    int stepsDown() const { return down_; }
    float bestFrameMs() const { return bestMs_; }

private:
    bool stepDown();
    bool stepUp();

    int shadows_ = 2, lights_ = 2, startShadows_ = 2, startLights_ = 2;
    int down_ = 0, ups_ = 0;
    int frames_ = 0, windowFrames_ = 0, windowSlow_ = 0, slowWindows_ = 0, longRun_ = 0;
    double windowTime_ = 0, sinceChange_ = 0, fastTime_ = 0;
    float bestMs_ = 1e9f, fakeMs_ = 0;
    bool locked_ = false, disabled_ = false;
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
    bool full = false;
    float resolutionScale = 0.5f;
    int bounces = 1, denoiseIterations = 3, samplesPerPixel = 1;
    float maxRoughness = 0.5f;
    bool shadowRays = false;
    bool operator==(const RtReflectionSettings&) const = default;
};
class RtQualityGovernor {
public:
    static constexpr int kLevels = 8;          // 0 authored .. 7 off
    void reset(const RtReflectionSettings& authored, gfx::RayTracingTier ceiling);
    // One completed GPU timing (ms) against the budget (ms). True when the applied level changed.
    bool update(double gpuMs, double budgetMs);
    int level() const { return level_; }
    gfx::RayTracingTier tier() const;          // tier of the applied settings
    const RtReflectionSettings& applied() const { return applied_; }
    const RtReflectionSettings& authored() const { return authored_; }
    gfx::RayTracingTier ceiling() const { return ceiling_; }
    void lock() { locked_ = true; }
    bool locked() const { return locked_; }
    double smoothedMs() const { return ema_; }
    int changes() const { return changes_; }
    // Settings of a ladder level (capped by the ceiling); level 7 / ceiling Off -> tier Off.
    RtReflectionSettings settingsAt(int level) const;
    bool offAt(int level) const { return level >= kLevels - 1 || ceiling_ == gfx::RayTracingTier::Off; }
private:
    bool apply(int level);
    RtReflectionSettings authored_{}, applied_{};
    gfx::RayTracingTier ceiling_ = gfx::RayTracingTier::Full;
    int level_ = 0, slow_ = 0, fast_ = 0, sinceChange_ = 0, upPenalty_ = 1, changes_ = 0, lastUpLevel_ = -1;
    double ema_ = 0;
    bool primed_ = false, locked_ = false;
};

} // namespace aiverse::render

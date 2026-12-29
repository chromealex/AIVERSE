// How fine a volume is drawn: by its size on the screen, and by the time that the GPU took for it (engine/fledge/flame_quality.fdg).
#pragma once
#include "SpectraFunctionalVolume.h"

namespace nemi::spectra::functional {

// Read in place by Fledge.
struct ScreenQualityPolicy {
    uint32_t enabled = 0;
    uint32_t continuous = 0; // the detail changes smoothly; between two of them both are drawn
    float transition = .20f;
    float tier1Pixels = 32, tier2Pixels = 96, tier3Pixels = 240, hysteresis = .15f;
    uint32_t minSteps = 16, maxSteps = 128, maxShadowSteps = 8, maxTier = 3;
    bool valid() const;
    static ScreenQualityPolicy mobile() {
        ScreenQualityPolicy p;
        p.enabled = 1;
        p.maxSteps = 64;
        p.maxShadowSteps = 2;
        return p;
    }
};
struct ScreenQualityState {
    bool initialized = false;
    uint32_t tier = 0;
};
struct ScreenQualityDecision {
    uint32_t tier = 0, steps = 0, shadowSteps = 0;
    float detailLevel = 0;
};
// How many pixels a box is wide or tall; 32768 or more if that cannot be told.
float projectedVolumePixels(float3 lo, float3 hi, const render::mat4& viewProjection, uint32_t width, uint32_t height, float3 relativeOrigin = {});
bool chooseScreenQuality(const ScreenQualityPolicy& policy, float pixels, uint32_t tier, uint32_t steps, uint32_t shadows, ScreenQualityState previous,
                         ScreenQualityDecision& out);

struct TimingQualityPolicy {
    bool enabled = false;
    double targetMs = 2.0;
    uint32_t maxAge = 16, overSamples = 2, underSamples = 6;
    bool valid() const;
    bool operator==(const TimingQualityPolicy&) const = default;
};
struct TimingQualityLimits {
    uint32_t steps = 0, shadows = 0;
    float detail = 0;
};
struct TimingQualityStats {
    uint32_t rung = 4, accepted = 0, rejected = 0, changes = 0;
    double filteredMs = 0, lastMs = 0;
    uint64_t lastFence = 0;
};
class TimingQualityGovernor {
public:
    TimingQualityStats stats() const {
        return {uint32_t(state_[0]), uint32_t(state_[1]), uint32_t(state_[2]), uint32_t(state_[3]), state_[4], state_[5], uint64_t(state_[6])};
    }
    void reset() { *this = TimingQualityGovernor{}; }
    void clearEvidence();
    bool observe(const TimingQualityPolicy& policy, uint64_t submitted, uint64_t completed, uint64_t now, double ms, bool valid);
    TimingQualityLimits limits(uint32_t steps, uint32_t shadows, float detail) const;

private:
    std::array<double, 9> state_{4};
};
} // namespace nemi::spectra::functional

// SpectraFX opt-in presentation GPU frame-time governor.
// The RHI's gpuFrameMs() is a WHOLE-FRAME GPU sample, not an isolated VFX
// timer. Never infer SpectraFX GPU cost or alter gameplay simulation from it.
// User/project opt-in only: unsupported timing (<=0) preserves scale 1.
// The rules are in engine/fledge/effect_budget.fdg.
#pragma once
#include <array>
#include <cstdint>

namespace nemi::fx {

class SpectraFxGpuBudgetGovernor {
public:
    struct Config {
        float targetFrameMs=0;       // 0 = disabled (default)
        float minSpawnScale=0.25f;
        float throttlePerSecond=1.0f;
        float recoverPerSecond=0.12f;
        float smoothSeconds=0.5f;
    };
    struct Stats {
        uint64_t samples=0, throttles=0, recoveries=0, invalidSamples=0;
        float filteredFrameMs=0;
        float spawnScale=1;
    };
    bool configure(const Config& cfg);
    void reset() {
        stats_={};
        state_={-1,1};
    }
    bool enabled() const {return config_.targetFrameMs>0;}
    float spawnScale() const {return stats_.spawnScale;}
    const Stats& stats() const {return stats_;}
    const Config& config() const {return config_;}

    void observe(float gpuFrameMs,float dt);
private:
    Config config_{};
    Stats stats_{};
    std::array<float,2> state_{-1,1}; // of effect_budget.fdg
};

} // namespace nemi::fx

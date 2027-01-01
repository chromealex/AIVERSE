#pragma once
// CPU-only, per-view MACRO work governor. Use only a host's completed
// scoped GPU view query (engine/fledge/screen_tiles.fdg). This measures overall VIEW pressure, not the
// isolated cost of MACRO. No frame/FPS estimate, query ownership or wait.
#include <cstdint>

namespace nemi::render::macro {

constexpr uint32_t stableTileScratchJobsPerSubmission=2;
constexpr uint32_t burstTileScratchJobsPerSubmission=3;
constexpr uint32_t burstTileScratchReserve=2;
constexpr double defaultMacroViewTargetGpuMs=1000.0/60.0;
constexpr uint64_t macroTimingMaxAge=8;
constexpr uint32_t macroSlowSamples=4,macroFastSamples=24,macroTimingCooldown=6;

enum class ReplayLoadTier : uint8_t { Low, Medium, Balanced, Burst };
struct AdaptiveReplayLimits {
    ReplayLoadTier tier=ReplayLoadTier::Balanced;
    uint32_t viewJobs=2,submissionJobs=2,samplesPerPixel=16;
    bool timingFresh=false;
    double viewGpuMs=0;
    uint64_t sampleSequence=0;
};

// Only the caller's actually free/completed slots are available. Keep
// the legacy stable allowance even under pressure. A third job is a
// burst and may not consume the last two free slots. Occupied includes
// all earlier views and failed allocations in this same submission.
uint32_t limitAdaptiveScratchJobs(uint32_t available,uint32_t occupied,uint32_t submissionLimit) noexcept;

class AdaptiveReplayGovernor {
public:
    // New/cut/retired view: baseline only; the most recent query from
    // before admission is not evidence for a new quality streak.
    void reset(uint64_t baselineSequence=0) noexcept {
        state_={};
        state_.seen=baselineSequence;
    }
    AdaptiveReplayLimits limits()const noexcept{
        return {state_.tier,uint32_t(state_.viewJobs),uint32_t(state_.jobs),uint32_t(state_.samples),state_.fresh,state_.ms,state_.number};
    }

    // sequence identifies a completed view scope (host contract).
    // readFence is its completed-fence snapshot when the host read it,
    // NOT the fence of the queried render. frame is used only to reject
    // repeat CPU visits and age a sample, never as completion evidence.
    void observe(uint64_t frame,uint64_t sequence,double gpuMs,
                 uint64_t readFence,uint64_t completedFence) noexcept;
private:
    // The same fields in the same order as ReplayState of Fledge.
    struct State {
        double ms=0;
        uint64_t number=0,seen=0,acceptedFrame=0,frame=0;
        int32_t viewJobs=2,jobs=2,samples=16,slow=0,fast=0,pause=0;
        ReplayLoadTier tier=ReplayLoadTier::Balanced;
        bool fresh=false;
    } state_;
};

} // namespace nemi::render::macro

#pragma once
// CPU-only, per-view MACRO work governor. Use only a host's completed
// scoped GPU view query. This measures overall VIEW pressure, not the
// isolated cost of MACRO. No frame/FPS estimate, query ownership or wait.
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace aiverse::render::macro {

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
inline uint32_t limitAdaptiveScratchJobs(uint32_t available,uint32_t occupied,
                                         uint32_t submissionLimit) noexcept {
    const uint32_t cap=std::min(submissionLimit,burstTileScratchJobsPerSubmission);
    if(occupied>=cap)return 0;
    const uint32_t stableCap=std::min(cap,stableTileScratchJobsPerSubmission);
    const uint32_t stable=occupied<stableCap?std::min(available,stableCap-occupied):0u;
    if(cap<=stableTileScratchJobsPerSubmission)return stable;
    const uint32_t extraCapacity=available>burstTileScratchReserve?available-burstTileScratchReserve:0u;
    return std::max(stable,std::min(extraCapacity,cap-occupied));
}

class AdaptiveReplayGovernor {
public:
    // New/cut/retired view: baseline only; the most recent query from
    // before admission is not evidence for a new quality streak.
    void reset(uint64_t baselineSequence=0) noexcept {
        *this=AdaptiveReplayGovernor{};
        seenSequence_=baselineSequence;
    }
    const AdaptiveReplayLimits& limits()const noexcept{return limits_;}

    // sequence identifies a completed view scope (host contract).
    // readFence is its completed-fence snapshot when the host read it,
    // NOT the fence of the queried render. frame is used only to reject
    // repeat CPU visits and age a sample, never as completion evidence.
    void observe(uint64_t frame,uint64_t sequence,double gpuMs,
                 uint64_t readFence,uint64_t completedFence) noexcept {
        if(!frame||(lastFrame_&&frame<lastFrame_)){
            reset(sequence);return;
        }
        if(frame==lastFrame_)return;
        lastFrame_=frame;
        const bool newer=sequence>seenSequence_;
        const bool valid=sequence&&std::isfinite(gpuMs)&&gpuMs>0.0&&gpuMs<=250.0&&
            readFence&&completedFence>=readFence&&completedFence-readFence<=macroTimingMaxAge;
        const bool recent=lastAcceptedFrame_&&frame-lastAcceptedFrame_<=macroTimingMaxAge;
        const bool duplicate=sequence==acceptedSequence_&&recent;
        if(!valid||(!newer&&!duplicate)||!recent){
            slow_=fast_=cooldown_=0;
            if(limits_.tier==ReplayLoadTier::Burst)limits_.tier=ReplayLoadTier::Balanced;
        }
        if(newer){
            seenSequence_=sequence;
            if(valid){
                acceptedSequence_=sequence;lastAcceptedFrame_=frame;
                limits_.timingFresh=true;limits_.viewGpuMs=gpuMs;limits_.sampleSequence=sequence;
                if(cooldown_)--cooldown_;
                else{
                    if(gpuMs>defaultMacroViewTargetGpuMs*1.15){++slow_;fast_=0;}
                    else if(gpuMs<defaultMacroViewTargetGpuMs*0.75){++fast_;slow_=0;}
                    else slow_=fast_=0;
                    const auto tier=static_cast<uint8_t>(limits_.tier);
                    auto next=tier;
                    if(slow_>=macroSlowSamples){
                        if(tier>static_cast<uint8_t>(ReplayLoadTier::Low))--next;
                        slow_=fast_=0;
                    }else if(fast_>=macroFastSamples){
                        if(tier<static_cast<uint8_t>(ReplayLoadTier::Burst))++next;
                        slow_=fast_=0;
                    }
                    if(next!=tier){limits_.tier=static_cast<ReplayLoadTier>(next);cooldown_=macroTimingCooldown;}
                }
            }else clearTiming();
        }else if(!valid||!duplicate)clearTiming();
        // Duplicates preserve the last accepted measurement, not a new
        // streak. Missing/stale data never promotes; retain reductions.
        applyTier();
    }
private:
    void clearTiming()noexcept{
        limits_.timingFresh=false;limits_.viewGpuMs=0;limits_.sampleSequence=0;
        acceptedSequence_=lastAcceptedFrame_=0;
    }
    void applyTier()noexcept{
        limits_.submissionJobs=stableTileScratchJobsPerSubmission;
        limits_.samplesPerPixel=16;
        switch(limits_.tier){
        case ReplayLoadTier::Low:limits_.viewJobs=1;limits_.samplesPerPixel=4;break;
        case ReplayLoadTier::Medium:limits_.viewJobs=1;break;
        case ReplayLoadTier::Balanced:limits_.viewJobs=2;break;
        case ReplayLoadTier::Burst:limits_.viewJobs=3;limits_.submissionJobs=burstTileScratchJobsPerSubmission;break;
        }
    }
    AdaptiveReplayLimits limits_{};
    uint64_t seenSequence_=0,acceptedSequence_=0,lastAcceptedFrame_=0,lastFrame_=0;
    uint32_t slow_=0,fast_=0,cooldown_=0;
};

} // namespace aiverse::render::macro

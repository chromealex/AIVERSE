// SpectraFX project GPU/CPU emitter playback, render-thread only (engine/fledge/fx_playback.fdg).
// Project assets and routes are presentation resources. ECS SimEvent remains
// authoritative for the occurrence of events, never for effect particles.
#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "SpectraFxCue.h"
#include "SpectraFxGpuBudgetGovernor.h"
#include "SpectraFxGpuEmitterLibrary.h"
#include "SpectraFxGpuSharedArena.h"

namespace nemi::fx {

class SpectraFxHybridPlayback {
public:
    static constexpr size_t kMaxEmitters=64;
    static constexpr size_t kMaxGpuPools=8;
    static constexpr uint32_t kMaxTotalPooledParticles=65536;
    // Upper bound on all GPU particle slots owned by one playback instance,
    // including dedicated emitters and retained homogeneous pool capacity.
    static constexpr uint32_t kMaxPlaybackGpuSlots=65536;
    static constexpr float kUnusedPoolRetireSeconds=5.0f;
    static constexpr uint64_t kMetalRetireFrameSlots=3;
    struct Route {
        std::string asset;
        bool enabled=true;
        // One-shot presentation ownership, seconds (hard retire and release).
        // The playing emitter may spawn particles until this deadline.
        float oneShotSeconds=3.0f;
        // Opt-in homogeneous GPU arena across routes; empty => existing
        // dedicated hybrid emitter behavior. No change to CPU fallback.
        std::string sharedPool;
        uint32_t sharedPoolCapacity=8192;
    };
    struct Stats {
        uint64_t played=0,moved=0,stopped=0,killed=0;
        uint64_t missing=0,refused=0,failed=0,oneShots=0,retired=0;
        uint64_t gpuImpacts=0,impactDropped=0,impactEffects=0;
        uint64_t pooledPlays=0,pooledFallbacks=0,pooledRetired=0,pooledFailures=0;
        uint64_t gpuBudgetCpuFallbacks=0,gpuBudgetRefusals=0;
        uint64_t unusedPoolsReleased=0;
        uint64_t sharedComputePrograms=0,sharedComputeFailures=0;
        uint64_t sharedAlphaPrograms=0,sharedCompactPrograms=0;
        uint64_t sharedMetalProgramFailures=0;
        uint64_t gpuRuntimeCpuFallbacks=0,gpuDeferredReleaseCompleted=0;
        uint64_t pooledCpuRecoveries=0,pooledRecoveryDropped=0;
        uint64_t pooledRenderFaults=0;
        uint64_t pooledResourceRetired=0,pooledResourceReleased=0;
        uint64_t dedicatedGpuRetired=0,dedicatedGpuReleased=0;
        uint64_t cpuUpdateSamples=0,cpuDrawSamples=0;
        uint64_t cpuUpdateEncodeUs=0,cpuDrawEncodeUs=0;
        uint64_t cpuUpdatePeakUs=0,cpuDrawPeakUs=0;
    };

    SpectraFxHybridPlayback(gfx::Device& device,ParticleSystem& cpu,SpectraFxGpuEmitterLibrary& library);
    // Destruction should happen before the RHI Device and CPU ParticleSystem.
    ~SpectraFxHybridPlayback();
    SpectraFxHybridPlayback(const SpectraFxHybridPlayback&)=delete;
    SpectraFxHybridPlayback& operator=(const SpectraFxHybridPlayback&)=delete;

    void route(uint32_t cueId,Route value);
    void unroute(uint32_t cueId);
    void clearRoutes();
    // Caps the authored quality. Off prevents NEW GPU spawns while old GPU particles go on aging; the host owns CPU ParticleSystem::setQuality.
    void setGlobalQuality(FxQuality quality);
    FxQuality globalQuality() const {return globalQuality_;}
    // Host/QA switch: every NEW emitter runs its asset on the CPU twin (what a compute-less RHI does). Env NEMI_SPECTRAFX_CPU=1 in hosts.
    void setForceCpuTwin(bool enabled);
    bool forceCpuTwin() const {return forceCpuTwin_;}
    // Off unless a host/debugger asks: CPU wall time spent issuing commands, NOT asynchronous GPU time.
    void setCpuEncodeProfiling(bool enabled) {cpuEncodeProfiling_=enabled;}
    bool cpuEncodeProfiling() const {return cpuEncodeProfiling_;}
    // Optional visual field of a native host, called once for each DEDICATED GPU/CPU-twin emitter at a safe pre-pass frame point. Pools cannot apply
    // different accelerations per source, so nothing new is pooled while it is installed. False or a wrong value is no acceleration.
    using AccelerationSampler=std::function<bool(render::float3,render::float3&)>;
    void setAccelerationSampler(AccelerationSampler sampler);
    bool hasAccelerationSampler() const;

    // Project/host opt-in. Uses device's WHOLE-FRAME GPU time only as a conservative spawn throttle, never as a claim about SpectraFX cost.
    bool configureGpuBudget(const SpectraFxGpuBudgetGovernor::Config& cfg) {return gpuGovernor_.configure(cfg);}
    const SpectraFxGpuBudgetGovernor::Stats& gpuBudgetStats() const {return gpuGovernor_.stats();}

    bool dispatch(const SpectraFxCue& cue);
    template<class Range>
    void dispatchAll(const Range& cues) {
        for(const auto& cue:cues) dispatch(cue);
    }

    // Call inside RHI beginFrame/endFrame, outside all render passes. The host separately updates the shared CPU ParticleSystem ONCE/frame.
    // Without a camera the LOD settings of the last view stay. Sorted alpha requires both camera position AND forward direction: without it such
    // effects safely switch to their authored CPU fallback rather than guess depth.
    void updateGpu(float dt);
    void updateGpu(float dt,render::float3 cameraEye) {updateGpu(dt,cameraEye,{0,0,0});}
    void updateGpu(float dt,render::float3 cameraEye,render::float3 cameraForward);
    // View-dependent LOD and alpha sorting again WITHOUT advancing time. For multiple cameras: updateGpu(dt,firstEye,forward) once, then this for each
    // offscreen pass. Only outside any render/compute encoder.
    bool prepareRenderView(render::float3 eye,render::float3 forward);
    // During a compatible open render pass after the compute stage: GPU-owned emitters only, and one draw per pool.
    void renderGpu(const render::mat4& viewProj,render::float3 cameraRight,render::float3 cameraUp);

    // On the presentation thread after async readbacks have been delivered (typically a subsequent beginFrame). No gameplay events.
    // `tell` gets what each effect hangs on, and says whether it had room (`tell` of engine/fledge/fx_signals.fdg).
    using ImpactTeller=std::function<bool(uint64_t key,const SpectraFxGpuImpact& impact)>;
    void publishGpuImpacts(const ImpactTeller& tell,size_t maxEvents=128);
    // Optional authored on-impact CPU sub-effects: once after ParticleSystem::setView and before ParticleSystem::update.
    void playGpuImpactEffects(size_t maxEffects=32);

    // For a live running frame, e.g. actor floating-origin change or rollback: no old GPU effect is drawn after this call, buffers are released after
    // completed frame slots. ONLY outside render/compute encoders. False with NO state changes if the device is not safe.
    bool resetPresentation();
    // Host teardown only: the RHI owner guarantees it is safe to destroy all resources now.
    void reset();

    // Resolve dedicated owners and individual resident shared arena sources.
    std::vector<LiveFxTarget> liveAppearanceTargets(size_t limit=24) const;
    std::optional<LiveFxTarget> liveAppearanceTarget(uint64_t publication) const;
    bool publishLiveAppearance(uint64_t publication,uint64_t version,const LiveFxAppearance& value);
    std::vector<LiveSpawnEmissionTarget> liveSpawnEmissionTargets(size_t limit=24) const;
    std::optional<LiveSpawnEmissionTarget> liveSpawnEmissionTarget(uint64_t publication) const;
    bool publishLiveSpawnEmission(uint64_t publication,uint64_t version,const LiveSpawnEmission& value) noexcept;
    bool prepareLiveAppearanceFrame();
    bool liveAppearanceFrameReady() const;

    size_t attached() const {return size_t(now_[43]+now_[45]);}
    size_t oneShotCount() const {return size_t(now_[44]+now_[46]);}
    struct BackendSnapshot {
        size_t dedicatedGpu=0, dedicatedCpu=0, suspendedGpu=0;
        size_t dedicatedCpuTwin=0; // same asset on the CPU twin kernel
        size_t pooledSources=0, pooledGroups=0;
        uint64_t activeGpuSlots=0, retiredGpuSlots=0;
        uint64_t nominalGpuBytes=0;
    };
    // Read-only presentation diagnostics: live ownership, not confirmed GPU draw submissions or particle instance FPS.
    BackendSnapshot backendSnapshot() const;
    size_t sharedPoolCount() const {return size_t(now_[47]);}
    uint32_t sharedPoolCapacity() const {return uint32_t(now_[49]);}
    // Includes both pools and dedicated emitters held for in-flight frames.
    uint64_t retiringGpuSlots() const {return uint64_t(now_[50]);}
    size_t retiringGpuResourceCount() const {return size_t(now_[48]);}
    // Approximate native RHI payload only, without driver overhead, pipeline state, staging and alignment.
    uint64_t nominalGpuBytes() const {return backendSnapshot().nominalGpuBytes;}
    uint64_t usedGpuSlots() const;
    const Stats& stats() const {return *reinterpret_cast<const Stats*>(now_);}
    void resetStats();

private:
    struct State;
    int64_t call(int what,int64_t a=0,int64_t b=0,const void* numbers=nullptr) const;
    template<class Visit> void live(Visit&& visit) const; // visit(owner of what is drawn), until true
    int64_t* now_; // the numbers of fx_playback.fdg
    bool cpuEncodeProfiling_=false,forceCpuTwin_=false;
    FxQuality globalQuality_=FxQuality::High;
    SpectraFxGpuBudgetGovernor gpuGovernor_{};
    std::unique_ptr<State> state_;
};

} // namespace nemi::fx

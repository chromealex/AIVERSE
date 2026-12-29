#pragma once
// Explicit, view-local charge of worst-case raster sites per submitted
// source triangle, including every member of a shared batch. Optional
// per-view admission consumes ONLY completed host GPU scope samples;
// it does not measure isolated MACRO time. No visibility/readback/wait.
// The native ray kernel still independently caps intervals.
#include "MacroAdaptiveReplay.h"
#include <cstdint>
#include <algorithm>
namespace nemi::render::macro {
inline constexpr uint64_t defaultSurfaceRayRasterSites=8ull*1024*1024;
inline constexpr uint64_t maxSurfaceRayRasterSites=32ull*1024*1024;
inline constexpr uint32_t maxSurfaceRayRasterDraws=64;
inline constexpr int maxSurfaceRayNativeVariants=32;
struct SurfaceRayBudgetLimits {
    uint64_t requestedSites=0,sites=0,sampleSequence=0; // RayLimits of Fledge
    double viewGpuMs=0;
    uint32_t memberLimit=0;
    ReplayLoadTier tier=ReplayLoadTier::Balanced;
    bool adaptive=false,timingFresh=false;
};
SurfaceRayBudgetLimits fixedSurfaceRayLimits(uint64_t requested)noexcept;

// One instance per stable presentation view. Reuse the existing MACRO
// completed-scope hysteresis, but map its load tiers to independent ray
// budgets. Never exceed the caller's authored ceiling (even on Burst).
// Missing or stale samples cannot raise a previously reduced budget.
class SurfaceRayBudgetGovernor {
public:
    void reset()noexcept{*this=SurfaceRayBudgetGovernor{};}
    SurfaceRayBudgetLimits observe(uint32_t w,uint32_t h,uint64_t authored,
            uint64_t frame,uint64_t sequence,double gpuMs,uint64_t readFence,
            uint64_t completedFence)noexcept;
private:
    struct State { // RayTurns of Fledge
        AdaptiveReplayGovernor governor;
        uint64_t ceiling=0,lastFrame=0;
        uint32_t width=0,height=0;
    } state_;
};

struct SurfaceRayRasterStats {
    SurfaceRayBudgetLimits limits{}; // actual view cap, not GPU completion/time of MACRO
    uint64_t chargedSites=0;
    uint32_t attempts=0,budgetRejected=0,pipelineFallbacks=0,drawFailures=0;
    uint32_t directDraws=0,replayBinds=0; // encoded draw / checked replay bind, not GPU completion
    uint32_t portableDraws=0,strataGpuDraws=0; // exact CPU alias / guarded GPU frontier submissions
    uint32_t instancedDraws=0,cpuMdiDraws=0,gpuIcbDraws=0,batchMembers=0;
    uint32_t incompatibleBatches=0,indirectFallbacks=0;
    uint32_t replayBudgetRejected=0; // whole tiles declined before scratch acquisition
    uint32_t temporalReceiverBinds=0,temporalReceiverBudgetRejected=0;
};
class SurfaceRayRasterBudget {
public:
    void reset(uint64_t sites=0)noexcept{begin(sites,fixedSurfaceRayLimits(sites));}
    // Called exactly once before the view's first native draw. The post
    // provider may only reduce the authored site and member ceiling.
    void begin(uint64_t authored,SurfaceRayBudgetLimits limits)noexcept{
        const auto ceiling=fixedSurfaceRayLimits(authored);
        limits.requestedSites=ceiling.requestedSites;
        limits.sites=std::min(limits.sites,ceiling.sites);
        limits.memberLimit=limits.sites?std::min(limits.memberLimit,ceiling.memberLimit):0;
        remainingSites_=limits.sites;remainingDraws_=limits.memberLimit;
        stats={};stats.limits=limits;
    }
    bool charge(uint32_t w,uint32_t h,uint64_t indices,uint32_t members=1)noexcept;
    // Native-centre + candidate each replay one actual source member;
    // the base phase is ordinary. Preflight both phases atomically, but
    // charge only attempted binds. No scratch, PSO or partial pass on a
    // known budget miss. Pixel/sample sites are already clipped tile areas.
    bool admitReplay(uint64_t pixels,uint64_t samples,uint64_t indices,uint32_t members)noexcept;
    // Native-centre metadata is one full-resolution pass. Preflight all
    // graph members before allocating targets or touching the encoder.
    // Non-graph replay is owned by the existing temporal receiver budget.
    bool admitTemporalReceivers(uint64_t pixels,uint64_t indices,uint32_t members)noexcept;
    uint64_t remainingSites()const noexcept{return remainingSites_;}
    uint32_t remainingMembers()const noexcept{return remainingDraws_;}
    SurfaceRayRasterStats stats{};
private:
    uint64_t remainingSites_=0;
    uint32_t remainingDraws_=0;
};
} // namespace nemi::render::macro

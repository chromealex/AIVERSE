#pragma once
// Explicit, view-local charge of worst-case raster sites per submitted
// source triangle, including every member of a shared batch. Optional
// per-view admission consumes ONLY completed host GPU scope samples;
// it does not measure isolated MACRO time. No visibility/readback/wait.
// The native ray kernel still independently caps intervals.
#include "MacroAdaptiveReplay.h"
#include <cstdint>
#include <algorithm>
namespace aiverse::render::macro {
inline constexpr uint64_t defaultSurfaceRayRasterSites=8ull*1024*1024;
inline constexpr uint64_t maxSurfaceRayRasterSites=32ull*1024*1024;
inline constexpr uint32_t maxSurfaceRayRasterDraws=64;
inline constexpr uint32_t maxSurfaceRayNativeVariants=32;
struct SurfaceRayBudgetLimits {
    uint64_t requestedSites=0,sites=0;
    uint32_t memberLimit=0;
    ReplayLoadTier tier=ReplayLoadTier::Balanced;
    bool adaptive=false,timingFresh=false;
    double viewGpuMs=0;
    uint64_t sampleSequence=0;
};
inline SurfaceRayBudgetLimits fixedSurfaceRayLimits(uint64_t requested)noexcept{
    SurfaceRayBudgetLimits out;
    out.requestedSites=out.sites=std::min(requested,maxSurfaceRayRasterSites);
    out.memberLimit=out.sites?maxSurfaceRayRasterDraws:0;
    return out;
}

// One instance per stable presentation view. Reuse the existing MACRO
// completed-scope hysteresis, but map its load tiers to independent ray
// budgets. Never exceed the caller's authored ceiling (even on Burst).
// Missing or stale samples cannot raise a previously reduced budget.
class SurfaceRayBudgetGovernor {
public:
    void reset()noexcept{*this=SurfaceRayBudgetGovernor{};}
    SurfaceRayBudgetLimits observe(uint32_t w,uint32_t h,uint64_t authored,
            uint64_t frame,uint64_t sequence,double gpuMs,uint64_t readFence,
            uint64_t completedFence)noexcept{
        auto out=fixedSurfaceRayLimits(authored);
        if(!out.sites||!w||!h||!frame){reset();return out;}
        out.adaptive=true;
        // A camera cut is explicitly reset by the owner. Extent/policy
        // change or a long gap also baselines old query evidence.
        if(!lastFrame_||frame<lastFrame_||frame-lastFrame_>macroTimingMaxAge||
           w!=width_||h!=height_||out.requestedSites!=ceiling_){
            governor_.reset(sequence);width_=w;height_=h;ceiling_=out.requestedSites;
            lastFrame_=frame;return out;
        }
        governor_.observe(frame,sequence,gpuMs,readFence,completedFence);
        lastFrame_=frame;
        const auto& limits=governor_.limits();
        out.tier=limits.tier;out.timingFresh=limits.timingFresh;
        out.viewGpuMs=limits.viewGpuMs;out.sampleSequence=limits.sampleSequence;
        const uint32_t divisor=limits.tier==ReplayLoadTier::Low?4u:
            limits.tier==ReplayLoadTier::Medium?2u:1u;
        out.sites=std::max<uint64_t>(1,out.sites/divisor);
        out.memberLimit=std::max(1u,out.memberLimit/divisor);
        return out;
    }
private:
    AdaptiveReplayGovernor governor_;
    uint32_t width_=0,height_=0;
    uint64_t ceiling_=0,lastFrame_=0;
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
    bool charge(uint32_t w,uint32_t h,uint64_t indices,uint32_t members=1)noexcept{
        if(!members||members>remainingDraws_||!w||!h||!indices||indices%3){
            ++stats.budgetRejected;return false;
        }
        const uint64_t sites=uint64_t(w)*h,triangles=indices/3u;
        if(sites>remainingSites_/triangles){++stats.budgetRejected;return false;}
        const uint64_t cost=sites*triangles;
        remainingSites_-=cost;remainingDraws_-=members;
        stats.chargedSites+=cost;stats.attempts+=members;return true;
    }
    // Native-centre + candidate each replay one actual source member;
    // the base phase is ordinary. Preflight both phases atomically, but
    // charge only attempted binds. No scratch, PSO or partial pass on a
    // known budget miss. Pixel/sample sites are already clipped tile areas.
    bool admitReplay(uint64_t pixels,uint64_t samples,uint64_t indices,uint32_t members)noexcept{
        if(!indices&&!members)return true;
        if(!indices||indices%3u||!members||members>remainingDraws_/2u||
           !pixels||!samples||samples>UINT64_MAX-pixels||
           pixels+samples>remainingSites_/(indices/3u)){
            ++stats.replayBudgetRejected;return false;
        }
        return true;
    }
    // Native-centre metadata is one full-resolution pass. Preflight all
    // graph members before allocating targets or touching the encoder.
    // Non-graph replay is owned by the existing temporal receiver budget.
    bool admitTemporalReceivers(uint64_t pixels,uint64_t indices,uint32_t members)noexcept{
        if(!indices&&!members)return true;
        if(!pixels||!indices||indices%3u||!members||members>remainingDraws_||
           pixels>remainingSites_/(indices/3u)){
            ++stats.temporalReceiverBudgetRejected;return false;
        }
        return true;
    }
    uint64_t remainingSites()const noexcept{return remainingSites_;}
    uint32_t remainingMembers()const noexcept{return remainingDraws_;}
    SurfaceRayRasterStats stats{};
private:
    uint64_t remainingSites_=0;
    uint32_t remainingDraws_=0;
};
} // namespace aiverse::render::macro

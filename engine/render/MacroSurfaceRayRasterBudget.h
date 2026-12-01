#pragma once
// Explicit, view-local charge of worst-case raster sites per submitted
// source triangle, including every member of a shared batch. No visibility/readback, adaptive GPU-time claim or
// reliance on the previous frame. Native ray kernel still caps intervals.
#include <cstdint>
#include <algorithm>
namespace aiverse::render::macro {
inline constexpr uint64_t defaultSurfaceRayRasterSites=8ull*1024*1024;
inline constexpr uint64_t maxSurfaceRayRasterSites=32ull*1024*1024;
inline constexpr uint32_t maxSurfaceRayRasterDraws=64;
inline constexpr uint32_t maxSurfaceRayNativeVariants=32;
struct SurfaceRayRasterStats {
    uint64_t chargedSites=0;
    uint32_t attempts=0,budgetRejected=0,pipelineFallbacks=0,drawFailures=0;
    uint32_t directDraws=0,replayBinds=0; // encoded draw / checked replay bind, not GPU completion
    uint32_t portableDraws=0,strataGpuDraws=0; // exact CPU alias / guarded GPU frontier submissions
    uint32_t instancedDraws=0,cpuMdiDraws=0,gpuIcbDraws=0,batchMembers=0;
    uint32_t incompatibleBatches=0,indirectFallbacks=0;
};
class SurfaceRayRasterBudget {
public:
    void reset(uint64_t sites=0)noexcept{
        remainingSites_=std::min(sites,maxSurfaceRayRasterSites);
        remainingDraws_=sites?maxSurfaceRayRasterDraws:0;stats={};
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
    uint64_t remainingSites()const noexcept{return remainingSites_;}
    SurfaceRayRasterStats stats{};
private:
    uint64_t remainingSites_=0;
    uint32_t remainingDraws_=0;
};
} // namespace aiverse::render::macro

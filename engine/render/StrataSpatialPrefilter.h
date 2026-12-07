#pragma once
#include "engine/spatial/GpuMortonBvhBuild.h"
#include "engine/spatial/GpuWideBvhQuery.h"
#include "engine/spatial/GpuCandidateMask.h"
#include <array>
namespace aiverse::render::strata {

// Explicit diagnostic-only borrowed inputs. The source owner must certify
// one conservative world AABB for every original instance ordinal, enclosing
// ALL selectable cluster bounds, including fallback ranges, with numerical
// guard for legacy object-to-clip evaluation. The supplied inward frustum
// must conservatively contain the legacy [-w,w] clip volume in that same
// coordinate frame. Do not certify near-plane-tightened or stale bounds.
// Also certify valid complete resident metadata: skipped instances do not
// exercise STRATA's traversal validation. No CPU readback or auto route.
struct SpatialDiagnosticInput {
    gfx::BufferHandle metadata{};
    spatial::GpuMortonBuffers build{};
    gfx::BufferHandle indices{},counters{},mask{};
    spatial::GpuBounds domain{};
    spatial::GpuQueryParams query{};
    uint64_t frameSerial=0,topologyRevision=0;
    uint64_t maxLogicalBytes=0,maxBuildWork=0;
    bool certified=false;
    std::array<gfx::BufferHandle,9> handles()const{
        return {build.source,build.keysA,build.keysB,build.leaves,build.entries,
                build.nodes,indices,counters,mask};
    }
};
inline uint64_t spatialDiagnosticLogicalBytes(const spatial::MortonBvhPlan& plan){
    return plan.scratchBytes+plan.outputBytes+uint64_t(plan.entries)*sizeof(spatial::GpuBounds)+
        uint64_t(plan.entries)*8+sizeof(spatial::GpuQueryCounters)+4;
}
class StrataSpatialPrefilter {
    spatial::GpuMortonBvhBuilder build_;
    spatial::GpuWideBvhQuery query_;
    spatial::GpuCandidateMask mask_;
public:
    bool prepare(gfx::Device& d,const SpatialDiagnosticInput& input,uint32_t count,
                 gfx::BufferHandle metadata){
        const auto plan=spatial::planMortonBvh(count);
        if(!input.certified||!count||count>4096||!plan.valid||
           input.metadata!=metadata||!metadata.valid()||
           input.frameSerial!=d.frameSerial()||!input.frameSerial||!input.topologyRevision||
           !d.gpuHealthy()||!d.gpuSubmissionFence()||
           !spatial::validGpuBounds(input.domain)||!spatial::validGpuQuery(input.query)||
           input.query.info[0]!=count||input.query.info[1]!=uint32_t(spatial::QueryMode::Frustum)||
           spatialDiagnosticLogicalBytes(plan)>input.maxLogicalBytes||plan.buildWork>input.maxBuildWork)
            return false;
        const auto handles=input.handles();
        for(size_t i=0;i<handles.size();++i){
            if(!handles[i].valid()||handles[i]==metadata)return false;
            for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return false;
        }
        // Validate downstream buffers before any Morton work is encoded.
        if(!spatial::gpu_query_detail::bufferFits(d,input.indices,size_t(count)*4)||
           !spatial::gpu_query_detail::bufferFits(d,input.counters,sizeof(spatial::GpuQueryCounters))||
           !spatial::gpu_query_detail::bufferFits(d,input.mask,(size_t(count)+1)*4))return false;
        if(!build_.initialize(d)||!query_.initialize(d)||!mask_.initialize(d))return false;
        spatial::GpuMortonPermutation permutation;
        if(!build_.build(d,input.build,count,input.domain,input.topologyRevision,
                         input.maxBuildWork,permutation))return false;
        const spatial::GpuWideParams params{input.query,{plan.nodes,plan.roots,8,0}};
        return query_.dispatch(d,{input.build.nodes,input.build.entries,input.indices,input.counters},params)&&
            mask_.dispatch(d,input.indices,input.counters,input.mask,count);
    }
    void shutdown(gfx::Device& d){mask_.shutdown(d);query_.shutdown(d);build_.shutdown(d);}
};
} // namespace aiverse::render::strata

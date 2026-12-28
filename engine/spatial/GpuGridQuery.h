#pragma once
#include "engine/compute/shaders/generated/grid_query.h"
#include "GpuGridTypes.h"
#include "GpuQuery.h"

namespace nemi::spatial {
// All GPU buffers are caller-owned, immutable packet buffers must originate
// from buildGpuGrid for the same snapshot. The range checks detect obvious
// malformed packets but cannot prove a partition or conservative cell union.
// Counters: produced, invalidBounds, invalidPacket, testedEntries.
// If invalidPacket != 0 the result must not be used; use flat/CPU fallback.
struct GpuGridBuffers {
    gfx::BufferHandle blocks{},entries{},indices{},counters{};
};

class GpuGridQuery {
public:
    GpuGridQuery()=default;
    GpuGridQuery(const GpuGridQuery&)=delete;
    GpuGridQuery& operator=(const GpuGridQuery&)=delete;
    static bool supported(const gfx::Device& d) {
        return GpuFlatQuery::supported(d) &&
            (d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0));
    }
    bool initialize(gfx::Device& d) {
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(reset_.valid()&&query_.valid())return true;
        owner_=&d;
        reset_=gpu_query_detail::createKernel(d,compute::flat_query::reset(),"SPATIUM grid reset");
        query_=gpu_query_detail::createKernel(d,compute::grid_query::query(),"SPATIUM grid query");
        if(!reset_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }
    bool dispatch(gfx::Device& d,const GpuGridBuffers& b,const GpuGridParams& p) {
        if(owner_!=&d||!reset_.valid()||!query_.valid()||!supported(d)||
           !validGpuQuery(p.query)||!d.frameSerial()||p.grid[1]||p.grid[2]||p.grid[3])
            return false;
        const size_t count=p.query.info[0],blocks=p.grid[0];
        if(blocks>count || (count&&(!blocks||blocks<(count+63)/64)))return false;
        if(!gpu_query_detail::bufferFits(d,b.counters,sizeof(GpuQueryCounters)))return false;
        if(count) {
            const gfx::BufferHandle handles[]={b.blocks,b.entries,b.indices,b.counters};
            for(size_t i=0;i<4;++i)
                for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return false;
            if(!gpu_query_detail::bufferFits(d,b.blocks,blocks*sizeof(GpuGridBlock))||
               !gpu_query_detail::bufferFits(d,b.entries,count*sizeof(GpuGridEntry))||
               !gpu_query_detail::bufferFits(d,b.indices,count*sizeof(uint32_t)))return false;
        }
        if(!d.beginCompute(reset_))return false;
        d.setComputeBuffer(0,b.counters);
        const uint32_t resetInfo[]={4,0,0,0};
        d.setComputeUniforms(resetInfo,sizeof resetInfo);
        const bool cleared=d.dispatchChecked(4);
        d.endCompute();
        if(!cleared)return false;
        if(!count)return true;
        if(!d.beginCompute(query_))return false;
        d.setComputeBuffer(0,b.blocks);
        d.setComputeBuffer(1,b.entries);
        d.setComputeBuffer(2,b.indices);
        d.setComputeBuffer(3,b.counters);
        d.setComputeUniforms(&p,sizeof p);
        // 64 invocations per block; spill block rows into Y beyond 65535.
        const uint32_t groupsX=std::min<uint32_t>(p.grid[0],65535u);
        const uint32_t groupsY=(p.grid[0]+groupsX-1)/groupsX;
        const bool ok=d.dispatchChecked(groupsX*64u,groupsY);
        d.endCompute();
        return ok;
    }
    void shutdown(gfx::Device& d) {
        if(owner_!=&d)return;
        if(query_.valid())d.destroyCompute(query_);
        if(reset_.valid())d.destroyCompute(reset_);
        owner_=nullptr;query_={};reset_={};
    }
private:
    gfx::Device* owner_=nullptr;
    gfx::ComputeHandle reset_{},query_{};
};

} // namespace nemi::spatial

#pragma once
#include "engine/compute/shaders/generated/wide_query.h"
#include "GpuQuantizedBvhTypes.h"
#include "GpuGridQuery.h"

namespace nemi::spatial {
// Trusted immutable CPU- or GPU-built packet. The kernel checks visited ranges and
// escape links; it does not certify partition completeness or containment.
// Caller owns buffers and leases through the last consumer fence.
// Output/counter ABI is identical to GpuGridQuery. invalidPacket != 0
// means the consumer must ignore the compacted list and take a safe fallback.
struct GpuWideBuffers {
    gfx::BufferHandle nodes{},entries{},indices{},counters{};
};
template<bool Quantized=false>
class BasicGpuWideBvhQuery {
public:
    BasicGpuWideBvhQuery()=default;
    BasicGpuWideBvhQuery(const BasicGpuWideBvhQuery&)=delete;
    BasicGpuWideBvhQuery& operator=(const BasicGpuWideBvhQuery&)=delete;
    static bool supported(const gfx::Device& d){return GpuGridQuery::supported(d);}
    bool initialize(gfx::Device& d) {
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(reset_.valid()&&query_.valid())return true;
        owner_=&d;
        reset_=gpu_query_detail::createKernel(d,compute::flat_query::reset(),"SPATIUM wide BVH reset");
        query_=gpu_query_detail::createKernel(d,compute::wide_query::query(),
            Quantized?"SPATIUM quantized wide BVH traversal":"SPATIUM wide BVH traversal");
        if(!reset_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }
    bool dispatch(gfx::Device& d,const GpuWideBuffers& b,const GpuWideParams& p) {
        if(owner_!=&d||!reset_.valid()||!query_.valid()||!supported(d)||
           !validGpuQuery(p.query)||!d.frameSerial()||p.tree[3]||
           (p.tree[2]!=4&&p.tree[2]!=8))return false;
        const size_t count=p.query.info[0],nodes=p.tree[0],roots=p.tree[1];
        if(!count){if(nodes||roots)return false;}
        else if(!roots||roots>count||nodes<2*roots||nodes>2*count)return false;
        if(!gpu_query_detail::bufferFits(d,b.counters,sizeof(GpuQueryCounters)))return false;
        if(count) {
            const gfx::BufferHandle h[]={b.nodes,b.entries,b.indices,b.counters};
            for(size_t i=0;i<4;++i)
                for(size_t j=0;j<i;++j)if(h[i]==h[j])return false;
            if(!gpu_query_detail::bufferFits(d,b.nodes,nodes*(Quantized?sizeof(GpuQuantizedNode):sizeof(GpuWideNode)))||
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
        d.setComputeBuffer(0,b.nodes);
        d.setComputeBuffer(1,b.entries);
        d.setComputeBuffer(2,b.indices);
        d.setComputeBuffer(3,b.counters);
        GpuWideParams params=p;
        params.tree[3]=Quantized; // which nodes the kernel reads
        d.setComputeUniforms(&params,sizeof params);
        const bool ok=d.dispatchChecked(p.tree[1]);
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

using GpuWideBvhQuery=BasicGpuWideBvhQuery<false>;
using GpuQuantizedBvhQuery=BasicGpuWideBvhQuery<true>;

} // namespace nemi::spatial

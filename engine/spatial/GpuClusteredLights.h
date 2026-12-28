#pragma once
#include "engine/compute/shaders/generated/light_clusters.h"
#include "ClusteredLightGrid.h"
#include "GpuRadixSort.h"

namespace nemi::spatial {

// GPU clustered light assignment (SPATIUM stage 44), same algorithm and test
// as ClusteredLightGrid.h. Deterministic two-pass CSR, no atomics:
//   1. count: one thread per cluster tests every light, writes its count
//   2. exclusive scan of the counts (the GpuRadixSort scan/add kernels)
//   3. fill: the SAME pipeline re-tests in ascending light order and writes
//      indices at offset+k (< capacity), the range, and (last cluster) the
//      header. Count and fill share one compiled kernel (uniform mode), so
//      the counts agree with the written lists on every device.
// O(clusters*lights) tests; intended for up to a few thousand lights.
// Output buffer (uint words):
//   [0] total  [1] overflow (total > capacity)  [2] capacity  [3] clusters
//   [4 + 2c] offset, [5 + 2c] full count of cluster c
//   [4 + 2*clusters + k] light index k of the global list (k < capacity)
// GPU lists equal the CPU reference except where the light lies within the
// documented margin of a cluster: exact(0) <= GPU <= reference(2) as sets.
struct GpuClusterScanPlan {
    uint32_t levels=0,words=0;
    std::array<uint32_t,kRadixMaxLevels> offset{},length{};
    bool valid=false;
};
inline GpuClusterScanPlan planGpuClusterScan(uint32_t count){
    GpuClusterScanPlan p;
    if(!count||count>kClusterMaxClusters)return p;
    uint64_t length=count,offset=0;
    for(;;){
        if(p.levels==kRadixMaxLevels)return GpuClusterScanPlan{};
        p.offset[p.levels]=uint32_t(offset);p.length[p.levels]=uint32_t(length);++p.levels;
        offset+=length;
        if(length<=kRadixPairsPerGroup)break;
        length=(length+kRadixPairsPerGroup-1)/kRadixPairsPerGroup;
    }
    p.words=uint32_t(offset);p.valid=true;
    return p;
}
inline size_t gpuClusterScanBytes(uint32_t clusters){return size_t(planGpuClusterScan(clusters).words)*4;}
inline size_t gpuClusterOutputBytes(uint32_t clusters,uint32_t capacity){
    return (size_t(4)+size_t(2)*clusters+capacity)*4;
}
struct alignas(16) GpuClusterParams {
    std::array<uint32_t,4> info{}; // clusters, lights, capacity, mode (0 count, 1 fill)
};
struct GpuClusterLightBuffers {
    gfx::BufferHandle bounds;  // GpuBounds per cluster (buildClusterBounds)
    gfx::BufferHandle lights;  // GpuClusterLight per light
    gfx::BufferHandle scan;    // gpuClusterScanBytes(clusters)
    gfx::BufferHandle output;  // gpuClusterOutputBytes(clusters, capacity)
};
// Parses an output buffer (GPU readback) into the CPU representation.
inline ClusterLightLists parseGpuClusterOutput(std::span<const uint32_t> words,uint32_t clusters,uint32_t capacity){
    ClusterLightLists out;
    if(words.size()<4+size_t(2)*clusters+capacity||words[3]!=clusters||words[2]!=capacity)return out;
    out.total=words[0];out.overflow=words[1]!=0;
    out.ranges.resize(clusters);
    for(uint32_t c=0;c<clusters;++c)out.ranges[c]={words[4+2*c],words[5+2*c]};
    const size_t stored=std::min<size_t>(out.total,capacity);
    out.indices.assign(words.begin()+4+2*clusters,words.begin()+4+2*clusters+stored);
    out.valid=true;
    return out;
}

class GpuClusteredLights {
    gfx::ComputeHandle assign_{},scan_{},add_{};
    gfx::Device* owner_=nullptr;
    template<class P>
    bool encode(gfx::Device& d,gfx::ComputeHandle k,std::initializer_list<gfx::BufferHandle> buffers,const P& p,uint32_t threads){
        if(!d.beginCompute(k))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
public:
    GpuClusteredLights()=default;
    GpuClusteredLights(const GpuClusteredLights&)=delete;
    GpuClusteredLights& operator=(const GpuClusteredLights&)=delete;
    static bool supported(const gfx::Device& d){
        return GpuFlatQuery::supported(d)&&(d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0));
    }
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&assign_.valid())return true;
        owner_=&d;
        assign_=gpu_query_detail::createKernel(d,compute::light_clusters::assign(),"SPATIUM GPU clustered lights");
        scan_=gpu_query_detail::createKernel(d,compute::radix_sort::scan(),"SPATIUM GPU cluster scan");
        add_=gpu_query_detail::createKernel(d,compute::radix_sort::add(),"SPATIUM GPU cluster scan add");
        if(!assign_.valid()||!scan_.valid()||!add_.valid()){shutdown(d);return false;}
        return true;
    }
    // Encodes count, scan and fill (no completion). bounds must hold
    // buildClusterBounds(config); lights validClusterLight records.
    // False: nothing usable was written, fall back to the CPU binner.
    bool assign(gfx::Device& d,const GpuClusterLightBuffers& b,const ClusterGridConfig& c,uint32_t lightCount){
        if(owner_!=&d||!assign_.valid()||!scan_.valid()||!add_.valid()||!d.frameSerial()||
           !validClusterGridConfig(c)||!lightCount||lightCount>kClusterMaxLights)return false;
        const uint32_t clusters=c.clusters();
        const auto plan=planGpuClusterScan(clusters);
        if(!plan.valid)return false;
        const gfx::BufferHandle all[]={b.bounds,b.lights,b.scan,b.output};
        for(size_t i=0;i<4;++i)for(size_t j=0;j<i;++j)if(all[i]==all[j])return false;
        if(!gpu_query_detail::bufferFits(d,b.bounds,size_t(clusters)*sizeof(GpuBounds))||
           !gpu_query_detail::bufferFits(d,b.lights,size_t(lightCount)*sizeof(GpuClusterLight))||
           !gpu_query_detail::bufferFits(d,b.scan,size_t(plan.words)*4)||
           !gpu_query_detail::bufferFits(d,b.output,gpuClusterOutputBytes(clusters,c.capacity)))return false;
        GpuClusterParams p{};
        p.info={clusters,lightCount,c.capacity,0};
        if(!encode(d,assign_,{b.bounds,b.lights,b.scan,b.output},p,clusters))return false;
        gpu_radix_detail::Params sp{};
        for(uint32_t l=0;l<plan.levels;++l){
            sp.b={plan.offset[l],plan.length[l],l+1<plan.levels?plan.offset[l+1]:0xffffffffu,0};
            if(!encode(d,scan_,{b.scan},sp,(plan.length[l]+255u)/256u*64u))return false;
        }
        for(uint32_t l=plan.levels-1;l-->0;){
            sp.b={plan.offset[l],plan.length[l],plan.offset[l+1],0};
            if(!encode(d,add_,{b.scan},sp,plan.length[l]))return false;
        }
        p.info[3]=1;
        return encode(d,assign_,{b.bounds,b.lights,b.scan,b.output},p,clusters);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto* k:{&assign_,&scan_,&add_}){if(k->valid())d.destroyCompute(*k);*k={};}
        owner_=nullptr;
    }
};

} // namespace nemi::spatial

#pragma once
#include "GpuComputeKernel.h"
#include "SdfPrimitiveBvh.h"
#include "engine/compute/shaders/generated/sdf_bvh.h"

namespace nemi::spatial {

// GPU twin of SdfPrimitiveBvh (SPATIUM stage 45): one thread per query point
// (distance + closest primitive) or per ray (sphere trace), same traversal,
// pruning and float formulas. Output: vec4 (distance or t, bitcast primitive).
struct alignas(16) GpuSdfQueryParams {
    std::array<uint32_t,4> info{};  // queries, nodes, mode (0 distance, 1 trace), steps
    std::array<float,4> trace{};    // eps
};

class GpuSdfPrimitiveBvh {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::sdf_bvh::query()},"SPATIUM GPU SDF primitive BVH");
    }
    // queries: 2 float4 per query (point | ray origin, ray dir xyz + tMax); results float4.
    bool dispatch(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle order,gfx::BufferHandle prims,gfx::BufferHandle queries,
                  gfx::BufferHandle results,const GpuSdfQueryParams& p,uint32_t primitiveCount){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[2]>1||(p.info[2]==1&&(!p.info[3]||!(p.trace[0]>0))))return false;
        if(!gpuBuffersDistinct({nodes,order,prims,queries,results}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,nodes,size_t(p.info[1])*sizeof(GpuBoxNode))||!bufferFits(d,order,size_t(primitiveCount)*4)||
           !bufferFits(d,prims,size_t(primitiveCount)*sizeof(GpuSdfPrimitive))||!bufferFits(d,queries,size_t(p.info[0])*32)||
           !bufferFits(d,results,size_t(p.info[0])*16))return false;
        return set_.encode(d,0,{nodes,order,prims,queries,results},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

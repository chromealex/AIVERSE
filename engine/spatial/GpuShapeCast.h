#pragma once
#include "engine/compute/shaders/generated/shape_cast.h"
#include "GpuComputeKernel.h"
#include "ShapeCast.h"

namespace nemi::spatial {

// GPU twin of ShapeCast.h (SPATIUM stage 45): one thread per shape walks the
// plain wide BVH packet like GpuRayQuery, with node boxes grown by
// extent+radius, and tests leaf boxes with the exact rounded-box entry of
// shapeCastBox. Output: GpuShapeHit (index ~0 = miss).
// Parity: same float formulas as the CPU reference; hit indices match except
// where two candidates' entry times differ by float rounding, and times agree
// to a few ulps (division and sqrt are not correctly rounded on every GPU).
struct alignas(16) GpuShapeCastParams {
    std::array<uint32_t,4> info{}; // shapes, entries, nodes (incl. directory), roots
};

class GpuShapeCast {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::shape_cast::firstHits()},"SPATIUM GPU shape cast");
    }
    // nodes/entries: plain wide BVH packet; shapes: GpuShape; hits: GpuShapeHit.
    bool dispatch(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle entries,gfx::BufferHandle shapes,
                  gfx::BufferHandle hits,const GpuShapeCastParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||!p.info[3]||p.info[2]<2*p.info[3])return false;
        if(!gpuBuffersDistinct({nodes,entries,shapes,hits}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,nodes,size_t(p.info[2])*sizeof(GpuWideNode))||!bufferFits(d,entries,size_t(p.info[1])*sizeof(GpuGridEntry))||
           !bufferFits(d,shapes,size_t(p.info[0])*sizeof(GpuShape))||!bufferFits(d,hits,size_t(p.info[0])*sizeof(GpuShapeHit)))return false;
        return set_.encode(d,0,{nodes,entries,shapes,hits},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

#pragma once
#include "engine/compute/shaders/generated/voxel_tree.h"
#include "GpuComputeKernel.h"
#include "SparseVoxelOctree.h"
#include <cstring>

namespace nemi::spatial {

// GPU twin of SparseVoxelOctree::raycast (SPATIUM stage 45): one thread per
// ray runs the same empty-subtree-skipping walk over the uploaded node and
// value arrays (same float formulas, same tie rules). Output per ray: uvec4
// (hit ? x | y << 10 | z << 20 : ~0, value, floatBits(t), steps).
struct alignas(16) GpuSvoParams {
    std::array<uint32_t,4> info{}; // rays, levels, nodes, values
};

inline SvoHit decodeGpuSvoHit(const std::array<uint32_t,4>& r){
    SvoHit h;
    if(r[0]==~0u)return h;
    h.hit=true;h.voxel={r[0]&1023u,(r[0]>>10)&1023u,(r[0]>>20)&1023u};h.value=r[1];
    std::memcpy(&h.t,&r[2],4);
    return h;
}

class GpuSparseVoxelOctree {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::voxel_tree::rays()},"SPATIUM GPU sparse voxel octree");
    }
    bool raycast(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle values,gfx::BufferHandle rays,gfx::BufferHandle out,const GpuSvoParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>SparseVoxelOctree::kMaxLevels||!p.info[2]||
           !gpuBuffersDistinct({nodes,values,rays,out}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,nodes,size_t(p.info[2])*4)||!bufferFits(d,values,size_t(std::max(p.info[3],1u))*4)||
           !bufferFits(d,rays,size_t(p.info[0])*sizeof(GpuSvoRay))||!bufferFits(d,out,size_t(p.info[0])*16))return false;
        return set_.encode(d,0,{nodes,values,rays,out},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

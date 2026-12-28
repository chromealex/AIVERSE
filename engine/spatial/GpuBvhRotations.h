#pragma once
#include "BvhRotations.h"
#include "engine/compute/shaders/generated/box_rotations.h"
#include "GpuComputeKernel.h"

namespace nemi::spatial {

// GPU twin of optimizeBvhRotations (SPATIUM stage 45). Per pass: a depth
// kernel (each node walks its parent links to the root), then for every
// depth from deep to shallow one dispatch where each inner node of that depth
// picks and applies its best rotation with the same snapped integer areas
// (and keeps the parent links current). The result is the CPU node array bit
// for bit. Nodes: GpuBoxNode; parents: uint per node (root ~0).
struct alignas(16) GpuBvhRotationParams {
    std::array<uint32_t,4> info{};   // nodes, depth (rotate pass), 0, 0
    std::array<float,4> lo{},scale{};// BvhQuantizer
};
inline std::vector<uint32_t> bvhParents(const std::vector<GpuBoxNode>& nodes){
    std::vector<uint32_t> parent(nodes.size(),~0u);
    for(uint32_t n=0;n<nodes.size();++n)if(nodes[n].info[2]!=FloatBoxHierarchy::kLeaf){parent[nodes[n].info[2]]=n;parent[nodes[n].info[3]]=n;}
    return parent;
}

class GpuBvhRotations {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::box_rotations::depths(), compute::box_rotations::turns()},"SPATIUM GPU BVH rotations");
    }
    static GpuBvhRotationParams params(const BvhQuantizer& q,uint32_t nodeCount){
        GpuBvhRotationParams p{};p.info={nodeCount,0,0,0};
        for(int a=0;a<3;++a){p.lo[size_t(a)]=q.lo[size_t(a)];p.scale[size_t(a)]=q.scale[size_t(a)];}
        return p;
    }
    // Pass step 1: depths of all nodes; counter[1] = max depth (atomic max,
    // reset counter to zero beforehand).
    bool encodeDepths(gfx::Device& d,gfx::BufferHandle parents,gfx::BufferHandle depths,gfx::BufferHandle counter,const BvhQuantizer& q,uint32_t nodeCount){
        if(!set_.ready(d)||!d.frameSerial()||!nodeCount||!gpuBuffersDistinct({parents,depths,counter}))return false;
        const auto p=params(q,nodeCount);
        return set_.encode(d,0,{parents,depths,counter},&p,sizeof p,nodeCount);
    }
    // Pass step 2: one rotate dispatch per depth from maxDepth (counter[1]) to 0;
    // counter[0] accumulates the rotations applied.
    bool encodeRotations(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle parents,gfx::BufferHandle depths,gfx::BufferHandle counter,
                         const BvhQuantizer& q,uint32_t nodeCount,uint32_t maxDepth){
        if(!set_.ready(d)||!d.frameSerial()||!nodeCount||!gpuBuffersDistinct({nodes,parents,depths,counter}))return false;
        auto p=params(q,nodeCount);
        for(uint32_t dep=maxDepth+1;dep-->0;){
            p.info[1]=dep;
            if(!set_.encode(d,1,{nodes,parents,depths,counter},&p,sizeof p,nodeCount))return false;
        }
        return true;
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

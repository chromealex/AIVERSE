#pragma once
#include "engine/compute/shaders/generated/near_points.h"
#include "GpuComputeKernel.h"
#include "KdTree.h"

namespace nemi::spatial {

// GPU k-nearest neighbours over a KdTree<3> (SPATIUM stage 45): one thread per
// query walks the uploaded tree with the same branch-and-bound order as
// KdTree::nearestK and keeps the k smallest (distance^2, id) pairs.
// Exactness: points and queries must be integer valued with |coordinate| <=
// kGpuKnnCoordLimit, so every squared distance is an exact uint32 and equals
// the double distance KdTree computes; the (distance^2, id) order is total, so
// the GPU rows are bit-identical to KdTree::nearestK.
inline constexpr int32_t kGpuKnnCoordLimit=1<<14;
inline constexpr uint32_t kGpuKnnMaxK=32;
struct alignas(16) GpuKdNode {
    std::array<float,4> lo{},hi{};
    std::array<uint32_t,4> info{}; // first, count, left, right (~0 = leaf)
};
static_assert(sizeof(GpuKdNode)==48);
struct alignas(16) GpuKnnParams {
    std::array<uint32_t,4> info{}; // queries, k, nodes, points
};
// Output row q: k uvec2 (id, distance^2); missing slots (k > points) are (~0, ~0).
struct GpuKnnBuffers {
    gfx::BufferHandle nodes;   // GpuKdNode per tree node
    gfx::BufferHandle order;   // uint per point (KdTree::order)
    gfx::BufferHandle points;  // int4 per point id (xyz)
    gfx::BufferHandle queries; // int4 per query (xyz)
    gfx::BufferHandle out;     // queries * k * uvec2
};
struct GpuKnnPacket {
    std::vector<GpuKdNode> nodes;
    std::vector<std::array<int32_t,4>> points;
    std::vector<uint32_t> order;
};
// Packs a built tree. Returns false if a coordinate is not an integer within
// the exact range (the CPU tree is still usable; the GPU twin is not).
inline bool packGpuKnn(const KdTree<3>& tree,GpuKnnPacket& out){
    out={};
    for(uint32_t i=0;i<tree.size();++i){
        std::array<int32_t,4> q{};
        for(int a=0;a<3;++a){
            const float x=tree.point(i)[a];
            if(!(std::fabs(x)<=float(kGpuKnnCoordLimit))||std::floor(x)!=x)return false;
            q[a]=int32_t(x);
        }
        out.points.push_back(q);
    }
    for(const auto& n:tree.nodes()){
        GpuKdNode g;
        for(int a=0;a<3;++a){g.lo[a]=n.lo[a];g.hi[a]=n.hi[a];}
        g.info={n.first,n.count,n.left,n.right};
        out.nodes.push_back(g);
    }
    out.order=tree.order();
    return true;
}
// CPU reference rows in the GPU layout (KdTree::nearestK).
inline std::vector<std::array<uint32_t,2>> gpuKnnReference(const KdTree<3>& tree,
                                                         std::span<const std::array<int32_t,4>> queries,uint32_t k){
    std::vector<std::array<uint32_t,2>> rows(queries.size()*k,{~0u,~0u});
    std::vector<KdTree<3>::Neighbor> nb;
    for(size_t q=0;q<queries.size();++q){
        tree.nearestK({float(queries[q][0]),float(queries[q][1]),float(queries[q][2])},k,nb);
        for(size_t j=0;j<nb.size();++j)rows[q*k+j]={nb[j].id,uint32_t(nb[j].distanceSquared)};
    }
    return rows;
}

class GpuKdTreeKnn {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::near_points::nearest()},"SPATIUM GPU kd-tree kNN");
    }
    bool dispatch(gfx::Device& d,const GpuKnnBuffers& b,const GpuKnnParams& p){
        const uint32_t q=p.info[0],k=p.info[1],nodes=p.info[2],pts=p.info[3];
        if(!set_.ready(d)||!d.frameSerial()||!q||!k||k>kGpuKnnMaxK||!nodes||!pts)return false;
        if(!gpuBuffersDistinct({b.nodes,b.order,b.points,b.queries,b.out}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.nodes,size_t(nodes)*sizeof(GpuKdNode))||!bufferFits(d,b.order,size_t(pts)*4)||
           !bufferFits(d,b.points,size_t(pts)*16)||!bufferFits(d,b.queries,size_t(q)*16)||
           !bufferFits(d,b.out,size_t(q)*k*8))return false;
        return set_.encode(d,0,{b.nodes,b.order,b.points,b.queries,b.out},&p,sizeof p,q);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

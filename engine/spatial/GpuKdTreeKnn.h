#pragma once
#include "engine/compute/shaders/generated/near_points.h"
#include "engine/fledge/SpaceIndex.h"
#include "GpuComputeKernel.h"
#include <cmath>

namespace nemi::spatial {

// The k nearest points on the GPU: one thread per question walks the tree of fledge::pointTree and keeps the k smallest
// (distance^2, id) pairs. Points and questions must be whole numbers up to kGpuKnnCoordLimit, so every square is an exact
// uint32 and the rows are those of fledge::nearPoints to the bit.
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
    gfx::BufferHandle order;   // uint per point 
    gfx::BufferHandle points;  // int4 per point id (xyz)
    gfx::BufferHandle queries; // int4 per query (xyz)
    gfx::BufferHandle out;     // queries * k * uvec2
};
struct GpuKnnPacket {
    std::vector<GpuKdNode> nodes;
    std::vector<std::array<int32_t,4>> points;
    std::vector<uint32_t> order;
};
// False if a coordinate is not a whole number within the limit.
inline bool packGpuKnn(std::span<const fledge::SpacePoint> points,GpuKnnPacket& out){
    out={};
    for(const auto& p:points){
        std::array<int32_t,4> q{};
        for(std::size_t a=0;a<3;++a){
            if(!(std::fabs(p[a])<=double(kGpuKnnCoordLimit))||std::floor(p[a])!=p[a])return false;
            q[a]=int32_t(p[a]);
        }
        out.points.push_back(q);
    }
    const auto rows=fledge::pointTree(points);
    if(rows.empty())return false;
    const auto count=std::size_t(rows[0]);
    for(std::size_t i=0;i<count;++i){
        const double* n=&rows[1+i*10];
        GpuKdNode g;
        for(std::size_t a=0;a<3;++a){g.lo[a]=float(n[a]);g.hi[a]=float(n[3+a]);}
        for(std::size_t a=0;a<4;++a)g.info[a]=uint32_t(int32_t(n[6+a]));
        out.nodes.push_back(g);
    }
    for(std::size_t i=1+count*10;i<rows.size();++i)out.order.push_back(uint32_t(rows[i]));
    return true;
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

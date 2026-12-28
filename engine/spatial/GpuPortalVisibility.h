#pragma once
#include "engine/compute/shaders/generated/portals.h"
#include "GpuComputeKernel.h"
#include "PortalVisibility.h"

namespace nemi::spatial {

// GPU twin of PortalGraph::visibleCells (SPATIUM stage 45) for many viewers
// at once (AI sight, server-side relevance, split screen): one thread per eye
// runs the same depth-first portal walk with an explicit stack. Polygons are
// clipped in float with a small outward tolerance and every narrowed plane is
// pushed out by the same tolerance, so the GPU set is a superset of the CPU
// set (never hides a cell the CPU sees) and equal away from grazing portals.
// Limits (else the row's overflow flag is set and the host uses the CPU walk):
// <= kGpuPortalMaxCells cells, portal polygons <= 8 vertices, view <= 6
// planes, walk depth <= 16, visits <= the visit budget.
inline constexpr uint32_t kGpuPortalMaxCells=1024;
inline constexpr uint32_t kGpuPortalMaxPolygon=8;
struct alignas(16) GpuPortalEye {
    std::array<float,4> eye{};           // xyz, w unused
    std::array<uint32_t,4> info{};       // start cell, view plane count (<= 6)
    std::array<std::array<float,4>,6> planes{}; // n.xyz, d (inside: n.p + d >= 0)
};
struct alignas(16) GpuPortalParams {
    std::array<uint32_t,4> info{}; // eyes, cells, visit budget, row words (cells/32 rounded up) + 1
    std::array<float,4> tolerance{}; // clip tolerance (world units)
};
static_assert(sizeof(GpuPortalEye)==128);
// Packed graph: per cell [begin,end) into `links` (uvec4: portal, other cell,
// first vertex, vertex count), vertices float4.
struct GpuPortalGraph {
    std::vector<std::array<uint32_t,2>> cellRanges;
    std::vector<std::array<uint32_t,4>> links;
    std::vector<std::array<float,4>> vertices;
};
// Output row per eye: word 0 = flags (1 overflow), then the visible bitset.
inline uint32_t gpuPortalRowWords(uint32_t cells){return (cells+31)/32+1;}
inline bool packGpuPortalGraph(const PortalGraph& g,GpuPortalGraph& out){
    out={};
    if(g.cellCount()>kGpuPortalMaxCells)return false;
    std::vector<uint32_t> firstVertex(g.portals().size());
    for(size_t pi=0;pi<g.portals().size();++pi){
        const auto& poly=g.portals()[pi].polygon;
        if(poly.size()>kGpuPortalMaxPolygon)return false;
        firstVertex[pi]=uint32_t(out.vertices.size());
        for(const auto& v:poly)out.vertices.push_back({float(v[0]),float(v[1]),float(v[2]),0});
    }
    for(uint32_t c=0;c<g.cellCount();++c){
        const uint32_t begin=uint32_t(out.links.size());
        for(uint32_t pi:g.portalsOf(c)){
            const auto& p=g.portals()[pi];
            out.links.push_back({pi,p.a==c?p.b:p.a,firstVertex[pi],uint32_t(p.polygon.size())});
        }
        out.cellRanges.push_back({begin,uint32_t(out.links.size())});
    }
    return true;
}

class GpuPortalVisibility {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::portals::seen()},"SPATIUM GPU portal visibility");
    }
    bool dispatch(gfx::Device& d,gfx::BufferHandle eyes,gfx::BufferHandle cellRanges,gfx::BufferHandle links,
                  gfx::BufferHandle vertices,gfx::BufferHandle rows,const GpuPortalParams& p,uint32_t linkCount,uint32_t vertexCount){
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||p.info[1]>kGpuPortalMaxCells||
           p.info[3]!=gpuPortalRowWords(p.info[1])||!(p.tolerance[0]>=0))return false;
        if(!gpuBuffersDistinct({eyes,cellRanges,links,vertices,rows}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,eyes,size_t(p.info[0])*sizeof(GpuPortalEye))||!bufferFits(d,cellRanges,size_t(p.info[1])*8)||
           !bufferFits(d,links,size_t(linkCount)*16)||!bufferFits(d,vertices,size_t(vertexCount)*16)||
           !bufferFits(d,rows,size_t(p.info[0])*p.info[3]*4))return false;
        return set_.encode(d,0,{eyes,cellRanges,links,vertices,rows},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

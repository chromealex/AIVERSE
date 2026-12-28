#pragma once
#include "GpuComputeKernel.h"
#include "SphereIndex.h"
#include "engine/compute/shaders/generated/sphere_index.h"

namespace nemi::spatial {

// GPU twins of SphereIndex (SPATIUM stage 48), one thread per query, exact 64-bit squared chords:
//  - cap:     every point within the query chord, rows [count, ascending ids...] (the maxResults smallest ids,
//             count is the full count), equal to SphereIndex::cap. Cells are tested by their bounding spheres.
//  - nearest: the k (<= kGpuSphereMaxK) smallest (squared chord, id), one uvec4 per slot {id, d2 low, d2 high, 0},
//             unused slots id 0xffffffff; equal to SphereIndex::nearest. Cells are skipped once their bounding
//             sphere is farther than the current k-th point (a conservative float bound; results stay exact).
inline constexpr uint32_t kGpuSphereMaxK=32;
struct alignas(16) GpuSphereParams {
    std::array<uint32_t,4> info{};          // queries, max results (cap) or k (nearest), cells, 0
};
struct GpuSphereBuffers {
    gfx::BufferHandle cells,first,points,queries,out;
};
struct GpuSpherePacket {
    std::vector<std::array<int32_t,4>> cells;   // centre xyz, bounding radius
    std::vector<uint32_t> first;                // cellCount + 1
    std::vector<std::array<int32_t,4>> points;  // dir xyz, id (bit cast)
};
inline GpuSpherePacket packGpuSphereIndex(const SphereIndex& index){
    GpuSpherePacket p;
    for(const auto& b:index.cellBounds())p.cells.push_back({b.centre[0],b.centre[1],b.centre[2],b.radius});
    p.first=index.cellFirst();
    for(const auto& pt:index.points())p.points.push_back({pt.dir[0],pt.dir[1],pt.dir[2],int32_t(pt.id)});
    return p;
}

class GpuSphereIndex {
    GpuKernelSet set_;
    bool check(gfx::Device& d,const GpuSphereBuffers& b,const GpuSphereParams& p,size_t outBytes){
        using gpu_query_detail::bufferFits;
        return set_.ready(d)&&d.frameSerial()&&p.info[0]&&p.info[1]&&p.info[2]&&
               gpuBuffersDistinct({b.cells,b.first,b.points,b.queries,b.out})&&
               bufferFits(d,b.cells,size_t(p.info[2])*16)&&bufferFits(d,b.first,(size_t(p.info[2])+1)*4)&&
               bufferFits(d,b.queries,size_t(p.info[0])*16)&&bufferFits(d,b.out,outBytes);
    }
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,5);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::sphere_index::within(),compute::sphere_index::nearest()},
                               "SPATIUM GPU sphere index");
    }
    // queries: int4 (q xyz raw, chord raw); out: queries*(maxResults+1) uints.
    bool cap(gfx::Device& d,const GpuSphereBuffers& b,const GpuSphereParams& p){
        if(p.info[1]>4096||!check(d,b,p,size_t(p.info[0])*(p.info[1]+1)*4))return false;
        return set_.encode(d,0,{b.cells,b.first,b.points,b.queries,b.out},&p,sizeof p,p.info[0]);
    }
    // queries: int4 (q xyz raw, unused); out: queries*k uvec4.
    bool nearest(gfx::Device& d,const GpuSphereBuffers& b,const GpuSphereParams& p){
        if(p.info[1]>kGpuSphereMaxK||!check(d,b,p,size_t(p.info[0])*p.info[1]*16))return false;
        return set_.encode(d,1,{b.cells,b.first,b.points,b.queries,b.out},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

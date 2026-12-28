#pragma once
#include "GridFields.h"
#include "GridVolume.h"
#include "engine/compute/shaders/generated/cell_fields.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <optional>

namespace nemi::lib {

// GPU twins of the exact grid fields (Vulkan, GLES 3.1, Metal), bit-identical to
// the CPU references:
//  - gridSquaredDistance / gridSignedSquaredDistance: the same separable lower
//    envelope, one thread per row, then one thread per column. Every finite
//    value is at most 2 * 4096^2, so the line transform runs in exact 32-bit
//    integers; the boundary division is the CPU's ceiling division.
//  - gridPropagate: the same Jacobi passes (max of attenuated neighbours). The
//    CPU stops early when a pass changes nothing; further passes are then the
//    identity, so running all passes gives the same field.
//  - volumeDistance, volumeFloodFill, volumeComponents (and gridComponents, a
//    volume of depth 1): BFS hop distance and component labels are unique
//    (shortest hop count; the CPU labels a component with its smallest cell
//    index), so min-relaxation passes until nothing changes reproduce them.
// GPU-TWIN: exempt — gridWatershed: its key (bottleneck, hops, label) is not
// monotone under extension (a smaller bottleneck can carry more hops), so only
// the priority order of the CPU flood defines the result; an exact parallel
// version needs one round per distinct key. It stays on the CPU.

struct alignas(16) GpuGridParams {
    std::array<uint32_t,4> info{};   // width, height, depth / invert / loss, connectivity
    std::array<uint32_t,4> extra{};  // volume: connectivity, mode, pass, seed count
};

// Buffers are uint32 per cell for masks/seeds/sources (0 / nonzero), int32 for
// distances and labels, int64 for squared distances.
class GpuGridFields {
    spatial::GpuKernelSet set_;
    enum K {EdtRows,EdtCols,Signed,PropInit,Prop,VolInit,VolSeeds,Vol};
public:
    static bool supported(const gfx::Device& d){return spatial::gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d, {compute::cell_fields::rowDistances(), compute::cell_fields::columnDistances(), compute::cell_fields::joinSides(),
             compute::cell_fields::spreadBegin(), compute::cell_fields::spread(), compute::cell_fields::volumeBegin(),
             compute::cell_fields::volumePlant(), compute::cell_fields::volumeStep()}, "GPU grid fields");
    }
    bool ready(const gfx::Device& d)const{return set_.ready(d);}
    // Squared distance to the nearest seed (invert: to the nearest non-seed).
    // sites/starts: int scratch of width*height each; mid: int per cell; out: int64 per cell.
    bool squaredDistance(gfx::Device& d,uint32_t w,uint32_t h,gfx::BufferHandle seeds,gfx::BufferHandle sites,gfx::BufferHandle starts,
                         gfx::BufferHandle mid,gfx::BufferHandle out,bool invert=false){
        if(!validGrid(w,h,size_t(w)*h)||!spatial::gpuBuffersDistinct({seeds,sites,starts,mid,out}))return false;
        GpuGridParams p{};p.info={w,h,invert?1u:0u,0};
        return set_.encode(d,EdtRows,{seeds,sites,starts,mid},&p,sizeof p,h)&&
               set_.encode(d,EdtCols,{mid,sites,starts,out},&p,sizeof p,w);
    }
    // Signed: outside = distance to the mask, inside = minus the distance to the
    // complement. `outside` receives the result; `inside` is int64 scratch.
    bool signedSquaredDistance(gfx::Device& d,uint32_t w,uint32_t h,gfx::BufferHandle mask,gfx::BufferHandle sites,gfx::BufferHandle starts,
                               gfx::BufferHandle mid,gfx::BufferHandle inside,gfx::BufferHandle outside){
        if(!spatial::gpuBuffersDistinct({mask,sites,starts,mid,inside,outside}))return false;
        GpuGridParams p{};p.info={w*h,0,0,0};
        return squaredDistance(d,w,h,mask,sites,starts,mid,outside,false)&&
               squaredDistance(d,w,h,mask,sites,starts,mid,inside,true)&&
               set_.encode(d,Signed,{mask,inside,outside},&p,sizeof p,w*h);
    }
    // gridPropagate: result in `a` when iterations is even, else in `b`
    // (gpuPropagateResultInB). iterations <= 256 as on the CPU.
    bool propagate(gfx::Device& d,uint32_t w,uint32_t h,gfx::BufferHandle passable,gfx::BufferHandle source,gfx::BufferHandle a,gfx::BufferHandle b,
                   uint32_t loss,uint32_t iterations,GridConnectivity mode=GridConnectivity::Four){
        if(!validGrid(w,h,size_t(w)*h)||iterations>256||!spatial::gpuBuffersDistinct({passable,source,a,b}))return false;
        GpuGridParams p{};p.info={w,h,loss,mode==GridConnectivity::Eight?1u:0u};
        if(!set_.encode(d,PropInit,{passable,source,a},&p,sizeof p,w*h))return false;
        for(uint32_t pass=0;pass<iterations;++pass)
            if(!set_.encode(d,Prop,{passable,pass%2?b:a,pass%2?a:b},&p,sizeof p,w*h))return false;
        return true;
    }
    static bool propagateResultInB(uint32_t iterations){return iterations%2==1;}
    // Volume relaxation. labels=false: distance from seeds (int32 seed indices,
    // validated by the caller: each < cells); labels=true: component labels.
    // Call begin once, then step(pass) in order; pass p reads buffer p%2 and
    // writes the other, and sets flags[p] when anything changed.
    bool volumeBegin(gfx::Device& d,GridVolume g,gfx::BufferHandle mask,gfx::BufferHandle seeds,uint32_t seedCount,gfx::BufferHandle a,bool labels){
        if(!g.valid(g.width*g.height*g.depth))return false;
        GpuGridParams p{};p.info={uint32_t(g.width),uint32_t(g.height),uint32_t(g.depth),0};p.extra={0,labels?1u:0u,0,seedCount};
        const uint32_t n=uint32_t(g.width*g.height*g.depth);
        if(!set_.encode(d,VolInit,{mask,a},&p,sizeof p,n))return false;
        return labels||!seedCount||set_.encode(d,VolSeeds,{mask,seeds,a},&p,sizeof p,seedCount);
    }
    bool volumeStep(gfx::Device& d,GridVolume g,VolumeConnectivity mode,bool labels,uint32_t pass,gfx::BufferHandle mask,
                    gfx::BufferHandle a,gfx::BufferHandle b,gfx::BufferHandle flags){
        GpuGridParams p{};p.info={uint32_t(g.width),uint32_t(g.height),uint32_t(g.depth),0};
        p.extra={uint32_t(mode),labels?1u:0u,pass,0};
        const uint32_t n=uint32_t(g.width*g.height*g.depth);
        return set_.encode(d,Vol,{mask,pass%2?b:a,pass%2?a:b,flags},&p,sizeof p,n);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

// Host decode of the int64 squared-distance buffer (already in CPU layout).
inline std::vector<int64_t> gpuGridDistanceDecode(std::span<const int64_t> raw){return {raw.begin(),raw.end()};}
// volumeFloodFill from a GPU distance field: the cells with a distance, ascending.
inline std::vector<size_t> gpuVolumeFloodCells(std::span<const int32_t> distance){
    std::vector<size_t> out;for(size_t i=0;i<distance.size();++i)if(distance[i]>=0)out.push_back(i);return out;
}

} // namespace nemi::lib

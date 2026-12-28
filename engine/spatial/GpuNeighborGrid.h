#pragma once
#include "engine/compute/shaders/generated/neighbour_grid.h"
#include "GpuRadixSort.h"
#include "NeighborDistance.h"
#include <bit>
#include <cstdlib>
#include <map>
#include <vector>

namespace nemi::spatial {

// GPU fixed-radius neighbour lists over integer points (SPATIUM stage 40f).
// Build: hash each point to a clamped uniform cell, stable radix sort of
// (cell, index), per-cell [begin,end) ranges, then one thread per point walks
// the 27 surrounding cells in z,y,x order. Integer coordinates and a per-axis
// pre-check keep the squared distance exact in 32 bits, so the GPU and the CPU
// reference below agree bit for bit, including truncation order.
//
// Output row i (stride maxNeighbors+1): [count, n0, n1, ...]. `count` is the
// full neighbour count; the first maxNeighbors indices follow, unused slots 0.
struct alignas(16) GpuNeighborParams {
    std::array<int32_t,4> origin{};       // xyz origin, w = mode (0 clamped grid, 1 hashed unbounded)
    std::array<uint32_t,4> dims{};        // clamped: cell counts xyz, w = total; hashed: {table,1,1,table}, table = 2^k
    std::array<uint32_t,4> info{};        // count, cellSize, radius, maxNeighbors
};
static_assert(sizeof(GpuNeighborParams)==48);
struct GpuNeighborBuffers {
    gfx::BufferHandle points;              // int4 per point (xyz, w unused)
    gfx::BufferHandle pairsA,pairsB;       // uint2 per point
    gfx::BufferHandle radixScratch;        // gpuRadixScratchBytes(count)
    gfx::BufferHandle ranges;              // uint2 per cell
    gfx::BufferHandle neighbors;           // count*(maxNeighbors+1) uints
};
inline constexpr int32_t kGpuNeighborMaxRadius=32767;
inline constexpr uint32_t kGpuNeighborMaxCells=kMaxGpuQueryEntries;
inline constexpr int32_t kGpuNeighborCoordLimit=1<<30;
inline bool validGpuNeighborParams(const GpuNeighborParams& p){
    if(p.origin[3]!=0&&p.origin[3]!=1)return false;
    if(p.origin[3]==1&&(p.dims[1]!=1||p.dims[2]!=1||!p.dims[0]||(p.dims[0]&(p.dims[0]-1))))return false;
    const uint64_t cells=uint64_t(p.dims[0])*p.dims[1]*p.dims[2];
    return p.info[0]&&p.info[0]<=kMaxGpuQueryEntries&&p.info[2]&&p.info[2]<=uint32_t(kGpuNeighborMaxRadius)&&
           p.info[1]>=p.info[2]&&p.info[1]<=uint32_t(kGpuNeighborCoordLimit)&&p.dims[0]&&p.dims[1]&&p.dims[2]&&
           cells<=kGpuNeighborMaxCells&&p.dims[3]==cells&&p.info[3]<=4096&&
           uint64_t(p.info[0])*(p.info[3]+1)<=0xffffffffull&&
           std::abs(int64_t(p.origin[0]))<=kGpuNeighborCoordLimit&&std::abs(int64_t(p.origin[1]))<=kGpuNeighborCoordLimit&&
           std::abs(int64_t(p.origin[2]))<=kGpuNeighborCoordLimit;
}
inline uint32_t gpuNeighborKeyBits(const GpuNeighborParams& p){
    uint32_t bits=0;while(bits<32&&(uint64_t(1)<<bits)<p.dims[3])++bits;
    return (std::max<uint32_t>(bits,4)+3u)/4u*4u;
}
// Points must lie within +-2^30 on every axis.
// nearest=true: each row keeps the maxNeighbors (<= kGpuNeighborMaxNearest)
// closest neighbours sorted by (squared distance, index); count stays the
// full number within the radius.
inline constexpr uint32_t kGpuNeighborMaxNearest=16;
// Owned by the caller. Scratch is derived, never part of a solver snapshot.
struct GpuNeighborScratch {
    std::vector<uint32_t> offsets, ids;
    neighbor_detail::Axes axes;
    std::vector<std::pair<uint32_t,uint32_t>> row;
    GpuNeighborScratch() = default;
    GpuNeighborScratch(const GpuNeighborScratch&) {}
    GpuNeighborScratch& operator=(const GpuNeighborScratch&) { return *this; }
    GpuNeighborScratch(GpuNeighborScratch&&) = default;
    GpuNeighborScratch& operator=(GpuNeighborScratch&&) = default;
};
inline void gpuNeighborReferenceInto(const std::vector<neighbor_detail::Point>& points,
        const GpuNeighborParams& p, std::vector<uint32_t>& out, GpuNeighborScratch& scratch,
        bool nearest=false, simd::SimdBackend backend=simd::SimdBackend::Auto) {
    if(!validGpuNeighborParams(p)||points.size()!=p.info[0]||(nearest&&p.info[3]>kGpuNeighborMaxNearest)){
        out.clear();
        return;
    }
    auto& row=scratch.row;
    row.clear();
    auto flush=[&](uint32_t i){
        const uint32_t stride=p.info[3]+1;
        if(!nearest)return;
        std::sort(row.begin(),row.end());
        for(uint32_t k=0;k<row.size()&&k<p.info[3];++k)out[size_t(i)*stride+1+k]=row[k].second;
        out[size_t(i)*stride]=uint32_t(row.size());
        row.clear();
    };
    const uint32_t stride=p.info[3]+1;
    out.assign(size_t(p.info[0])*stride,0);
    const uint32_t r=p.info[2];
    auto consider=[&](uint32_t i,uint32_t j){
        if(i==j)return;
        uint32_t sum=0;
        for(int k=0;k<3;++k){
            const auto delta=uint32_t(points[i][k])-uint32_t(points[j][k]);
            sum+=delta*delta;
        }
        if(sum>r*r)return;
        if(nearest){row.emplace_back(sum,j);return;}
        auto* dst=out.data()+size_t(i)*stride;
        if(++dst[0]<=p.info[3])dst[dst[0]]=j;
    };
    if(p.origin[3]==1){
        // Unbounded cells; iteration order = neighbour cell (z,y,x) then index.
        auto fdiv=[&](int32_t v){const int32_t s=int32_t(p.info[1]);return v>=0?v/s:-((-v+s-1)/s);};
        std::map<std::array<int32_t,3>,std::vector<uint32_t>> cells;
        for(uint32_t i=0;i<p.info[0];++i)cells[{fdiv(points[i][0]),fdiv(points[i][1]),fdiv(points[i][2])}].push_back(i);
        for(uint32_t i=0;i<p.info[0];++i){
            const std::array<int32_t,3> c{fdiv(points[i][0]),fdiv(points[i][1]),fdiv(points[i][2])};
            for(int z=-1;z<=1;++z)for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x){
                const auto it=cells.find({c[0]+x,c[1]+y,c[2]+z});
                if(it==cells.end())continue;
                for(uint32_t j:it->second)if(neighbor_detail::inside(points[i],points[j],r))consider(i,j);
            }
            flush(i);
        }
        return;
    }
    using simd::SimdBackend;
    backend=simd::simdResolve(backend);
    auto cellOf=[&](const neighbor_detail::Point& q,int axis){
        const int64_t d=int64_t(q[axis])-p.origin[axis];
        return d<0?0u:std::min<uint32_t>(uint32_t(d)/p.info[1],p.dims[axis]-1);
    };
    auto key=[&](const neighbor_detail::Point& q){
        return cellOf(q,0)+p.dims[0]*(cellOf(q,1)+p.dims[1]*cellOf(q,2));
    };
    auto& offsets=scratch.offsets;
    auto& ids=scratch.ids;
    auto& axes=scratch.axes;
    offsets.assign(size_t(p.dims[3])+1,0);
    ids.resize(points.size());
    if(backend!=SimdBackend::Scalar)for(auto& axis:axes)axis.resize(points.size());
    // SIMD: exempt — histogram scatter, dependent prefix sums and stable reverse scatter.
    for(const auto& q:points)++offsets[key(q)];
    for(size_t k=1;k<offsets.size();++k)offsets[k]+=offsets[k-1];
    for(uint32_t i=p.info[0];i>0;--i){
        const auto& q=points[i-1];
        const uint32_t slot=--offsets[key(q)];
        ids[slot]=i-1;
        if(backend!=SimdBackend::Scalar)for(int k=0;k<3;++k)axes[k][slot]=q[k];
    }
    for(uint32_t i=0;i<p.info[0];++i){
        const auto& q=points[i];
        const uint32_t cx=cellOf(q,0),cy=cellOf(q,1),cz=cellOf(q,2);
        // All x cells in this row form one contiguous ordered candidate span.
        for(uint32_t z=cz?cz-1:0;z<=std::min(cz+1,p.dims[2]-1);++z)
        for(uint32_t y=cy?cy-1:0;y<=std::min(cy+1,p.dims[1]-1);++y){
            const auto base=p.dims[0]*(y+p.dims[1]*z);
            uint32_t pos=offsets[base+(cx?cx-1:0)];
            const auto end=offsets[base+std::min(cx+2,p.dims[0])];
            // SIMD: exempt — compact surviving indices in the exact GPU traversal order.
            [[maybe_unused]] auto emit=[&](unsigned mask){
                while(mask){
                    consider(i,ids[pos+std::countr_zero(mask)]);
                    mask&=mask-1;
                }
            };
#if defined(NEMI_SIMD_AVX2)
            if(backend==SimdBackend::Avx2)
                for(;end-pos>=8;pos+=8)emit(neighbor_detail::cube8(q,axes,pos,r));
#endif
#if defined(NEMI_SIMD_SSE2) || defined(NEMI_SIMD_NEON) || defined(NEMI_SIMD_WASM128)
            if(backend!=SimdBackend::Scalar)
                for(;end-pos>=4;pos+=4)emit(neighbor_detail::cube4(q,axes,pos,r));
#endif
            for(;pos<end;++pos)
                if(neighbor_detail::inside(q,points[ids[pos]],r))consider(i,ids[pos]);
        }
        flush(i);
    }
}

inline std::vector<uint32_t> gpuNeighborReference(const std::vector<neighbor_detail::Point>& points,
                                                  const GpuNeighborParams& p,bool nearest=false){
    GpuNeighborScratch scratch;
    std::vector<uint32_t> out;
    gpuNeighborReferenceInto(points,p,out,scratch,nearest);
    return out;
}

namespace gpu_neighbor_detail {
enum class Pass:uint32_t{Hash,Clear,Ranges,Query,Nearest,Total};
} // namespace gpu_neighbor_detail

class GpuNeighborGrid {
    using Pass=gpu_neighbor_detail::Pass;
    std::array<gfx::ComputeHandle,size_t(Pass::Total)> kernels_{};
    GpuRadixSort radix_;
    gfx::Device* owner_=nullptr;
    bool encode(gfx::Device& d,Pass pass,std::initializer_list<gfx::BufferHandle> buffers,
                const GpuNeighborParams& p,uint32_t threads){
        if(!d.beginCompute(kernels_[size_t(pass)]))return false;
        uint32_t slot=0;for(auto h:buffers)d.setComputeBuffer(slot++,h);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(threads);d.endCompute();return ok;
    }
public:
    GpuNeighborGrid()=default;
    GpuNeighborGrid(const GpuNeighborGrid&)=delete;
    GpuNeighborGrid& operator=(const GpuNeighborGrid&)=delete;
    static bool supported(const gfx::Device& d){
        if(!GpuRadixSort::supported(d))return false;
        return d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0);
    }
    bool initialize(gfx::Device& d){
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(owner_==&d&&kernels_.back().valid())return true;
        owner_=&d;
        if(!radix_.initialize(d)){shutdown(d);return false;}
        const compute::Kernel kernels[]={compute::neighbour_grid::keys(),
            compute::neighbour_grid::clear(),
            compute::neighbour_grid::findRanges(),
            compute::neighbour_grid::neighbours(),
            compute::neighbour_grid::nearest()};
        static_assert(std::size(kernels)==size_t(Pass::Total));
        for(size_t i=0;i<kernels_.size();++i){
            kernels_[i]=gpu_query_detail::createKernel(d,kernels[i],"SPATIUM GPU neighbour grid");
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    // Encodes the whole build + query (no completion). Points must lie within
    // +-2^30 on every axis. False: nothing usable was written.
    // nearest=true: rows hold the maxNeighbors (<= 16) closest, sorted by
    // (squared distance, index), as gpuNeighborReference(...,true).
    bool build(gfx::Device& d,const GpuNeighborBuffers& b,const GpuNeighborParams& p,bool nearest=false){
        if(owner_!=&d||!validGpuNeighborParams(p)||!d.frameSerial()||(nearest&&(!p.info[3]||p.info[3]>kGpuNeighborMaxNearest)))return false;
        for(auto k:kernels_)if(!k.valid())return false;
        const uint32_t n=p.info[0];
        const gfx::BufferHandle all[]={b.points,b.pairsA,b.pairsB,b.radixScratch,b.ranges,b.neighbors};
        for(size_t i=0;i<6;++i)for(size_t j=i+1;j<6;++j)if(all[i]==all[j])return false;
        if(!gpu_query_detail::bufferFits(d,b.points,size_t(n)*16)||
           !gpu_query_detail::bufferFits(d,b.ranges,size_t(p.dims[3])*8)||
           !gpu_query_detail::bufferFits(d,b.neighbors,size_t(n)*(p.info[3]+1)*4))return false;
        if(!encode(d,Pass::Hash,{b.points,b.pairsA},p,n))return false;
        gfx::BufferHandle sorted;
        if(!radix_.sort(d,b.pairsA,b.pairsB,b.radixScratch,n,gpuNeighborKeyBits(p),sorted))return false;
        if(!encode(d,Pass::Clear,{b.ranges},p,p.dims[3]))return false;
        if(!encode(d,Pass::Ranges,{sorted,b.ranges},p,n))return false;
        return encode(d,nearest?Pass::Nearest:Pass::Query,{b.points,sorted,b.ranges,b.neighbors},p,n);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        radix_.shutdown(d);
        owner_=nullptr;
    }
};

} // namespace nemi::spatial

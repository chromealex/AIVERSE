#pragma once
#include "GpuRadixSort.h"
#include <cstdlib>
#include <vector>

namespace aiverse::spatial {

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
    std::array<int32_t,4> origin{};       // xyz origin, w unused
    std::array<uint32_t,4> dims{};        // cell counts xyz, w = total cells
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
inline std::vector<uint32_t> gpuNeighborReference(const std::vector<std::array<int32_t,4>>& points,
                                                  const GpuNeighborParams& p){
    std::vector<uint32_t> out;
    if(!validGpuNeighborParams(p)||points.size()!=p.info[0])return out;
    const uint32_t stride=p.info[3]+1;
    out.assign(size_t(p.info[0])*stride,0);
    auto cellOf=[&](const std::array<int32_t,4>& q,int axis){
        const int32_t d=q[axis]-p.origin[axis];
        return d<0?0u:std::min<uint32_t>(uint32_t(d)/p.info[1],p.dims[axis]-1);
    };
    std::vector<std::vector<uint32_t>> cells(p.dims[3]);
    for(uint32_t i=0;i<p.info[0];++i)
        cells[cellOf(points[i],0)+p.dims[0]*(cellOf(points[i],1)+p.dims[1]*cellOf(points[i],2))].push_back(i);
    const uint32_t r=p.info[2];
    for(uint32_t i=0;i<p.info[0];++i){
        uint32_t n=0,c[3];
        for(int a=0;a<3;++a)c[a]=cellOf(points[i],a);
        for(uint32_t z=c[2]?c[2]-1:0;z<=std::min(c[2]+1,p.dims[2]-1);++z)
        for(uint32_t y=c[1]?c[1]-1:0;y<=std::min(c[1]+1,p.dims[1]-1);++y)
        for(uint32_t x=c[0]?c[0]-1:0;x<=std::min(c[0]+1,p.dims[0]-1);++x)
            for(uint32_t j:cells[x+p.dims[0]*(y+p.dims[1]*z)]){
                if(j==i)continue;
                uint32_t sum=0;bool near=true;
                for(int a=0;a<3;++a){
                    const uint32_t dd=uint32_t(std::abs(points[i][a]-points[j][a]));
                    if(dd>r){near=false;break;}
                    sum+=dd*dd;
                }
                if(!near||sum>r*r)continue;
                if(n<p.info[3])out[size_t(i)*stride+1+n]=j;
                ++n;
            }
        out[size_t(i)*stride]=n;
    }
    return out;
}

namespace gpu_neighbor_detail {
enum class Pass:uint32_t{Hash,Clear,Ranges,Query,Total};
inline constexpr char kCell[]=R"S(
uint axisCell(int v,int o,uint dim){
    int d=v-o;
    return d<0?0u:min(uint(d)/p.info.y,dim-1u);
}
)S";
inline constexpr char kHashBody[]=R"S(
    if(i>=p.info.x)return;
    ivec4 q=points[i];
    uint key=axisCell(q.x,p.origin.x,p.dims.x)+p.dims.x*(axisCell(q.y,p.origin.y,p.dims.y)+p.dims.y*axisCell(q.z,p.origin.z,p.dims.z));
    pairs[i]=uvec2(key,i);
)S";
inline constexpr char kClearBody[]=R"S(
    if(i>=p.dims.w)return;
    ranges[i]=uvec2(0u,0u);
)S";
inline constexpr char kRangesBody[]=R"S(
    if(i>=p.info.x)return;
    uint k=pairs[i].x;
    if(i==0u||pairs[i-1u].x!=k)ranges[k].x=i;
    if(i+1u==p.info.x||pairs[i+1u].x!=k)ranges[k].y=i+1u;
)S";
inline constexpr char kQueryBody[]=R"S(
    if(i>=p.info.x)return;
    ivec4 q=points[i];
    uint cx=axisCell(q.x,p.origin.x,p.dims.x),cy=axisCell(q.y,p.origin.y,p.dims.y),cz=axisCell(q.z,p.origin.z,p.dims.z);
    uint r=p.info.z,stride=p.info.w+1u,n=0u;
    uint z1=min(cz+1u,p.dims.z-1u),y1=min(cy+1u,p.dims.y-1u),x1=min(cx+1u,p.dims.x-1u);
    for(uint z=cz>0u?cz-1u:0u;z<=z1;++z)
    for(uint y=cy>0u?cy-1u:0u;y<=y1;++y)
    for(uint x=cx>0u?cx-1u:0u;x<=x1;++x){
        uvec2 range=ranges[x+p.dims.x*(y+p.dims.y*z)];
        for(uint s=range.x;s<range.y;++s){
            uint j=pairs[s].y;
            if(j==i)continue;
            ivec4 o=points[j];
            uint dx=uint(abs(q.x-o.x)),dy=uint(abs(q.y-o.y)),dz=uint(abs(q.z-o.z));
            if(dx>r||dy>r||dz>r)continue;
            if(dx*dx+dy*dy+dz*dz>r*r)continue;
            if(n<p.info.w)outRows[i*stride+1u+n]=j;
            n+=1u;
        }
    }
    for(uint k=min(n,p.info.w);k<p.info.w;++k)outRows[i*stride+1u+k]=0u;
    outRows[i*stride]=n;
)S";
inline std::string source(Pass pass,bool metal){
    const char* body=pass==Pass::Hash?kHashBody:pass==Pass::Clear?kClearBody:pass==Pass::Ranges?kRangesBody:kQueryBody;
    std::string s;
    if(metal){
        s=R"S(#include <metal_stdlib>
using namespace metal;
#define uvec2 uint2
#define uvec4 uint4
#define ivec4 int4
struct Params { int4 origin; uint4 dims,info; };
)S";
        s+=gpu_radix_detail::replaceAll(kCell,"p.info.y","cellSize");
        s+="kernel void cs_main(";
        switch(pass){
        case Pass::Hash:s+="device const int4* points [[buffer(0)]],device uint2* pairs [[buffer(1)]],";break;
        case Pass::Clear:s+="device uint2* ranges [[buffer(0)]],";break;
        case Pass::Ranges:s+="device const uint2* pairs [[buffer(0)]],device uint* rangeWords [[buffer(1)]],";break;
        default:s+="device const int4* points [[buffer(0)]],device const uint2* pairs [[buffer(1)]],device const uint2* ranges [[buffer(2)]],device uint* outRows [[buffer(3)]],";break;
        }
        s+="constant Params& p [[buffer(8)]],uint i [[thread_position_in_grid]]){\n    uint cellSize=p.info.y;\n";
        std::string b=body;
        if(pass==Pass::Ranges){
            b=gpu_radix_detail::replaceAll(b,"ranges[k].x","rangeWords[k*2u]");
            b=gpu_radix_detail::replaceAll(b,"ranges[k].y","rangeWords[k*2u+1u]");
        }
        // Metal has no uint(abs(int)) overload ambiguity issues, but abs of
        // INT_MIN differences cannot occur: coordinates are within +-2^30.
        s+=b;
        s=gpu_radix_detail::replaceAll(s,"axisCell(q.","axisCell(cellSize,q.");
        s=gpu_radix_detail::replaceAll(s,"uint axisCell(int v","uint axisCell(uint cellSize,int v");
    }else{
        s=R"S(#version 450
layout(local_size_x=64) in;
struct Params { ivec4 origin; uvec4 dims,info; };
layout(std140,binding=8) uniform NeighborUniforms { Params p; };
)S";
        switch(pass){
        case Pass::Hash:s+="layout(std430,binding=0) readonly buffer P{ivec4 points[];};\nlayout(std430,binding=1) writeonly buffer K{uvec2 pairs[];};\n";break;
        case Pass::Clear:s+="layout(std430,binding=0) writeonly buffer R{uvec2 ranges[];};\n";break;
        case Pass::Ranges:s+="layout(std430,binding=0) readonly buffer K{uvec2 pairs[];};\nlayout(std430,binding=1) writeonly buffer R{uint rangeWords[];};\n";break;
        default:s+="layout(std430,binding=0) readonly buffer P{ivec4 points[];};\nlayout(std430,binding=1) readonly buffer K{uvec2 pairs[];};\nlayout(std430,binding=2) readonly buffer R{uvec2 ranges[];};\nlayout(std430,binding=3) writeonly buffer O{uint outRows[];};\n";break;
        }
        s+=kCell;
        s+="void main(){\n    uint i=gl_GlobalInvocationID.x;\n";
        std::string b=body;
        if(pass==Pass::Ranges){
            b=gpu_radix_detail::replaceAll(b,"ranges[k].x","rangeWords[k*2u]");
            b=gpu_radix_detail::replaceAll(b,"ranges[k].y","rangeWords[k*2u+1u]");
        }
        s+=b;
    }
    s+="}\n";
    return s;
}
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
        constexpr uint32_t masks[]={3u,1u,3u,15u};
        for(size_t i=0;i<kernels_.size();++i){
            const auto m=gpu_neighbor_detail::source(Pass(i),true),g=gpu_neighbor_detail::source(Pass(i),false);
            kernels_[i]=gpu_query_detail::createKernel(d,m.c_str(),g.c_str(),"SPATIUM GPU neighbour grid",masks[i]);
            if(!kernels_[i].valid()){shutdown(d);return false;}
        }
        return true;
    }
    // Encodes the whole build + query (no completion). Points must lie within
    // +-2^30 on every axis. False: nothing usable was written.
    bool build(gfx::Device& d,const GpuNeighborBuffers& b,const GpuNeighborParams& p){
        if(owner_!=&d||!validGpuNeighborParams(p)||!d.frameSerial())return false;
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
        return encode(d,Pass::Query,{b.points,sorted,b.ranges,b.neighbors},p,n);
    }
    void shutdown(gfx::Device& d){
        if(owner_!=&d)return;
        for(auto& k:kernels_){if(k.valid())d.destroyCompute(k);k={};}
        radix_.shutdown(d);
        owner_=nullptr;
    }
};

} // namespace aiverse::spatial

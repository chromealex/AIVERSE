#pragma once
#include "GpuGridTypes.h"
#include "GpuQuery.h"

namespace aiverse::spatial {
namespace gpu_grid_detail {

inline constexpr char kBlockPredicate[]=R"S(
struct GridBlock { Bounds bounds; uvec4 info; };
struct GridEntry { Bounds bounds; uvec4 info; };
bool blockVisible(GridBlock b, Params p) {
    if(b.info.z!=0u || !validBounds(b.bounds))return true;
    if(p.info.y==0u)return queryVisible(b.bounds,p);
    for(uint i=0u;i<p.info.z;++i) {
        vec4 n=p.planes[i];
        vec4 lo=b.bounds.lo,hi=b.bounds.hi;
        float x=n.x*(n.x>=0.0f?hi.x:lo.x);
        float y=n.y*(n.y>=0.0f?hi.y:lo.y);
        float z=n.z*(n.z>=0.0f?hi.z:lo.z);
        float mx=abs(n.x)*max(abs(lo.x),abs(hi.x));
        float my=abs(n.y)*max(abs(lo.y),abs(hi.y));
        float mz=abs(n.z)*max(abs(lo.z),abs(hi.z));
        float margin=(mx+my+mz+abs(n.w))*8e-6f+4e-6f;
        if(((x+y)+z)+n.w < -margin)return false;
    }
    return true;
}
bool validRange(GridBlock b, uint count) {
    return b.info.y>0u && b.info.y<=64u && b.info.x<=count &&
           b.info.y<=count-b.info.x && b.info.z<=1u;
}
)S";

inline std::string metalSource() {
    return std::string(R"S(#include <metal_stdlib>
using namespace metal;
#define vec4 float4
#define uvec4 uint4
#define floatBitsToUint as_type<uint>
struct Bounds { float4 lo,hi; };
struct Params { float4 lo,hi; float4 planes[6]; uint4 info; };
)S")+gpu_query_detail::kPredicate+kBlockPredicate+R"S(
struct GridParams { Params query; uint4 grid; };
kernel void cs_main(device const GridBlock* blocks [[buffer(0)]],
                    device const GridEntry* entries [[buffer(1)]],
                    device uint* indices [[buffer(2)]],
                    device atomic_uint* counters [[buffer(3)]],
                    constant GridParams& args [[buffer(8)]],
                    uint i [[thread_position_in_grid]]) {
    if(i>=args.grid.x)return;
    const Params p=args.query;
    const GridBlock b=blocks[i];
    if(!validRange(b,p.info.x)){
        atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);return;
    }
    if(!blockVisible(b,p))return;
    atomic_fetch_add_explicit(counters+3,b.info.y,memory_order_relaxed);
    for(uint j=0u;j<b.info.y;++j) {
        const GridEntry e=entries[b.info.x+j];
        if(e.info.x>=p.info.x){
            atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);continue;
        }
        if(!validBounds(e.bounds))
            atomic_fetch_add_explicit(counters+1,1u,memory_order_relaxed);
        else if(!queryVisible(e.bounds,p))continue;
        uint at=atomic_fetch_add_explicit(counters,1u,memory_order_relaxed);
        if(at<p.info.x)indices[at]=e.info.x;
        else atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);
    }
}
)S";
}

inline std::string glslSource() {
    return std::string(R"S(#version 450
layout(local_size_x=64) in;
struct Bounds { vec4 lo,hi; };
struct Params { vec4 lo,hi; vec4 planes[6]; uvec4 info; };
)S")+gpu_query_detail::kPredicate+kBlockPredicate+R"S(
layout(std430,binding=0) readonly buffer Blocks { GridBlock blocks[]; };
layout(std430,binding=1) readonly buffer Entries { GridEntry entries[]; };
layout(std430,binding=2) writeonly buffer Indices { uint indices[]; };
layout(std430,binding=3) buffer Counters { uint counters[]; };
layout(std140,binding=8) uniform GridParams { Params p; uvec4 grid; };
void main() {
    uint i=gl_GlobalInvocationID.x;
    if(i>=grid.x)return;
    GridBlock b=blocks[i];
    if(!validRange(b,p.info.x)){atomicOr(counters[2],1u);return;}
    if(!blockVisible(b,p))return;
    atomicAdd(counters[3],b.info.y);
    for(uint j=0u;j<b.info.y;++j) {
        GridEntry e=entries[b.info.x+j];
        if(e.info.x>=p.info.x){atomicOr(counters[2],1u);continue;}
        if(!validBounds(e.bounds))atomicAdd(counters[1],1u);
        else if(!queryVisible(e.bounds,p))continue;
        uint at=atomicAdd(counters[0],1u);
        if(at<p.info.x)indices[at]=e.info.x;
        else atomicOr(counters[2],1u);
    }
}
)S";
}
} // namespace gpu_grid_detail

// All GPU buffers are caller-owned, immutable packet buffers must originate
// from buildGpuGrid for the same snapshot. The range checks detect obvious
// malformed packets but cannot prove a partition or conservative cell union.
// Counters: produced, invalidBounds, invalidPacket, testedEntries.
// If invalidPacket != 0 the result must not be used; use flat/CPU fallback.
struct GpuGridBuffers {
    gfx::BufferHandle blocks{},entries{},indices{},counters{};
};

class GpuGridQuery {
public:
    GpuGridQuery()=default;
    GpuGridQuery(const GpuGridQuery&)=delete;
    GpuGridQuery& operator=(const GpuGridQuery&)=delete;
    static bool supported(const gfx::Device& d) {
        return GpuFlatQuery::supported(d) &&
            (d.info().backend!=gfx::Backend::GLES3||d.supportsGlesComputeResources(4,0));
    }
    bool initialize(gfx::Device& d) {
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(reset_.valid()&&query_.valid())return true;
        owner_=&d;
        reset_=gpu_query_detail::createKernel(d,gpu_query_detail::kResetMsl,
            gpu_query_detail::kResetGlsl,"SPATIUM grid reset",1u);
        const auto m=gpu_grid_detail::metalSource(),g=gpu_grid_detail::glslSource();
        query_=gpu_query_detail::createKernel(d,m.c_str(),g.c_str(),
            "SPATIUM grid query",15u);
        if(!reset_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }
    bool dispatch(gfx::Device& d,const GpuGridBuffers& b,const GpuGridParams& p) {
        if(owner_!=&d||!reset_.valid()||!query_.valid()||!supported(d)||
           !validGpuQuery(p.query)||!d.frameSerial()||p.grid[1]||p.grid[2]||p.grid[3])
            return false;
        const size_t count=p.query.info[0],blocks=p.grid[0];
        if(blocks>count || (count&&(!blocks||blocks<(count+63)/64)))return false;
        if(!gpu_query_detail::bufferFits(d,b.counters,sizeof(GpuQueryCounters)))return false;
        if(count) {
            const gfx::BufferHandle handles[]={b.blocks,b.entries,b.indices,b.counters};
            for(size_t i=0;i<4;++i)
                for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return false;
            if(!gpu_query_detail::bufferFits(d,b.blocks,blocks*sizeof(GpuGridBlock))||
               !gpu_query_detail::bufferFits(d,b.entries,count*sizeof(GpuGridEntry))||
               !gpu_query_detail::bufferFits(d,b.indices,count*sizeof(uint32_t)))return false;
        }
        if(!d.beginCompute(reset_))return false;
        d.setComputeBuffer(0,b.counters);
        const uint32_t resetInfo[]={4,0,0,0};
        d.setComputeUniforms(resetInfo,sizeof resetInfo);
        const bool cleared=d.dispatchChecked(4);
        d.endCompute();
        if(!cleared)return false;
        if(!count)return true;
        if(!d.beginCompute(query_))return false;
        d.setComputeBuffer(0,b.blocks);
        d.setComputeBuffer(1,b.entries);
        d.setComputeBuffer(2,b.indices);
        d.setComputeBuffer(3,b.counters);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(p.grid[0]);
        d.endCompute();
        return ok;
    }
    void shutdown(gfx::Device& d) {
        if(owner_!=&d)return;
        if(query_.valid())d.destroyCompute(query_);
        if(reset_.valid())d.destroyCompute(reset_);
        owner_=nullptr;query_={};reset_={};
    }
private:
    gfx::Device* owner_=nullptr;
    gfx::ComputeHandle reset_{},query_{};
};

} // namespace aiverse::spatial

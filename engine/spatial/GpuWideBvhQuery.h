#pragma once
#include "GpuWideBvhTypes.h"
#include "GpuGridQuery.h"

namespace aiverse::spatial {
namespace gpu_wide_detail {

inline constexpr char kTraversal[]=R"S(
struct WideNode { Bounds bounds; uvec4 info; };
bool wideVisible(WideNode n, Params p) {
    GridBlock b;
    b.bounds=n.bounds;
    b.info=uvec4(0u,0u,n.info.w,0u);
    return blockVisible(b,p);
}
bool validRoot(WideNode n, uvec4 tree) {
    return n.info.x>=tree.y && n.info.x<n.info.z &&
           n.info.z<=tree.x && n.info.z-n.info.x<=127u &&
           n.info.y==0u && n.info.w==0u;
}
bool validNode(WideNode n,uint at,uint end,uint entries) {
    if(n.info.w>1u || n.info.z<=at || n.info.z>end)return false;
    if(n.info.y==0u)return n.info.x==0u && n.info.z-at>=3u;
    return n.info.y<=64u && n.info.x<=entries &&
           n.info.y<=entries-n.info.x && n.info.z==at+1u;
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
)S")+gpu_query_detail::kPredicate+gpu_grid_detail::kBlockPredicate+kTraversal+R"S(
struct WideParams { Params query; uint4 tree; };
kernel void cs_main(device const WideNode* nodes [[buffer(0)]],
                    device const GridEntry* entries [[buffer(1)]],
                    device uint* indices [[buffer(2)]],
                    device atomic_uint* counters [[buffer(3)]],
                    constant WideParams& args [[buffer(8)]],
                    uint r [[thread_position_in_grid]]) {
    if(r>=args.tree.y)return;
    const Params p=args.query;
    const WideNode root=nodes[r];
    if(!validRoot(root,args.tree)){
        atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);return;
    }
    uint at=root.info.x,end=root.info.z;
    for(uint step=0u;step<127u && at<end;++step) {
        const WideNode n=nodes[at];
        if(!validNode(n,at,end,p.info.x)){
            atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);return;
        }
        if(!wideVisible(n,p)){at=n.info.z;continue;}
        if(n.info.y==0u){++at;continue;}
        atomic_fetch_add_explicit(counters+3,n.info.y,memory_order_relaxed);
        for(uint j=0u;j<n.info.y;++j) {
            const GridEntry e=entries[n.info.x+j];
            if(e.info.x>=p.info.x){
                atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);continue;
            }
            if(!validBounds(e.bounds))
                atomic_fetch_add_explicit(counters+1,1u,memory_order_relaxed);
            else if(!queryVisible(e.bounds,p))continue;
            uint slot=atomic_fetch_add_explicit(counters,1u,memory_order_relaxed);
            if(slot<p.info.x)indices[slot]=e.info.x;
            else atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);
        }
        at=n.info.z;
    }
    if(at!=end)atomic_fetch_or_explicit(counters+2,1u,memory_order_relaxed);
}
)S";
}

inline std::string glslSource() {
    return std::string(R"S(#version 450
layout(local_size_x=64) in;
struct Bounds { vec4 lo,hi; };
struct Params { vec4 lo,hi; vec4 planes[6]; uvec4 info; };
)S")+gpu_query_detail::kPredicate+gpu_grid_detail::kBlockPredicate+kTraversal+R"S(
layout(std430,binding=0) readonly buffer Nodes { WideNode nodes[]; };
layout(std430,binding=1) readonly buffer Entries { GridEntry entries[]; };
layout(std430,binding=2) writeonly buffer Indices { uint indices[]; };
layout(std430,binding=3) buffer Counters { uint counters[]; };
layout(std140,binding=8) uniform WideParams { Params p; uvec4 tree; };
void main() {
    uint r=gl_GlobalInvocationID.x;
    if(r>=tree.y)return;
    WideNode root=nodes[r];
    if(!validRoot(root,tree)){atomicOr(counters[2],1u);return;}
    uint at=root.info.x,end=root.info.z;
    for(uint step=0u;step<127u && at<end;++step) {
        WideNode n=nodes[at];
        if(!validNode(n,at,end,p.info.x)){atomicOr(counters[2],1u);return;}
        if(!wideVisible(n,p)){at=n.info.z;continue;}
        if(n.info.y==0u){++at;continue;}
        atomicAdd(counters[3],n.info.y);
        for(uint j=0u;j<n.info.y;++j) {
            GridEntry e=entries[n.info.x+j];
            if(e.info.x>=p.info.x){atomicOr(counters[2],1u);continue;}
            if(!validBounds(e.bounds))atomicAdd(counters[1],1u);
            else if(!queryVisible(e.bounds,p))continue;
            uint slot=atomicAdd(counters[0],1u);
            if(slot<p.info.x)indices[slot]=e.info.x;
            else atomicOr(counters[2],1u);
        }
        at=n.info.z;
    }
    if(at!=end)atomicOr(counters[2],1u);
}
)S";
}
} // namespace gpu_wide_detail

// Trusted immutable CPU-built packet. The kernel checks visited ranges and
// escape links; it does not certify partition completeness or containment.
// Caller owns buffers and leases through the last consumer fence.
// Output/counter ABI is identical to GpuGridQuery. invalidPacket != 0
// means the consumer must ignore the compacted list and take a safe fallback.
struct GpuWideBuffers {
    gfx::BufferHandle nodes{},entries{},indices{},counters{};
};
class GpuWideBvhQuery {
public:
    GpuWideBvhQuery()=default;
    GpuWideBvhQuery(const GpuWideBvhQuery&)=delete;
    GpuWideBvhQuery& operator=(const GpuWideBvhQuery&)=delete;
    static bool supported(const gfx::Device& d){return GpuGridQuery::supported(d);}
    bool initialize(gfx::Device& d) {
        if((owner_&&owner_!=&d)||!supported(d))return false;
        if(reset_.valid()&&query_.valid())return true;
        owner_=&d;
        reset_=gpu_query_detail::createKernel(d,gpu_query_detail::kResetMsl,
            gpu_query_detail::kResetGlsl,"SPATIUM wide BVH reset",1u);
        const auto m=gpu_wide_detail::metalSource(),g=gpu_wide_detail::glslSource();
        query_=gpu_query_detail::createKernel(d,m.c_str(),g.c_str(),
            "SPATIUM wide BVH traversal",15u);
        if(!reset_.valid()||!query_.valid()){shutdown(d);return false;}
        return true;
    }
    bool dispatch(gfx::Device& d,const GpuWideBuffers& b,const GpuWideParams& p) {
        if(owner_!=&d||!reset_.valid()||!query_.valid()||!supported(d)||
           !validGpuQuery(p.query)||!d.frameSerial()||p.tree[3]||
           (p.tree[2]!=4&&p.tree[2]!=8))return false;
        const size_t count=p.query.info[0],nodes=p.tree[0],roots=p.tree[1];
        if(!count){if(nodes||roots)return false;}
        else if(!roots||roots>count||nodes<2*roots||nodes>2*count)return false;
        if(!gpu_query_detail::bufferFits(d,b.counters,sizeof(GpuQueryCounters)))return false;
        if(count) {
            const gfx::BufferHandle h[]={b.nodes,b.entries,b.indices,b.counters};
            for(size_t i=0;i<4;++i)
                for(size_t j=0;j<i;++j)if(h[i]==h[j])return false;
            if(!gpu_query_detail::bufferFits(d,b.nodes,nodes*sizeof(GpuWideNode))||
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
        d.setComputeBuffer(0,b.nodes);
        d.setComputeBuffer(1,b.entries);
        d.setComputeBuffer(2,b.indices);
        d.setComputeBuffer(3,b.counters);
        d.setComputeUniforms(&p,sizeof p);
        const bool ok=d.dispatchChecked(p.tree[1]);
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

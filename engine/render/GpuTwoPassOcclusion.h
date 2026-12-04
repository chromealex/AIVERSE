#pragma once
#include "GpuSceneDrawCommands.h"
#include "../gfx/metal/MetalIndirectInstances.h"
#include "GpuOcclusionVulkan.h"
#include "LumaWeaveHybridDepthPass.h"
#include <algorithm>
#include <cstddef>
#include <span>

namespace aiverse::render {

// One owner can require two indirect commands (near and far). Each bit
// represents an offset from slot. Replay only the slots that actually used
// the partition. A failed submission retries the same unpartitioned command,
// retaining its GPU-generated LOD mask. Never submit a successful slot twice.
struct GpuOcclusionSpan {
    static constexpr uint32_t batchMask=UINT32_MAX,batchSize=32,orderedMask=UINT32_MAX-1;
    uint32_t item=0, slot=0, mask=1;
    struct Result { uint32_t issued=0, partitioned=0; };
    template<class Draw>
    Result submit(gfx::BufferHandle partition, gfx::BufferHandle original, Draw draw) const {
        Result result{};
        for (uint32_t n=0;n<2;++n) {
            const uint32_t bit=1u<<n;
            if (!(mask&bit)) continue;
            const size_t offset=(size_t(slot)+n)*sizeof(gfx::DrawIndexedIndirectCommand);
            if (partition.valid() && draw(partition,offset)) result.partitioned|=bit;
            else if (!original.valid() || !draw(original,offset)) continue;
            result.issued|=bit;
        }
        return result;
    }
    static uint32_t count(uint32_t mask) { return (mask&1u)+((mask>>1)&1u); }
};

// Renderer-local history. A previous depth test can only delay a command.
// Only the current view's depth can discard one. The three command lists
// stay on the GPU and preserve the source order, base vertex and LOD.
class GpuTwoPassOcclusion {
    static constexpr uint32_t maxRecords=65536;
    static constexpr uint64_t maxDepthBytes=96ull<<20;
    static_assert(offsetof(GpuPrimitiveDrawRecord,boundsMin)==64);
    static_assert(offsetof(GpuPrimitiveDrawRecord,boundsMax)==80);
    static_assert(sizeof(GpuPrimitiveDrawRecord)%16==0);
    // Reduce directly from depth. A clear sample or invalid depth makes
    // the entire cell visible. The same kernel reduces all later levels.
    static constexpr const char* depthMax=R"MSL(
#include <metal_stdlib>
using namespace metal;
kernel void cs_main(texture2d<float,access::write> dst [[texture(0)]],
#if defined(READ_DEPTH)
                    depth2d<float,access::read> src [[texture(4)]],
#else
                    texture2d<float,access::read> src [[texture(4)]],
#endif
                    uint2 p [[thread_position_in_grid]]) {
    if(any(p>=uint2(dst.get_width(),dst.get_height()))) return;
    uint2 size(src.get_width(),src.get_height());
    float farthest=0;
    for(uint y=0;y<4;++y)for(uint x=0;x<4;++x){
        uint2 q=p*4+uint2(x,y);
        if(any(q>=size))continue;
#if defined(READ_DEPTH)
        float z=src.read(q);
        if(!isfinite(z)||z<0||z>1)z=1;
#else
        float z=src.read(q).r;
#endif
        farthest=max(farthest,z);
    }
    dst.write(float4(farthest),p);
}
)MSL";
    static constexpr const char* filter=R"MSL(
#include <metal_stdlib>
using namespace metal;
struct Args { uint count,instances,first; int base; uint firstInstance; };
struct Params { float4x4 vp; uint count,levels,stride,late; uint2 extent; };
using Pyramid=array<texture2d<float,access::read>,4>;
static bool hidden(device const float4* r, constant Params& u, Pyramid pyramid) {
    float4x4 m=u.vp*float4x4(r[0],r[1],r[2],r[3]);
    float2 lo=1, hi=0;
    float nearest=1;
    if (!all(isfinite(r[4].xyz)) || !all(isfinite(r[5].xyz)) || any(r[4].xyz>r[5].xyz)) return false;
    for(uint i=0;i<8;++i) {
        float3 p=float3((i&1)?r[5].x:r[4].x,(i&2)?r[5].y:r[4].y,(i&4)?r[5].z:r[4].z);
        float4 q=m*float4(p,1);
        // Never infer coverage across a clip plane or a projection singularity.
        if(!all(isfinite(q))||q.w<=1e-5f||q.z<=0||q.z>=q.w||any(abs(q.xy)>q.w))return false;
        float2 uv=q.xy/q.w*float2(.5f,-.5f)+.5f;
        lo=min(lo,uv);hi=max(hi,uv);nearest=min(nearest,q.z/q.w);
    }
    uint2 size=u.extent;
    // Expand by a full pixel. Ceil-sized mip levels use integer shifts,
    // not normalized UV remapping, including at the odd right/bottom edge.
    uint2 a=uint2(max(floor(lo*float2(size))-1.f,0.f));
    uint2 b=min(uint2(ceil(hi*float2(size))+1.f),size-1);
    a>>=2; b>>=2;
    uint level=0;
    // Prefer a tighter footprint for small objects at depth discontinuities.
    // Fourfold reduction can otherwise pull a clear cell across an occluder.
    while(level+1<u.levels && any(b-a>11u)) { a>>=2; b>>=2; ++level; }
    if(any(b-a>11u))return false;
    for(uint y=a.y;y<=b.y;++y)for(uint x=a.x;x<=b.x;++x) {
        float farthest=pyramid[level].read(uint2(x,y)).r;
        if(!(nearest>farthest+0.0001f))return false;
    }
    return true;
}
kernel void cs_main(device const float4* records [[buffer(0)]],
                    device const Args* original [[buffer(1)]],
                    device Args* early [[buffer(2)]],
                    device Args* late [[buffer(3)]],
                    constant Params& u [[buffer(8)]],
                    Pyramid pyramid [[texture(0)]],
                    uint i [[thread_position_in_grid]],
                    uint tid [[thread_index_in_threadgroup]]) {
    const uint packed=u.late>>1;
    const bool retest=(u.late&1u)!=0;
    const bool active=i<u.count;
    const bool candidate=active && (!retest || late[i].instances!=0);
    Args args=active?original[i]:Args{};
    bool occluded=candidate && args.instances && hidden(records+i*u.stride,u,pyramid);
    const bool front=!retest && args.instances && !occluded;
    const bool back=candidate && args.instances && (retest?!occluded:occluded);
    if(active && !retest) {
        early[i]=args;
        if(!front)early[i].instances=0;
        late[i]=args;
        if(!back)late[i].instances=0;
    } else if(candidate && occluded)late[i].instances=0;

    // Every 64-thread dispatch group reaches the barrier together, including
    // the padded tail. Two independent 32-slot scans preserve raster order.
    if(i-tid>=packed)return;
    threadgroup uint flags[64];
    flags[tid]=uint(front)+(uint(back)<<16);
    threadgroup_barrier(mem_flags::mem_threadgroup);
    if(i>=packed)return;
    const uint lane=i&31u, base=i-lane;
    uint prefix=0;
    for(uint k=tid-lane;k<tid;++k)prefix+=flags[k];
    const uint at=((u.count*20u+15u)&~15u)+(base/32u)*(32u+32u*144u);
    device uchar* e=(device uchar*)early+at;
    device uchar* l=(device uchar*)late+at;
    if(lane==31u) {
        uint sums=prefix+flags[tid];
        args.firstInstance=0;
        if(!retest){args.instances=sums&65535u;*(device Args*)e=args;}
        args.instances=sums>>16;*(device Args*)l=args;
    }
    if(front||back) {
        device const float4* src=(device const float4*)((device uchar*)early+65536u*20u)-(packed-i)*9u;
        device float4* dst=(device float4*)((front?e:l)+32u)+(front?(prefix&65535u):(prefix>>16))*9u;
        for(uint k=0;k<9;++k)dst[k]=src[k];
    }
}
)MSL";
    hybrid::DepthResources levels_;
    LumaWeaveTextureRetirement retired_;
    gfx::ComputeHandle normalize_{},reduce_{},filter_{};
    gfx::BufferHandle early_{},late_{},input_{},original_{};
    uint64_t fence_=0,history_=0,frame_=0;
    mat4 previous_{},current_{};
    uint32_t count_=0;
    bool split_=false;
    // Reuse unused tails of the two command buffers. No extra allocation or
    // frame-ring lifetime. The early tail also holds the upload for retest.
    uint16_t packed_=0;
    static_assert(sizeof(gfx::DrawIndexedIndirectCommand)==20);
    static constexpr size_t capacity=maxRecords*sizeof(gfx::DrawIndexedIndirectCommand);
    static constexpr size_t block=32+GpuOcclusionSpan::batchSize*144;
    static size_t start(size_t count){return (count*sizeof(gfx::DrawIndexedIndirectCommand)+15)&~size_t(15);}

    bool classify(gfx::Device& d,bool late) {
        if (!d.beginCompute(filter_))return false;
        d.setComputeBuffer(0,input_);d.setComputeBuffer(1,original_);
        d.setComputeBuffer(2,early_);d.setComputeBuffer(3,late_);
        const bool vk=d.info().backend==gfx::Backend::Vulkan;
        const uint32_t slots=vk?8u:4u;
        for(uint32_t i=0;i<slots;++i)d.setComputeTexture(i,levels_.level(std::min(i,levels_.count()-1)));
        struct Params { mat4 vp; uint32_t count,levels,stride,late,width,height,pad[2]; };
        static_assert(offsetof(Params,width)==80 && sizeof(Params)==96);
        const Params u{late?current_:previous_,count_,levels_.count(),sizeof(GpuPrimitiveDrawRecord)/16,(uint32_t(packed_)<<1)|(late?1u:0u),
                       levels_.sourceKey().width,levels_.sourceKey().height,{}};
        d.setComputeUniforms(&u,vk?offsetof(Params,width):sizeof u);
        bool ok=d.dispatchChecked(count_,1);
        d.endCompute();
        return ok;
    }
public:
    static uint32_t packable(size_t count){
        if(count>maxRecords)return 0;
        return uint32_t(std::min(count/32,(capacity-start(count))/(block+32*144))*32);
    }
    bool packed(uint32_t slot)const{return slot<packed_ && !(slot%32);}
    bool drawPacked(gfx::Device& d,gfx::BufferHandle args,uint32_t slot)const{
        const size_t at=start(count_)+(slot/32)*block;
        return packed(slot)&&gfx::drawMetalIndirectInstances(d,args,at,at+32,32*144);
    }
    // The ordered queue completes earlier draws before the upload blit and
    // compute writes. No mapped CPU writes to in-flight storage.
    bool begin(gfx::Device& d,const GpuSceneDrawCommands& commands,size_t submission,
               size_t count,const mat4& vp,uint32_t width,uint32_t height,std::span<const float> instances={}) {
        auto frame=d.frameSerial();
        if(!frame||frame==frame_||!count||count>maxRecords||!d.gpuHealthy()||
           (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan)||!d.supportsCompute()||!d.gpuSubmissionFence())return false;
        split_=false;
        input_=commands.input(frame,submission,count);
        original_=commands.output(frame,submission);
        if(!input_.valid()||!original_.valid())return false;
        retired_.collect(d.gpuCompletedFence(),[&](auto h){d.destroyTexture(h);});
        const bool vk=d.info().backend==gfx::Backend::Vulkan;
        if(!d.supportsStorageTexture(gfx::PixelFormat::R32F,gfx::TextureDimension::Texture2D))return false;
        const hybrid::ViewResourceKey key{0,0,0,width,height,false};
        if(!levels_.matches(key)){
            history_=0;
            if(!levels_.retire(retired_,fence_)||!levels_.allocate(d,key,maxDepthBytes,true,!vk))return false;
        }
        if(!normalize_.valid()){
            const auto source=std::string("#define READ_DEPTH 1\n")+depthMax;
            normalize_=d.createCompute({source.c_str(),occlusion_vk::depth,"Hi-Z depth max",gfx::VulkanComputeLayout::TextureResources,8,8});
        }
        if(!reduce_.valid())
            reduce_=d.createCompute({depthMax,occlusion_vk::depth,"Hi-Z reduction",gfx::VulkanComputeLayout::TextureResources,8,8});
        if(!filter_.valid())filter_=d.createCompute({filter,occlusion_vk::filter,"Hi-Z indirect partition"});
        if(!filter_.valid()||!normalize_.valid()||!reduce_.valid())return false;
        gfx::BufferDesc desc{};
        desc.type=gfx::BufferType::Storage;desc.usage=gfx::Usage::Immutable;
        desc.size=maxRecords*sizeof(gfx::DrawIndexedIndirectCommand);
        desc.label="Hi-Z early";if(!early_.valid())early_=d.createBuffer(desc);
        desc.label="Hi-Z deferred";if(!late_.valid())late_=d.createBuffer(desc);
        if(!early_.valid()||!late_.valid())return false;
        frame_=frame;count_=uint32_t(count);current_=vp;fence_=d.gpuSubmissionFence();
        packed_=0;
        if(!vk && !instances.empty() && history_ && history_+1==frame){
            const uint32_t n=packable(count);
            if(n && instances.size_bytes()==n*144 &&
               d.updateStorageBufferChecked(early_,instances.data(),n*144,capacity-n*144))
                packed_=uint16_t(n);
        }
        split_=history_ && history_+1==frame && classify(d,false);
        history_=0;
        return true;
    }
    gfx::BufferHandle early()const{return split_?early_:gfx::BufferHandle{};}
    // Build from the early opaque pass. If this fails, late_ still contains
    // every postponed command, so the caller must still submit it.
    gfx::BufferHandle finish(gfx::Device& d,gfx::TextureHandle depth) {
        const auto result=split_?late_:gfx::BufferHandle{};
        split_=false;
        gfx::TextureInfo info{};
        if(!depth.valid()||!d.textureInfo(depth,info)||!info.depthReplay||info.sampleCount!=1||info.format!=gfx::PixelFormat::Depth||
           !levels_.matches({0,0,0,uint32_t(info.width),uint32_t(info.height),false}))return result;
        const bool tiled=d.info().backend==gfx::Backend::Metal;
        const auto next=[tiled](uint32_t n){return tiled?(n+3)/4:(n+1)/2;};
        uint32_t w=info.width,h=info.height;
        if(tiled){w=next(w);h=next(h);}
        if(!hybrid::dispatchDepthLevel(d,normalize_,depth,levels_.level(0),w,h,false,false))return result;
        for(uint32_t i=1;i<levels_.count();++i){
            w=next(w);h=next(h);
            if(!hybrid::dispatchDepthLevel(d,reduce_,levels_.level(i-1),levels_.level(i),w,h,false,true))return result;
        }
        history_=frame_;previous_=current_;
        if(result.valid())classify(d,true);
        return result;
    }
    GpuOwnedMemoryStats memory(const gfx::Device& d)const{
        GpuOwnedMemoryCounter stats(d);
        stats.buffer(early_);stats.buffer(late_);
        for(uint32_t i=0;i<levels_.count();++i)stats.texture(levels_.level(i));
        return stats.stats();
    }
    void releaseAfterIdle(gfx::Device& d) {
        levels_.releaseAfterCompletion(d);
        retired_.drainAfterGpuIdle([&](auto h){d.destroyTexture(h);});
        for(auto* h:{&early_,&late_}){if(h->valid())d.destroyBuffer(*h);*h={};}
        for(auto* p:{&normalize_,&reduce_,&filter_}){if(p->valid())d.destroyCompute(*p);*p={};}
        history_=frame_=fence_=0;split_=false;
    }
};
}

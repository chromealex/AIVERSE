#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/depth_levels.h"
#include "engine/compute/shaders/generated/scene_occlusion.h"
#include "GpuSceneDrawCommands.h"
#include "../gfx/metal/MetalIndirectInstances.h"
#include "LumaWeaveHybridDepthPass.h"
#include "../spatial/HzbOcclusion.h"
#include <algorithm>
#include <cstddef>
#include <span>

namespace nemi::render {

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
    hybrid::DepthResources levels_;
    LumaWeaveTextureRetirement retired_;
    // Metal has levels of 4x4 and depth from 0 in clip space, the others 2x2 and OpenGL's (engine/spatial/HzbOcclusion.h).
    // A clear sample or invalid depth makes the cell visible.
    static spatial::HzbConvention convention(const gfx::Device& d){
        return d.info().backend==gfx::Backend::Metal?spatial::HzbConvention::metalTiled():spatial::HzbConvention::halving();
    }
    gfx::ComputeHandle reduce_{},filter_{};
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
        for(uint32_t i=0;i<8;++i)d.setComputeTexture(i,levels_.level(std::min(i,levels_.count()-1)));
        const auto c=convention(d);
        struct Params { mat4 vp; uint32_t count,levels,stride,late,width,height,packed,fromZero,firstShift,nextShift,fine,most; };
        static_assert(sizeof(Params)==112);
        const Params u{late?current_:previous_,count_,levels_.count(),sizeof(GpuPrimitiveDrawRecord)/16,late?1u:0u,
                       levels_.sourceKey().width,levels_.sourceKey().height,packed_,c.zeroToOneClip,c.baseShift,c.levelShift,c.refineSpan,c.maxSpan};
        d.setComputeUniforms(&u,sizeof u);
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
           (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan&&d.info().backend!=gfx::Backend::WebGPU)||
           !d.supportsResidentCompute()||!d.gpuSubmissionFence())return false;
        split_=false;
        input_=commands.input(frame,submission,count);
        original_=commands.output(frame,submission);
        if(!input_.valid()||!original_.valid())return false;
        retired_.collect(d.gpuCompletedFence(),[&](auto h){d.destroyTexture(h);});
        const bool vk=d.info().backend==gfx::Backend::Vulkan||d.info().backend==gfx::Backend::WebGPU;   // WebGPU: same GLSL, WGSL from the pack
        if(!d.supportsStorageTexture(gfx::PixelFormat::R32F,gfx::TextureDimension::Texture2D))return false;
        const hybrid::ViewResourceKey key{0,0,0,width,height,false};
        if(!levels_.matches(key)){
            history_=0;
            if(!levels_.retire(retired_,fence_)||!levels_.allocate(d,key,maxDepthBytes,true,!vk))return false;
        }
        if(!reduce_.valid())reduce_=compute::createPipeline(d,compute::depth_levels::farthest(),"Hi-Z reduction");
        if(!filter_.valid())filter_=compute::createPipeline(d,vk?compute::scene_occlusion::split():compute::scene_occlusion::splitPacked(),"Hi-Z indirect partition");
        if(!filter_.valid()||!reduce_.valid())return false;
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
    // Diagnostics (tests, Studio): the last partition's command buffers and their length. Read them only with
    // readBufferAsync after the frame; instances == 0 marks a command the depth test held back.
    struct Debug { gfx::BufferHandle early, late; uint32_t count=0; uint64_t frame=0; };
    Debug debug()const{return {early_,late_,count_,frame_};}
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
        const auto c=convention(d);
        uint32_t w=info.width,h=info.height;
        if(tiled){w=next(w);h=next(h);}
        if(!hybrid::dispatchDepthLevel(d,reduce_,depth,levels_.level(0),w,h,false,false,c.baseShift))return result;
        for(uint32_t i=1;i<levels_.count();++i){
            w=next(w);h=next(h);
            if(!hybrid::dispatchDepthLevel(d,reduce_,levels_.level(i-1),levels_.level(i),w,h,false,true,c.levelShift))return result;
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
        for(auto* p:{&reduce_,&filter_}){if(p->valid())d.destroyCompute(*p);*p={};}
        history_=frame_=fence_=0;split_=false;
    }
};
}

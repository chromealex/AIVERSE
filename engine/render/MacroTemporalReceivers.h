#pragma once
// Current native-centre replay metadata and bounded source lookup.
// No history ownership: a consumer must verify actual native depth at
// each sampled pixel, and never compare transient owner words across frames.
#include "MacroRigidMotion.h"
#include "engine/gfx/Gfx.h"
#include <span>
#include <array>

namespace aiverse::render::macro {
constexpr uint32_t maxTemporalReceiverSources=32;
constexpr uint64_t maxTemporalReceiverPixels=1920ull*1080;
constexpr uint64_t maxTemporalReceiverRasterSites=32ull*1024*1024;
inline bool temporalReceiverBudget(int w,int h,size_t members) noexcept {
    if(w<=0||h<=0||!members||members>maxTemporalReceiverSources)return false;
    const uint64_t pixels=uint64_t(w)*uint64_t(h);
    return pixels<=maxTemporalReceiverPixels&&pixels<=maxTemporalReceiverRasterSites/members;
}
struct ReceiverSourceKey {
    uint64_t entity=0,modelNamespace=0;
    uint32_t node=0,mesh=0,primitive=0,firstIndex=0,indexCount=0;
    bool operator==(const ReceiverSourceKey&)const=default;
};
struct TemporalReceiverSource {
    ReceiverSourceKey key{};
    uint64_t revision=0; // pose-free state hash; not collision-free identity
    mat4 world{};
    uint32_t owner=0; // exact two FP32 uint16 words, valid in this frame ONLY
    uint8_t mode=0;
};
inline bool validTemporalReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept {
    if(sources.empty()||sources.size()>maxTemporalReceiverSources)return false;
    for(size_t i=0;i<sources.size();++i){
        const auto& s=sources[i];
        if(!s.owner||!s.key.entity||!s.key.modelNamespace||!s.key.indexCount||
           s.mode>4||!rigidTemporalTransform(s.world))return false;
        for(size_t j=0;j<i;++j)
            if(s.owner==sources[j].owner||s.key==sources[j].key)return false;
    }
    return true;
}
inline const TemporalReceiverSource* temporalReceiverByOwner(
        std::span<const TemporalReceiverSource> sources,uint32_t owner) noexcept {
    if(!owner)return nullptr;
    for(const auto& s:sources)if(s.owner==owner)return &s;
    return nullptr;
}
// CPU reference of the future consumer's current/native-depth guard.
// Depth is not identity: matching depth still cannot disambiguate a
// coplanar tie. Never compare owner words directly to the previous frame.
inline bool temporalReceiverDepthMatch(float replay,float native) noexcept {
    if(!std::isfinite(replay)||!std::isfinite(native)||replay<0.f||replay>1.f||
       native<0.f||native>1.f||(replay==1.f)!=(native==1.f))return false;
    const auto a=std::bit_cast<uint32_t>(replay==0.f?0.f:replay);
    const auto b=std::bit_cast<uint32_t>(native==0.f?0.f:native);
    return (a>b?a-b:b-a)<=2u;
}
inline const TemporalReceiverSource* decodeTemporalReceiver(float4 pixel,float nativeDepth,
        std::span<const TemporalReceiverSource> sources) noexcept {
    if(!temporalReceiverDepthMatch(pixel.x,nativeDepth)||nativeDepth==1.f||
       !std::isfinite(pixel.y)||!std::isfinite(pixel.z)||
       pixel.y<0.f||pixel.y>65535.f||pixel.z<0.f||pixel.z>65535.f||
       std::floor(pixel.y)!=pixel.y||std::floor(pixel.z)!=pixel.z)return nullptr;
    const uint32_t owner=uint32_t(pixel.y)|(uint32_t(pixel.z)<<16u);
    const auto* source=temporalReceiverByOwner(sources,owner);
    if(!source||pixel.w!=(source->mode>=2?2.f:1.f))return nullptr;
    return source;
}
inline const TemporalReceiverSource* matchPreviousTemporalReceiver(
        const TemporalReceiverSource& current,std::span<const TemporalReceiverSource> previous) noexcept {
    // Tables are separately validated on publication. Compare the stable
    // key AND pose-free material/geometry revision; owner is irrelevant.
    for(const auto& s:previous)
        if(s.key==current.key&&s.revision==current.revision&&s.mode==current.mode)return &s;
    return nullptr;
}
inline bool temporalReceiverPreviousProjection(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current,const mat4& previousViewProjection,mat4& out) noexcept {
    if(previous.key!=current.key||previous.revision!=current.revision||previous.mode!=current.mode||
       !rigidTemporalTransform(previous.world)||!rigidTemporalTransform(current.world)||
       !finiteTemporalMatrix(previousViewProjection))return false;
    const auto mapped=previousViewProjection*previous.world*current.world.inverse();
    if(!finiteTemporalMatrix(mapped))return false;
    out=mapped;return true;
}
// Uniform rows for the canonical temporal variant. Zero rows are not
// valid mappings. Store previous owner words, not current frame ordinals.
struct ReceiverMotionMapping {
    float owners[4]{};
    float previousProjection[16]{};
};
static_assert(sizeof(ReceiverMotionMapping)==80);
using ReceiverMotionMappings=std::array<ReceiverMotionMapping,maxTemporalReceiverSources>;
inline uint32_t buildReceiverMotionMappings(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const mat4& previousViewProjection,
        ReceiverMotionMappings& out) noexcept {
    out={};
    if(!validTemporalReceiverTable(current)||!validTemporalReceiverTable(previous))return 0;
    uint32_t count=0;
    for(const auto& source:current){
        const auto* old=matchPreviousTemporalReceiver(source,previous);
        mat4 mapped;
        if(!old||!temporalReceiverPreviousProjection(*old,source,previousViewProjection,mapped))continue;
        auto& row=out[count++];
        row.owners[0]=float(source.owner&65535u);row.owners[1]=float(source.owner>>16u);
        row.owners[2]=float(old->owner&65535u);row.owners[3]=float(old->owner>>16u);
        for(unsigned i=0;i<16;++i)row.previousProjection[i]=mapped.m[i];
    }
    return count;
}
// One extra FP32 metadata history; existing colour ping-pong costs 16 B/px.
// The optional route must not exceed the authored total history quota.
inline bool temporalReceiverHistoryBudget(int w,int h,uint32_t maxMiB) noexcept {
    return temporalReceiverBudget(w,h,1)&&(!maxMiB||
        uint64_t(w)*uint64_t(h)*32u<=uint64_t(maxMiB)*1024u*1024u);
}
constexpr uint32_t maxTemporalReceiverHistoryViews=4;
struct TemporalReceiverTargets {
    gfx::TextureHandle metadata{},scratchDepth{},sceneDepth{};
    int width=0,height=0;
    uint64_t view=0,fence=0,frameSerial=0;
};
inline bool validTemporalReceiverTargets(gfx::Device& dev,const TemporalReceiverTargets& t,
        gfx::TextureHandle nativeDepth,int w,int h) {
    if(!t.fence||t.fence!=dev.gpuSubmissionFence()||t.frameSerial!=dev.frameSerial()||
       t.width!=w||t.height!=h||t.sceneDepth!=nativeDepth||!temporalReceiverBudget(w,h,1)||
       !t.metadata.valid()||!t.scratchDepth.valid()||!nativeDepth.valid()||
       t.metadata==nativeDepth||t.scratchDepth==nativeDepth||t.metadata==t.scratchDepth)return false;
    const auto exact=[&](gfx::TextureHandle tex,gfx::PixelFormat fmt){
        gfx::TextureInfo info{};
        return dev.textureInfo(tex,info)&&info.width==w&&info.height==h&&info.format==fmt;
    };
    return exact(t.metadata,gfx::PixelFormat::RGBA32F)&&exact(t.scratchDepth,gfx::PixelFormat::Depth)&&
        exact(nativeDepth,gfx::PixelFormat::Depth);
}
// Borrowed by the synchronous PostFrame consumer only. The scratch depth
// can be reused after this replay. The source span must not be retained.
struct TemporalReceiverFrame {
    TemporalReceiverTargets targets{};
    std::span<const TemporalReceiverSource> sources{};
    bool encoded=false;
};
inline bool validTemporalReceiverFrame(gfx::Device& dev,const TemporalReceiverFrame& frame,
        gfx::TextureHandle nativeDepth,int w,int h,uint64_t view) {
    return frame.encoded&&frame.targets.view==view&&
        temporalReceiverBudget(w,h,frame.sources.size())&&validTemporalReceiverTable(frame.sources)&&
        validTemporalReceiverTargets(dev,frame.targets,nativeDepth,w,h);
}
} // namespace aiverse::render::macro

#pragma once
// Current native-centre replay metadata and bounded source lookup.
// No history ownership: a consumer must verify actual native depth at
// each sampled pixel, and never compare transient owner words across frames.
#include "MacroRigidMotion.h"
#include "MacroSurfaceRayHistory.h"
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
    // Current-frame-only identity domain. Never compare its owner/ordinal
    // to another frame or confuse it with a persistent entity namespace.
    bool frameLocal=false;
    bool strataCluster=false; // separate stable logical-cluster domain
    bool operator==(const ReceiverSourceKey&)const=default;
};
struct TemporalReceiverSource {
    ReceiverSourceKey key{};
    uint64_t revision=0; // pose-free state hash; not collision-free identity
    mat4 world{};
    uint32_t owner=0; // exact two FP32 uint16 words, valid in this frame ONLY
    uint8_t mode=0;
    bool historyEligible=true;
    bool graphCurrentOnly=false; // graph PSO: never use the ordinary receiver mapping
    SurfaceRayHistoryProof graphHistory{}; // opt-in certified material-local ray-grid route
};
inline bool validTemporalReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept {
    if(sources.empty()||sources.size()>maxTemporalReceiverSources)return false;
    for(size_t i=0;i<sources.size();++i){
        const auto& s=sources[i];
        if(!s.owner||!s.key.entity||!s.key.modelNamespace||!s.key.indexCount||
           s.mode>4||(s.key.frameLocal&&s.historyEligible)||
           s.key.strataCluster!=s.graphHistory.strataPairedOnly||
           (s.key.strataCluster&&(!s.graphHistory.generation||s.key.frameLocal||s.historyEligible||!s.graphCurrentOnly||
               s.key.modelNamespace!=uint64_t(reinterpret_cast<uintptr_t>(s.graphHistory.trianglePatch.get()))))||
           (s.graphCurrentOnly&&(s.historyEligible||s.mode!=3))||
           (s.graphHistory.generation&&(!s.graphCurrentOnly||s.key.frameLocal||
                                        !validSurfaceRayHistoryProof(s.graphHistory)))||
           !rigidTemporalTransform(s.world))return false;
        for(size_t j=0;j<i;++j)
            if(s.owner==sources[j].owner||s.key==sources[j].key)return false;
    }
    return true;
}
// Both the current frame and the last successful metadata store must
// have one coherent canonical phase, projection and native extent. A
// frame containing contradictory graph certificates cannot authorize
// route 4, even if an individual receiver would otherwise match.
inline bool nativeGraphJitterFrameMatches(std::span<const TemporalReceiverSource> sources,
        const mat4& projection,uint32_t width,uint32_t height,float2 phase)noexcept{
    if(!validSurfaceRayNativeJitter(phase,width,height))return false;
    bool found=false;
    for(const auto& source:sources){
        const auto& proof=source.graphHistory;
        if(!proof.generation)continue;
        if(!source.graphCurrentOnly||!validSurfaceRayHistoryProof(proof)||
           proof.width!=width||proof.height!=height||!sameTemporalTransform(proof.projection,projection)||
           !surfaceRayHistoryGridMatches(proof,true,phase))return false;
        found=true;
    }
    return found;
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
    if(!source)return nullptr;
    if(pixel.w==3.f||pixel.w==4.f){
        if(!source->graphCurrentOnly||!validSurfaceRayHistoryProof(source->graphHistory)||
           source->graphHistory.nativeJitterGrid!=(pixel.w==4.f))return nullptr;
    }else if(pixel.w!=(source->mode>=2?2.f:1.f))return nullptr;
    return source;
}
inline const TemporalReceiverSource* matchPreviousTemporalReceiver(
        const TemporalReceiverSource& current,std::span<const TemporalReceiverSource> previous) noexcept {
    // Tables are separately validated on publication. Compare the stable
    // key AND pose-free material/geometry revision; owner is irrelevant.
    if(!current.historyEligible||current.key.frameLocal||current.graphCurrentOnly)return nullptr;
    for(const auto& s:previous)
        if(s.historyEligible&&!s.key.frameLocal&&!s.graphCurrentOnly&&s.key==current.key&&
           s.revision==current.revision&&s.mode==current.mode)return &s;
    return nullptr;
}
inline bool temporalReceiverPreviousProjection(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current,const mat4& previousViewProjection,mat4& out) noexcept {
    if(!previous.historyEligible||!current.historyEligible||
       previous.graphCurrentOnly||current.graphCurrentOnly||
       previous.key.frameLocal||current.key.frameLocal||
       previous.key!=current.key||previous.revision!=current.revision||previous.mode!=current.mode||
       !rigidTemporalTransform(previous.world)||!rigidTemporalTransform(current.world)||
       !finiteTemporalMatrix(previousViewProjection))return false;
    const auto mapped=previousViewProjection*previous.world*current.world.inverse();
    if(!finiteTemporalMatrix(mapped))return false;
    out=mapped;return true;
}
// Uniform rows for the canonical temporal variant. Zero rows are not
// valid mappings. Store previous owner words, not current frame ordinals.
// A negative previous low owner word is the graph-grid mapping tag:
// the first projection vec4 then holds exact integer XY pixel shift
// and a valid w=1. A negative prior high word stores the metric tolerance
// of a point mapping; the next zero-owner slot stores the inverse matrix.
// Both routes require a full graph-hit pixel.
struct ReceiverMotionMapping {
    float owners[4]{};
    float previousProjection[16]{};
};
static_assert(sizeof(ReceiverMotionMapping)==80);
using ReceiverMotionMappings=std::array<ReceiverMotionMapping,maxTemporalReceiverSources>;
struct GraphReceiverMappingContext {
    mat4 projection{};
    uint32_t width=0,height=0;
    bool pointHistory=false; // separate opt-in after exact/ordinary mappings
    bool nativeJitterHistory=false;
    float2 currentJitterUv{},previousJitterUv{};
};
inline uint32_t buildReceiverMotionMappings(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const mat4& previousViewProjection,
        ReceiverMotionMappings& out,const GraphReceiverMappingContext* graph=nullptr,
        uint32_t* graphMapped=nullptr,uint32_t* pointMapped=nullptr) noexcept {
    out={};if(graphMapped)*graphMapped=0;if(pointMapped)*pointMapped=0;
    if(!validTemporalReceiverTable(current)||!validTemporalReceiverTable(previous))return 0;
    uint32_t count=0;
    for(const auto& source:current){
        if(source.graphCurrentOnly){
            // No graph -> ordinary or ordinary -> graph mapping even if
            // both permutations happen to use physical mode 3.
            if(!graph||source.owner>maxTemporalReceiverSources||
               !validSurfaceRayHistoryProof(source.graphHistory)||
               source.graphHistory.width!=graph->width||source.graphHistory.height!=graph->height||
               !sameTemporalTransform(source.graphHistory.projection,graph->projection)||
               !surfaceRayHistoryGridMatches(source.graphHistory,graph->nativeJitterHistory,graph->currentJitterUv))continue;
            for(const auto& old:previous){
                float2 shift{};
                if(!old.graphCurrentOnly||old.owner>maxTemporalReceiverSources||
                   old.key!=source.key||old.revision!=source.revision||old.mode!=source.mode||
                   !sameTemporalTransform(old.graphHistory.projection,previousViewProjection)||
                   !surfaceRayHistoryGridMatches(old.graphHistory,graph->nativeJitterHistory,graph->previousJitterUv)||
                   !surfaceRayHistoryPixelShift(old.graphHistory,source.graphHistory,old.world,source.world,shift))continue;
                auto& row=out[count++];
                row.owners[0]=float(source.owner);row.owners[2]=-float(old.owner);
                row.previousProjection[0]=shift.x;row.previousProjection[1]=shift.y;row.previousProjection[3]=1.f;
                if(graphMapped)++*graphMapped;
                break;
            }
            continue;
        }
        const auto* old=matchPreviousTemporalReceiver(source,previous);
        mat4 mapped;
        if(!old||!temporalReceiverPreviousProjection(*old,source,previousViewProjection,mapped))continue;
        auto& row=out[count++];
        row.owners[0]=float(source.owner&65535u);row.owners[1]=float(source.owner>>16u);
        row.owners[2]=float(old->owner&65535u);row.owners[3]=float(old->owner>>16u);
        for(unsigned i=0;i<16;++i)row.previousProjection[i]=mapped.m[i];
    }
    // Preserve all exact and ordinary rows first. A point mapping uses
    // two slots but counts as one source; the auxiliary row has zero owners.
    uint32_t used=count;
    if(graph&&graph->pointHistory)for(const auto& source:current){
        if(used+1>=out.size())break;
        if(!source.graphCurrentOnly||source.owner>maxTemporalReceiverSources||
           !validSurfaceRayHistoryProof(source.graphHistory)||
           source.graphHistory.width!=graph->width||source.graphHistory.height!=graph->height||
           !sameTemporalTransform(source.graphHistory.projection,graph->projection)||
               !surfaceRayHistoryGridMatches(source.graphHistory,graph->nativeJitterHistory,graph->currentJitterUv))continue;
        bool mappedAlready=false;
        for(uint32_t i=0;i<used;++i)if(out[i].owners[0]==float(source.owner)&&out[i].owners[1]==0.f)mappedAlready=true;
        if(mappedAlready)continue;
        for(const auto& old:previous){
            mat4 mapped,inverse,priorClip;float tolerance=0.f;
            if(!old.graphCurrentOnly||old.owner>maxTemporalReceiverSources||
               old.key!=source.key||old.revision!=source.revision||old.mode!=source.mode||
               !sameTemporalTransform(old.graphHistory.projection,previousViewProjection)||
                   !surfaceRayHistoryGridMatches(old.graphHistory,graph->nativeJitterHistory,graph->previousJitterUv)||
               !surfaceRayHistoryPointProjection(old.graphHistory,source.graphHistory,old.world,source.world,
                   mapped,inverse,tolerance,&priorClip))continue;
            auto& row=out[used++];auto& aux=out[used++];
            row.owners[0]=float(source.owner);row.owners[2]=-float(old.owner);row.owners[3]=-tolerance;
            for(unsigned i=0;i<16;++i){row.previousProjection[i]=priorClip.m[i];aux.previousProjection[i]=inverse.m[i];}
            ++count;if(graphMapped)++*graphMapped;if(pointMapped)++*pointMapped;
            break;
        }
    }
    return count;
}
// Production receiver replay is model-only and bounded to 32 slots.
// Keep the general raw RGBA32F interchange and CPU lookup intact; compact
// private history is admitted only for these exact small frame-local IDs.
inline bool validCompactReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept {
    if(!validTemporalReceiverTable(sources))return false;
    for(const auto& s:sources)if(s.owner>maxTemporalReceiverSources)return false;
    return true;
}
// Lossless D32 bit representation in *numeric* FP16 channels. Integers
// 0..2047 (11 bits) and 0..1023 (10 bits) are exactly representable in half;
// no NaN payload, normalized-depth quantization or half subnormal encoding.
// The fourth lane preserves legacy 2*owner + (route-1) for routes 1/2.
// Full graph-hit route 3 uses 129..160; native jitter graph route 4
// uses 193..224. Zero/gaps are invalid. All tags remain exact FP16 integers.
inline bool packTemporalReceiverHistory(float4 raw,float4& out) noexcept {
    out={};
    if(!(raw.x>=0.f&&raw.x<1.f&&raw.y>=1.f&&raw.y<=float(maxTemporalReceiverSources)&&
        raw.z==0.f&&std::floor(raw.y)==raw.y&&(raw.w==1.f||raw.w==2.f||raw.w==3.f||raw.w==4.f)))return false;
    const uint32_t bits=std::bit_cast<uint32_t>(raw.x==0.f?0.f:raw.x);
    const float tag=raw.w==4.f?192.f+raw.y:(raw.w==3.f?128.f+raw.y:raw.y*2.f+raw.w-1.f);
    out={float(bits&2047u),float((bits>>11u)&2047u),float(bits>>22u),tag};
    return true;
}
inline bool unpackTemporalReceiverHistory(float4 packed,float4& raw) noexcept {
    raw={1,0,0,0};
    const auto integral=[](float v,float hi){return v>=0.f&&v<=hi&&std::floor(v)==v;};
    if(!integral(packed.x,2047.f)||!integral(packed.y,2047.f)||!integral(packed.z,1023.f)||
       !integral(packed.w,192.f+float(maxTemporalReceiverSources))||packed.w<2.f||
       (packed.w>2.f*float(maxTemporalReceiverSources)+1.f&&packed.w<129.f)||
       (packed.w>160.f&&packed.w<193.f))return false;
    const uint32_t bits=uint32_t(packed.x)|(uint32_t(packed.y)<<11u)|(uint32_t(packed.z)<<22u);
    const float d=std::bit_cast<float>(bits);
    if(!(d>=0.f&&d<1.f))return false;
    const uint32_t tag=uint32_t(packed.w);
    raw=tag>=193u?float4{d,float(tag-192u),0.f,4.f}:
        tag>=129u?float4{d,float(tag-128u),0.f,3.f}:
        float4{d,float(tag>>1u),0.f,float(1u+(tag&1u))};
    return true;
}
// One 8 B/px lossless packed metadata history; existing colour ping-pong
// costs 16 B/px. This is the total camera-private history quota, not VRAM.
constexpr uint32_t temporalReceiverHistoryBytesPerPixel=24;
inline bool temporalReceiverHistoryBudget(int w,int h,uint32_t maxMiB) noexcept {
    return temporalReceiverBudget(w,h,1)&&(!maxMiB||
        uint64_t(w)*uint64_t(h)*temporalReceiverHistoryBytesPerPixel<=uint64_t(maxMiB)*1024u*1024u);
}
constexpr uint32_t maxTemporalReceiverHistoryViews=4;

// Optional replay yields under genuine completed *per-view* GPU pressure.
// Hysteresis counts distinct fresh samples only; no CPU time, frame count
// or stale whole-frame query is treated as a measured GPU interval.
struct ReceiverReplayGovernor {
    uint64_t lastSequence=0;
    uint8_t high=0,low=0;
    bool throttled=false;
    void observe(uint64_t sequence,double gpuMs,double targetMs,bool fresh) noexcept {
        if(!fresh||!sequence||sequence<=lastSequence||!std::isfinite(gpuMs)||gpuMs<=0.||
           !std::isfinite(targetMs)||targetMs<=0.)return;
        lastSequence=sequence;
        if(!throttled){
            low=0;
            high=gpuMs>=targetMs*1.25?uint8_t(high+1):0u;
            if(high>=2){throttled=true;high=0;}
        }else{
            high=0;
            low=gpuMs<=targetMs*.8?uint8_t(low+1):0u;
            if(low>=4){throttled=false;low=0;}
        }
    }
};
struct TemporalReceiverTargets {
    gfx::TextureHandle metadata{},scratchDepth{},sceneDepth{};
    int width=0,height=0;
    uint64_t view=0,fence=0,frameSerial=0;
    bool nativeMrt=false; // compact current metadata, shares actual scene depth
};
inline bool validTemporalReceiverTargets(gfx::Device& dev,const TemporalReceiverTargets& t,
        gfx::TextureHandle nativeDepth,int w,int h) {
    if(!t.fence||t.fence!=dev.gpuSubmissionFence()||t.frameSerial!=dev.frameSerial()||
       t.width!=w||t.height!=h||t.sceneDepth!=nativeDepth||!temporalReceiverBudget(w,h,1)||
       !t.metadata.valid()||!nativeDepth.valid()||t.metadata==nativeDepth)return false;
    if(t.nativeMrt){
        if(t.scratchDepth.valid())return false;
    }else if(!t.scratchDepth.valid()||t.scratchDepth==nativeDepth||t.metadata==t.scratchDepth)return false;
    const auto exact=[&](gfx::TextureHandle tex,gfx::PixelFormat fmt){
        gfx::TextureInfo info{};
        return dev.textureInfo(tex,info)&&info.width==w&&info.height==h&&info.format==fmt;
    };
    return exact(t.metadata,t.nativeMrt?gfx::PixelFormat::RGBA16F:gfx::PixelFormat::RGBA32F)&&
        (t.nativeMrt||exact(t.scratchDepth,gfx::PixelFormat::Depth))&&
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
    if(!frame.encoded||frame.targets.view!=view||
       !temporalReceiverBudget(w,h,frame.sources.size())||!validTemporalReceiverTable(frame.sources)||
       !validTemporalReceiverTargets(dev,frame.targets,nativeDepth,w,h))return false;
    for(const auto& source:frame.sources)
        if(source.graphHistory.generation&&(frame.targets.nativeMrt||
           source.graphHistory.width!=uint32_t(w)||source.graphHistory.height!=uint32_t(h)))return false;
    return true;
}
} // namespace aiverse::render::macro

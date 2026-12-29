#pragma once
// Current native-centre replay metadata and bounded source lookup.
// No history ownership: a consumer must verify actual native depth at
// each sampled pixel, and never compare transient owner words across frames.
#include "MacroRigidMotion.h"
#include "MacroSurfaceRayHistory.h"
#include "engine/gfx/Gfx.h"
#include <span>
#include <array>

namespace nemi::render::macro {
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
bool validTemporalReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept;
// Both the current frame and the last successful metadata store must
// have one coherent canonical phase, projection and native extent. A
// frame containing contradictory graph certificates cannot authorize
// route 4, even if an individual receiver would otherwise match.
bool nativeGraphJitterFrameMatches(std::span<const TemporalReceiverSource> sources,
        const mat4& projection,uint32_t width,uint32_t height,float2 phase)noexcept;
inline const TemporalReceiverSource* temporalReceiverByOwner(
        std::span<const TemporalReceiverSource> sources,uint32_t owner) noexcept {
    if(!owner)return nullptr;
    for(const auto& s:sources)if(s.owner==owner)return &s;
    return nullptr;
}
// CPU reference of the future consumer's current/native-depth guard.
// Depth is not identity: matching depth still cannot disambiguate a
// coplanar tie. Never compare owner words directly to the previous frame.
bool temporalReceiverDepthMatch(float replay,float native) noexcept;
const TemporalReceiverSource* decodeTemporalReceiver(float4 pixel,float nativeDepth,
        std::span<const TemporalReceiverSource> sources) noexcept;
const TemporalReceiverSource* matchPreviousTemporalReceiver(
        const TemporalReceiverSource& current,std::span<const TemporalReceiverSource> previous) noexcept;
bool temporalReceiverPreviousProjection(const TemporalReceiverSource& previous,
        const TemporalReceiverSource& current,const mat4& previousViewProjection,mat4& out) noexcept;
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
uint32_t buildReceiverMotionMappings(std::span<const TemporalReceiverSource> current,
        std::span<const TemporalReceiverSource> previous,const mat4& previousViewProjection,
        ReceiverMotionMappings& out,const GraphReceiverMappingContext* graph=nullptr,
        uint32_t* graphMapped=nullptr,uint32_t* pointMapped=nullptr) noexcept;
// Production receiver replay is model-only and bounded to 32 slots.
// Keep the general raw RGBA32F interchange and CPU lookup intact; compact
// private history is admitted only for these exact small frame-local IDs.
bool validCompactReceiverTable(std::span<const TemporalReceiverSource> sources) noexcept;
// Lossless D32 bit representation in *numeric* FP16 channels. Integers
// 0..2047 (11 bits) and 0..1023 (10 bits) are exactly representable in half;
// no NaN payload, normalized-depth quantization or half subnormal encoding.
// The fourth lane preserves legacy 2*owner + (route-1) for routes 1/2.
// Full graph-hit route 3 uses 129..160; native jitter graph route 4
// uses 193..224. Zero/gaps are invalid. All tags remain exact FP16 integers.
bool packTemporalReceiverHistory(float4 raw,float4& out) noexcept;
bool unpackTemporalReceiverHistory(float4 packed,float4& raw) noexcept;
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
    void observe(uint64_t sequence,double gpuMs,double targetMs,bool fresh) noexcept;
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
} // namespace nemi::render::macro

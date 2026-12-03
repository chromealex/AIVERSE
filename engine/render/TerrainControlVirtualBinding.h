// Adapter to the existing indexed virtual texture streamer. No duplicate
// page table, disk queue, residency cache or texture allocation.
// All mutations of the borrowed streamers remain with their host owner.
#pragma once
#include "engine/render/TerrainControlMaterial.h"
#include "engine/render/TerrainControlStreamedHeight.h"
#include "engine/gfx/VirtualTextureFeedbackPass.h"
#include <functional>
#include <memory>

namespace aiverse::render {
enum class TerrainControlTextureMode:uint8_t {Direct,Auto,Virtual};
enum class TerrainControlVirtualChannel:uint8_t {BaseAo,NormalRoughness,Height};

struct TerrainControlVirtualDomain {
    std::shared_ptr<gfx::VirtualTextureFileStreamer> stream;
    float gutterPixels=2.f,mipBias=0.f;
    // The disk streamer currently reads linear RGBA8. Color RGB must be
    // authored/converted to linear; AO, normal, roughness and height are
    // already data channels. Gutters must be authored for repeat wrap.
    bool linearRepeatPagesCertified=false;
};
struct TerrainControlVirtualMaterial {
    std::string materialAsset;
    std::array<int32_t,3> layers{-1,-1,-1}; // -1 => direct array for channel
};
struct TerrainControlVirtualAssets {
    std::array<TerrainControlVirtualDomain,3> domains;
    std::vector<TerrainControlVirtualMaterial> resolved;
    std::shared_ptr<const void> retain;
    // Owner certifies resource generation, GPU use, and exclusive
    // mutation ordering for ALL three canonical streamers. The callbacks
    // are owner-thread checks; neither may wait or mutate the stream.
    std::function<bool(gfx::Device&,uint64_t)> markUsed;
    std::function<bool(gfx::Device&)> canPump;
    std::shared_ptr<const TerrainControlStreamedHeight> verifiedHeight;
};

struct alignas(16) TerrainControlVirtualUniforms {
    std::array<std::array<int32_t,4>,32> layers{}; // xyz logical layers, w reserved
    std::array<std::array<float,4>,3> params{}; // logical texels X/Y, gutter, mip bias
    std::array<std::array<int32_t,4>,3> layout{}; // base tiles X/Y, mip count, layer count
    std::array<int32_t,4> feedback{}; // channel, overlay selector, detile anchor, upper mip
    std::array<float,4> feedbackScale{1,1,0,0}; // feedback/main viewport derivative scale
};
static_assert(sizeof(TerrainControlVirtualUniforms)==640);

struct TerrainControlVirtualDomainView {
    gfx::TextureHandle atlas{},table{};
    int tilesX=0,tilesY=0,mips=0,layers=0,pageSize=0;
    uint64_t resourceEpoch=0;
};
struct TerrainControlVirtualView {
    std::shared_ptr<const TerrainControlVirtualAssets> assets;
    std::array<TerrainControlVirtualDomainView,3> domains{};
    TerrainControlVirtualUniforms uniforms{};
    // Immutable material-generation policy, not current page residency.
    // These height channels always use the already bound direct array.
    uint32_t stableDirectHeightMask=0;
};
using TerrainControlVirtualLease=std::shared_ptr<const TerrainControlVirtualView>;
inline constexpr int kTerrainControlVirtualTextureSlots=13;

// The existing negative layer sentinel selects direct sampling in
// BOTH color and feedback shaders. No page-table or shader ABI changes.
inline void terrainControlApplyStableDirectHeight(TerrainControlVirtualUniforms& u,uint32_t mask) noexcept {
    for(uint32_t slot=0;slot<32;++slot)
        if(mask&(uint32_t(1)<<slot))u.layers[slot][2]=-1;
}
inline bool terrainControlVirtualHeightDirect(const TerrainControlVirtualUniforms& u,
        uint32_t a,uint32_t b) noexcept {
    return a<32&&b<32&&u.layers[a][2]==-1&&u.layers[b][2]==-1;
}

inline bool terrainControlVirtualDomainCurrent(const TerrainControlVirtualDomain& domain,
        const TerrainControlVirtualDomainView& view) {
    if(!domain.stream||!domain.stream->ready()||
       domain.stream->resourceEpoch()!=view.resourceEpoch)return false;
    const auto& c=domain.stream->atlasStreamer().configuration();
    return c.indexedMipTable&&c.tilesX==view.tilesX&&c.tilesY==view.tilesY&&
           c.mipLevels==view.mips&&c.virtualLayers==view.layers&&c.physicalPageSize==view.pageSize&&
           domain.stream->physicalAtlas()==view.atlas&&domain.stream->indexedMipPageTableTexture()==view.table;
}
inline bool terrainControlVirtualCurrent(const TerrainControlVirtualLease& view) {
    if(!view||!view->assets||!view->assets->retain||!view->assets->markUsed||!view->assets->canPump)return false;
    for(size_t c=0;c<3;++c)if(!terrainControlVirtualDomainCurrent(view->assets->domains[c],view->domains[c]))return false;
    return true;
}

// The canonical sample helper computes physical-page addressing on a
// power-of-two mip-zero grid. Require that geometry for feedback parity;
// also enforce the existing feedback codec's 16-layer/2048-tile limits.
inline bool terrainControlVirtualLayoutValid(int x,int y,int mips,int layers,int pageSize,float gutter,float bias) {
    const auto pow2=[](int v){return v>0&&v<=2048&&(v&(v-1))==0;};
    if(!pow2(x)||!pow2(y)||x!=y||layers<1||layers>16||mips<1||mips>12||
       pageSize<4||pageSize>4096||!std::isfinite(gutter)||gutter<1||
       std::floor(gutter)!=gutter||2*gutter>=float(pageSize)||!std::isfinite(bias)||std::abs(bias)>8)
        return false;
    int required=1;for(int n=std::max(x,y);n>1;n>>=1)++required;
    return mips==required;
}

inline TerrainControlVirtualLease prepareTerrainControlVirtual(gfx::Device& d,
        const terrain::TerrainMaterialPalette& palette,
        const std::shared_ptr<const TerrainControlVirtualAssets>& assets,
        std::span<const gfx::TextureResourceInfo> resources,uint32_t stableDirectHeightMask=0,
        const TerrainControlResolvedPalette* directPalette=nullptr,const void* directOwner=nullptr,
        const gfx::TextureResourceInfo* directHeight=nullptr) {
    if(!assets||!assets->retain||!assets->markUsed||!assets->canPump||
       d.maxFragmentTextureSlots()<kTerrainControlVirtualTextureSlots||
       d.maxUniformBytes()<sizeof(TerrainControlVirtualUniforms)||assets->resolved.size()>4096)return {};
    TerrainControlVirtualView out;out.assets=assets;
    auto& u=out.uniforms;
    for(auto& row:u.layers)row={-1,-1,-1,0};
    std::array<gfx::TextureHandle,6> handles{};
    for(size_t i=0;i<3;++i) {
        const auto& domain=assets->domains[i];
        if(!domain.stream||domain.stream->device()!=&d||!domain.stream->ready()||
           !domain.linearRepeatPagesCertified)return {};
        const auto& c=domain.stream->atlasStreamer().configuration();
        if(!c.indexedMipTable||c.physicalFormat!=gfx::PixelFormat::RGBA8||
           !terrainControlVirtualLayoutValid(c.tilesX,c.tilesY,c.mipLevels,c.virtualLayers,
                c.physicalPageSize,domain.gutterPixels,domain.mipBias))return {};
        auto& v=out.domains[i];
        v={domain.stream->physicalAtlas(),domain.stream->indexedMipPageTableTexture(),
           c.tilesX,c.tilesY,c.mipLevels,c.virtualLayers,c.physicalPageSize,domain.stream->resourceEpoch()};
        const auto* atlas=terrainControlTextureResource(resources,v.atlas);
        const auto* table=terrainControlTextureResource(resources,v.table);
        if(!terrainControlSampledArray(atlas)||!terrainControlSampledArray(table)||
           atlas->format!=gfx::PixelFormat::RGBA8||table->format!=gfx::PixelFormat::RGBA8||
           atlas->width!=c.physicalPageSize||atlas->height!=c.physicalPageSize||
           atlas->arrayLayers!=c.physicalPages||atlas->mipLevels!=c.physicalMipLevels||
           table->width!=c.tilesX||table->height!=c.tilesY||
           table->arrayLayers!=c.virtualLayers*c.mipLevels||table->mipLevels!=1)return {};
        handles[2*i]=v.atlas;handles[2*i+1]=v.table;
        const float interior=float(c.physicalPageSize)-2*domain.gutterPixels;
        u.params[i]={float(c.tilesX)*interior,float(c.tilesY)*interior,domain.gutterPixels,domain.mipBias};
        u.layout[i]={c.tilesX,c.tilesY,c.mipLevels,c.virtualLayers};
    }
    for(size_t i=0;i<handles.size();++i)for(size_t j=0;j<i;++j)if(handles[i]==handles[j])return {};
    bool anyVirtual=false;uint32_t usedMask=0;
    for(size_t i=0;i<32;++i)if(palette[i]) {
        usedMask|=uint32_t(1)<<i;
        const TerrainControlVirtualMaterial* match=nullptr;
        for(const auto& item:assets->resolved)if(item.materialAsset==palette[i]->materialAsset) {
            if(match)return {};match=&item;
        }
        if(!match)continue;
        for(size_t c=0;c<3;++c) {
            const int layer=match->layers[c];
            if(layer< -1||layer>=out.domains[c].layers)return {};
            u.layers[i][c]=layer;anyVirtual|=layer>=0;
        }
    }
    if(!anyVirtual||(stableDirectHeightMask&~usedMask))return {};
    // Validate the originally requested VT bindings first. An explicit
    // stable-height policy may route the only virtual channel to direct;
    // that does not make an invalid VT domain valid or silently switch mode.
    uint32_t useDirect=stableDirectHeightMask;
    const auto& domain=assets->domains[2];
    if(assets->verifiedHeight&&domain.stream->pageValidator()==assets->verifiedHeight.get()&&
       directPalette&&directHeight&&directOwner){
        const auto& cfg=domain.stream->atlasStreamer().configuration();
        for(uint32_t slot=0;slot<32;++slot){
            const auto bit=uint32_t(1)<<slot;
            if((stableDirectHeightMask&bit)&&assets->verifiedHeight->matches(directOwner,*directHeight,cfg,
                    domain.gutterPixels,domain.mipBias,u.layers[slot][2],uint32_t(directPalette->slots[slot].values[2]))){
                u.layers[slot][3]=1;
                useDirect&=~bit;
            }
        }
    }
    out.stableDirectHeightMask=useDirect;
    terrainControlApplyStableDirectHeight(u,useDirect);
    return std::make_shared<const TerrainControlVirtualView>(std::move(out));
}

// Feedback sessions may keep the same physical atlas/page-table handles
// across an asset policy edit. The logical routes are also part of their
// immutable identity: an old height capture must not authorize the new map.
inline bool terrainControlVirtualSameRouting(const TerrainControlVirtualLease& a,
        const TerrainControlVirtualLease& b) noexcept {
    return a&&b&&a->assets==b->assets&&a->stableDirectHeightMask==b->stableDirectHeightMask&&
        a->uniforms.layers==b->uniforms.layers;
}

inline bool pinTerrainControlVirtual(gfx::Device& d,const TerrainControlVirtualLease& view) {
    if(!d.gpuSubmissionFence()||!d.gpuHealthy()||!terrainControlVirtualCurrent(view))return false;
    for(const auto& domain:view->assets->domains)if(domain.stream->device()!=&d)return false;
    return view->assets->markUsed(d,d.gpuSubmissionFence());
}
inline void bindTerrainControlVirtual(gfx::Device& d,const TerrainControlVirtualView& view) {
    for(int c=0;c<3;++c) {
        d.setTexture(7+2*c,view.domains[size_t(c)].atlas);
        d.setTexture(8+2*c,view.domains[size_t(c)].table);
    }
    d.setUniforms(3,&view.uniforms,sizeof view.uniforms);
}

// Feedback is one exact RGBA8 page ID per pixel, per selected domain.
// Cycle base/overlay, the four actual detile taps and both mip endpoints;
// no CPU-projected approximation of virtual UV visibility is used.
struct TerrainControlFeedbackSelection {
    TerrainControlVirtualChannel channel=TerrainControlVirtualChannel::BaseAo;
    uint8_t overlay=0,anchor=0,upperMip=0;
    float derivativeScaleX=1,derivativeScaleY=1;
};
inline TerrainControlFeedbackSelection terrainControlFeedbackSelection(uint64_t frame,
        float scaleX=1,float scaleY=1) {
    const uint32_t i=uint32_t(frame%48);
    return {static_cast<TerrainControlVirtualChannel>(i%3),uint8_t((i/3)%2),
            uint8_t((i/6)%4),uint8_t(i/24),scaleX,scaleY};
}
// Keep the canonical 48-entry cycle (channel, overlay, tap, mip), but
// skip channels with no virtual layer in this immutable publication.
// Inactive height is not a request for the fallback/parent pages.
inline uint32_t terrainControlVirtualActiveChannels(const TerrainControlVirtualUniforms& u) noexcept {
    uint32_t mask=0;
    for(const auto& row:u.layers)for(uint32_t c=0;c<3;++c)
        if(row[c]>=0)mask|=uint32_t(1)<<c;
    return mask;
}
inline std::optional<uint32_t> terrainControlFeedbackNextActiveSequence(
        uint32_t sequence,uint32_t activeChannels) noexcept {
    activeChannels&=7u;
    if(!activeChannels)return std::nullopt;
    for(uint32_t i=0;i<3;++i){
        const uint32_t next=(sequence%48u+i)%48u;
        if(activeChannels&(uint32_t(1)<<(next%3u)))return next;
    }
    return std::nullopt;
}

inline std::optional<TerrainControlVirtualUniforms> terrainControlFeedbackUniforms(
        const TerrainControlVirtualLease& view,TerrainControlFeedbackSelection s) {
    if(!terrainControlVirtualCurrent(view)||uint32_t(s.channel)>=3||s.overlay>1||s.anchor>3||s.upperMip>1||
       !std::isfinite(s.derivativeScaleX)||!std::isfinite(s.derivativeScaleY)||
       s.derivativeScaleX<=0||s.derivativeScaleY<=0||s.derivativeScaleX>16||s.derivativeScaleY>16)return {};
    auto u=view->uniforms;
    u.feedback={int32_t(s.channel),s.overlay,s.anchor,s.upperMip};
    u.feedbackScale={s.derivativeScaleX,s.derivativeScaleY,0,0};
    return u;
}
} // namespace aiverse::render

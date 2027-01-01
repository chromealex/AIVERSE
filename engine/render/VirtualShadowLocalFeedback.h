// Per-view, per-bank local receiver feedback owner. Reuses the existing VT
// pass/decoder and exact captured map identity. No shadow atlas allocation.
#pragma once
#include "VirtualShadowLocalRaster.h"
#include "VirtualShadowLocalSampling.h"
#include "SunShadowProjection.h"
#include "ShadowPageCards.h"
#include "engine/gfx/VirtualTextureFeedbackPass.h"
#include "shaders/generated/page_views.h"

namespace nemi::render {
// One map of a lamp for each asked pixel, `phase` turns which one: all have their turn. What was not asked still
// has the shadow map without pages.
struct alignas(16) LocalShadowFeedbackUniforms {
    mat4 inverseViewProj;
    float4 source{},grid{},control{}; // width,height,clip convention,flipY; grid; count,phase
    std::array<mat4,kLocalShadowLayers> projections{};
    std::array<float4,kLocalShadowLayers> layers{}; // x = actual layer
};
static_assert(sizeof(LocalShadowFeedbackUniforms)==(7+5*kLocalShadowLayers)*16);
inline bool localShadowMakeFeedbackUniforms(const LocalShadowProjectionSet& set,
        const mat4& vp,int width,int height,int w,int h,bool zeroToOne,bool flipY,
        unsigned phase,LocalShadowFeedbackUniforms& out){
    out={};
    if(!set.valid()||width<1||height<1||w<1||h<1||w>width||h>height)return false;
    mat4 inv;
    if(!shadowViewInverse(vp,inv))return false;
    LocalShadowFeedbackUniforms u{};
    u.inverseViewProj=inv;
    u.source={float(width),float(height),zeroToOne?1.f:0.f,flipY?1.f:0.f};
    u.grid={float(w),float(h),w<width?((phase&1u)?.25f:-.25f):0.f,
        h<height?((phase&2u)?.25f:-.25f):0.f};
    size_t count=0;
    for(size_t layer=0;layer<set.frame.maps.size();++layer){
        if(!set.frame.maps[layer].valid())continue;
        if(!set.projections[layer].matrix(true,u.projections[count]))return false;
        u.layers[count++]={float(layer),0,0,0};
    }
    u.control={float(count),float(phase%count),0,0};
    out=u;return true;
}
inline constexpr uint64_t kLocalShadowFeedbackAge=16;
struct LocalShadowFeedbackStats {
    uint64_t capturedFence=0,consumedFence=0;
    size_t direct=0,expanded=0,stale=0,omitted=0;
    bool pending=false;
};
void localShadowExpandRequests(std::span<const gfx::VirtualTextureVisibleRegion> regions,
        const LocalShadowProjectionSet& captured,const LocalShadowProjectionSet& current,
        std::vector<LocalShadowRequest>& out,LocalShadowFeedbackStats& stats,
        size_t limit=kVirtualShadowMaxRequests);
class LocalShadowReceiverFeedback {
public:
    static constexpr int maxWidth=480,maxHeight=270;
    bool initialize(gfx::Device& d){
        if(device_)return false;
        if(!d.gpuHealthy()||!d.supportsPersistentDepthAtlas()||
           d.maxUniformBytes()<sizeof(LocalShadowFeedbackUniforms))return false;
        auto budget=d.acquireGpuAllocationBudget();
        constexpr size_t bytes=size_t(maxWidth)*maxHeight*8+6*sizeof(float)+3*sizeof(uint16_t);
        if(!budget||!budget->reserve(bytes))return false;
        device_=&d;budget_=std::move(budget);charged_=bytes;
        gfx::VirtualTextureFeedbackConfig cfg;
        cfg.tilesX=cfg.tilesY=kLocalShadowTiles;cfg.mipLevels=1;cfg.virtualLayers=kLocalShadowLayers;
        cfg.maxUniquePages=cfg.maxVisibleRegions=kVirtualShadowMaxRequests;
        cfg.maxReadbackPixels=size_t(maxWidth)*maxHeight;
        gfx::VirtualTexturePrefetchConfig prefetch;
        prefetch.tilesX=prefetch.tilesY=kLocalShadowTiles;prefetch.mipLevels=1;prefetch.virtualLayers=kLocalShadowLayers;
        if(!pass_.initialize(d,maxWidth,maxHeight,cfg,prefetch,8,true))return false;
        ready_=card_.make(d,page_views::lamps::kVertex,page_views::lamps::kFragment,page_views::lamps::kMetal,"local VSM receiver feedback");
        return ready_;
    }
    bool prepare(const LocalShadowProjectionSet& set){
        requests_.clear();current_={};
        if(!ready_||!device_||!device_->gpuHealthy()||!set.valid())return false;
        current_=set;
        if(pass_.takeVisibleRegions(regions_)){
            consumed_=captured_;stats_.consumedFence=stats_.capturedFence;
        }
        const auto fence=device_->gpuSubmissionFence();
        if(!stats_.consumedFence||fence<stats_.consumedFence||
           fence-stats_.consumedFence>kLocalShadowFeedbackAge){
            regions_.clear();consumed_={};
        }
        localShadowExpandRequests(regions_,consumed_,current_,requests_,stats_);
        stats_.pending=pass_.pending();return true;
    }
    bool capture(gfx::TextureHandle depth,const mat4& vp){
        if(!ready_||!device_||!current_.valid()||pass_.pending()||pass_.readyToSubmit())return false;
        auto& d=*device_;const auto fence=d.gpuSubmissionFence();
        if(!fence||fence<=stats_.capturedFence)return false;
        gfx::TextureInfo info{};
        if(!d.textureInfo(depth,info)||info.format!=gfx::PixelFormat::Depth||
           info.sampleCount!=1||!info.depthReplay||info.width<1||info.height<1)return false;
        const int w=std::min(info.width,maxWidth),h=std::min(info.height,maxHeight);
        LocalShadowFeedbackUniforms u;
        if(!localShadowMakeFeedbackUniforms(current_,vp,info.width,info.height,w,h,
            d.info().clipDepthZeroToOne,d.info().renderTargetFlipY,phase_,u))return false;
        if(!pass_.renderAndCapture([&](gfx::Device& gpu){
            return card_.ask(gpu,depth,w,h,&u,sizeof u);
        }))return false;
        captured_=current_;stats_.capturedFence=fence;stats_.pending=true;++phase_;return true;
    }
    std::span<const LocalShadowRequest> requests()const{return requests_;}
    const LocalShadowFeedbackStats& stats()const{return stats_;}
    void releaseAfterIdle(){
        if(device_){
            pass_.shutdown();
            card_.drop(*device_);
            if(budget_&&charged_)budget_->retire(charged_,0);
        }
        device_=nullptr;budget_.reset();charged_=0;ready_=false;phase_=0;
        current_={};captured_={};consumed_={};
        regions_.clear();requests_.clear();stats_={};
    }
private:
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    size_t charged_=0;
    gfx::VirtualTextureFeedbackPass pass_;
    ShadowAskCard card_;
    LocalShadowProjectionSet current_{},captured_{},consumed_{};
    std::vector<gfx::VirtualTextureVisibleRegion> regions_;
    std::vector<LocalShadowRequest> requests_;
    LocalShadowFeedbackStats stats_{};
    unsigned phase_=0;
    bool ready_=false;
};
} // namespace nemi::render

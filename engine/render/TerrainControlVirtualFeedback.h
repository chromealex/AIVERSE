// Optional terrain feedback driver. Reuses VirtualTextureFeedbackPass,
// its async readback decoder/prefetch planner and the existing file streamers.
// No second feedback codec, page cache, worker, or implicit scene scheduler.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"

namespace aiverse::render {
struct TerrainControlFeedbackSettings {
    uint32_t width=256,height=144;
    size_t maxRequestsPerDomain=16;
    size_t maxNewGpuPagesPerDomain=4;
    size_t maxDeferredFrames=8;
};
struct TerrainControlFeedbackStats {
    uint64_t captures=0,refused=0,submittedRequests=0,stagedPages=0;
};

// One session per observer. The caller pumps before the scene is submitted;
// capture is an opt-in extra terrain-only depth-tested pass. Other scene
// occluders are not replayed here (possible excess requests, never inferred
// full-scene occlusion). A failed capture does not change the color route.
class TerrainControlVirtualFeedbackSession final {
public:
    TerrainControlVirtualFeedbackSession()=default;
    TerrainControlVirtualFeedbackSession(const TerrainControlVirtualFeedbackSession&)=delete;
    TerrainControlVirtualFeedbackSession& operator=(const TerrainControlVirtualFeedbackSession&)=delete;
    ~TerrainControlVirtualFeedbackSession(){assert(!device_&&"Terrain VT feedback explicit shutdown required");}

    bool initialize(gfx::Device& d,const TerrainControlVirtualLease& publication,
                    uint64_t observerId,TerrainControlFeedbackSettings settings={}) {
        if(device_||!observerId||!d.gpuSubmissionFence()||!d.gpuHealthy()||!d.canUpdateSharedBuffers()||
           !terrainControlVirtualCurrent(publication)||!settings.width||!settings.height||
           settings.width>2048||settings.height>2048||
           !settings.maxRequestsPerDomain||settings.maxRequestsPerDomain>256||
           !settings.maxNewGpuPagesPerDomain||settings.maxNewGpuPagesPerDomain>64||
           !settings.maxDeferredFrames||settings.maxDeferredFrames>1024)return false;
        for(const auto& domain:publication->assets->domains)if(domain.stream->device()!=&d)return false;
        // Reserve actual logical RGBA8+depth attachments for all domains.
        // RenderTargetSet is the existing target owner. This ledger charge
        // is not a driver memory measurement.
        const size_t bytes=size_t(settings.width)*settings.height*8*3;
        auto budget=d.acquireGpuAllocationBudget();
        if(!budget||!budget->reserve(bytes))return false;
        budget_=std::move(budget);bytes_=bytes;device_=&d;
        publication_=publication;observerId_=observerId;settings_=settings;
        lastFence_=d.gpuSubmissionFence();
        for(size_t c=0;c<3;++c) {
            const auto& domain=publication->domains[c];
            gfx::VirtualTextureFeedbackConfig f;
            f.tilesX=domain.tilesX;f.tilesY=domain.tilesY;f.mipLevels=domain.mips;f.virtualLayers=domain.layers;
            f.maxReadbackPixels=size_t(settings.width)*settings.height;
            gfx::VirtualTexturePrefetchConfig p;
            p.tilesX=f.tilesX;p.tilesY=f.tilesY;p.mipLevels=f.mipLevels;p.virtualLayers=f.virtualLayers;
            p.maxRequestsPerFrame=settings.maxRequestsPerDomain;
            passes_[c]=std::make_unique<gfx::VirtualTextureFeedbackPass>();
            if(!passes_[c]->initialize(d,int(settings.width),int(settings.height),f,p,
                                       settings.maxDeferredFrames,true))
                return false; // explicit shutdown reclaims partial initialization
        }
        ready_=true;return true;
    }

    bool matches(const TerrainControlVirtualLease& publication,uint64_t observerId)const {
        if(!ready_||observerId_!=observerId||!terrainControlVirtualCurrent(publication_)||
           !terrainControlVirtualCurrent(publication)||!terrainControlVirtualSameRouting(publication_,publication))
            return false;
        for(size_t i=0;i<3;++i)
            if(publication_->domains[i].atlas!=publication->domains[i].atlas||
               publication_->domains[i].table!=publication->domains[i].table||
               publication_->domains[i].resourceEpoch!=publication->domains[i].resourceEpoch)return false;
        return true;
    }

    // Only the stream owner may grant the mutation barrier. It must cover
    // other views/users of these domains, not merely this terrain session.
    // The existing streamer queues coarse ancestors first and publishes
    // pages/table updates after successful transfer. Never block GPU/disk.
    bool updateStreaming() {
        if(!ready_||!device_||!device_->gpuHealthy()||!device_->gpuSubmissionFence()||
           !device_->canUpdateSharedBuffers()||!terrainControlVirtualCurrent(publication_)||
           !publication_->assets->canPump(*device_))return false;
        lastFence_=std::max(lastFence_,device_->gpuSubmissionFence());
        bool ok=true;
        for(size_t c=0;c<3;++c) {
            auto& stream=*publication_->assets->domains[c].stream;
            const auto result=passes_[c]->updateStreaming(stream,settings_.maxNewGpuPagesPerDomain);
            stats_.submittedRequests+=result.visibility.submittedNewRequests;
            stats_.stagedPages+=result.stagedGpuPages;ok&=result.streamingReady;
        }
        return ok&&terrainControlVirtualCurrent(publication_);
    }

    // Same view projection, origin, geometry lease and immutable mask as
    // the color pass. Feedback target derivatives are scaled back to the
    // actual scene pixel grid. Only advance the 48-capture schedule when
    // the asynchronous capture was accepted; busy targets retry next time.
    bool captureNext(GeometryClipmapGpuRenderer& geometry,const GeometryClipmapGpuLease& view,
            const TerrainControlPbrLease& material,const std::array<float,16>& vp,
            GeometryClipmapRenderOriginCm origin,int sceneWidth,int sceneHeight,
            const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask={},float morphCells=2.f) {
        const auto refuse=[&]{++stats_.refused;return false;};
        if(!ready_||!device_||!view||!material||
           !matches(material->virtualTexture,view->observerId)||
           !device_->gpuSubmissionFence()||!device_->canUpdateSharedBuffers()||
           sceneWidth<=0||sceneHeight<=0||int(settings_.width)>sceneWidth||
           int(settings_.height)>sceneHeight)return refuse();
        const auto active=terrainControlVirtualActiveChannels(material->virtualTexture->uniforms);
        const auto next=terrainControlFeedbackNextActiveSequence(sequence_,active);
        if(!next)return refuse(); // all channels direct; no feedback draw
        const auto selection=terrainControlFeedbackSelection(*next,
                float(settings_.width)/float(sceneWidth),float(settings_.height)/float(sceneHeight));
        const auto c=size_t(selection.channel);
        auto& pass=*passes_[c];
        if(pass.active()||pass.pending()||pass.readyToSubmit())return refuse();
        if(view&&view->bakedMorph&&!mask)return refuse();
        if(mask&&(!geometry.ownsMasked(view,*mask)||!geometry.prepareMasked(view,mask)))return refuse();
        if(!geometry.prepareVirtualFeedback(view,material,origin,mask&&!mask->transition.empty()))return refuse();
        const auto green=std::array<float,3>{0.28f,0.36f,0.19f};
        lastFence_=std::max(lastFence_,device_->gpuSubmissionFence());
        const bool ok=pass.renderAndCapture([&](gfx::Device& d){
            if(mask)return geometry.drawMasked(d,view,*mask,vp,origin,
                GeometryClipmapGpuPass::VirtualFeedback,green,material,{},&selection);
            return geometry.draw(d,view,vp,origin,GeometryClipmapGpuPass::VirtualFeedback,
                                 morphCells,green,material,{},&selection);
        });
        if(!ok)return refuse();
        sequence_=(*next+1)%48;++stats_.captures;return true;
    }

    const TerrainControlFeedbackStats& stats()const noexcept{return stats_;}
    uint32_t nextCapture()const noexcept{return sequence_;}
    // Readback callback state is invalidated by canonical pass shutdown.
    // GPU target destruction is delayed until actual completion; never
    // destroy borrowed streamers here.
    bool shutdown(gfx::Device& d,bool allowIdle=false) {
        if(!device_)return true;
        if(device_!=&d||d.gpuSubmissionFence())return false;
        for(const auto& pass:passes_)if(pass&&pass->active())return false;
        if(lastFence_>d.gpuCompletedFence()&&(!allowIdle||!d.waitForResourceIdle()))return false;
        for(auto& pass:passes_)pass.reset();
        if(bytes_)budget_->retire(bytes_,0);
        budget_.reset();bytes_=0;lastFence_=0;publication_.reset();
        device_=nullptr;observerId_=0;ready_=false;sequence_=0;stats_={};
        return true;
    }
private:
    gfx::Device* device_=nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    TerrainControlVirtualLease publication_;
    std::array<std::unique_ptr<gfx::VirtualTextureFeedbackPass>,3> passes_{};
    TerrainControlFeedbackSettings settings_{};
    TerrainControlFeedbackStats stats_{};
    uint64_t observerId_=0,lastFence_=0;
    size_t bytes_=0;
    uint32_t sequence_=0;
    bool ready_=false;
};

// Optional argument for native pre-pass scene submission. Host owns session
// and calls updateStreaming at the real shared resource mutation barrier.
struct TerrainControlFeedbackCapture {
    TerrainControlVirtualFeedbackSession* session=nullptr;
    int sceneWidth=0,sceneHeight=0;
};
} // namespace aiverse::render

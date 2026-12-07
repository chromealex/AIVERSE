// Optional bounded LENS-owned receiver feedback. The host owns the GPU
// frame and must shut down after GPU idle, before the device lifetime ends.
#pragma once
#include "Renderer3D.h"
#include "SunShadowReceiverFeedback.h"
#include <map>
#include <memory>

namespace aiverse::render {
class CameraSunVsmFeedbackPool {
    struct Entry {
        std::shared_ptr<SunShadowReceiverFeedback> producer;
        uint64_t attemptedFence=0;
        bool selected=false;
    };
    gfx::Device* device_=nullptr;
    std::map<uint64_t,Entry> entries_;
public:
    bool init(gfx::Device& d){if(device_)return false;device_=&d;return true;}
    // Called at the beginning of each camera replay, including non-VSM
    // replay. Skipped/removed cameras cannot contribute old requests.
    void beginReplay(){for(auto& [id,e]:entries_){(void)id;e.selected=false;}}
    bool attach(Renderer3D& renderer,const SunVsmAudience& audience,
                const SunVsmWorldBounds& bounds,uint64_t worldEpoch){
        if(!device_||!device_->gpuHealthy()||!device_->supportsPersistentDepthAtlas()||
           !device_->gpuSubmissionFence()||!worldEpoch||!bounds.valid()||
           !audience.audience||!audience.unrestricted())return false;
        auto found=entries_.find(audience.view);
        if(found==entries_.end()){
            if(entries_.size()>=kSunVsmMaxSecondaryViews)return false;
            auto p=std::make_shared<SunShadowReceiverFeedback>();
            found=entries_.emplace(audience.view,Entry{p}).first;
            if(!p->initialize(*device_))return false;
        }
        auto& e=found->second;
        if(!e.producer->ready()||e.selected||e.attemptedFence==device_->gpuSubmissionFence())return false;
        if(!renderer.requestSecondarySunVsmFeedback(e.producer,audience,bounds,worldEpoch))return false;
        e.selected=true;e.attemptedFence=device_->gpuSubmissionFence();return true;
    }
    // Collect only last replay's actually prepared camera producers, at a
    // later GPU fence. In-flight readback stays owned; no wait or flush.
    SunVsmSecondaryDemand collect(const SunVsmProjection& primary){
        SunVsmSecondaryDemand result;
        if(!device_||!device_->gpuHealthy()||!primary.valid())return result;
        const auto fence=device_->gpuSubmissionFence();
        for(auto& [id,e]:entries_){
            (void)id;
            if(!e.selected||!e.attemptedFence||e.attemptedFence>=fence||
               !sunVsmFeedbackFresh(e.attemptedFence,fence)||
               e.producer->stats().preparedFence!=e.attemptedFence||!e.producer->pollDemand())continue;
            SunVsmViewDemand demand;
            if(e.producer->snapshotDemand(demand)&&sunVsmCompatibleDemand(primary,demand,fence))
                result.views.push_back(std::move(demand));
        }
        return result;
    }
    size_t ownerCount()const{return entries_.size();}
    // Slots are deliberately not recycled during active GPU work. Camera
    // churn beyond the cap falls back rather than freeing in-flight targets.
    void shutdownAfterGpuIdle(){
        for(auto& [id,e]:entries_){(void)id;e.producer->releaseAfterIdle();}
        entries_.clear();device_=nullptr;
    }
};
} // namespace aiverse::render

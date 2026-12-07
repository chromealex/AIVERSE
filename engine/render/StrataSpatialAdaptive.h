#pragma once
#include "StrataSpatialRouteTiming.h"

namespace aiverse::render::strata {

// Explicit diagnostic-only host adapter. At most one request per frame;
// all selected ranges remain diagnostic, including the legacy baseline.
// Workload key/epoch and independent native parity certification are
// supplied by the host. This is not a Renderer3D production draw route.
class StrataSpatialAdaptive {
public:
    explicit StrataSpatialAdaptive(SpatialSnapshotGpuLimits limits):spatial_(limits){}
    StrataSpatialAdaptive(const StrataSpatialAdaptive&)=delete;
    StrataSpatialAdaptive& operator=(const StrataSpatialAdaptive&)=delete;
    using Route=spatial::MortonCostRoute;
    bool dispatch(gfx::Device& d,const GpuMetadataScene& owner,
        const std::string& key,const Model& model,const ModelAsset& asset,
        const std::vector<GpuSceneInstance>& instances,const GpuPassConfig& pass,
        uint64_t scene,uint64_t sourceEpoch,const spatial::MortonTimingKey& timingKey,
        bool parityCertified,bool allowTrials,GpuSelectionSubmission& out) {
        out={};
        const auto frame=d.frameSerial(),fence=d.gpuSubmissionFence();
        if((device_&&device_!=&d)||!frame||frame<=lastFrame_||!fence||
            !d.canUpdateSharedBuffers()||instances.empty()||instances.size()>4096||
            !pass.frustumCull||pass.hysteresisFraction!=0.f||pass.gpuFallbackEnabled||
            pass.maxRasterIndexCount||!pass.maxOutputClusters||pass.maxOutputClusters>2048)
            return false;
        if(!d.gpuHealthy()){invalidate(d);return false;}
        const auto metadata=owner.findCasterMetadata(key,model,asset);
        if(!metadata.valid())return false;
        device_=&d;lastFrame_=frame;
        if(!(timingKey==key_)||scene!=scene_||sourceEpoch!=sourceEpoch_||
           metadata!=metadata_||model.geometryRevision!=revision_){
            timing_.reset(d);lastTrial_=lastBaseline_=0;
            key_=timingKey;scene_=scene;sourceEpoch_=sourceEpoch;
            metadata_=metadata;revision_=model.geometryRevision;
        }
        const bool measured=timingKey.count==instances.size()&&timing_.prepare(d,timingKey,frame);
        const auto baseline=timing_.estimate(Route::Legacy);
        const bool baselineDue=!lastBaseline_||frame-lastBaseline_>=8||baseline.samples<3;
        bool preferred=false;
        if(measured&&parityCertified)
            for(auto r:{Route::Rebuild,Route::FullRefit,Route::DirtyRefit,Route::Reuse})
                preferred=timing_.prefer(r,true,true)||preferred;
        const bool trial=measured&&parityCertified&&allowTrials&&!baselineDue&&
            (!lastTrial_||frame-lastTrial_>=8);
        if(measured&&parityCertified&&!baselineDue&&(preferred||trial)&&timing_.begin(d)){
            if(trial)lastTrial_=frame;
            const auto gate=[&](spatial::MortonSnapshotRoute predicted){
                Route route=Route::Legacy;
                return spatial::mortonCostRoute(predicted,route)&&
                    (trial||timing_.prefer(route,parityCertified,true));
            };
            const bool ok=spatial_.dispatch(d,owner,key,model,asset,instances,pass,
                scene,sourceEpoch,parityCertified,out,gate);
            timing_.finishSpatial(d,out,ok);
            if(ok)return true;
            // Do not label a mixed failed spatial + legacy attempt as a
            // clean baseline sample. Any submitted spatial work stays leased.
            out={};
            if(!d.gpuHealthy()){invalidate(d);return false;}
            return legacy(d,metadata,instances,pass,out);
        }
        // Baseline samples must not include failed spatial work. If the
        // timer refuses, still issue the ordinary diagnostic path.
        const bool timed=measured&&timing_.begin(d);
        const bool ok=legacy(d,metadata,instances,pass,out);
        if(timed)timing_.finish(d,Route::Legacy,ok);
        if(ok)lastBaseline_=frame;
        return ok;
    }
    bool requestReadback(gfx::Device& d,const GpuSelectionSubmission& s,
                         GpuSelectionReadbackFn callback){
        if(device_!=&d){if(callback)callback({});return false;}
        return s.spatialPrefilterApplied?spatial_.requestReadback(d,s,std::move(callback)):
            legacy_.requestReadback(d,s,std::move(callback));
    }
    spatial::MortonRouteEstimate estimate(Route r)const{return timing_.estimate(r);}
    void invalidate(gfx::Device& d){
        if(device_&&device_!=&d)return;
        timing_.reset(d);spatial_.invalidate();key_={};
        lastTrial_=lastBaseline_=0;
    }
    bool shutdown(gfx::Device& d){
        if(device_&&device_!=&d)return false;
        for(auto fence:legacyFences_)
            if(!spatial::mortonSnapshotFenceReady(fence,d.gpuCompletedFence()))return false;
        if(!spatial_.shutdown(d))return false;
        timing_.reset(d);legacy_.shutdown(d);
        legacyFences_={};device_=nullptr;lastFrame_=lastTrial_=lastBaseline_=0;
        key_={};scene_=sourceEpoch_=revision_=0;metadata_={};
        return true;
    }
private:
    bool legacy(gfx::Device& d,gfx::BufferHandle metadata,
        const std::vector<GpuSceneInstance>& instances,const GpuPassConfig& pass,
        GpuSelectionSubmission& out){
        const auto frame=d.frameSerial();
        auto& fence=legacyFences_[frame%legacyFences_.size()];
        if(!spatial::mortonSnapshotFenceReady(fence,d.gpuCompletedFence()))return false;
        fence=d.gpuSubmissionFence();
        if(!legacy_.dispatch(d,metadata,instances,pass,frame,out)){out={};return false;}
        // This adapter never hands an indirect draw candidate to the host.
        out.indirect={};
        return true;
    }
    gfx::Device* device_=nullptr;
    uint64_t lastFrame_=0,lastTrial_=0,lastBaseline_=0,scene_=0,sourceEpoch_=0,revision_=0;
    gfx::BufferHandle metadata_{};
    spatial::MortonTimingKey key_{};
    std::array<uint64_t,3> legacyFences_{};
    SpatialSnapshotGpu spatial_;
    GpuClusterCulling legacy_;
    StrataSpatialRouteTiming timing_;
};

} // namespace aiverse::render::strata

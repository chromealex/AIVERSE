#pragma once
#include "StrataSpatialSnapshotGpu.h"
#include "StrataSpatialParity.h"
#include "StrataVulkanIndirectContract.h"

namespace nemi::render::strata {

// Presentation-only owner. Build/query once for a staged source and view,
// then let individual rigid primitive selections borrow its immutable mask.
// The three acceleration slots are retained through every consumer fence.
// No mutable scratch is exposed. Only the explicit separately gated
// production entry may publish a command handle with an owner receipt.
class StrataSpatialBatchMask {
public:
    explicit StrataSpatialBatchMask(SpatialSnapshotGpuLimits limits):stores_(limits){}
    StrataSpatialBatchMask(const StrataSpatialBatchMask&)=delete;
    StrataSpatialBatchMask& operator=(const StrataSpatialBatchMask&)=delete;

    using RouteGate=SpatialRouteGate;
    bool prepare(gfx::Device& d,const GpuMetadataScene& owner,const std::string& key,
        const Model& model,const ModelAsset& asset,const std::vector<GpuSceneInstance>& instances,
        const GpuPassConfig& pass,uint64_t scene,uint64_t sourceEpoch,bool independentlyCertified,
        const RouteGate& gate={}){
        const auto frame=d.frameSerial(),fence=d.gpuSubmissionFence();
        if((device_&&device_!=&d)||!frame||frame<=lastFrame_||!fence||
           !d.gpuHealthy()||!d.canUpdateSharedBuffers()||!independentlyCertified||
           !scene||!sourceEpoch||instances.size()>stores_.limits().capacity||pass.maxOutputClusters>2048||
           (d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))
            return false;
        PreparedSpatialSnapshot packet;
        if(!prepareSpatialSnapshot(owner,key,model,asset,instances,pass,frame,packet))return false;
        mask_={};device_=&d;lastFrame_=frame;
        if(!selector_.prepareBatchMask(d,stores_,packet.source(scene,sourceEpoch),instances,packet,gate,mask_))return false;
        packet_=std::move(packet);pass_=pass;
        return true;
    }

    // Only the exact source, pass and ordered instance captured by prepare
    // may use this ordinal; no stale camera or transformed object is reused.
    // The mask stays read-only and the GPU verifies every negative decision.
    bool dispatchOrdinal(gfx::Device& d,const GpuMetadataScene& owner,const std::string& key,
        const Model& model,const ModelAsset& asset,uint32_t ordinal,
        const GpuSceneInstance& instance,const GpuPassConfig& pass,GpuSelectionSubmission& out){
        out={};
        if(!current(d,owner,key,model,asset,ordinal,instance,pass))return false;
        auto slice=mask_;
        slice.ordinal=ordinal;
        return selector_.dispatchBatchMaskDiagnostic(d,packet_.metadata,instance,pass,slice,out);
    }
    // Borrow the selector only for a live verified Metal receipt. The
    // batch owner and source must survive the renderer's last GPU fence.
    const GpuClusterCulling* verifiedMetalSelector(const gfx::Device& d,
        const GpuSelectionSubmission& selection,const GpuSceneInstance& instance,
        const GpuPassConfig& view)const{
        if(device_!=&d||!mask_.fence||mask_.frame!=d.frameSerial()||mask_.fence!=d.gpuSubmissionFence()||
           !selector_.ownsVerifiedMetalSelection(d,selection,packet_.metadata,instance,view))
            return nullptr;
        return &selector_;
    }

    // Separate production opt-in. Gates belong to the host/deployed build;
    // never infer native selection/raster/cost evidence from diagnostic encode.
    bool dispatchProductionOrdinal(gfx::Device& d,const GpuMetadataScene& owner,const std::string& key,
        const Model& model,const ModelAsset& asset,uint32_t ordinal,
        const GpuSceneInstance& instance,const GpuPassConfig& pass,
        bool selectionVerified,bool rasterVerified,bool costVerified,
        GpuSelectionSubmission& out,GpuClusterCulling*& commandOwner){
        out={};commandOwner=nullptr;
        if(!selectionVerified||!rasterVerified||!costVerified||
           d.info().backend!=gfx::Backend::Vulkan||
           d.info().executionKind!=gfx::GpuExecutionKind::Physical||
           !asset.sourceSeamsCertified||asset.primitives.size()!=1||
           !asset.primitives[0].geometry.seamCertified||
           !current(d,owner,key,model,asset,ordinal,instance,pass))return false;
        GpuMetadataScene::IndexBinding binding;
        VulkanIndirectContract contract;GpuPassConfig guarded{};
        if(!owner.indexBinding(key,model,binding)||
           !prepareVulkanIndirectContract(d,model,asset,binding,pass,false,contract,guarded)||
           guarded.maxRasterIndexCount)return false;
        auto slice=mask_;
        slice.ordinal=ordinal;
        if(!selector_.dispatchBatchMaskDiagnostic(d,packet_.metadata,instance,guarded,slice,out,true)){
            out={};return false;
        }
        mat4 world{};std::memcpy(world.m,instance.objectToWorld,sizeof(world.m));
        if(!selector_.ownsSpatialBatchIndirect(d,out.indirect,packet_.metadata,out.capacity,
            instance.primitiveIndex,instance.instanceToken,contract.originalFirstIndex,
            contract.originalIndexCount,contract.pooledBaseVertex,world,pass.viewProjection,
            pass.width,pass.height)){out={};return false;}
        commandOwner=&selector_;return true;
    }
    // Same guarded compute/strict source contract as production, but no
    // cost claim, no command publication and no Renderer3D draw authority.
    bool dispatchGuardedProbeOrdinal(gfx::Device& d,const GpuMetadataScene& owner,const std::string& key,
        const Model& model,const ModelAsset& asset,uint32_t ordinal,
        const GpuSceneInstance& instance,const GpuPassConfig& pass,
        GpuPassConfig& guardedView,GpuSelectionSubmission& out){
        out={};
        if(!asset.sourceSeamsCertified||asset.primitives.size()!=1||
           !asset.primitives[0].geometry.seamCertified||
           !current(d,owner,key,model,asset,ordinal,instance,pass))return false;
        GpuMetadataScene::IndexBinding binding;
        VulkanIndirectContract contract;GpuPassConfig guarded{};
        if(!owner.indexBinding(key,model,binding)||
           !prepareVulkanIndirectContract(d,model,asset,binding,pass,false,contract,guarded)||
           guarded.maxRasterIndexCount)return false;
        auto slice=mask_;
        slice.ordinal=ordinal;
        if(!selector_.dispatchBatchMaskDiagnostic(d,packet_.metadata,instance,guarded,slice,out,false,true))
            return false;
        guardedView=guarded;return true;
    }
    bool requestGuardedProbeBytes(gfx::Device& d,const GpuSelectionSubmission& s,
        std::function<void(std::vector<uint8_t>)> callback){
        if(device_!=&d){if(callback)callback({});return false;}
        return selector_.requestVerifiedSpatialIndirectReadback(d,s,std::move(callback));
    }
    bool requestReadback(gfx::Device& d,const GpuSelectionSubmission& s,GpuSelectionReadbackFn callback){
        if(device_!=&d){if(callback)callback({});return false;}
        return selector_.requestReadback(d,s,std::move(callback));
    }
    spatial::MortonSnapshotRoute maintenanceRoute()const{return mask_.route;}
    uint64_t accelerationLogicalBytes()const{return stores_.bytes();}
    void invalidate(){mask_={};packet_={};pass_={};selector_.invalidate(stores_);}
    bool shutdown(gfx::Device& d){
        if((device_&&device_!=&d)||!selector_.shutdown(d,stores_))return false;
        mask_={};packet_={};pass_={};device_=nullptr;lastFrame_=0;
        return true;
    }
private:
    bool current(const gfx::Device& d,const GpuMetadataScene& owner,const std::string& key,const Model& model,
        const ModelAsset& asset,uint32_t ordinal,const GpuSceneInstance& instance,const GpuPassConfig& pass)const{
        if(device_!=&d||!d.gpuHealthy()||!mask_.fence||mask_.fence!=d.gpuSubmissionFence()||mask_.frame!=d.frameSerial()||
           ordinal>=packet_.instances.size()||packet_.owner!=&owner||packet_.model!=&model||packet_.asset!=&asset||
           packet_.sourceKey!=key||packet_.sourceRevision!=model.geometryRevision||
           packet_.metadata!=owner.findCasterMetadata(key,model,asset)||!sameSpatialParityPass(pass_,pass))return false;
        const auto& expected=packet_.instances[ordinal];
        return expected.instanceToken==instance.instanceToken&&expected.primitiveIndex==instance.primitiveIndex&&
            expected.enabled==instance.enabled&&expected.reserved==instance.reserved&&
            !std::memcmp(expected.objectToWorld,instance.objectToWorld,sizeof(instance.objectToWorld));
    }
    gfx::Device* device_=nullptr;
    uint64_t lastFrame_=0;
    SpatialSceneStores stores_;
    GpuClusterCulling::BatchMaskSlice mask_{}; // of the last prepared scene; no fence: none
    PreparedSpatialSnapshot packet_{};
    GpuPassConfig pass_{};
    GpuClusterCulling selector_;
};

} // namespace nemi::render::strata

#pragma once
#include "StrataSpatialSnapshot.h"
#include <functional>

namespace nemi::render::strata {

// A choice of clusters with a mask over the instances of a scene, whose tree stays from frame to frame. The boxes of the CPU are no proof that a
// shader computes alike: the caller must know that before it asks. Only on the thread of the device; the metadata stay with GpuMetadataScene.
// It owns no draws, falls back to nothing by itself and never waits.
class SpatialSnapshotGpu {
public:
    explicit SpatialSnapshotGpu(SpatialSnapshotGpuLimits limits):stores_(limits){}
    SpatialSnapshotGpu(const SpatialSnapshotGpu&)=delete;
    SpatialSnapshotGpu& operator=(const SpatialSnapshotGpu&)=delete;

    uint64_t accelerationLogicalBytes() const { return stores_.bytes(); }
    using RouteGate=SpatialRouteGate;

    // On refusal use the ordinary STRATA route. The source must survive
    // through the last consumer fence even after a partially failed call.
    bool dispatch(gfx::Device& d,const GpuMetadataScene& metadataOwner,
        const std::string& key,const Model& model,const ModelAsset& asset,
        const std::vector<GpuSceneInstance>& instances,const GpuPassConfig& pass,
        uint64_t scene,uint64_t sourceEpoch,bool independentlyCertified,
        GpuSelectionSubmission& out,const RouteGate& gate={}) {
        out={};
        if (owner_&&owner_!=&d) return false;
        if (!d.gpuHealthy()) { invalidate(); return false; }
        if (!independentlyCertified||!scene||!sourceEpoch||instances.size()>stores_.limits().capacity||
            !d.canUpdateSharedBuffers()||!d.gpuSubmissionFence()) return false;
        PreparedSpatialSnapshot packet;
        if (!prepareSpatialSnapshot(metadataOwner,key,model,asset,instances,
                                    pass,d.frameSerial(),packet)) return false;
        owner_=&d;
        return selector_.dispatchSpatialScene(d,stores_,packet.source(scene,sourceEpoch),instances,packet,pass,gate,out);
    }

    bool requestReadback(gfx::Device& d,const GpuSelectionSubmission& submission,
                         GpuSelectionReadbackFn callback) {
        if (owner_!=&d) return false;
        return selector_.requestReadback(d,submission,std::move(callback));
    }

    // Invalidation does not release leases. Call on observed GPU failure,
    // owner recovery, external metadata lifetime changes or rollback.
    void invalidate() { selector_.invalidate(stores_); }

    // Only the settled owning device may destroy allocations. The caller
    // must also settle any external consumers of returned diagnostic ranges.
    bool shutdown(gfx::Device& d) {
        if ((owner_&&owner_!=&d)||!selector_.shutdown(d,stores_)) return false;
        owner_=nullptr;
        return true;
    }
private:
    gfx::Device* owner_=nullptr;
    SpatialSceneStores stores_;
    GpuClusterCulling selector_;
};

} // namespace nemi::render::strata

#pragma once
#include "StrataGpuCulling.h"
#include <cstring>
#include <utility>

namespace nemi::render::strata {

// CPU-side prepared packet, not an uploaded-buffer or GPU lease receipt.
// Do not use this packet alone to set SpatialDiagnosticInput::certified.
// All ordinals are preserved, including disabled instances.
struct PreparedSpatialSnapshot : SpatialSceneBoxes {
    const GpuMetadataScene* owner=nullptr;
    const Model* model=nullptr;
    const ModelAsset* asset=nullptr;
    std::string sourceKey;
    gfx::BufferHandle metadata{};
    uint64_t sourceRevision=0;
    uint64_t frameSerial=0;
    std::vector<GpuSceneInstance> instances;
    float viewProjection[16]{};
    SpatialSceneSource source(uint64_t scene,uint64_t epoch)const{return {owner,model,asset,sourceRevision,scene,epoch,metadata};}
};

// Refuse unsupported selector modes and stale metadata, preserving out.
// The caller owns the source and passes the exact selector instance list.
inline bool prepareSpatialSnapshot(const GpuMetadataScene& owner,
    const std::string& key, const Model& model, const ModelAsset& asset,
    const std::vector<GpuSceneInstance>& instances, const GpuPassConfig& pass,
    uint64_t frameSerial, PreparedSpatialSnapshot& out) {
    const auto metadata=owner.findCasterMetadata(key,model,asset);
    if (!frameSerial || !metadata.valid()) return false;
    std::vector<spatial::GpuBounds> local;
    local.reserve(instances.size());
    for (const auto& instance:instances) {
        ClusterBounds box;
        if (!owner.localClusterBounds(key,model,asset,instance.primitiveIndex,box)) return false;
        local.push_back({{box.min[0],box.min[1],box.min[2]},{box.max[0],box.max[1],box.max[2]}});
    }
    PreparedSpatialSnapshot next;
    if (!spatialSceneBoxes(local,instances,pass,next)) return false;
    next.metadata=metadata; next.owner=&owner; next.model=&model; next.asset=&asset;
    next.sourceKey=key; next.sourceRevision=model.geometryRevision;
    next.frameSerial=frameSerial; next.instances=instances;
    std::memcpy(next.viewProjection,pass.viewProjection.m,sizeof(next.viewProjection));
    out=std::move(next);
    return true;
}

} // namespace nemi::render::strata

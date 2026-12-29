#pragma once
// Stage 16: source-revision-aware face certification and bounded regeneration.
// A host must regenerate affected chunks from the SAME immutable density
// snapshot, then publish certified groups at its graphics/physics barrier.
#include "engine/world/TerraWeaveCavernsLodPolicy.h"
#include "engine/world/TerraWeaveCavernsShards.h"
#include <algorithm>
#include <cstdint>
#include <array>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>
namespace nemi::terraweave::caverns {
struct CaveCertifiedChunk {
    CaveMesh mesh{};
    uint32_t resolution=0;
    int32_t spacingCm=0;
    uint64_t sourceRevision=0;
    uint64_t renderRevision=0;
};
struct CaveRebuildRequest {
    ChunkKey3 key{};
    uint32_t resolution=0;
    int32_t spacingCm=0;
    uint64_t sourceRevision=0;
    uint64_t requestSerial=0;
};
struct CaveSeamGateStats {
    size_t certifiedFaces=0;
    size_t fallbackFaces=0;
    size_t pendingChunks=0;
};
// A face between a chunk and the next one along an axis. `how`: 0 it fits, 1 with points of the other side, 2 both must be made again.
struct CaveFaceMark {
    ChunkKey3 low{};
    int32_t axis=0,how=0;
    uint64_t firstRevision=0,secondRevision=0;
    int32_t resolution=0,spacingCm=0;
};
class CaveSeamPublicationGate {
public:
    explicit CaveSeamPublicationGate(size_t maxChunks=512):maxChunks_(maxChunks) {
        if(maxChunks==0||maxChunks>8192)
            throw std::invalid_argument("Caverns seam gate capacity");
    }
    // Source and visual revisions are never inferred from mesh topology.
    // A changed chunk invalidates all its neighboring certifications.
    void upsert(CaveCertifiedChunk chunk) {
        if(!chunk.sourceRevision||!chunk.renderRevision||
           !chunk.resolution||chunk.resolution>64||chunk.spacingCm<=0)
            throw std::invalid_argument("Caverns seam gate chunk");
        if(!chunks_.contains(chunk.mesh.key)&&chunks_.size()>=maxChunks_)
            throw std::length_error("Caverns seam gate full");
        const auto key=chunk.mesh.key;
        const auto it=chunks_.find(key);
        if(it!=chunks_.end()&&it->second.sourceRevision==chunk.sourceRevision&&
           it->second.renderRevision==chunk.renderRevision&&
           it->second.resolution==chunk.resolution&&
           it->second.spacingCm==chunk.spacingCm)
            return;
        chunks_.insert_or_assign(key,std::move(chunk));
        forget(key);
        invalidate(key);
    }
    bool erase(ChunkKey3 key) {
        if(!chunks_.erase(key))return false;
        forget(key);invalidate(key);
        return true;
    }
    // Process all loaded face neighbors at a stable owner-thread snapshot.
    // Unsupported mixed contours request the finest common lattice;
    // NO mismatched pair may be published until both rebuilt sources arrive.
    CaveSeamGateStats analyze();
    // The oldest first: a freshly requeued low-key chunk must not starve its older neighbor
    // when a host can rebuild only one side of the seam at a time.
    std::vector<CaveRebuildRequest> requests(size_t budget=8)const;
    // Only accept completed rebuilt meshes for a current, outstanding job.
    // Analyze again afterwards: a source must never be exposed based only
    // on the completion of one side of the seam.
    bool accept(const CaveRebuildRequest& request,CaveCertifiedChunk rebuilt);
    // A chunk cannot enter STRATA/Renderer3D publication if ANY loaded face
    // is uncertified or a regeneration is still pending.
    bool canPublish(ChunkKey3 key,uint64_t renderRevision)const;
private:
    void invalidate(ChunkKey3 key);
    std::vector<CaveRebuildRequest>::iterator pendingAt(ChunkKey3 key){
        return std::find_if(pending_.begin(),pending_.end(),[&](const auto& r){return r.key==key;});
    }
    void forget(ChunkKey3 key){if(const auto it=pendingAt(key);it!=pending_.end())pending_.erase(it);}
    size_t maxChunks_;
    uint64_t serial_=0;
    std::map<ChunkKey3,CaveCertifiedChunk,KeyLess> chunks_;
    std::vector<CaveRebuildRequest> pending_; // in the order of KeyLess
    std::vector<CaveFaceMark> faces_;
};
} // namespace nemi::terraweave::caverns

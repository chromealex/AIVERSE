#pragma once
// TerraWeave Caverns Stage36: world-owned cave residency intent.
// No GPU/Box3D/NavMesh mutation here. Build/retire tickets remain live
// until the actual native owner confirms publication/retirement.
// Dirty edits, worker jobs and gameplay readers are held by explicit leases.
#include "engine/world/TerraWeaveCavernsStreaming.h"
#include "engine/world/TerraWeaveCavernsDistanceLod.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {
// World-to-chunk conversion for gameplay camera/player positions in cm.
// Use the same resolution and spacing as the active authoritative cave world.
inline ChunkKey3 caveStreamingChunkAt(PointCm worldCm,
                                     uint32_t resolution,int32_t spacingCm){
    if(!resolution||resolution>64||spacingCm<=0||spacingCm>10000)
        throw std::invalid_argument("Caverns streaming chunk dimensions");
    validatePoint(worldCm);
    const int64_t span=int64_t(resolution)*spacingCm;
    return {floorDiv(worldCm.x,span),floorDiv(worldCm.y,span),
            floorDiv(worldCm.z,span)};
}
enum class CaveResidencyAction : uint8_t { Build, Retire };
enum class CaveLeasePurpose : uint8_t { Edit, Worker, Reader, Publication };
struct CaveResidencyTicket {
    CaveResidencyAction action=CaveResidencyAction::Build;
    ChunkKey3 key{};
    uint64_t generation=0;
    uint64_t sourceRevision=0;
    uint32_t lod=0;
};
struct CaveResidencyStats {
    size_t tracked=0,ready=0,buildsInFlight=0,retirePending=0,pinned=0;
    uint64_t sourceRevision=0;
};

class CaveWorldResidency {
public:
    explicit CaveWorldResidency(StreamSettings settings={}):settings_(settings){
        if(settings_.radiusXZ>16 || settings_.radiusY>8 ||
           !settings_.maxResident || settings_.maxResident>65536 ||
           !settings_.maxBuildsPerPump || settings_.maxBuildsPerPump>1024 ||
           !settings_.maxRetiresPerPump || settings_.maxRetiresPerPump>1024)
            throw std::invalid_argument("Caverns residency settings");
    }
    void center(ChunkKey3 key){
        if(key.x< -kLimitCm||key.x>kLimitCm||
           key.y< -kLimitCm||key.y>kLimitCm||
           key.z< -kLimitCm||key.z>kLimitCm)
            throw std::out_of_range("Caverns streaming center outside world");
        center_=key;
    }
    // Old visuals remain owned until the new revision is committed.
    void sourceRevision(uint64_t revision);
    // Visual-only caller can replace camera demand with an exact bounded
    // group. Invalidate tickets even on the same authored SDF revision:
    // the mesh transformation associated with this demand changed.
    void setExplicitVisualDemand(std::optional<std::set<ChunkKey3,KeyLess>> demand);
    // Explicit visual chart: invalidate the complete LOD epoch together.
    void setExplicitVisualLods(std::map<ChunkKey3,uint32_t,KeyLess> lods);
    void enableDistanceLod(CaveDistanceLodSettings settings={}) {
        validateCaveDistanceLod(settings);
        distanceLod_=settings;
        adaptiveLod_=true;
    }
    void disableDistanceLod(){adaptiveLod_=false;}
    bool adaptiveLodEnabled()const noexcept{return adaptiveLod_;}
    void visualLod(uint32_t lod);

    // A lease is a numbered owner reference. It cannot silently disappear
    // on camera movement; unpin must match both key and exact lease ID.
    uint64_t pin(ChunkKey3 key,CaveLeasePurpose purpose);
    bool unpin(ChunkKey3 key,uint64_t leaseId);
    bool pinned(ChunkKey3 key)const{const auto* s=slot(key);return s&&s->held;}
    // Bounded closest-first desired set. Pinned entries outside camera range
    // remain desired without consuming unrelated resident selection slots.
    std::vector<CaveResidencyTicket> pump();
    bool current(CaveResidencyTicket ticket)const;
    // ACK only after native graphics/collider/nav resources for this ticket
    // have successfully been published or fully retired at an owner barrier.
    bool acknowledge(CaveResidencyTicket ticket);
    // Failed or stale completion remains retryable; a new generation fences
    // off any old asynchronously completing result.
    bool fail(CaveResidencyTicket ticket);
    CaveResidencyStats stats()const;
    bool tracked(ChunkKey3 key)const{return slot(key);}
    bool ready(ChunkKey3 key)const{const auto* s=slot(key);return s&&(s->state&1);}
private:
    struct Lease{uint64_t id=0;ChunkKey3 key{};CaveLeasePurpose purpose{};};
    const CaveChunkSlot* slot(ChunkKey3 key)const;
    int32_t answer(const CaveResidencyTicket& ticket,int32_t what)const;
    void renew();
    std::vector<ChunkKey3> explicitDemand_; // empty: chunks around the centre
    std::vector<int32_t> explicitLods_;     // of the demand
    StreamSettings settings_;
    ChunkKey3 center_{};
    uint64_t revision_=0,nextLease_=0;
    mutable uint64_t nextGeneration_=0;
    uint32_t lod_=0;
    CaveDistanceLodSettings distanceLod_{};
    bool adaptiveLod_=false;
    mutable std::vector<CaveChunkSlot> items_; // in the order of KeyLess
    std::vector<Lease> leases_;
};
} // namespace nemi::terraweave::caverns

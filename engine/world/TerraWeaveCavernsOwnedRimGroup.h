#pragma once
#include "engine/world/TerraWeaveCavernsOwnedRimChunk.h"
#include <map>
#include <span>

namespace nemi::terraweave::caverns {
struct CaveOwnedRimGroupRequest {
    uint64_t entranceId=0;
    Real lowerPlane{};
    std::vector<ChunkKey3> keys;
};
// Conservative automatic slot selection from a frozen mouth and a host
// selected trim plane. Include the entire padded shaft envelope; missing
// dirty slots refuse rather than silently narrowing the affected region.
std::vector<CaveOwnedRimRequest> selectOwnedRimRequests(
        const CaveSurfaceGroupPlan& surface,const CaveVolumeSnapshot& snapshot,
        const std::map<uint64_t,Real>& lowerPlanes,uint32_t resolution,int32_t spacingCm,
        size_t maxSlots=64);
struct CaveOwnedRimSlot {
    CaveCertifiedChunk candidate;
    CaveCollisionPrepared collision;
};
struct CaveOwnedRimGroup {
    uint64_t entranceId=0;
    CaveRimTransition collar;
    std::vector<CaveOwnedRimSlot> slots;
};
// A complete rectangular slot group is required. Every source must be the
// same native epoch and lattice. No source outside the group is touched.
// The actual retained volume triangles stay in their original slots.
// A face-coplanar collar polygon belongs to the slot on the positive side.
// Internal faces must match exactly and exterior faces must stay as in the
// source (engine/fledge/cave_body.fdg).
CaveOwnedRimGroup prepareOwnedRimGroup(
        std::span<const CaveCertifiedChunk> sources,const CaveOwnedRimGroupRequest& request,
        const CaveSurfaceGroupPlan& surface,const CaveVolumeSnapshot& snapshot);
} // namespace nemi::terraweave::caverns

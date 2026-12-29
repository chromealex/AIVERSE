#pragma once
// The step from the boxes that a tree holds to new ones: engine/fledge/morton_routes.fdg.
#include "GpuQueryTypes.h"
#include "MortonSnapshotPolicy.h"
#include <span>
#include <vector>

namespace nemi::spatial {

// Stable identity of an original ordinal, not a sorted Morton index.
struct MortonOrdinalIdentity {
    uint64_t token=0, primitive=0;
};

// One state per acceleration storage slot. Only publish a proposed state
// after the corresponding maintenance encoding succeeds. Invalidate it on
// GPU failure, external overwrite, or device/owner recovery.
struct MortonDeltaState {
    MortonSnapshotStamp stamp{};
    uint64_t sourceEpoch=0;
    GpuBounds domain{};
    std::vector<MortonOrdinalIdentity> identities;
    std::vector<GpuBounds> bounds;
};
struct MortonDeltaProposal {
    MortonDeltaState next;
    MortonSnapshotUpdate update{};
    std::vector<uint32_t> dirtyOrdinals;
};

// Pure proposal: old is the last accepted snapshot of THIS storage slot,
// not the previous displayed frame. sourceEpoch must advance on source
// replacement, coordinate-frame changes or recycled owner identity.
// Scene/storage epochs are externally owned, never inferred from handles.
// The domain is padded and stays until a box leaves it. False leaves out as it is.
bool proposeMortonDelta(const MortonDeltaState& old,
    uint64_t scene,uint64_t storage,uint64_t sourceEpoch,
    std::span<const MortonOrdinalIdentity> identities,
    std::span<const GpuBounds> bounds,MortonDeltaProposal& out);

} // namespace nemi::spatial

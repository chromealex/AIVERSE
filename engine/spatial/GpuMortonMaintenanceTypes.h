#pragma once
#include "GpuMortonBvhTypes.h"
#include "GpuQuantizedBvhTypes.h"

namespace nemi::spatial {

struct MortonDirtyPlan {
    uint64_t inverseBytes=0,flagBytes=0,work=0,compressionBytes=0;
};
inline MortonDirtyPlan planMortonMaintenance(const MortonBvhPlan& p,uint32_t dirtyCount) {
    if(!p.valid||dirtyCount>p.entries)throw std::invalid_argument("invalid dirty count");
    // Include a full-refit worst case (invalid dirty ordinal forces all).
    return {uint64_t(p.entries)*4,uint64_t(p.leaves+1)*4,
            uint64_t(dirtyCount)+p.leaves+1+p.refitWork,
            uint64_t(p.nodes)*sizeof(GpuQuantizedNode)};
}
uint32_t mortonLeafNode(const MortonBvhPlan& p,uint32_t leaf);
std::vector<uint32_t> mortonInverseCpu(std::span<const MortonKey> keys);
struct MortonDirtyStats {uint32_t leaves=0,parents=0,roots=0;bool fullFallback=false;};
// CPU oracle for the selective GPU algorithm. The packet and inverse must
// belong to the same trusted topology. A bad dirty ordinal forces all leaves.
MortonDirtyStats refitMortonDirtyCpu(GpuWidePacket& packet,
        std::span<const GpuBounds> source,std::span<const uint32_t> inverse,
        std::span<const uint32_t> dirty);

} // namespace nemi::spatial

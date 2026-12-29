#pragma once
#include "GpuWideBvhTypes.h"

namespace nemi::spatial {

inline constexpr uint32_t kMortonMaxEntries=4000000;
// Per-entry passes (and the leaves+1 flag clear) are 1-D dispatches.
static_assert(kMortonMaxEntries+1<=kMaxGpuDispatchThreads);
inline constexpr uint32_t kMortonLeafEntries=8;
inline constexpr uint32_t kMortonRootLeaves=64;
inline constexpr uint32_t kMortonFullRootNodes=73;
struct alignas(8) MortonKey {uint32_t key=0,index=0;};
static_assert(sizeof(MortonKey)==8);
struct MortonBvhPlan {
    uint32_t entries=0,leaves=0,roots=0,nodes=0,mergeRounds=0;
    uint64_t scratchBytes=0,outputBytes=0,buildWork=0,refitWork=0;
    bool valid=false;
};
// engine/fledge/box_trees.fdg.
uint32_t mortonRootNodes(uint32_t leaves);
MortonBvhPlan planMortonBvh(uint32_t entries);
MortonKey mortonKey(const GpuBounds& b,const GpuBounds& domain,uint32_t index);
// Independent CPU equivalent of each merge-rank dispatch. Unique ordinal
// tie-break prevents write collisions even for identical Morton codes.
void mergeMortonRound(std::span<const MortonKey> in,std::span<MortonKey> out,uint32_t width);
std::vector<MortonKey> sortMortonCpu(std::span<const GpuBounds> rows,const GpuBounds& domain);
// CPU reference for GPU scatter, parallel leaves, root-local assembly.
// Permutation must cover exactly the current source IDs; refit may reuse it.
GpuWidePacket buildMortonBvhCpu(std::span<const GpuBounds> rows,std::span<const MortonKey> keys);

} // namespace nemi::spatial

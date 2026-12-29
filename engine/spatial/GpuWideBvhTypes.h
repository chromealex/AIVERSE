#pragma once
#include "GpuGridTypes.h"

namespace nemi::spatial {

inline constexpr uint32_t kWideRootLeafBudget=64;
inline constexpr uint32_t kWideRootNodeBudget=127;
struct alignas(16) GpuWideNode {
    GpuBounds bounds{};
    // Leaf: first entry, entry count, escape node, bypass coarse test.
    // Internal: first=0, count=0, first child at node+1, escape, bypass.
    // Root directory prefix: first=root, count=0, escape=end, bypass=0.
    std::array<uint32_t,4> info{};
};
struct alignas(16) GpuWideParams {
    GpuQueryParams query{};
    std::array<uint32_t,4> tree{}; // total nodes (incl directory), roots, width, reserved
};
static_assert(sizeof(GpuWideNode)==48 && offsetof(GpuWideNode,info)==32);
static_assert(sizeof(GpuWideParams)==160 && offsetof(GpuWideParams,tree)==144);

struct GpuWidePacket {
    std::vector<GpuGridEntry> entries;
    std::vector<GpuWideNode> nodes;
    uint32_t roots=0,width=8;
};

// Build a forest of true 4/8-way trees from the existing sparse-grid
// spatial order. Each root covers <=64 leaf blocks; no global traversal
// bottleneck and no per-thread stack. Entries keep original input indices.
// Uncompressed float bounds for this stage; quantization is separate.
GpuWidePacket buildGpuWideBvh(std::span<const GpuBounds> input,
                              uint32_t width=8,GpuGridConfig config={});

inline bool wideNodeVisible(const GpuWideNode& n,const GpuQueryParams& p) {
    return gridBlockVisible({n.bounds,{0,0,n.info[3],0}},p);
}

} // namespace nemi::spatial

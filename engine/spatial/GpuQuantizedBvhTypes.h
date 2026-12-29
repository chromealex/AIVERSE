#pragma once
#include "GpuWideBvhTypes.h"
#include "SpatialSimd.h"
#include <bit>

namespace nemi::spatial {

// One 32-byte record per node or root directory entry. In the directory,
// words 0..5 are the exact float32 root endpoints, 6..7 the tree interval.
// In nodes, each of words 0..2 packs a 16-bit low and high endpoint;
// word 3 is reserved and words 4..7 preserve the original node metadata.
struct alignas(16) GpuQuantizedNode {
    std::array<uint32_t,4> a{},b{};
};
static_assert(sizeof(GpuQuantizedNode)==32 && offsetof(GpuQuantizedNode,b)==16);
struct GpuQuantizedPacket {
    std::vector<GpuGridEntry> entries;
    std::vector<GpuQuantizedNode> nodes;
    uint32_t roots=0,width=8;
};
inline GpuBounds quantizedRootBounds(const GpuQuantizedNode& root) {
    return {{std::bit_cast<float>(root.a[0]),std::bit_cast<float>(root.a[1]),
             std::bit_cast<float>(root.a[2]),0},
            {std::bit_cast<float>(root.a[3]),std::bit_cast<float>(root.b[0]),
             std::bit_cast<float>(root.b[1]),0}};
}
inline std::array<uint32_t,4> quantizedRootInfo(const GpuQuantizedNode& root) {
    return {root.b[2],0,root.b[3],0};
}

// One guard bin on each side of the mathematically outward-rounded code.
// Root endpoints are exact floats, so double host arithmetic is sufficient
// for cooking; decoder also expands to cover float32 arithmetic/FTZ error.
// This host cook is NOT bit-identical to the GPU Morton compress pass
// (GpuMortonMaintenance.h packWide), which quantizes in float32 and uses two
// guard bins plus a containment check. Both are conservative; compare query
// results across the two paths, never packed node codes.
uint32_t quantizeAxis(float lo,float hi,float rootLo,float rootHi);
GpuWideNode decodeQuantizedNode(const GpuQuantizedNode& node,const GpuBounds& root);

// Only accept packets produced by the trusted wide builder. Invalid bounds
// are retained as bypass nodes; if any decoded axis cannot enclose the
// original node, bypass that node rather than clipping a visible object.
GpuQuantizedPacket quantizeTrustedWidePacket(GpuWidePacket wide);
inline GpuQuantizedPacket buildGpuQuantizedBvh(std::span<const GpuBounds> input,
                                              uint32_t width=8,GpuGridConfig config={}) {
    return quantizeTrustedWidePacket(buildGpuWideBvh(input,width,config));
}
struct QuantizedCpuStats {
    size_t visitedNodes=0,testedEntries=0,invalidBounds=0;
};

// CPU presentation backend for the same compact immutable packet. Its
// leaf tests use exact input bounds; quantization affects only broad phase.
// Root directory and visited ranges are checked, but callers must supply
// a trusted builder packet (not arbitrary externally serialized nodes).
QuantizedCpuStats queryQuantizedBvhCpu(const GpuQuantizedPacket& packet,
                                       const GpuQueryParams& p,
                                       std::vector<uint32_t>& out);
} // namespace nemi::spatial

// Fixed-topology GPU BVH candidate. Input triangle order is preserved:
// static CPU prefix followed by actual GPU-produced primitive ranges.
// This is topology only, not a valid BVH until all positions/bounds are
// produced. Never pass the unrefitted nodes to a lighting consumer.
// The code is Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiGpuBvhValidator.h"
#include <span>

namespace nemi::render {
struct GiGpuCasterRefitLevel {uint32_t first=0,count=0;};
struct GiGpuCasterRefitTopology {
    std::vector<GiGpuBvhNode> nodes;
    std::vector<GiGpuCasterRefitLevel> levels; // breadth-first; dispatch in reverse
    uint32_t triangleCount=0;
};
bool makeGiGpuCasterRefitTopology(size_t triangleCount,GiGpuCasterRefitTopology& out);
bool giGpuCasterTriangleFinite(const GiGpuBvhTri& t)noexcept;
// CPU parity oracle for the same bottom-up refit. It rebuilds the canonical
// topology locally, so no externally modified node/level metadata is trusted.
bool refitGiGpuCasterCpuReference(std::span<const GiGpuBvhTri> triangles,GiGpuBvh& out);
} // namespace nemi::render

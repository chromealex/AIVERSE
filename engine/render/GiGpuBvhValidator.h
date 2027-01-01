// Preflight the FLAT Metal/Vulkan BVH packet before uploading any GPU bytes.
// The same ABI is used by single-scene, chunk-cached and paged/compacted GI.
// Node index 0 is the traversal root. Page arenas may contain unreachable
// freed slots or a reserved TLAS prefix; validate only ROOT-REACHABLE nodes.
// Never let corrupt child/triangle pointers, cycles or excessive traversal
// stack depth reach MSL/SPIR-V storage-buffer readers. The code is Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiGpuBvh.h"
#include <cstddef>

namespace nemi::render {

struct GiGpuBvhValidation {
    bool valid=false;
    const char* error=nullptr;
    size_t reachableNodes=0;
    size_t referencedTriangles=0;
    size_t maxDepth=0;
};

GiGpuBvhValidation giValidateGpuBvh(const GiGpuBvh& bvh,
        size_t maxTriangles=GiGpuBvh::kMaxTriangles);

} // namespace nemi::render

// Conservative local-volume source selection for GPU GI. A huge world may
// contain millions of triangles outside a bounded probe clipmap's possible
// ray reach. Exclude ONLY those provably remote chunks; if the potentially
// intersecting set still exceeds the backend's triangle budget, refuse the
// GPU update. NEVER silently drop a relevant occluder: that leaks light.
//
// The selected immutable scene shares per-chunk BVHs via filteredChunks()
// and remains independent of authoritative ECS/terrain/physics ownership.
// CPU GI can retain the unfiltered snapshot as its exact fallback.
// The code is Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiGpuBvh.h"
#include <cstddef>
#include <cstdint>
#include <memory>

namespace nemi::render {

struct GiGpuResidencyPlan {
    std::shared_ptr<const GiChunkedGeometrySnapshot> selected;
    size_t sourceChunks=0,sourceTriangles=0;
    size_t relevantChunks=0,relevantTriangles=0;
    size_t excludedRemoteChunks=0,excludedRemoteTriangles=0;
    bool admitted=false,exceededBudget=false;
};

class GiGpuResidencyPlanner {
public:
    static GiGpuResidencyPlan plan(
        const GiChunkedGeometrySnapshot& full,float3 volumeOrigin,
        float spacing,int nx,int ny,int nz,float traceDistance,
        float maximumMovingLightRadius=64,
        size_t maxTriangles=GiGpuBvh::kMaxTriangles);
};

} // namespace nemi::render

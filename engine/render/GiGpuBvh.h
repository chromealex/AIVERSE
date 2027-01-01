// CPU-built, GPU-consumed BVH for the opt-in Metal GI reference backend.
// One contiguous 48-byte node and 64-byte triangle stream; both have stable
// C++/Metal layouts, with deterministic centroid splits and a bounded stack.
// This is NOT the final chunk-streamed GPU BVH: a snapshot still flattens
// changed geometry on publication. It removes per-ray O(all triangles) scans.
// The code is Fledge: engine/fledge/gi_tree.fdg.
#pragma once
#include "GiChunkedGeometry.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <type_traits>
#include <vector>

namespace nemi::render {

struct GiGpuBvhTri {
    float4 a{}, b{}, c{}, albedo{};
};
struct GiGpuBvhNode {
    float4 lo{}, hi{};
    // x=left, y=right, z=first triangle, w=leaf triangle count.
    // Internal nodes have w=0 and x/y valid; leaf nodes have w=1..4.
    std::array<uint32_t,4> meta{};
};
static_assert(sizeof(GiGpuBvhTri)==64 && sizeof(GiGpuBvhNode)==48,
              "GI GPU BVH C++/MSL layout changed");

class GiGpuBvh {
public:
    static constexpr size_t kMaxTriangles=8192; // legacy packet / individual BLAS
    static constexpr size_t kMaxPagedTriangles=65536; // explicit larger packet consumers only
    static constexpr uint32_t kLeafSize=4;
    static constexpr uint32_t kGpuStackCapacity=64;
    std::vector<GiGpuBvhTri> triangles;
    std::vector<GiGpuBvhNode> nodes;

    static GiGpuBvh build(const GiChunkedGeometrySnapshot& snapshot);

    // Build a single chunk BLAS without re-reading any other chunk.
    static GiGpuBvh fromPackedTriangles(std::vector<GiGpuBvhTri> packed);

    // CPU reference build with exact source permutation for per-triangle
    // sidecars. Keep the existing GPU packet ABI and legacy BLAS cap unchanged.
    static GiGpuBvh fromPackedTrianglesWithSourceOrder(
            std::vector<GiGpuBvhTri> packed,std::vector<uint32_t>& sourceOrder);

    struct RayHit {
        float distance=0;
        float3 normal{},albedo{};
        uint32_t trianglesVisited=0, nodesVisited=0;
    };

    // Children on the way are kept on a stack, as in the shaders.
    RayHit trace(float3 origin,float3 dir,float limit) const;

    // Rejecting a geometric hit must NOT shorten the traversal distance.
    // Index is in final BVH order; u/v are weights for vertices b/c.
    template<class Accept>
    RayHit traceAccepting(float3 origin,float3 dir,float limit,Accept&& accept) const {
        return traceAdjusted(origin,dir,limit,0.f,[&](uint32_t i,float u,float v,float hit){
            return accept(i,u,v,hit)?hit:limit;
        });
    }

    // Same base-triangle traversal for a bounded positive analytical
    // displacement along the ray. Query boxes and base intersections to
    // best+padding: an earlier analytical hit may have its base behind best.
    // The callback may only shorten a candidate, never move it behind base.
    template<class Adjust>
    RayHit traceAdjusted(float3 origin,float3 dir,float limit,float padding,Adjust&& adjust) const {
        return traceWith(origin,dir,limit,padding,const_cast<void*>(static_cast<const void*>(&adjust)),
            [](void* user,int32_t i,float u,float v,float hit) {
                return float((*static_cast<std::remove_reference_t<Adjust>*>(user))(uint32_t(i),u,v,hit));
            });
    }

private:
    RayHit traceWith(float3 origin,float3 dir,float limit,float padding,void* user,
                     float (*adjust)(void*,int32_t,float,float,float)) const;
    void makeNodes(std::vector<uint32_t>* sourceOrder);
};

} // namespace nemi::render

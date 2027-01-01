#pragma once
#include "GpuWideBvhQuery.h"

namespace nemi::spatial {

// Batched closest-hit rays against a plain wide BVH packet (buildGpuWideBvh
// or GpuMortonBvhBuilder output). One thread per ray walks every root with
// the packet's escape links (stackless). Hit = entry AABB slab entry time in
// [tMin,tMax]; ties keep the lowest original index. SPATIUM stage 42.
struct alignas(16) GpuRay {
    std::array<float,4> origin{}; // xyz, w = tMin
    std::array<float,4> dir{};    // xyz, w = tMax
};
struct alignas(8) GpuRayHit {
    uint32_t index=0xffffffffu; // original input index, ~0 = miss
    float t=0;
};
static_assert(sizeof(GpuRay)==32&&sizeof(GpuRayHit)==8);
struct alignas(16) GpuRayParams {
    std::array<uint32_t,4> info{}; // rays, entries, nodes (incl. directory), roots
};
// Brute-force CPU reference over the original boxes: the slab entry time of a ray against a box; an axis
// with a zero direction component requires the origin inside the slab.
std::vector<GpuRayHit> gpuRayReference(std::span<const GpuBounds> boxes,std::span<const GpuRay> rays);

class GpuRayQuery {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d);
    // nodes/entries: plain wide BVH packet; rays: GpuRay; hits: GpuRayHit.
    bool dispatch(gfx::Device& d,gfx::BufferHandle nodes,gfx::BufferHandle entries,gfx::BufferHandle rays,
                  gfx::BufferHandle hits,const GpuRayParams& p);
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

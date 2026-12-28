#pragma once
#include "engine/compute/shaders/generated/nav_funnel.h"
#include "engine/spatial/GpuComputeKernel.h"
#include "NavMesh.h"
#include <array>
#include <string>
#include <vector>

namespace nemi::nav {

using spatial::GpuKernelBinding;
using spatial::GpuKernelSet;
using spatial::gpuBuffersDistinct;
using spatial::gpuKernelSupported;
using spatial::kMaxGpuQueryEntries;
namespace gpu_query_detail = spatial::gpu_query_detail;

// GPU twin of the navigation-mesh funnel core (funnelCorners in NavMesh.h):
// one thread string-pulls one gate chain in the same Q47.16 fixed point
// (GpuFixedPoint.h), so the corner list is bit-identical to the CPU's.
// Gates: 2 x uvec4 per gate (left, right; Fixed raw lo/hi words, x then z).
// Queries: (first gate, gate count, first output slot, output capacity).
// Corners: uint per corner, gate index | side << 31 (side 1 = right end).
// Results: (corner count, overflow flag, 0, 0) per query.
struct alignas(16) GpuFunnelParams {std::array<uint32_t,4> info{};};   // queries, 0, 0, 0
inline std::array<uint32_t,4> gpuFunnelVec(Vec2 v){
    const uint64_t x=uint64_t(q16(v.x)),y=uint64_t(q16(v.y));
    return {uint32_t(x),uint32_t(x>>32),uint32_t(y),uint32_t(y>>32)};
}

struct GpuFunnelBuffers {
    gfx::BufferHandle gates;    // 2 x uvec4 per gate
    gfx::BufferHandle queries;  // uvec4 per query
    gfx::BufferHandle corners;  // uint, per-query slots
    gfx::BufferHandle results;  // uvec4 per query
};
class GpuNavFunnel {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::nav_funnel::corners()},"NAV GPU funnel");
    }
    bool encode(gfx::Device& d,const GpuFunnelBuffers& b,const GpuFunnelParams& p){
        if(!p.info[0]||p.info[0]>kMaxGpuQueryEntries||!gpuBuffersDistinct({b.gates,b.queries,b.corners,b.results}))return false;
        return set_.encode(d,0,{b.gates,b.queries,b.corners,b.results},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::nav

#pragma once
#include "CpuOcclusionRaster.h"
#include "engine/compute/shaders/generated/occluders.h"
#include "GpuComputeKernel.h"

namespace nemi::spatial {

// GPU twin of CpuOcclusionRaster (SPATIUM stage 45): the same conservative
// corner-coverage occluder raster on Metal/Vulkan/GLES compute, producing the
// float depth buffer that GpuHzbOcclusion / buildHzbPyramid consume.
//   setup:  one thread per triangle projects it (GL clip convention, same
//           near-plane and w rules) and stores pixel-space edges and far depth;
//   corner: one thread per (occluder, pixel corner) takes the farthest depth
//           of that occluder's triangles covering the corner;
//   resolve: one thread per pixel writes min over occluders of the farthest
//           depth of its four corners, if all four are covered.
// Float instead of double: a corner counts as covered only if it is at least
// kGpuOcclusionEdgeTolerance pixels inside every edge, and depths are pushed
// slightly farther, so the GPU buffer is never nearer than the CPU buffer
// (it can only hide less) and is equal except at silhouettes within the
// tolerance. Occluders per dispatch <= kGpuOcclusionMaxOccluders.
inline constexpr float kGpuOcclusionEdgeTolerance=1e-3f;
inline constexpr uint32_t kGpuOcclusionMaxOccluders=256;
struct alignas(16) GpuOccluder {
    std::array<float,16> clipFromObject{}; // column-major, as CpuOcclusionRaster
    std::array<uint32_t,4> info{};         // first triangle, triangle count (into the triangle list)
};
struct alignas(16) GpuOcclusionTriangle {
    std::array<uint32_t,4> info{};         // vertex indices (into the position buffer), occluder
};
struct alignas(16) GpuOcclusionParams {
    std::array<uint32_t,4> info{};   // width, height, occluders, triangles
    std::array<uint32_t,4> extra{};  // positions
};
static_assert(sizeof(GpuOccluder)==80&&sizeof(GpuOcclusionTriangle)==16);
struct GpuOcclusionBuffers {
    gfx::BufferHandle positions;  // float4 xyz
    gfx::BufferHandle triangles;  // GpuOcclusionTriangle
    gfx::BufferHandle occluders;  // GpuOccluder
    gfx::BufferHandle setup;      // 3 float4 per triangle (scratch)
    gfx::BufferHandle corners;    // occluders * (w+1)*(h+1) floats (scratch)
    gfx::BufferHandle depth;      // w*h floats (output)
};

class GpuOcclusionRaster {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::occluders::project(), compute::occluders::corners(), compute::occluders::resolve()},"SPATIUM GPU occluder raster");
    }
    static size_t cornerBytes(uint32_t w,uint32_t h,uint32_t occluders){return size_t(w+1)*(h+1)*occluders*4;}
    bool dispatch(gfx::Device& d,const GpuOcclusionBuffers& b,const GpuOcclusionParams& p){
        const uint32_t w=p.info[0],h=p.info[1],occ=p.info[2],tris=p.info[3];
        if(!set_.ready(d)||!d.frameSerial()||!w||!h||!occ||occ>kGpuOcclusionMaxOccluders||!tris||!p.extra[0])return false;
        if(uint64_t(w+1)*(h+1)*occ>kMaxGpuQueryEntries)return false;
        if(!gpuBuffersDistinct({b.positions,b.triangles,b.occluders,b.setup,b.corners,b.depth}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.positions,size_t(p.extra[0])*16)||!bufferFits(d,b.triangles,size_t(tris)*16)||
           !bufferFits(d,b.occluders,size_t(occ)*sizeof(GpuOccluder))||!bufferFits(d,b.setup,size_t(tris)*48)||
           !bufferFits(d,b.corners,cornerBytes(w,h,occ))||!bufferFits(d,b.depth,size_t(w)*h*4))return false;
        return set_.encode(d,0,{b.positions,b.triangles,b.occluders,b.setup},&p,sizeof p,tris)&&
               set_.encode(d,1,{b.setup,b.occluders,b.corners},&p,sizeof p,(w+1)*(h+1)*occ)&&
               set_.encode(d,2,{b.corners,b.depth},&p,sizeof p,w*h);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

#pragma once
#include "ConvexDecomposition.h"
#include "engine/compute/shaders/generated/mesh_voxels.h"
#include "GpuComputeKernel.h"

namespace nemi::spatial {

// GPU twin of voxelizeSolid (SPATIUM stage 45): one thread per (x, y) column
// gathers the triangles whose projection owns the column centre (same exact
// integer orientation and top-left rule, 64-bit barycentric numerators via
// the I64 helpers), then sets every voxel of the column by the parity of the
// crossings above its centre. Bit-identical to the CPU grid. A column with
// more than kGpuVoxelizeMaxCrossings crossings sets flag bit 1 (the host
// voxelizes that column on the CPU; never happens for ordinary meshes).
inline constexpr uint32_t kGpuVoxelizeMaxCrossings=64;
struct alignas(16) GpuVoxelizeParams {
    std::array<uint32_t,4> info{}; // nx, ny, nz, triangles
};

class GpuMeshVoxelizer {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::mesh_voxels::voxels()},"SPATIUM GPU solid voxelizer");
    }
    // verts: int4 snapped lattice vertices (|x| <= 4096); tris: uvec4; solid: uint per voxel; flags: uint per column.
    bool dispatch(gfx::Device& d,gfx::BufferHandle verts,gfx::BufferHandle tris,gfx::BufferHandle solid,gfx::BufferHandle flags,const GpuVoxelizeParams& p){
        const uint64_t cols=uint64_t(p.info[0])*p.info[1];
        if(!set_.ready(d)||!d.frameSerial()||!cols||!p.info[2]||!p.info[3]||p.info[0]>kVoxelizeMaxResolution||p.info[1]>kVoxelizeMaxResolution||
           p.info[2]>kVoxelizeMaxResolution||cols>kMaxGpuQueryEntries||!gpuBuffersDistinct({verts,tris,solid,flags}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,tris,size_t(p.info[3])*16)||!bufferFits(d,solid,size_t(cols)*p.info[2]*4)||!bufferFits(d,flags,size_t(cols)*4))return false;
        return set_.encode(d,0,{verts,tris,solid,flags},&p,sizeof p,uint32_t(cols));
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

#pragma once
#include "engine/compute/shaders/generated/mesh_distance.h"
#include "GpuComputeKernel.h"
#include "MeshSdf.h"

namespace nemi::spatial {

// GPU twin of MeshSdf / SdfVolume (SPATIUM stage 45).
//  bake:   one thread per grid point walks the uploaded FloatBoxHierarchy
//          (same stack order and pruning as MeshSdf::query), takes the
//          closest triangle with the same float closest-point code and signs
//          it with the closest feature's pseudonormal;
//  sample: trilinear samples of a baked volume at arbitrary points.
// Parity: same float formulas; values agree to float rounding (a few ulps of
// the distance) and the sign agrees except within rounding of the surface.
struct alignas(16) GpuSdfParams {
    std::array<uint32_t,4> dims{};   // nx, ny, nz, points (sample) | nodes (bake)
    std::array<float,4> origin{};    // xyz, h
    std::array<uint32_t,4> range{};  // bake: first sample, end sample (0 = all), unused, unused
};
struct GpuMeshSdfBuffers {
    gfx::BufferHandle nodes;      // GpuBoxNode
    gfx::BufferHandle order;      // uint
    gfx::BufferHandle triangles;  // MeshSdfTriangle
    gfx::BufferHandle values;     // float per grid point
};

class GpuMeshSdf {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,4);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::mesh_distance::bake(), compute::mesh_distance::sampleAt()},"SPATIUM GPU mesh SDF");
    }
    // Bakes the volume described by p (dims.w = node count, origin.w = spacing).
    bool bake(gfx::Device& d,const GpuMeshSdfBuffers& b,const GpuSdfParams& p,uint32_t triangles){
        const uint64_t n=uint64_t(p.dims[0])*p.dims[1]*p.dims[2];
        if(!set_.ready(d)||!d.frameSerial()||!n||n>kMaxGpuQueryEntries||!p.dims[3]||!triangles||!(p.origin[3]>0))return false;
        if(!gpuBuffersDistinct({b.nodes,b.order,b.triangles,b.values}))return false;
        using gpu_query_detail::bufferFits;
        if(!bufferFits(d,b.nodes,size_t(p.dims[3])*sizeof(GpuBoxNode))||!bufferFits(d,b.order,size_t(triangles)*4)||
           !bufferFits(d,b.triangles,size_t(triangles)*sizeof(MeshSdfTriangle))||!bufferFits(d,b.values,size_t(n)*4))return false;
        // p.range picks [first, end) of the samples (end 0 = all); one dispatch thread per sample in it.
        const uint64_t first=p.range[0],end=p.range[1]?std::min<uint64_t>(p.range[1],n):n;
        if(first>=end)return false;
        return set_.encode(d,0,{b.nodes,b.order,b.triangles,b.values},&p,sizeof p,uint32_t(end-first));
    }
    // Trilinear samples: points float4 (xyz), out float; p.dims.w = point count.
    bool sample(gfx::Device& d,gfx::BufferHandle volume,gfx::BufferHandle points,gfx::BufferHandle out,const GpuSdfParams& p){
        if(!set_.ready(d)||!d.frameSerial()||!p.dims[0]||!p.dims[1]||!p.dims[2]||!p.dims[3]||!(p.origin[3]>0)||
           !gpuBuffersDistinct({volume,points,out}))return false;
        return set_.encode(d,1,{volume,points,out},&p,sizeof p,p.dims[3]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

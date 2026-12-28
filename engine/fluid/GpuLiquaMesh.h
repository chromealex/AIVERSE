#pragma once
#include "LiquaMesh.h"
#include "engine/compute/shaders/generated/liqua_surface.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::fluid {
namespace mesh_detail {
struct alignas(16) Params {
    std::array<uint32_t,4> size;
    render::float3 origin;
    float step;
    float iso;
    uint32_t particles;
    uint32_t pad[2];
};
static_assert(sizeof(Params)==48);
} // namespace mesh_detail

class GpuLiquaMesh {
    spatial::GpuKernelSet kernel_;
public:
    bool initialize(gfx::Device& d) {
        return spatial::gpuKernelSupported(d,4) && kernel_.initialize(d,
            {compute::liqua_surface::amount(),compute::liqua_surface::triangles()}, "LIQUA mesh");
    }
    void shutdown(gfx::Device& d) { kernel_.shutdown(d); }
    // Upload liquaMeshCases() once, and packed LiquaMeshParticle[] each frame.
    // Allocate n samples, 3*n edge vertices and n triangle lists, all as storage.
    bool encode(gfx::Device& d, const LiquaMeshGrid& g, uint32_t particles,
                gfx::BufferHandle points, gfx::BufferHandle table, gfx::BufferHandle field,
                gfx::BufferHandle vertices, gfx::BufferHandle triangles) {
        using spatial::gpu_query_detail::bufferFits;
        const uint32_t n = liquaMeshNodes(g,particles);
        if (!n || !kernel_.ready(d) || !d.frameSerial() ||
            !spatial::gpuBuffersDistinct({points,table,field,vertices,triangles}) ||
            !bufferFits(d,points,std::max<size_t>(16,particles*sizeof(LiquaMeshParticle))) ||
            !bufferFits(d,table,sizeof(liquaMeshCases())) || !bufferFits(d,field,n*sizeof(LiquaMeshSample)) ||
            !bufferFits(d,vertices,n*3*sizeof(LiquaMeshVertex)) || !bufferFits(d,triangles,n*sizeof(LiquaMeshTriangles)))
            return false;
        const mesh_detail::Params p{{g.nx,g.ny,g.nz,n},g.origin,g.step,g.iso,particles,{}};
        return kernel_.encode(d,0,{points,field},&p,sizeof p,n) &&
               kernel_.encode(d,1,{field,table,vertices,triangles},&p,sizeof p,n);
    }
};
} // namespace nemi::fluid

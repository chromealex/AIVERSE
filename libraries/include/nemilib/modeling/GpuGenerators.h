// Modeling library: GPU twin of the generator element meshing in Generators.h (Vulkan / GLES 3.1 / Metal, one body).
// One thread per output vertex: element = i / verticesPerElement, vertex k = i % verticesPerElement, the same float
// formulas as genBoxVertex / genTubeVertex / genCardVertex (the box corner table travels in the uniforms as 3-bit
// codes). Indices are fixed per element and built on the CPU (genQuadIndices / genTubeIndices) for both paths.
// Check: Tolerance (authoring geometry, not simulation state): positions |gpu - cpu| <= 1e-4 + 1e-4 |p| metres,
// normals and UVs <= 1e-3 (catalog modeling.generator_mesh, fixture tests/render/compute_gpu_modeling_fixture.h;
// GPU sin / cos and fused multiply-add are the only differences).
#pragma once
#include "Generators.h"
#include "engine/compute/shaders/generated/parts.h"
#include "engine/spatial/GpuComputeKernel.h"
#include <array>
#include <vector>

namespace nemi::modeling {

enum class GpuGenElement : uint32_t { Box = 0, Tube = 1, Card = 2 };

struct alignas(16) GpuGeneratorParams {
    std::array<uint32_t, 4> info{};    // vertex count, element kind, tube sides, vertices per element
    std::array<uint32_t, 4> table{};   // box face corners: 24 x 3-bit codes (bit 0 +x, 1 +y, 2 +z), 8 per word
};

namespace gpu_generators_detail {
inline std::array<uint32_t, 4> cornerTable() {
    std::array<uint32_t, 4> t{};
    for (uint32_t idx = 0; idx < 24; ++idx) {
        const auto& c = gen_detail::kCorner[idx];
        const uint32_t code = (c[0] > 0 ? 1u : 0u) | (c[1] > 0 ? 2u : 0u) | (c[2] > 0 ? 4u : 0u);
        t[idx / 8] |= code << ((idx % 8) * 3);
    }
    return t;
}
} // namespace gpu_generators_detail

// Element buffers: 4 vec4 per element.
//   box:  (cx,cy,cz,sx) (sy,sz,rx,ry) (rz,taperX,taperZ,shiftX) (shiftZ,0,0,0)
//   tube: (ax,ay,az,bx) (by,bz,ra,rb) 0 0      card: (cx,cy,cz,nx) (ny,nz,size,angle) 0 0  (element arrays as stored)
template<size_t W> inline std::vector<std::array<float, 4>> gpuGenPack(const std::vector<std::array<float, W>>& elements) {
    std::vector<std::array<float, 4>> out(elements.size() * 4, std::array<float, 4>{0, 0, 0, 0});
    for (size_t e = 0; e < elements.size(); ++e)
        for (size_t k = 0; k < W; ++k) out[e * 4 + k / 4][k % 4] = elements[e][k];
    return out;
}
inline uint32_t gpuGenVerticesPerElement(GpuGenElement kind, uint32_t sides) {
    return kind == GpuGenElement::Box ? kGenBoxVertices : kind == GpuGenElement::Card ? kGenCardVertices : genTubeVertices(sides);
}

class GpuGenerators {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 3); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::parts::make()}, "GPU modeling generators");
    }
    // elements: 4 vec4 per element (gpuGenPack); pos / nrm: one vec4 per output vertex (xyz, then uv.x / uv.y in w).
    bool mesh(gfx::Device& d, gfx::BufferHandle elements, gfx::BufferHandle pos, gfx::BufferHandle nrm, GpuGenElement kind, uint32_t count,
              uint32_t sides = 7) {
        if (!set_.ready(d) || !d.frameSerial() || !count || (kind == GpuGenElement::Tube && (sides < 3 || sides > 16)) ||
            !spatial::gpuBuffersDistinct({elements, pos, nrm}))
            return false;
        const uint32_t per = gpuGenVerticesPerElement(kind, sides);
        const uint64_t vertices = uint64_t(count) * per;
        if (vertices > spatial::kMaxGpuQueryEntries) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, elements, size_t(count) * 64) || !bufferFits(d, pos, size_t(vertices) * 16) || !bufferFits(d, nrm, size_t(vertices) * 16))
            return false;
        GpuGeneratorParams p;
        p.info = {uint32_t(vertices), uint32_t(kind), sides, per};
        p.table = gpu_generators_detail::cornerTable();
        return set_.encode(d, 0, {elements, pos, nrm}, &p, sizeof p, uint32_t(vertices));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

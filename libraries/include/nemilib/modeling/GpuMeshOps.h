// Modeling library: GPU twins of the mesh operations in MeshOps.h (Vulkan / GLES 3.1 / Metal, one body each).
//  - smooth: one Jacobi step of smoothStep per dispatch (Taubin = lambda step + mu step); neighbours summed in the
//    CPU's CSR order, so the GPU differs only by float contraction (fused multiply-add).
//  - displace: displaceAlongNormals (noise octaves through GpuNoise's latticeSample, bit-identical lattice; or a
//    constant offset for solidify). Coordinates are rounded from float products on both sides.
// Check: Tolerance (authoring geometry, not simulation state): |gpu - cpu| <= 1e-5 + 1e-5 |p| per coordinate after
// the whole operation (fixture tests/render/compute_gpu_modeling_fixture.h).
#pragma once
#include "engine/compute/shaders/generated/mesh_points.h"
#include "MeshOps.h"
#include "../algorithms/GpuNoise.h"

namespace nemi::modeling {

struct alignas(16) GpuMeshOpsParams {
    std::array<uint32_t, 4> info{};    // vertex count, pin boundary (smooth) / noise (displace), octaves, seed (as uint)
    std::array<float, 4> values{};     // smooth: factor; displace: amplitude, frequency
};

// Buffer layouts: positions / normals as vec4 (xyz, 0); topology as uint (offsets n + 1, neighbours, boundary n).
inline std::vector<std::array<float, 4>> gpuMeshPackPoints(const std::vector<render::float3>& p) {
    std::vector<std::array<float, 4>> out(p.size());
    for (size_t i = 0; i < p.size(); ++i) out[i] = {p[i].x, p[i].y, p[i].z, 0};
    return out;
}

class GpuMeshOps {
    spatial::GpuKernelSet set_;
    enum K { Smooth, Displace };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::mesh_points::smoothPoints(), compute::mesh_points::movePoints()}, "GPU modeling mesh ops");
    }
    // One smoothStep (factor = lambda or mu). boundary: one uint per vertex.
    bool smoothStep(gfx::Device& d, gfx::BufferHandle in, gfx::BufferHandle offsets, gfx::BufferHandle neighbors, gfx::BufferHandle boundary,
                    gfx::BufferHandle out, uint32_t count, float factor, bool pinBoundary) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({in, offsets, neighbors, boundary, out}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, in, size_t(count) * 16) || !bufferFits(d, out, size_t(count) * 16) || !bufferFits(d, offsets, size_t(count + 1) * 4) ||
            !bufferFits(d, boundary, size_t(count) * 4))
            return false;
        GpuMeshOpsParams p;
        p.info = {count, pinBoundary ? 1u : 0u, 0, 0};
        p.values = {factor, 0, 0, 0};
        return set_.encode(d, Smooth, {in, offsets, neighbors, boundary, out}, &p, sizeof p, count);
    }
    // displaceAlongNormals; status: one uint per vertex (0 = noise coordinate out of range, use the CPU).
    bool displace(gfx::Device& d, gfx::BufferHandle in, gfx::BufferHandle normals, gfx::BufferHandle out, gfx::BufferHandle status,
                  uint32_t count, const DisplaceOptions& o) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries || o.octaves < 1 || o.octaves > 8 ||
            !spatial::gpuBuffersDistinct({in, normals, out, status}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, in, size_t(count) * 16) || !bufferFits(d, normals, size_t(count) * 16) || !bufferFits(d, out, size_t(count) * 16) ||
            !bufferFits(d, status, size_t(count) * 4))
            return false;
        GpuMeshOpsParams p;
        p.info = {count, o.noise ? 1u : 0u, uint32_t(o.octaves), uint32_t(o.seed)};
        p.values = {o.amplitude, o.frequency, 0, 0};
        return set_.encode(d, Displace, {in, normals, out, status}, &p, sizeof p, count);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

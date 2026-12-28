// Modeling library: GPU twin of the sculpt dab (Sculpt.h sculptDab), Vulkan / GLES 3.1 / Metal from one body.
// One dispatch per dab, ping-pong between two vertex buffers (float4: xyz position, w mask); smooth reads neighbours
// in the CPU's CSR order (MeshTopology offsets / neighbors), so results differ only by float contraction.
// Check: Tolerance (authoring geometry, not simulation state): |gpu - cpu| <= 1e-5 + 1e-5 |p| per coordinate and mask
// after a whole stroke set (fixture tests/render/compute_gpu_sculpt_fixture.h).
#pragma once
#include "Sculpt.h"
#include "engine/compute/shaders/generated/sculpt.h"
#include "engine/spatial/GpuComputeKernel.h"

namespace nemi::modeling {

struct alignas(16) GpuSculptParams {
    std::array<uint32_t, 4> info{};      // vertex count, brush, clip, 0
    std::array<float, 4> center{};       // xyz, radius
    std::array<float, 4> normal{};       // xyz, strength
    std::array<float, 4> extra{};        // sign
};

inline GpuSculptParams gpuSculptParams(const SculptDab& d, uint32_t count) {
    GpuSculptParams p;
    p.info = {count, uint32_t(d.brush), d.clip, 0};
    p.center = {d.center.x, d.center.y, d.center.z, d.radius};
    p.normal = {d.normal.x, d.normal.y, d.normal.z, d.strength};
    p.extra = {d.sign, 0, 0, 0};
    return p;
}
inline std::vector<std::array<float, 4>> gpuSculptPack(const std::vector<render::float4>& s) {
    std::vector<std::array<float, 4>> out(s.size());
    for (size_t i = 0; i < s.size(); ++i) out[i] = {s[i].x, s[i].y, s[i].z, s[i].w};
    return out;
}

class GpuSculpt {
    spatial::GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 4); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::sculpt::touch()}, "GPU modeling sculpt");
    }
    // One sculptDab: in -> out (vec4 per welded vertex), topology as MeshTopology offsets (count + 1) / neighbors.
    bool dab(gfx::Device& d, gfx::BufferHandle in, gfx::BufferHandle offsets, gfx::BufferHandle neighbors, gfx::BufferHandle out,
             uint32_t count, const SculptDab& dab) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries ||
            !spatial::gpuBuffersDistinct({in, offsets, neighbors, out}) || !(dab.radius > 0) || uint32_t(dab.brush) > 5u)
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, in, size_t(count) * 16) || !bufferFits(d, out, size_t(count) * 16) || !bufferFits(d, offsets, size_t(count + 1) * 4))
            return false;
        const auto p = gpuSculptParams(dab, count);
        return set_.encode(d, 0, {in, offsets, neighbors, out}, &p, sizeof p, count);
    }
    // All dabs ping-pong between a and b; returns the buffer holding the result (a for an even dab count), or an
    // invalid handle on failure.
    gfx::BufferHandle apply(gfx::Device& d, gfx::BufferHandle a, gfx::BufferHandle b, gfx::BufferHandle offsets, gfx::BufferHandle neighbors,
                            uint32_t count, const std::vector<SculptDab>& dabs) {
        for (const auto& x : dabs) {
            if (!dab(d, a, offsets, neighbors, b, count, x)) return {};
            std::swap(a, b);
        }
        return a;
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

// Modeling library: GPU twins of the texture bake kernels in TextureBake.h (Vulkan / GLES 3.1 / Metal, one body each).
//  - trace: bakeTraceTexel — cage ray through the target surface over the uploaded FloatBoxHierarchy (same
//    stack order, slab test and Möller–Trumbore as the CPU), tangent-space normal, curvature, hemisphere occlusion
//    from the same direction / rotation tables and the same integer hash;
//  - wear: bakeWearTexel — edge wear, dirt, chips through GpuNoise's latticeSample (the displace modifier's lattice).
// Formulas are the CPU's line by line; the GPU differs by float contraction (fused multiply-add) and the precision of
// sqrt / division, so a ray that grazes an edge can hit the neighbouring triangle or flip an occlusion sample.
// Check: Tolerance (baked texture data, not simulation state), fixture tests/render/compute_gpu_modeling_bake_fixture.h:
//   normals: >= 99.5% of texels within 2e-3 per component, mean error <= 1e-3;
//   occlusion: mean |delta| <= 0.01, >= 99% of texels within 2 samples (2 / aoSamples);
//   curvature: >= 99.5% of texels within 1e-3 + 1e-3 |k|;
//   wear: >= 99% of texels within 2 / 255 per channel (mask thresholds may flip on boundary texels).
#pragma once
#include "engine/compute/shaders/generated/texture_baker.h"
#include "TextureBake.h"
#include "../algorithms/GpuNoise.h"

namespace nemi::modeling {

struct alignas(16) GpuBakeTraceParams {
    std::array<uint32_t, 4> info{};   // texels this dispatch, first texel, direction count, nodes
    std::array<float, 4> values{};    // distance, aoDistance, eps
};
struct alignas(16) GpuBakeWearParams {
    std::array<uint32_t, 4> info{};   // texels this dispatch, first texel, seed (as uint)
    std::array<float, 4> base{}, baseM{}, edge{}, edgeM{}, dirt{}, dirtM{}, chip{}, chipM{};
};

inline GpuBakeWearParams gpuBakeWearParams(const WearSettings& o, uint32_t first, uint32_t count) {
    GpuBakeWearParams p;
    p.info = {count, first, uint32_t(o.seed), 0};
    p.base = {o.baseColor.x, o.baseColor.y, o.baseColor.z, o.roughness};
    p.baseM = {o.metallic, o.curvatureRadius, o.noiseFrequency, o.chipFrequency};
    p.edge = {o.edge.color.x, o.edge.color.y, o.edge.color.z, o.edge.amount};
    p.edgeM = {o.edge.roughness, o.edge.metallic, o.edge.width, 0};
    p.dirt = {o.dirt.color.x, o.dirt.color.y, o.dirt.color.z, o.dirt.amount};
    p.dirtM = {o.dirt.roughness, 0, 0, 0};
    p.chip = {o.chips.color.x, o.chips.color.y, o.chips.color.z, o.chips.amount};
    p.chipM = {o.chips.roughness, o.chips.metallic, 0, 0};
    return p;
}

class GpuTextureBake {
    spatial::GpuKernelSet set_;
    enum K { Trace, Wear };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 6); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        return set_.initialize(d, {compute::texture_baker::look(), compute::texture_baker::wear()}, "GPU modeling texture bake");
    }
    // Texels [first, first + count) of `texels` -> same slots of `samples`. Buffers: nodes (GpuBoxNode), tris (BakeTri),
    // directions / rotations (vec4, kBakeRotations rotations), texels (BakeTexel), samples (BakeSample).
    bool trace(gfx::Device& d, gfx::BufferHandle nodes, gfx::BufferHandle tris, gfx::BufferHandle directions, gfx::BufferHandle rotations,
               gfx::BufferHandle texels, gfx::BufferHandle samples, uint32_t first, uint32_t count, uint32_t nodeCount, uint32_t directionCount,
               uint32_t totalTexels, const BakeTraceSettings& o) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries || first + count > totalTexels ||
            directionCount > 1024 || !spatial::gpuBuffersDistinct({nodes, tris, directions, rotations, texels, samples}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, texels, size_t(totalTexels) * sizeof(BakeTexel)) || !bufferFits(d, samples, size_t(totalTexels) * sizeof(BakeSample)) ||
            !bufferFits(d, nodes, size_t(nodeCount) * sizeof(spatial::GpuBoxNode)) || !bufferFits(d, rotations, size_t(kBakeRotations) * 16) ||
            !bufferFits(d, directions, size_t(directionCount) * 16))
            return false;
        GpuBakeTraceParams p;
        p.info = {count, first, directionCount, nodeCount};
        p.values = {o.distance, o.aoDistance, o.eps, 0};
        return set_.encode(d, Trace, {nodes, tris, directions, rotations, texels, samples}, &p, sizeof p, count);
    }
    bool wear(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle out, uint32_t first, uint32_t count, uint32_t totalTexels,
              const WearSettings& o) {
        if (!set_.ready(d) || !d.frameSerial() || !count || count > spatial::kMaxGpuQueryEntries || first + count > totalTexels ||
            !spatial::gpuBuffersDistinct({samples, out}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, samples, size_t(totalTexels) * sizeof(BakeSample)) || !bufferFits(d, out, size_t(totalTexels) * sizeof(WearTexel)))
            return false;
        const auto p = gpuBakeWearParams(o, first, count);
        return set_.encode(d, Wear, {samples, out}, &p, sizeof p, count);
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace nemi::modeling

// Modeling library: texture baking (docs/modeling.md, "Texture baking", 4.1.0).
// CPU references of the per-texel bake kernels, written in Fledge (engine/fledge/paint_bake.fdg), with GPU twins
// (GpuTextureBake.h, Vulkan / GLES 3.1 / Metal from one body):
//  - trace: a texel of the target (simplified / LOD) surface casts one cage ray from `distance` outside along its normal
//    back through the surface (2 x distance) against the detailed source surface, takes the
//    first source triangle that faces the ray (by its vertex normals) and returns the source normal in the target's tangent frame, the interpolated source curvature and hemisphere ambient
//    occlusion (precomputed cosine directions, per-texel rotation from an integer hash: no trigonometry on the GPU);
//  - wear: base colour / roughness / metallic with edge wear (convex curvature), dirt (occlusion + cavity) and chips
//    (convex curvature + integer value noise, the same lattice as the displace modifier), plus the masks.
// Setup and post passes (UV rasterization of target triangles into texels, welded vertex curvature of the source,
// seam dilation, 8-bit encoding) are linear passes, also in paint_bake.fdg.
// Check: Tolerance (baked texture data, not simulation state), statistical like the light baker: grazing rays can hit
// a neighbouring triangle under float contraction; see GpuTextureBake.h for the stated bounds.
#pragma once
#include "MeshOps.h"
#include "engine/render/fledge/PaintBake.h"
#include <array>
#include <cstdint>
#include <vector>

namespace nemi::modeling {

using fledge::BakeTri;
using fledge::BakeTexel;
using fledge::BakeSample;
using fledge::BakeTraceSettings;
using fledge::BakeSource;
using fledge::kBakeRotations;
using fledge::WearLayer;
using fledge::WearSettings;
using fledge::WearTexel;

inline std::array<float, 4> bakeF4(render::float3 v, float w = 0) { return {v.x, v.y, v.z, w}; }
// positions / normals / curvature per vertex (model space) and triangle indices.
inline BakeSource makeBakeSource(const std::vector<render::float3>& p, const std::vector<render::float3>& n, const std::vector<float>& curvature,
                                 const std::vector<uint32_t>& indices, uint32_t aoSamples) {
    return fledge::bakeSource(p, n, curvature, indices, aoSamples);
}
inline BakeSample bakeTraceTexel(const BakeSource& s, const BakeTexel& texel, const BakeTraceSettings& o) {
    BakeSample out;
    fledge::bakeLook(s, o, {&texel, 1}, {&out, 1});
    return out;
}
inline WearTexel bakeWearTexel(const BakeSample& sample, const WearSettings& o) {
    WearTexel out;
    fledge::bakeWear({&sample, 1}, o, {&out, 1});
    return out;
}

// Welded vertex mean curvature (1/m) of a source mesh: k_i = sum_j 2 n_i.(p_i - p_j) / sum_j |p_i - p_j|^2 over the
// welded neighbours (positive convex, negative concave; a sphere of radius r gives 1 / r).
inline std::vector<float> weldedCurvature(const MeshTopology& t) {
    std::vector<float> k(t.positions.size());
    fledge::surfaceBends(t.positions, t.normals, t.links(), k);
    return k;
}

} // namespace nemi::modeling

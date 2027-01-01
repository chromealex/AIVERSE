// VIVID facial morph surface correspondence for independently decimated LODs.
// Pure CPU authoring, no model mutation or animation scheduler. The work is done in Fledge: engine/fledge/near_surface.fdg.
#pragma once
#include "SparseMorph.h"
#include "engine/render/Math3D.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::vivid {
struct LodSurfaceSample {
    std::uint32_t triangle=0; // triangle offset / 3 in source index array
    render::float3 bary{1,0,0};
    float distanceSquared=0;
};
class MorphLodSurface {
public:
    // The place on the source surface that is nearest to each LOD vertex; of triangles that are equally near the first one.
    // maxDistance is measured in model-space units. Samples that are too far from the original mesh fail closed.
    // Indices must reference the same source vertex stream as morph CSR.
    // For small meshes: 65536 source and 32768 LOD vertices, 131072 triangles.
    static std::vector<LodSurfaceSample> project(
        std::span<const render::float3> source,
        std::span<const std::uint32_t> sourceIndices,
        std::span<const render::float3> lod,
        float maxDistance=0.05f);
    // The same for production-size surfaces: a million vertices, two million triangles.
    static std::vector<LodSurfaceSample> projectAccelerated(
        std::span<const render::float3> source,
        std::span<const std::uint32_t> sourceIndices,
        std::span<const render::float3> lod,
        float maxDistance=0.05f);
    static SparseMorphLibrary transfer(
        const SparseMorphLibrary& source,
        std::span<const std::uint32_t> sourceIndices,
        std::span<const LodSurfaceSample> mapping);
};
} // namespace nemi::vivid

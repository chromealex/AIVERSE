// Conservative VIVID GPU ID occluders for Creator scene elements.
// All geometry contributes hardware depth but outputs zero selectable ID.
// For alpha masks/transparency, the ENTIRE polygon is treated as an opaque
// blocker. That may suppress GPU confirmation but never expose a hidden
// source vertex as a false-positive GPU hit. CPU BVH remains the fallback.
#pragma once
#include "SculptGpuPickShaders.h"
#include <cmath>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::vivid {

inline bool sculptGpuFinite(render::float3 p) noexcept {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);
}

// Append one fully validated zero-ID model mesh, using the same
// morphed/skinned CPU world-space surface as the primary GPU pick.
// Caller stages the full scene vector and discards it if any pass fails.
bool appendSculptGpuMeshOccluder(
        const render::Model& model,
        const SkinnedWeightSurface& surface,
        std::vector<SculptGpuIdVertex>& destination,
        std::size_t maximumTriangles=1000000u);

// Add a floor, a separate procedural groom or other CPU-resident scene mesh.
// 'local' indexes are validated; the supplied world matrix is the SAME
// transform that the primary Renderer3D draw uses this frame.
bool appendSculptGpuWorldOccluder(
        std::span<const render::float3> local,
        std::span<const std::uint32_t> triangles,
        const render::mat4& world,
        std::vector<SculptGpuIdVertex>& destination,
        std::size_t maximumTriangles=1000000u);

// ModelVertex version avoids allocating another full position array when
// the VIVID groom cards have already been updated by CPU simulation.
bool appendSculptGpuWorldOccluder(
        std::span<const render::ModelVertex> vertices,
        std::span<const std::uint32_t> triangles,
        const render::mat4& world,
        std::vector<SculptGpuIdVertex>& destination,
        std::size_t maximumTriangles=1000000u);

} // namespace nemi::vivid

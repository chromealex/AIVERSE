// VIVID presentation-only, skin-aware picking and weight heatmap positions.
// The source CPU Model is immutable; MotionWeave supplies final nodeWorld.
// Morph GPU displacement is intentionally not included in this CPU reference.
#pragma once
#include "ViewportSculptPick.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace nemi::vivid {
struct SkinnedWeightSurface {
    std::vector<render::float3> world;
    std::vector<std::uint8_t> included;
    std::size_t mesh=0;
    bool ready=false;
};

// Reused per-editor scratch: the currently published surface is never
// changed until a complete replacement has passed validation.
struct SkinnedWeightScratch {
    SkinnedWeightSurface staging;
};

// Build a scratch world-space vertex stream for exactly one mesh. Reject
// ambiguous multi-owner meshes and vertex IDs used with unequal palettes.
// Rigid parts also work; skinned parts use sum(weight*jointWorld*inverseBind).
bool prepareSkinnedWeightSurface(
    const render::Model& model, std::size_t meshId,
    std::span<const render::mat4> nodeWorld,
    SkinnedWeightSurface& out,
    std::span<const render::float3> deformedBindPositions={},
    SkinnedWeightScratch* scratch=nullptr);

SculptPick pickSkinnedWeightVertex(
    const render::Model& model,const SkinnedWeightSurface& surface,
    render::float3 origin,render::float3 direction,
    std::size_t sourceVertexCount=std::numeric_limits<std::size_t>::max(),
    std::span<const std::uint32_t> authorVertexIds={}) noexcept;
} // namespace nemi::vivid

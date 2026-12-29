// VIVID explicit source-to-LOD sparse morph transfer.
// Authoring is conservative: a stable source-vertex map is mandatory.
#pragma once
#include "SparseMorph.h"
#include "engine/render/Math3D.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::vivid {
class MorphLodTransfer {
public:
    // Exact/near-exact vertex correspondence only, at most 32K vertices. Ambiguous matches,
    // generated unrelated vertices and nonfinite positions fail closed.
    static std::vector<std::uint32_t> matchPositions(
            std::span<const render::float3> source,
            std::span<const render::float3> lod,
            float tolerance=1.e-5f);
    // Each target LOD vertex references a source vertex. Invalid IDs are
    // rejected instead of applying approximate facial deformation silently.
    // Authoring tools can generate the mapping externally via surface bake.
    static SparseMorphLibrary transfer(
            const SparseMorphLibrary& source,
            std::span<const std::uint32_t> lodToSource);
};
} // namespace nemi::vivid

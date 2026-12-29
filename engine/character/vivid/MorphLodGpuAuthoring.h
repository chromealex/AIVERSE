// VIVID shared full-model CSR for base facial mesh and authored LOD meshes.
// A single GpuActorStream dispatch deforms the existing full ModelVertex
// array, so Renderer3D's already implemented LOD selection remains valid.
#pragma once
#include "SparseMorph.h"
#include <cstdint>
#include <span>

namespace nemi::vivid {
class MorphLodGpuAuthoring {
public:
    struct Layer {
        const SparseMorphLibrary* morphs=nullptr;
        std::span<const std::uint32_t> modelVertexIds{};
    };
    // Merge multiple authored LODs in one transaction, retaining target
    // order so a single ARKit weight vector drives every mesh stream.
    // Layers may be 0..8; all target vertex IDs must be pairwise disjoint
    // wherever the same morph has a nonzero delta.
    static SparseMorphLibrary combineMany(
        const SparseMorphLibrary& full,std::span<const Layer> layers);
    // compactLod targets correspond to sorted model-relative target IDs.
    // The names and order must match the original full-model library.
    // Fail closed if LOD indices overlap existing source-shape deltas.
    static SparseMorphLibrary combine(
        const SparseMorphLibrary& full,
        const SparseMorphLibrary& compactLod,
        std::span<const std::uint32_t> targetVertexIds) {
        const Layer layer{&compactLod,targetVertexIds};
        return combineMany(full,{&layer,1});
    }
};
} // namespace nemi::vivid

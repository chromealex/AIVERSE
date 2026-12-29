// Transfer skinned vertex influences to authored LOD surface samples.
// In Fledge: engine/fledge/skin_weights.fdg. All edits staged; existing Model and morph vertex IDs remain unchanged.
#pragma once
#include "MorphLodMapping.h"
#include "engine/render/Model.h"
#include <cstdint>
#include <span>

namespace nemi::vivid {
class SkinWeightLodTransfer final {
public:
    struct Stats {std::size_t transferred=0;};
    static Stats apply(render::Model& model,std::size_t sourceMesh,
                       std::size_t targetMesh,const MorphLodMapping& mapping,
                       std::span<const std::uint32_t> sourceIndices);
};
} // namespace nemi::vivid

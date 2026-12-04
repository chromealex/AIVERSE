#pragma once
#include "Model.h"
#include "../gfx/VertexPlanes.h"

namespace aiverse::render {
inline constexpr gfx::VertexPlanes modelVertexPlanes{{
    offsetof(ModelVertex, pos), offsetof(ModelVertex, nrm), offsetof(ModelVertex, uv),
    offsetof(ModelVertex, tangent), offsetof(ModelVertex, color), offsetof(ModelVertex, joints),
    offsetof(ModelVertex, weights), sizeof(ModelVertex)}, 7};

inline bool canSplitStaticVertices(const Model& model) {
    if (model.skinned() || model.vertices.size() < (1u << 20) / sizeof(ModelVertex)) return false;
    for (const auto& mesh : model.meshes)
        for (const auto& prim : mesh.primitives)
            if (prim.morphTargets || !prim.jointPalette.empty()) return false;
    return true;
}
} // namespace aiverse::render

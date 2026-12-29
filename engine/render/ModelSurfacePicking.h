// Shared CPU visual-surface picking. Bound rigid authoring geometry only;
// missing CPU data never falls back to an invisible radius or box. GPU vertex
// displacement/baked deformation require a dedicated rendered-ID path.
// The rays are engine/fledge/picked_model.fdg.
#pragma once
#include "Model.h"
#include <cmath>
#include <limits>
namespace nemi::render {
// Model-space bounds are tested in world coordinates; this is never a hit result.
bool rayModelBounds(float3 origin, float3 direction, float3 lo, float3 hi, const mat4& transform, float limit = std::numeric_limits<float>::infinity());
float modelPickAlpha(const Model& model, const Material& material, float2 uv);

struct ModelSurfaceHit {
    float distance = std::numeric_limits<float>::infinity();
    int node = -1;
    int mesh = -1;
    int primitive = -1;
    std::size_t triangle = 0;
    explicit operator bool() const { return std::isfinite(distance); }
};

// Double-sided, ray measured in world-space units when dir is normalized. Handles thin and open surfaces without inflated bounds.
float rayModelTriangle(float3 origin, float3 direction, float3 a, float3 b, float3 c);

ModelSurfaceHit pickModelSurface(const Model& model, const mat4& world, float3 origin, float3 direction, std::size_t maxTriangles = 1000000,
                                 const std::vector<mat4>* posedNodes = nullptr, const std::vector<Material>* resolvedMaterials = nullptr,
                                 const std::vector<int>* nodeMaterials = nullptr);
}

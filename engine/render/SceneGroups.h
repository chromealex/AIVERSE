// Groups of instances of a scene and the simplified models that stand for them: engine/fledge/scene_groups.fdg.
#pragma once
#include "engine/render/Model.h"
#include <span>
#include <vector>

namespace nemi::render {
struct SceneBounds {
    float3 min, max;
};
SceneBounds sceneBounds(const mat4& world, float3 low, float3 high);

struct SceneGroupPlan {
    int left = -1, right = -1; // the halves, they come later in the list
    std::vector<size_t> ids;
    SceneBounds bounds;
};
// The whole scene is the first one.
std::vector<SceneGroupPlan> planSceneGroups(std::span<const SceneBounds> boxes, std::span<const float3> places);

// Adds the triangles `sides` of a model that `world` moves, each vertex once.
void joinSceneTriangles(const mat4& world, std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, std::vector<ModelVertex>& to, std::vector<uint32_t>& toSides);
// Brings the triangles of each material together: `parts` (material, first index, count) becomes one part for each material that has any.
void joinSceneParts(std::vector<uint32_t>& sides, std::vector<Primitive>& parts, size_t materials);
// Draws without joining, for the numbers of the drawn parts (the same number for the same part of the same model).
size_t sceneDraws(std::span<int> parts);
float sceneStretch(const mat4& m);

struct SceneView {
    mat4 clip;
    int width = 0, height = 0;
    bool zeroToOne = false;
};
// If the box takes no more than `largest` pixels, and what an error of `error` metres in it no more than `most`; below 0: without an error.
bool sceneFar(const SceneView& view, float3 low, float3 high, float largest, float error = -1, float most = 0);
// By how much more error is let through, so that a frame has about `wanted` triangles.
float sceneErrorScale(float scale, uint64_t drawn, uint64_t wanted);
} // namespace nemi::render

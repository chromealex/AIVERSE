#pragma once
#include "Model.h"
#include "../data/Json.h"
#include <array>
#include <span>
#include <utility>

namespace nemi::render {
// Presentation-only policies. No dependency on simulation or hardware compute features.
struct GeometryPolicy {
    bool clusters = false, occlusion = false, occluder = false, shadowClusters = false;
    float errorPixels = 1, shadowErrorPixels = 1;
};
GeometryPolicy parseGeometryPolicy(const Json& value);
struct GeometryCluster {
    uint32_t firstIndex = 0, indexCount = 0, coarseFirst = 0, coarseCount = 0;
    float3 min, max;
    float error = 0;
};
struct GeometryData {
    std::vector<std::vector<GeometryCluster>> primitives;
    // Exact source triangles, never bounding boxes or simplified proxies used as occluders.
    std::vector<std::vector<std::array<float3, 3>>> occluders;
};
// Must run before upload. Existing vertex data and primitive ranges remain unchanged.
void prepareGeometry(Model& model, uint32_t trianglesPerCluster = 128);
bool geometryBoxVisible(const mat4& clip, float3 min, float3 max);
float geometryErrorPixels(const mat4& clip, float3 min, float3 max, float error, int width, int height, bool zeroToOne = true);

// Conservative full-cell coverage. Rebuilt from the current view every frame; no GPU readback,
// temporal history, or false occlusion caused by holes in a mesh or a near-plane crossing.
class GeometryOcclusion {
public:
    static constexpr int kWidth = 64, kHeight = 36;
    void clear(bool zeroToOne);
    void triangles(const mat4& clip, std::span<const std::array<float3, 3>> list, bool doubleSided = true);
    void triangle(const mat4& clip, const std::array<float3, 3>& vertices, bool doubleSided = true) { triangles(clip, {&vertices, 1}, doubleSided); }
    bool hidden(const mat4& clip, float3 min, float3 max) const;
    std::span<const float> depth() const { return depth_; }
private:
    std::array<float, kWidth * kHeight> depth_{};
    bool zeroToOne_ = false;
};

// Which clusters of a primitive to draw: runs of indices, first and count each.
struct GeometryChoice {
    std::array<std::pair<uint32_t, uint32_t>, 4> runs{};
    int count = 0; // -1: more runs than there is room for, the primitive is cheaper as a whole
    uint32_t culled = 0, coarser = 0;
    uint64_t indices = 0;
};
// `coarse`: a cluster may be drawn in its coarser form where that is wrong by `errorPixels` at most. `behind`: leave out what it hides.
GeometryChoice chooseClusters(std::span<const GeometryCluster> clusters, const mat4& clip, int width, int height, float errorPixels, bool coarse, bool zeroToOne,
                              const GeometryOcclusion* behind);
}

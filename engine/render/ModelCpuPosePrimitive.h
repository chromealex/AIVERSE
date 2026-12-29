// Checked, CPU-only position evaluation for the retained ModelVertex source.
// The raster shader applies sparse morph deltas, then normalized 3x4 joint
// rows (model space), then the actual instance transform. This adapter uses
// the same joint matrix helper as paletteMatrices; it never resamples clips,
// infers a pose from ECS, or claims to read a GPU-only deformation stream.
#pragma once
#include "Animation.h"
#include "engine/render/MovedVertices.h"
#include <array>
#include <limits>
#include <span>

namespace nemi::render {
bool modelCpuFiniteAffine(const mat4& matrix) noexcept;
class ModelCpuPosePrimitive {
public:
    // Borrowed only for synchronous iteration of one actual primitive.
    // requireUploadedMorph=true is the renderer-facing source contract;
    // offline CPU GI can explicitly evaluate retained pre-upload morphs.
    bool prepare(const Model& model, size_t nodeIndex, const Primitive& p, std::span<const mat4> nodeWorld, std::span<const NodePose> pose, const mat4& instance,
                 bool requireUploadedMorph = true);
    bool places(std::span<const ModelVertex> vertices, std::span<const uint32_t> sides, std::span<float3> out,
                float most = std::numeric_limits<float>::infinity()) const;
private:
    std::array<int, kMaxMorphTargets> faces_{};
    std::array<float, kMaxMorphTargets> shares_{};
    std::array<mat4, kMaxPaletteJoints> palette_{};
    std::span<const float> delta_;
    mat4 transform_{};
    size_t activeCount_ = 0, paletteCount_ = 0;
    uint32_t firstVertex_ = 0, vertexCount_ = 0;
    bool ready_ = false;
};
} // namespace nemi::render

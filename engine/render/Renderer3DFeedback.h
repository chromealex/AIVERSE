// Virtual texture feedback of the forward renderer: the feedback pipelines and binders of meshes and models, custom
// producers and the depth-tested pass that records requested pages.
#pragma once
#include "Model.h"
#include "../gfx/Gfx.h"
#include "../gfx/VirtualTextureFeedbackPass.h"
#include <cstdint>
#include <functional>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class VirtualTextureFeedback {
public:
    // Bridge the current opaque immediate-mesh scene queue into VT feedback.
    // The caller supplies a compatible feedback pipeline and per-mesh
    // material binding. This does not cover ModelItem or custom renderers
    // (terrain) until their UV/material binding paths are integrated.
    using FeedbackMeshBinder = std::function<bool(
        gfx::Device&, const Mesh&, const mat4&)>;
    // Optional rigid-model feedback. Animated/skinned/morphed model
    // primitives require a matching deformation pipeline and are excluded
    // until such a pipeline is registered. Callback supplies UV/material
    // uniforms for the exact visible primitive and world transform.
    using FeedbackModelBinder = std::function<bool(
        gfx::Device&, const Model&, const Primitive&, const Material&,
        const mat4&)>;

    // Optional LOD-crossfade feedback variant. The renderer must use the
    // exact same per-fragment dither/coverage function and thresholds as
    // its visible model pass; otherwise the pages would be overrequested.
    // The callback receives the incoming/outgoing selection explicitly.
    // RHI fragments use pixel centers; preserve alignment with the scene
    // 4x4 ordered-dither grid when feedback and scene sizes differ.
    struct FeedbackPixelGrid {
        float scaleX = 1.0f, scaleY = 1.0f;
        float offsetX = 0.0f, offsetY = 0.0f;
    };
    using FeedbackLodBinder = std::function<bool(
        gfx::Device&, const Model&, const Primitive&, const Material&,
        const mat4&, float threshold, bool invert,
        const FeedbackPixelGrid&)>;

    // Deformed model feedback is submitted through a dedicated callback,
    // because skinning palettes, baked animation and morph targets use
    // distinct vertex layouts and GPU resources. The callback must draw
    // the same deformed silhouette as the visible model pass.
    struct FeedbackDeformedModel {
        const Model& model;
        const Primitive& primitive;
        const Material& material;
        const mat4& world;
        int32_t jointOffset;
        int32_t morphOffset;
        bool baked;
        float4 animation;
        float lodThreshold;
        bool lodInvert;
        uint32_t firstIndex;
        uint32_t indexCount;
        uint32_t gpuFirstIndex;
        int32_t gpuBaseVertex;
        FeedbackPixelGrid pixelGrid;
        const std::vector<float>& jointData;
        const std::vector<float>& morphData;
    };
    using FeedbackDeformedModelDraw = std::function<bool(
        gfx::Device&, const FeedbackDeformedModel&)>;

    // Per-scene feedback producers for terrain, foliage and procedural
    // renderers that do not use the immediate Mesh queue. Each producer
    // binds its own compatible feedback pipeline, geometry and uniforms.
    // Unlike the main scene's CustomDraw, these callbacks execute only
    // when renderVirtualTextureFeedback() is explicitly invoked.
    using FeedbackCustomDraw = std::function<bool(gfx::Device&)>;

    // Optional owner-thread scheduler for multiple independent VT feedback
    // domains. Invoked after shadows and before the main scene pass starts.
    // When installed it takes precedence over the single feedbackPass_.
    // Must be detached before destroying the scheduler/captured resources.
    using VirtualTextureFeedbackScheduler = std::function<void(Renderer3D&)>;
    bool collectMeshDraws(const Renderer3D& r,
        std::vector<gfx::VirtualTextureFeedbackDraw>& out,
        gfx::PipelineHandle pipeline,
        const FeedbackMeshBinder& bind) const;
    void setModel(gfx::PipelineHandle pipeline,
                                        FeedbackModelBinder binder);
    void clearModel();
    void setMaskedModel(
        gfx::PipelineHandle pipeline, FeedbackModelBinder binder);
    void clearMaskedModel();
    FeedbackPixelGrid pixelGrid(const Renderer3D& r, const gfx::VirtualTextureFeedbackPass& pass) const;
    void setLodModel(
        gfx::PipelineHandle pipeline, FeedbackLodBinder binder);
    void clearLodModel();
    void setMaskedLodModel(
        gfx::PipelineHandle pipeline, FeedbackLodBinder binder);
    void clearMaskedLodModel();
    void setDeformedModel(
        FeedbackDeformedModelDraw draw);
    void clearDeformedModel();
    bool render(Renderer3D& r,
        gfx::VirtualTextureFeedbackPass& pass,
        gfx::PipelineHandle meshPipeline,
        const FeedbackMeshBinder& bind);
    void set(
        gfx::VirtualTextureFeedbackPass* pass,
        gfx::PipelineHandle meshPipeline,
        FeedbackMeshBinder binder);
    void clearCustom() { customFeedback_.clear(); }

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::vector<FeedbackCustomDraw> customFeedback_;
    VirtualTextureFeedbackScheduler feedbackScheduler_;
    gfx::VirtualTextureFeedbackPass* feedbackPass_ = nullptr; // non-owning
    gfx::PipelineHandle feedbackMeshPipeline_;
    FeedbackMeshBinder feedbackMeshBinder_;
    gfx::PipelineHandle feedbackModelPipeline_;
    FeedbackModelBinder feedbackModelBinder_;
    gfx::PipelineHandle feedbackMaskedModelPipeline_;
    FeedbackModelBinder feedbackMaskedModelBinder_;
    gfx::PipelineHandle feedbackLodModelPipeline_;
    FeedbackLodBinder feedbackLodModelBinder_;
    gfx::PipelineHandle feedbackMaskedLodModelPipeline_;
    FeedbackLodBinder feedbackMaskedLodModelBinder_;
    FeedbackDeformedModelDraw feedbackDeformedModelDraw_;
};

} // namespace aiverse::render

// Object motion of the forward renderer: per-view previous poses, the motion and depth targets PRISMA reads, reactive
// masks, and fence-tracked retirement of replaced targets.
#pragma once
#include "MotionFrame.h"
#include "PrismaGpuRetirement.h"
#include "PrismaMotionTextureInput.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <functional>
#include <map>
#include <vector>
#include <array>
#include <tuple>
#include <utility>

namespace aiverse::render {
class PostProcess;
class Renderer3D;

class ObjectMotionPass {
public:
    struct ObjectMotionStats {
        uint64_t viewId = 0;
        uint32_t rigidInstances = 0;
        uint32_t rigidDraws = 0;
        uint32_t cutoutDraws = 0;
        uint32_t skinnedDraws = 0;
        uint32_t bakedDraws = 0;
        uint32_t reactiveDraws = 0;
        uint32_t reactiveAnimatedDraws = 0;
        uint32_t reactiveCallbacks = 0; // invoked by the current-frame mask pass
        uint32_t reactiveCallbacksDropped = 0; // scene/post/depth or pipeline unavailable
        uint32_t reactiveMeshDraws = 0; // includes unit water sheets
        uint32_t cutoutReactiveDraws = 0; // per-pixel alpha cutout on rigid/animated
        uint32_t dissolveReactiveDraws = 0; // current-deformed object-space discard
        uint32_t actorRevealReactiveDraws = 0; // camera-local aperture mask
        uint32_t lodReactiveDraws = 0;
        uint32_t rejected = 0;
        bool submitted = false; // actual object velocity draw, NEVER reactive-only
        bool velocitySeedOnly = false; // cut/first/resize, do not fabricate prior pose
        bool reactiveSubmitted = false; // independent current-frame mask encoded
    };
    struct MotionRetirementStats {
        size_t liveViews = 0;
        size_t fencedTextures = 0;
        size_t unfencedTextures = 0;
        uint64_t knownPendingBytes = 0;
        uint64_t lastGpuCompletedFence = 0;
    };
    // Generic presentation-only reactive-mask hook for water, particles and
    // user render modules. Register AFTER beginScene() and BEFORE resolvePrisma().
    // Called once with the reactive RGBA8 render pass already open. The callback
    // only submits draws (do not beginPass/endPass), writes R=coverage [0..1],
    // binds its own pipeline/buffers and may sample the READ-ONLY scene depth.
    // Prefer blending which preserves earlier coverage; keep all owned GPU
    // resources alive through resolvePrisma. Zero callbacks => no extra pass.
    using MotionReactiveDraw = std::function<void(gfx::Device&, gfx::TextureHandle sceneDepth,
                                                   int width, int height)>;
    struct MotionDeformPose {
        const Model* sourceModel = nullptr; // identity only, never dereference after frame
        mat4 world;
        std::array<float, size_t(kMaxPaletteJoints) * 12> joints{};
        std::array<float, kMaxMorphTargets> weights{};
        bool hasSkin = false;
        bool baked = false;
        float4 animation{}; // baked clip A/B rows and interpolation for this view
    };
    struct MotionRigidPose {
        const Model* sourceModel = nullptr;
        mat4 world;
    };
    struct ObjectMotionHistory {
        gfx::TextureHandle target;
        gfx::TextureHandle depth;
        gfx::TextureHandle reactive; // current-frame translucent coverage; no temporal content
        int width = 0, height = 0;
        uint64_t epoch = 0; // last observed PostProcess camera-cut generation
        bool valid = false;
        detail::MotionFrame<std::pair<uint64_t, int>, MotionRigidPose> previous;
        // Same node can draw different primitives with distinct skin palettes.
        detail::MotionFrame<std::tuple<uint64_t, int, size_t>, MotionDeformPose> previousDeformed;
    };
    void resetHistory(uint64_t viewId);
    void resetAllHistory();
    void releaseViewAfterGpuIdle(Renderer3D& r, uint64_t viewId);
    void retireView(Renderer3D& r, uint64_t viewId, uint64_t lastSubmittedFence = 0);
    size_t retireUnregisteredViews(Renderer3D& r,
        const std::vector<uint64_t>& liveViewIds);
    size_t collectCompleted(Renderer3D& r, uint64_t completedGpuFence);
    size_t drainAfterGpuIdle(Renderer3D& r);
    MotionRetirementStats retirementStats(const Renderer3D& r) const;
    void renderVectors(Renderer3D& r, PostProcess& post); // RHI pass, rigid + deformed models
    // Camera-current reactive coverage is NOT motion history: still encode
    // it on first frame, camera cut, resize or unavailable RGBA16F velocity.
    // Borrowed scene depth is only sampled; never owned by this renderer.
    void renderReactiveMask(Renderer3D& r, PostProcess& post,
        ObjectMotionHistory& history, gfx::TextureHandle sceneDepth,
        int width, int height);
    void queueTexture(Renderer3D& r, gfx::TextureHandle& texture,
                                  uint64_t lastSubmittedFence);
    void shutdown(Renderer3D& r);   // the device is idle

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::map<uint64_t, ObjectMotionHistory> objectMotionViews_;
    PrismaGpuRetirementQueue<gfx::TextureHandle> motionRetired_;
    std::vector<gfx::TextureHandle> motionUnfenced_; // quarantined until GPU idle
    uint64_t motionLastSubmittedFence_ = 0; // 0: unknown, never guess
    ObjectMotionStats objectMotionStats_{};
    std::vector<MotionReactiveDraw> motionReactiveDraws_;
    gfx::ShaderHandle objectMotionShader_;
    gfx::PipelineHandle objectMotionPipeline_;
    gfx::ShaderHandle objectMotionInstancedShader_;
    gfx::PipelineHandle objectMotionInstancedPipeline_;
    gfx::ShaderHandle objectMotionDeformedShader_;
    gfx::PipelineHandle objectMotionDeformedPipeline_;
    gfx::ShaderHandle objectMotionBakedShader_;
    gfx::PipelineHandle objectMotionBakedPipeline_;
    gfx::ShaderHandle objectMotionMaskedShader_;
    gfx::PipelineHandle objectMotionMaskedPipeline_;
    gfx::ShaderHandle objectMotionReactiveShader_;
    gfx::PipelineHandle objectMotionReactivePipeline_;
    gfx::ShaderHandle objectMotionReactiveCutoutShader_;
    gfx::PipelineHandle objectMotionReactiveCutoutPipeline_;
    gfx::PipelineHandle objectMotionReactiveMeshPipeline_; // MeshVertex water/translucency
    gfx::ShaderHandle objectMotionReactiveSkinShader_;
    gfx::PipelineHandle objectMotionReactiveSkinPipeline_;
    gfx::ShaderHandle objectMotionReactiveBakedShader_;
    gfx::PipelineHandle objectMotionReactiveBakedPipeline_;
};

} // namespace aiverse::render

// Opt-in provenance of submitted model primitives, bounded per scene (diagnostics and Studio picking).
#pragma once
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <span>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class ModelSubmissionLog {
public:
    using ModelItem = renderer3d_detail::ModelItem;
    // Frame-local provenance of Renderer3D's ACTUAL drawModel geometry/LOD
    // decisions, taken after a source model was submitted to this scene.
    // It is pre-render submission data, NOT proof an eventual draw passed
    // GPU occlusion or pipeline compilation. Never cache pointers across
    // beginScene, asset republish or Device resource retirement.
    struct ModelViewPrimitive {
        const Model* model=nullptr;
        uint32_t nodeIndex=0,meshIndex=0,primitiveIndex=0;
        uint64_t drawInvocation=0; // one renderer drawModel() instance
        uint32_t firstIndex=0,indexCount=0;
        gfx::BufferHandle vertexOverride{};
        uint32_t vertexOverrideCount=0;
        bool visible=false,colourCandidate=false;
        bool gpuLodConditional=false,lodFade=false,batched=false;
        bool alternativeMeshLod=false;
        bool skinning=false,baked=false,shaderVertexOffset=false;
        bool translucent=false; // real colour-pass tint/material/flag classification
        bool customGpuStream=false;
        // Stage 7BA: exact sampled Mask state used by the normal colour
        // draw. No raw Material* escapes the frame. A later model/material
        // hot-reload must NOT silently alter VIVID's alpha/depth source.
        bool maskedMaterial=false,maskVertexColors=true;
        gfx::TextureHandle maskBaseTexture{};
        float maskAlpha=1.f,maskCutoff=.5f,maskUvRotation=0.f;
        float2 maskUvOffset{0,0},maskUvScale{1,1};
        mat4 world{};
    };
    struct ModelViewProvenance {
        uint64_t frameSerial=0;
        bool hasModel=false;
        bool complete=false; // false if renderer source view is unsuitable
        std::vector<ModelViewPrimitive> primitives;
    };
    // Stage 7AW: opt-in, frame-local record of *encoded main-colour*
    // indexed commands, not an extrapolation from staged ModelItems.
    // Only one queried model is tracked, avoiding a per-world audit cost.
    enum class ModelSubmissionKind : uint8_t {
        Direct, DirectInstanced, IndexedIndirect, GpuIndirect, GpuIcb
    };
    struct ModelSubmittedPrimitive {
        ModelViewPrimitive source{};
        ModelSubmissionKind kind=ModelSubmissionKind::Direct;
        uint8_t phase=0; // 1 opaque main, 2 blended, 4 transparent depth
        gfx::PipelineHandle pipeline{};
    };
    struct ModelSubmissionProvenance {
        uint64_t frameSerial=0;
        bool mainPassEncoded=false;
        bool truncated=false;
        std::vector<ModelSubmittedPrimitive> commands;
    };
    // Stage 7BA: at most 1 selected model + 4 candidate blockers.
    // Opt-in bounded, frame-local diagnostics; no global scene registry.
    // The producer supplies candidate model identities before staging
    // draws. Every unique pointer is borrowed only through this frame.
    static constexpr std::size_t kMaxTrackedSubmissionModels=5u;
    ModelViewProvenance viewProvenance(const Renderer3D& r, const Model& model) const;
    void track(
        std::span<const Model* const> models) noexcept;
    ModelSubmissionProvenance provenance(const Renderer3D& r,
        const Model& model) const;
    void record(Renderer3D& r, const ModelItem& item,int phase,
                               ModelSubmissionKind kind,
                               gfx::PipelineHandle pipeline);
    uint64_t modelDrawInvocation() const { return modelDrawInvocation_; }
    bool modelSubmissionMainEncoded() const { return modelSubmissionMainEncoded_; }
    const std::size_t& trackedModelCount() const { return trackedModelCount_; }
    void beginScene();

private:
    friend class Renderer3D;   // the frame schedule and the public API

    uint64_t modelDrawInvocation_=0; // reset per scene, no persistent identity
    std::array<const Model*,kMaxTrackedSubmissionModels> trackedModels_{};
    std::size_t trackedModelCount_=0;
    std::vector<ModelSubmittedPrimitive> modelSubmitted_;
    bool modelSubmissionTruncated_=false;
    bool modelSubmissionMainEncoded_=false;
};

} // namespace aiverse::render

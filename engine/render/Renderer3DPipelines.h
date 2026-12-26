// Model shader permutations and pipelines of the forward renderer: the key, lookup and creation, warm-up and
// asynchronous compilation jobs.
#pragma once
#include "Renderer3DItems.h"
#include "Model.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class ModelPipelineCache {
public:
    using ModelItem = renderer3d_detail::ModelItem;
    enum class PipelineWarmStatus : uint8_t { Ready, Pending, Failed };
    // Strict authoring preflight distinguishes an asynchronous GPU compiler
    // still working from a rejected shader/pipeline. A rejected appearance
    // must retain its last-good Model/Material/AnimationGraph publication.
    // Which draw forms of the model to compile (defaults: every form the renderer can draw it in). A host
    // that draws a model one way only (a skinned character: not instanced, never LOD-faded or outlined, not
    // in the LumaWeave receiver passes) cuts its variant count (and first-launch compile time) several-fold.
    struct PipelineWarmForms {
        bool instanced = true, fades = true, outline = true, receiverPasses = true;
    };
    // Pass variants warmModelPipelinesChecked compiles besides the current state: a model shader is a
    // different program inside the LumaWeave material / surface receiver passes, the surface G-buffer MRT
    // pass (with or without the specular targets) and with reflection probes bound. Without them those
    // programs compiled synchronously at first use (seconds of a frame, museum 2026-11-30). Variants seen
    // in a rendered frame are added automatically; reflectionProbes follows setReflectionProbes. A host
    // that knows its passes up front (loading screen) sets them before warming.
    struct PipelineWarmVariants {
        bool materialCapture = false, surfaceCapture = false, surfaceGBuffer = false, specularGBuffer = false;
        bool operator==(const PipelineWarmVariants&) const = default;
    };
    struct GpuWarmStats {
        size_t shaderJobs=0,pipelineJobs=0,colorVariants=0;
        uint64_t colorPollAttempts=0,colorVariantsReady=0,colorVariantsFailed=0;
    };
    struct ModelShaderKey {
        uint32_t variant;
        std::shared_ptr<const graph::Program> graph;
        gfx::BlendMode blend = gfx::BlendMode::Opaque;
        uint8_t gbuffer = 0;    // MRT permutation 1..5, high bit = read-only depth-equal AO replay
        uint8_t subsurface = 0; // 1: SUBSURFACE permutation (SubsurfaceShaders.h, material block rows in U2)
        uint8_t macroAppearance = 0; // U6: 1 procedural albedo, 2 analytic grains, 3 continuous height, 4 combined surface
        uint8_t macroTilePass = 0; // independent U7 and metadata output ABI
        bool macroSlab=false; uint8_t particleSide=0,particleOwnerMode=0; // separate phase-2 U6 slab contract, never opaque MACRO mode
        bool sedimentSampling=false;
        uint16_t particleLayouts=0; // primary / coverage-owner shape families for mixed programs
        std::shared_ptr<const macro::SurfaceRayShaderSource> surfaceRay; // canonical cache entry, not material pointer
        bool mobileSingleCompare=false;
        bool sunVsmReceiver=false,sunVsmSplit=false,localSurfaceReceiver=false;
        bool operator==(const ModelShaderKey& other) const {
            if (mobileSingleCompare != other.mobileSingleCompare || sunVsmReceiver!=other.sunVsmReceiver || sunVsmSplit!=other.sunVsmSplit || localSurfaceReceiver!=other.localSurfaceReceiver) return false;
            if (variant != other.variant || blend != other.blend || gbuffer != other.gbuffer ||
                subsurface != other.subsurface || macroAppearance != other.macroAppearance || sedimentSampling!=other.sedimentSampling || particleLayouts!=other.particleLayouts ||
                macroTilePass != other.macroTilePass || macroSlab != other.macroSlab || particleSide!=other.particleSide || particleOwnerMode!=other.particleOwnerMode || surfaceRay!=other.surfaceRay) return false;
            if (graph == other.graph) return true;
            if (!graph || !other.graph) return false;
            // Material fragment and vertex shader source are backend-specific.
            // A GL-only comparison may alias two distinct MSL shader programs;
            // a mere texture count also loses the source binding identity.
            // Preserve the Virtual Texture permutation flag explicitly,
            // including graphs with an unused/disconnected VT node.
            return graph->domain == other.graph->domain &&
                   graph->glsl == other.graph->glsl &&
                   graph->msl == other.graph->msl &&
                   graph->vertexGlsl == other.graph->vertexGlsl &&
                   graph->vertexMsl == other.graph->vertexMsl &&
                   graph->textures == other.graph->textures &&
                   graph->outputs == other.graph->outputs &&
                   graph->usesVirtualTexture == other.graph->usesVirtualTexture &&
                   graph->minQuality == other.graph->minQuality;
        }
    };
    struct ShaderEntry { gfx::ShaderHandle shader; bool failed = false; gfx::Device::ShaderJob job; };
    PipelineWarmStatus warmChecked(Renderer3D& r,
        const Model& model,const std::vector<Material>* materials=nullptr);
    PipelineWarmStatus warmChecked(Renderer3D& r,
        const Model& model,const std::vector<Material>* materials,const PipelineWarmForms& forms);
    bool hasPendingJobs() const noexcept;
    bool pollPendingJobs(Renderer3D& r);
    GpuWarmStats gpuWarmStats() const noexcept;
    bool warm(Renderer3D& r, const Model& model, const std::vector<Material>* materials = nullptr);
    // Quality/instance-limit changes retire old shaders and pipelines
    // without freeing GPU-visible handles until their own completion token.
    void retirePrograms(Renderer3D& r);
    gfx::PipelineHandle get(Renderer3D& r, const ModelItem& it, int phase, bool instanced,
                                      bool gpuInstances = false, bool instancePalette = false,
                                      bool allowMacroAppearance = false, uint8_t* macroApplied = nullptr,
                                      bool allowMacroAnalytic = true,uint8_t tilePass=0,int forcedMacroMode=-1,
                                      uint8_t screenDetailMask=0xff,bool* slabApplied=nullptr,
                                      std::shared_ptr<const macro::SurfaceRayShaderSource> surfaceRay={},bool checkedMacro=false,
                                      bool sunVsmReceiver=false,bool localSurfaceReceiver=false);
    void destroyVariants(gfx::Device& dev);   // every compiled permutation; the device must be idle for them

private:
    friend class Renderer3D;   // the frame schedule and the public API
    PipelineWarmVariants warmVariants_{};
    bool warmProbeVariant_=false;                  // warm-up only: model programs as if probes were bound
    bool warmingPipelines_ = false, warmingPending_ = false, asyncPipelineCompiles_ = false;
    bool warmingFailed_ = false;
    std::vector<std::pair<ModelShaderKey, gfx::Device::PipelineJob>> pendingModelPipes_;
    // Backend colour-target warmup may be asynchronous even when it returns
    // no ShaderJob/PipelineJob. Poll these handles without reloading Models.
    std::vector<gfx::PipelineHandle> pendingColorWarms_;
    // Do not re-poll or repeatedly count an HDR variant rejected by its backend.
    // Invalidated alongside its original model pipeline generation.
    std::vector<gfx::PipelineHandle> failedColorWarms_;
    uint64_t colorWarmPollAttempts_=0,colorWarmReady_=0,colorWarmFailed_=0;
    std::vector<std::pair<ModelShaderKey, ShaderEntry>> modelShaders_;
    std::vector<std::pair<ModelShaderKey, gfx::PipelineHandle>> modelPipes_;
};

} // namespace aiverse::render

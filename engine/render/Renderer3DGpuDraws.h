// GPU-authored model draws of the forward renderer: selection records, indirect command batches, two-pass occlusion and
// their per-frame statistics.
#pragma once
#include "GpuMaterialResourceTable.h"
#include "GpuSceneDrawCommands.h"
#include "GpuTwoPassOcclusion.h"
#include "ModelVirtualTextureSampling.h"
#include "Renderer3DItems.h"
#include "../gfx/Gfx.h"
#include <cstdint>
#include <span>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class GpuModelDraws {
public:
    using ModelItem = renderer3d_detail::ModelItem;
    struct GpuModelDrawStats {
        uint32_t eligible = 0, submitted = 0;
        uint32_t dynamicRigidEligible = 0, gpuLodEligible = 0;
        uint32_t gpuEncodedSubmissions = 0, gpuEncodedCommands = 0;
        uint32_t gpuIcbCandidates = 0, gpuIcbPrepared = 0;
        uint32_t gpuIcbRejected = 0, gpuIcbExecuteFailed = 0;
        uint32_t uploadedRecords = 0, uploadRanges = 0;
        size_t uploadBytes = 0;
        uint32_t preflightGroups = 0, batchCacheHits = 0, batchCacheMisses = 0;
        bool adaptiveInstancing = false;
        bool compacted = false, prepared = false;
        // Counts only successful Metal ICB executions, not GPU staging.
        uint32_t perCommandVtExecutions = 0, mixedVtExecutions = 0;
        // Host-accepted ICB submissions; actual GPU completion is async.
        uint32_t perCommandPbrSubmissions = 0, mixedPbrSubmissions = 0;
        uint32_t shaderGraphIcbSubmissions = 0, mixedGraphSourceSubmissions = 0;
    };
    struct GpuBatchPlanItem {
        const Model* model = nullptr;
        const Material* material = nullptr;
        uint32_t itemIndex = 0, flags = 0, vb = 0, ib = 0;
        uint32_t bakedTex = 0, morphTex = 0;
        uint64_t materialHash = 0;
        bool operator==(const GpuBatchPlanItem&) const = default;
    };
    struct GpuBatchPlan {
        std::vector<GpuBatchPlanItem> signature;
        std::vector<std::vector<uint32_t>> groups;
    };
    struct GpuEncodedBatch {
        std::vector<uint32_t> items;
        uint32_t token = 0;
        uint32_t macroReceiverOwnerMask=0; // exact CPU-authored U0 snapshot
        bool fusedMacro=false;
        gfx::TextureHandle macroNormalTexture{},macroHeightTexture{};
        uint64_t macroGeometryRevision=0,macroMaterialRevision=0;
        // Capture the exact external resources when GPU commands are
        // encoded. A Horizon revision switch can change bindings between
        // prepareGpuModelDraws() and the actual scene render pass.
        ModelVirtualTextureBinding virtualTexture;
        gfx::TextureHandle alphaCoverage;
        bool usesVirtualTexture = false;
        bool perCommandVt = false; // Metal opt-in per-command fragment ABI
        bool perCommandPbr = false; // exact per-command U2 and slots 1..6
        bool mixedVtResources = false; // actual different VT bindings
        bool mixedPbrResources = false;
        bool shaderGraph = false;
        bool mixedGraphSources = false;
        Material pbrPipelineSnapshot; // pipeline-only for per-command PBR; exact material for fused MACRO
        std::vector<GpuMaterialResourceTicket> perCommandTickets;
        // CPU table snapshot validates each command before ICB execution. The Metal GPU ICB
        // still inherits homogeneous fragment resources per submission.
        GpuMaterialResourceTicket materialResources;
    };
    GpuModelDrawStats stats() const;
    void prepareOrderedLod(Renderer3D& r, GpuLodRuns&,gfx::BufferHandle args,gfx::BufferHandle source,bool late);
    bool drawOrderedLod(Renderer3D& r, GpuLodRuns&,uint32_t page,bool late);
    size_t submitLodRun(Renderer3D& r, std::span<const uint32_t> order,
                           std::span<const GpuOcclusionSpan> replay,
                           gfx::BufferHandle partition, gfx::BufferHandle original);
    void prepare(Renderer3D& r);
    bool gpuAuthoredDrawEnabled() const { return gpuAuthoredDrawEnabled_; }
    const std::vector<GpuEncodedBatch>& gpuEncodedBatches() const { return gpuEncodedBatches_; }
    bool gpuModelCommandsReady() const { return gpuModelCommandsReady_; }
    const GpuMaterialResourceTable& gpuMaterialResources() const { return gpuMaterialResources_; }
    const GpuSceneDrawCommands& gpuModelCommands() const { return gpuModelCommands_; }
    uint64_t gpuModelFrame() const { return gpuModelFrame_; }
    const std::vector<GpuPrimitiveDrawRecord>& gpuModelRecords() const { return gpuModelRecords_; }
    const std::vector<uint32_t>& gpuModelSlots() const { return gpuModelSlots_; }
    size_t gpuModelSubmission() const { return gpuModelSubmission_; }
    void markEncoded(uint32_t item) { gpuEncodedCovered_[item] = 1; }
    void countEncodedBatch(uint32_t commands) { ++gpuEncodedDrawCalls_; gpuEncodedCommands_ += commands; }
    void shutdown(gfx::Device& dev);   // the device is idle

private:
    friend class Renderer3D;   // the frame schedule and the public API
    bool gpuAuthoredDrawEnabled_ = true;
    // Opt-in actual GPU-authored draw commands for static opaque primitives.
    GpuSceneDrawCommands gpuModelCommands_;
    GpuTwoPassOcclusion gpuHiZ_;
    gfx::BufferHandle gpuHiZEarly_{};
    std::vector<GpuOcclusionSpan> gpuHiZReplay_;
    uint32_t gpuHiZRetests_=0;
    bool gpuHiZEnabled_=true;
    std::vector<GpuPrimitiveDrawRecord> gpuModelRecords_;
    std::vector<uint32_t> gpuModelSlots_;
    bool gpuModelCommandsReady_ = false;
    // Adaptive GPU ICB may choose the baseline instancing renderer before
    // expensive material grouping and GPU command preparation.
    bool gpuAdaptiveInstancingFallback_ = false;
    uint32_t gpuPreflightGroups_ = 0;
    uint32_t gpuBatchCacheHits_ = 0, gpuBatchCacheMisses_ = 0;
    GpuBatchPlan gpuBatchPlan_;
    uint64_t gpuModelFrame_ = 0;
    size_t gpuModelSubmission_ = 0;
    GpuMaterialResourceTable gpuMaterialResources_{4096};
    // Set only around an opt-in per-command ICB draw submission.
    // Non-ICB direct/MDI batches must continue exact VT grouping.
    bool gpuIcbPerCommandMaterialSubmit_ = false;
    std::vector<GpuEncodedBatch> gpuEncodedBatches_;
    // Retained CPU packing scratch, never shared with the in-flight GPU buffers.
    std::vector<uint32_t> gpuIcbSourceSlotsScratch_;
    std::vector<float> gpuIcbInstancesScratch_;
    // Conservative automatic CPU/GPU authoring: previous successful batches
    // are feedback, not a GPU-duration estimate.
    uint32_t gpuIcbAutoMinimum_ = 64;
    uint32_t gpuIcbAutoMisses_ = 0;
    std::vector<uint8_t> gpuEncodedCovered_;
    uint32_t gpuEncodedDrawCalls_ = 0, gpuEncodedCommands_ = 0;
    uint32_t gpuIcbCandidates_ = 0, gpuIcbPrepared_ = 0;
    uint32_t gpuIcbRejected_ = 0, gpuIcbExecuteFailed_ = 0;
    uint32_t gpuIcbPerCommandVtExecuted_ = 0, gpuIcbMixedVtExecuted_ = 0;
    uint32_t gpuIcbPerCommandPbrSubmitted_ = 0, gpuIcbMixedPbrSubmitted_ = 0;
    uint32_t gpuIcbGraphSubmitted_ = 0, gpuIcbMixedGraphSubmitted_ = 0;
    uint32_t gpuModelEligible_ = 0, gpuModelDrawn_ = 0;
    uint32_t gpuModelDynamicEligible_ = 0, gpuModelLodEligible_ = 0;
};

} // namespace aiverse::render

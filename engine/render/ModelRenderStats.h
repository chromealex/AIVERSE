// Per-scene counters of the model passes (reset by Renderer3D::beginScene).
#pragma once
#include "SunVsmResidentRasterPolicy.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace aiverse::render {

struct ModelRenderStats {
    SunVsmResidentRasterStats sunVsmResidentRaster{};
    uint64_t rigidHeroTriangles = 0, rigidHeroDenials = 0;
    uint64_t nodes = 0, culledNodes = 0, lodNodes[4] = {};
    // Main-camera source nodes only; excludes shadow/reflection repetitions.
    uint64_t cameraLodNodes[4] = {};
    uint64_t cameraLodChains = 0, cameraNoLodChains = 0;
    uint64_t cameraLodBlocked = 0, cameraShadowLimitedLod = 0;
    uint64_t triangles = 0, instancedDraws = 0, drawnInstances = 0;
    uint64_t macroReceiverColourDraws=0,macroMaterialReceiverDraws=0,macroSurfaceReceiverDraws=0;
    uint64_t macroReceiverRefusals=0;
    uint64_t multiDrawSubmissions = 0, indirectCommands = 0;
    // Stage 16.3: main opaque, one-primitive Vulkan STRATA route only.
    uint64_t strataGpuCandidates=0, strataGpuSubmitted=0;
    uint64_t strataGpuRejected=0, strataGpuFallbackDraws=0;
    uint64_t strataMetalIcbPrepared=0,strataMetalIcbSubmitted=0,strataMetalIcbFallbacks=0;
    uint64_t strataGpuSunShadowSubmitted=0;
    uint64_t strataGpuSpotShadowSubmitted=0;
    uint64_t strataGpuReflectionSubmitted=0;
    uint64_t strataGpuSpotShadowPrepared=0;
    uint64_t strataGpuReflectionPrepared=0;
    // Submitted indexed MDI batches using an exact validated persistent
    // layout, without copying cached CPU commands into transient scratch.
    uint64_t mdiLayoutZeroCopySubmissions = 0;
    uint64_t mdiLayoutCopyAvoidedBytes = 0;
    // Exact-layout caching declined because the per-pass bounded cache is
    // full or this batch exceeds the maximum cached signature length.
    uint64_t mdiLayoutCacheBypassed = 0;
    // Indirect indexed command bytes *submitted to the RHI*. Metal/Vulkan
    // snapshot/dirty policies may avoid CPU copies; not GPU execution bytes.
    uint64_t mdiIndirectCommandBytes = 0;
    uint64_t mdiIndirectPrefixOverwrites = 0;
    // Backend-observed CPU operations taken before/after renderModels(0)
    // sun-shadow and the main-view renderModels(1) opaque pass. Aggregated
    // within one beginScene; reset with this ModelRenderStats struct.
    // These are deltas of monotonic counters, not GPU bytes/time. All other
    // model phases and reflection/auxiliary views are excluded.
    std::array<gfx::BufferUpdateStats, 2> mdiBackendPassTransfers{};
    std::array<uint64_t, 2> mdiBackendPassSamples{};
    // Opt-in Scene profile timings: shadow = 0, main-camera opaque = 1.
    // Timed only while profiling_ is enabled; these are synchronous CPU
    // durations and NEVER GPU execution times. Reset by beginScene().
    struct CpuMdiStageProfile {
        uint64_t passes = 0;           // eligible renderModels invocations
        uint64_t candidateScans = 0;   // MDI candidate groups inspected
        uint64_t indirectAttempts = 0; // reached exact command packing
        uint64_t submitted = 0;        // successful indirect API submissions
        uint64_t pipelineWarmups = 0;  // pipeline not yet ready, no MDI draw
        uint64_t underThreshold = 0;   // encoded command count too small
        uint64_t backendFallbacks = 0; // indirect failed, ordinary draws used
        double totalMs = 0.0;
        double selectionMs = 0.0;
        double groupingSortMs = 0.0;
        double candidateScanMs = 0.0;
        double commandPackingMs = 0.0;
        double pipelineSetupMs = 0.0;
        double bufferUploadMs = 0.0;
        double backendSubmitMs = 0.0;
    };
    std::array<CpuMdiStageProfile, 2> mdiCpuStages{};
    // CPU MDI groups spanning at least two different Model instances
    // using the SAME pooled vertex/index arena, after independent LOD and
    // per-view culling. These are successful submissions, not candidates.
    uint64_t staticCrossModelSubmissions = 0;
    uint64_t staticCrossModelCommands = 0;
    uint64_t staticCrossModelItems = 0;
    // Current-frame, per-pass page/material preflight. Groups are necessary
    // conditions; only actual indirect submissions count above.
    uint64_t staticCrossModelPreflightGroups = 0;
    uint64_t staticCrossModelPreflightReady = 0;
    uint64_t staticCrossModelPreflightRejected = 0;
    uint64_t staticCrossModelPreflightItems = 0;
    // Number of distinct permitted static page/material groups ordered
    // once per pass, rather than comparing full model/page state per item.
    uint64_t staticCrossModelRankedGroups = 0;
    // CPU ordering stats (not real draw calls); only large ranked prefixes
    // bucketized by exact page/material group contribute.
    uint64_t staticCrossModelBucketedItems = 0;
    uint64_t staticCrossModelBucketedGroups = 0;
    // Retained high-water workspace bytes, not per-frame allocation count.
    size_t staticCrossModelPreflightWorkspaceBytes = 0;
    uint64_t staticCrossModelAdaptiveSkippedPasses = 0;
    uint64_t staticCrossModelAdaptiveProbePasses = 0;
    uint64_t staticCrossModelAdaptiveMeasuredAttempts = 0;
    uint64_t staticCrossModelAdaptiveSkippedGroups = 0;
    uint64_t staticCrossModelAdaptiveProbeGroups = 0;
    // A subset of CPU MDI submissions: different rigid meshes and materials
    // share shader/texture state, with per-command base/PBR factors in U3.
    uint64_t mdiPaletteSubmissions = 0, mdiPaletteCommands = 0;
    // GPU-state grouping work across all model passes in a single scene.
    // Reused covers per-item or same-(model,material)-pointer cache hits;
    // resolved counts new GPU-state hashes/representative comparisons.
    uint64_t materialGroupsReused = 0, materialGroupsResolved = 0;
    // Per-frame diagnostic counters: only the model pass, not custom
    // renderers. Eligible scans are distinct from actual GPU submissions.
    uint64_t mdiScans = 0, mdiShort = 0, mdiBelowThreshold = 0;
    uint64_t mdiIneligible = 0, mdiFailed = 0;
    // Exclusive reason per ineligible MDI scan attempt (not per entity).
    uint64_t mdiIneligibleGeometry = 0, mdiIneligibleLighting = 0;
    uint64_t mdiIneligibleMaterial = 0, mdiIneligibleDeform = 0;
    uint64_t mdiIneligibleAlpha = 0;
    uint64_t mdiGeometryBreaks = 0, mdiMaterialBreaks = 0;
    uint64_t mdiStateBreaks = 0;
};

} // namespace aiverse::render

// CPU multi-draw batching of the forward renderer: policies, cached indirect layouts, adaptive cost feedback and the
// rolling stage profile.
#pragma once
#include "AutoCpuBatchPolicy.h"
#include "CpuMdiAdaptivePolicy.h"
#include "ModelRenderStats.h"
#include "StaticCrossModelBatchPolicy.h"
#include "../gfx/Gfx.h"
#include <array>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <vector>

namespace aiverse::render {
class Renderer3D;

class CpuModelBatches {
public:
    // Explicit editor-view override for the opt-in pooled static CPU MDI
    // feature. Environment preserves the process-level opt-in (OFF by
    // default), and Forbid/Enable are scoped by the caller to one view.
    // This affects only eligible static CPU MDI ordering/admission; the
    // authoritative geometry/material/LOD/backend checks remain.
    enum class StaticCrossModelBatchMode : uint8_t {
        Environment = 0, Enable = 1, Forbid = 2
    };
    // Runtime CPU MDI policies shared by every game/host. Environment
    // preserves existing defaults and flags; Enabled/Forbid affect the
    // renderer's next beginScene only, never global process settings.
    enum class CpuMdiPolicyMode : uint8_t {
        Environment = 0, Enable = 1, Forbid = 2
    };
    // Value-type configuration snapshot lets a host preserve its existing
    // renderer policy while a different viewport temporarily overrides it.
    // This is CPU-only and does not serialize GPU buffers or dynamic feedback.
    struct CpuMdiPolicyOverrides {
        StaticCrossModelBatchMode crossModel = StaticCrossModelBatchMode::Environment;
        CpuMdiPolicyMode adaptive = CpuMdiPolicyMode::Environment;
        CpuMdiPolicyMode layoutCache = CpuMdiPolicyMode::Environment;
        CpuMdiPolicyMode geometrySort = CpuMdiPolicyMode::Environment;
        double adaptiveBudgetUs = 0.0;
        uint64_t adaptiveScope = 0;
    };
    static constexpr size_t kCpuMdiRollingWindow = 120;
    // Diagnostic heuristic, not a performance target. Require enough
    // samples and both relative and absolute P95 excursion to avoid
    // alarming about nanosecond-scale noise on otherwise quiet stages.
    static constexpr size_t kCpuMdiSpikeMinSamples = 30;
    static constexpr double kCpuMdiSpikeMinP95Ms = 0.25;
    static constexpr double kCpuMdiSpikeMinExcessMs = 0.15;
    static constexpr double kCpuMdiSpikeP95ToMeanRatio = 1.8;
    // Independent steady-cost heuristic: a high median indicates that
    // at least half of the sampled invocations spend real CPU time here.
    // Also require material share of the mean *whole* model pass. These
    // limits diagnose candidates only and never change batching policy.
    static constexpr double kCpuMdiSustainedMinMedianMs = 0.35;
    static constexpr double kCpuMdiSustainedMinMeanShare = 0.15;
    // The eight independent CPU durations are: total model pass,
    // visibility selection, material grouping+sort, candidate scanning,
    // CPU command packing, pipeline setup, indirect buffer update, backend
    // API submission. P95 is nearest-rank for the last <=120 eligible
    // model-pass invocations, not frame time or GPU work.
    struct CpuMdiRollingSummary {
        size_t samples = 0;
        std::array<double, 8> meanMs{};
        std::array<double, 8> p50Ms{}; // nearest-rank median, not an average
        std::array<double, 8> p95Ms{};
        // Index 0 is total model-pass wall time; indexes 1..7 are the
        // specific CPU stages. Total may spike without any tracked stage.
        std::array<bool, 8> spike{};
        size_t highlightedStages = 0; // excludes overlapping total
        int dominantStage = -1;       // 1..7, -1 if none
        double dominantExcessMs = 0.0;
        // Independent steady-cost candidates. Index 0 is always false:
        // the whole model pass is an overlapping total, not an MDI stage.
        std::array<bool, 8> sustained{};
        size_t sustainedStages = 0;
        int dominantSustainedStage = -1; // 1..7, -1 when no expensive stage
        double dominantSustainedP50Ms = 0.0;
        double dominantSustainedShare = 0.0; // ratio of means, not GPU occupancy
        bool hasBaseline = false;     // at least 30 eligible samples
    };
    struct IndirectLayoutCacheStats {
        size_t entries = 0, retainedBytes = 0;
        uint64_t retired = 0;
    };
    struct CpuMdiPageStats {
        uint64_t reused = 0, created = 0, evicted = 0, untracked = 0;
        size_t live = 0, slowShadow = 0, slowOpaque = 0;
    };
    // Fixed storage persists across beginScene() without allocating on the
    // render hot path; full scene invalidation/shutdown retires this history.
    struct CpuMdiRollingHistory {
        std::array<std::array<double, 8>, kCpuMdiRollingWindow> samples{};
        size_t next = 0;
        size_t count = 0;
    };
    // Experimental persistent indirect command layout. Cache entries are
    // validated against the full per-item geometry signature on every use.
    struct IndirectLayoutItem {
        // Borrowed only while the asset is loaded. Model unload explicitly
        // retires dependent layouts before these pointers can be recycled.
        const Model* model = nullptr;
        uint64_t geometryRevision = 0;
        uint32_t vertexBuffer = 0, indexBuffer = 0;
        const void* primitive = nullptr;
        uint32_t indexCount = 0, firstIndex = 0, gpuFirstIndex = 0, gpuBaseVertex = 0;
        bool operator==(const IndirectLayoutItem&) const = default;
    };
    struct IndirectLayoutEntry {
        std::vector<IndirectLayoutItem> signature;
        std::vector<gfx::DrawIndexedIndirectCommand> commands;
        uint64_t triangles = 0;
        uint64_t lastUsedScene = 0; // ageing across beginScene epochs
    };
    // There are five model phases (shadow, opaque, blended, outline, depth).
    // Limit both positional entries and per-entry signature size: at most
    // 96 * 5 * 256 retained item signatures/commands across all phases.
    // Larger scenes still render normally using indirectCommandScratch_.
    static constexpr size_t kMaxMdiLayoutsPerPhase = 96;
    static constexpr uint32_t kMaxMdiCachedItems = 256;
    static constexpr uint64_t kMdiLayoutIdleScenes = 120;
    struct CpuMdiPageEntry {
        std::weak_ptr<GeometryPoolPage> lifetime;
        std::array<CpuMdiAdaptiveFeedback, 2> byPass{};
        uint64_t seen = 0;
        // A page receives at most one adaptive decision per render-scene
        // epoch and pass, regardless of how many material groups it contains.
        std::array<uint64_t, 2> decisionEpoch{};
        std::array<bool, 2> permitted{true, true};
    };
    CpuMdiRollingSummary rollingSummary(size_t phase) const;
    IndirectLayoutCacheStats layoutCacheStats() const;
    CpuMdiPageStats pageStats() const;
    void recordStageSample(Renderer3D& r,
        size_t phase, const ModelRenderStats::CpuMdiStageProfile& before);
    void clearLayouts();
    void retireLayoutsFor(const Model* model);
    void maintainLayouts();
    CpuMdiPageEntry* pageEntry(const Model& model);
    bool modelMultiDrawEnabled() const { return modelMultiDrawEnabled_; }
    gfx::BufferHandle indirectCommands() const { return indirectCommands_; }
    void setIndirectCommands(gfx::BufferHandle value) { indirectCommands_ = value; }
    void clear();
    void beginScene();   // resolves the environment and host policies of this view

private:
    friend class Renderer3D;   // the frame schedule and the public API
    std::array<CpuMdiRollingHistory, 2> cpuMdiRolling_{};
    gfx::BufferHandle indirectCommands_;
    // Reuse command storage across submissions; only contents/size change.
    std::vector<gfx::DrawIndexedIndirectCommand> indirectCommandScratch_;
    std::vector<IndirectLayoutEntry> indirectLayoutCache_[5];
    size_t indirectLayoutCursor_[5] = {};
    uint64_t indirectLayoutSceneEpoch_ = 0;
    uint64_t indirectLayoutsRetired_ = 0;
    bool modelMultiDrawEnabled_ = true;
    uint32_t diagnosticCpuMdiGroupCap_ = 0; // 0: unchanged default grouping
    // Optional CPU MDI sorter for static rigid meshes sharing one GPU arena.
    // Never bypass per-object culling, LOD, material or shader compatibility.
    bool staticCrossModelBatchesEnabled_ = false;
    StaticCrossModelBatchMode staticCrossModelBatchMode_ =
        StaticCrossModelBatchMode::Environment;
    CpuMdiPolicyMode cpuMdiAdaptiveMode_ = CpuMdiPolicyMode::Environment;
    CpuMdiPolicyMode mdiLayoutCacheMode_ = CpuMdiPolicyMode::Environment;
    CpuMdiPolicyMode mdiGeometrySortMode_ = CpuMdiPolicyMode::Environment;
    double cpuMdiAdaptiveBudgetOverrideUs_ = 0.0; // 0: env (default 25 us)
    uint64_t cpuMdiAdaptiveScope_ = 0; // default namespace, not an Entity ID
    bool mdiLayoutCacheEnabled_ = true;
    bool mdiGeometrySortRequested_ = false;
    // Per-renderer reusable hash directory, group storage and item mode map.
    // All records are invalidated at each independent render pass.
    StaticCrossModelPreflightWorkspace staticCrossPreflight_;
    bool cpuMdiAdaptiveEnabled_ = false;
    double cpuMdiAdaptiveBudgetUs_ = 25.0;
    // Aggregate display-only diagnostics, not used to suppress any page.
    std::array<CpuMdiAdaptiveFeedback, 2> cpuMdiAdaptive_{};
    AutoCpuBatchPolicy autoCpuBatch_{}; // reset with world/cache invalidation
    std::unordered_map<CpuMdiPageKey, CpuMdiPageEntry, CpuMdiPageKeyHash>
        cpuMdiPages_;
    uint64_t cpuMdiPageEpoch_ = 0;
    CpuMdiPageStats cpuMdiPageStats_{};
};

} // namespace aiverse::render

// CPU multi-draw batching of the forward renderer (Renderer3DCpuBatches.h).
#include "Renderer3D.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>

namespace aiverse::render {

namespace {
std::array<double, 8> cpuMdiStageValues(
    const ModelRenderStats::CpuMdiStageProfile& p) {
    return {p.totalMs, p.selectionMs, p.groupingSortMs, p.candidateScanMs,
            p.commandPackingMs, p.pipelineSetupMs, p.bufferUploadMs,
            p.backendSubmitMs};
}

} // namespace

Renderer3D::CpuMdiPageStats CpuModelBatches::pageStats() const {
    auto stats = cpuMdiPageStats_;
    stats.live = cpuMdiPages_.size();
    for (const auto& [key, entry] : cpuMdiPages_) {
        (void)key;
        if (entry.lifetime.expired()) continue;
        for (size_t phase = 0; phase < 2; ++phase) {
            const auto& feedback = entry.byPass[phase];
            if (feedback.samples >= 8 &&
                feedback.avgUsPerCommand > cpuMdiAdaptiveBudgetUs_) {
                if (phase == 0) ++stats.slowShadow;
                else ++stats.slowOpaque;
            }
        }
    }
    return stats;
}

void CpuModelBatches::recordStageSample(Renderer3D& r,
    size_t phase, const ModelRenderStats::CpuMdiStageProfile& before) {
    if (phase >= cpuMdiRolling_.size() || !r.profiling_) return;
    auto& history = cpuMdiRolling_[phase];
    const auto start = cpuMdiStageValues(before);
    const auto finish = cpuMdiStageValues(r.modelStats_.mdiCpuStages[phase]);
    auto& target = history.samples[history.next];
    for (size_t i = 0; i < target.size(); ++i)
        target[i] = std::max(0.0, finish[i] - start[i]);
    history.next = (history.next + 1) % history.samples.size();
    history.count = std::min(history.count + 1, history.samples.size());
}

Renderer3D::CpuMdiRollingSummary CpuModelBatches::rollingSummary(
    size_t phase) const {
    CpuMdiRollingSummary result{};
    if (phase >= cpuMdiRolling_.size()) return result;
    const auto& history = cpuMdiRolling_[phase];
    result.samples = history.count;
    if (!result.samples) return result;
    // Only the read-only UI/query path sorts a fixed stack scratch array.
    // Nothing allocates, sorts or scans the ring while rendering a pass.
    std::array<double, kCpuMdiRollingWindow> sorted{};
    const size_t rank = ((95 * result.samples + 99) / 100) - 1; // nearest-rank P95
    const size_t medianRank = ((50 * result.samples + 99) / 100) - 1; // nearest-rank P50
    for (size_t metric = 0; metric < result.meanMs.size(); ++metric) {
        double sum = 0.0;
        for (size_t i = 0; i < result.samples; ++i) {
            const double value = history.samples[i][metric];
            sum += value;
            sorted[i] = value;
        }
        std::sort(sorted.begin(), sorted.begin() + result.samples);
        result.meanMs[metric] = sum / double(result.samples);
        result.p50Ms[metric] = sorted[medianRank];
        result.p95Ms[metric] = sorted[rank];
    }
    // Variance diagnosis runs on the same explicit summary/UI read as
    // Stage 31's bounded sorting, never in the renderer hot loop. A high
    // P95 only indicates intermittent CPU latency, not a regression.
    result.hasBaseline = result.samples >= kCpuMdiSpikeMinSamples;
    if (result.hasBaseline) {
        for (size_t metric = 0; metric < result.spike.size(); ++metric) {
            const double excess = result.p95Ms[metric] - result.meanMs[metric];
            result.spike[metric] =
                result.p95Ms[metric] >= kCpuMdiSpikeMinP95Ms &&
                excess >= kCpuMdiSpikeMinExcessMs &&
                result.p95Ms[metric] >=
                    result.meanMs[metric] * kCpuMdiSpikeP95ToMeanRatio;
            if (metric > 0 && result.spike[metric]) {
                ++result.highlightedStages;
                if (excess > result.dominantExcessMs) {
                    result.dominantStage = int(metric);
                    result.dominantExcessMs = excess;
                }
            }
            // Independently identify stages that are consistently costly:
            // P50 protects against isolated outliers lifting the mean.
            // Index 0 is a whole-pass total and never attributed as a
            // specific CPU MDI stage. Stage time share is only diagnostic;
            // individual stages can overlap and must not be summed.
            if (metric > 0 && result.meanMs[0] > 0.0) {
                const double share = result.meanMs[metric] / result.meanMs[0];
                result.sustained[metric] =
                    result.p50Ms[metric] >= kCpuMdiSustainedMinMedianMs &&
                    share >= kCpuMdiSustainedMinMeanShare;
                if (result.sustained[metric]) {
                    ++result.sustainedStages;
                    if (result.p50Ms[metric] > result.dominantSustainedP50Ms) {
                        result.dominantSustainedStage = int(metric);
                        result.dominantSustainedP50Ms = result.p50Ms[metric];
                        result.dominantSustainedShare = share;
                    }
                }
            }
        }
    }
    return result;
}

Renderer3D::CpuMdiPageEntry* CpuModelBatches::pageEntry(const Model& model) {
    const auto page = model.geometryPoolPage;
    if (!page || !model.vb.valid() || !model.ib.valid()) return nullptr;
    const CpuMdiPageKey key{
        page.get(), model.vb.id, model.ib.id, cpuMdiAdaptiveScope_};
    auto it = cpuMdiPages_.find(key);
    if (it != cpuMdiPages_.end()) {
        // An allocator can recycle the raw pointer and even GPU handle IDs.
        // A weak reference to the actual shared arena detects that case.
        const auto retained = it->second.lifetime.lock();
        if (retained == page) {
            ++cpuMdiPageStats_.reused;
            it->second.seen = cpuMdiPageEpoch_;
            return &it->second;
        }
        cpuMdiPages_.erase(it);
        ++cpuMdiPageStats_.evicted;
    }
    constexpr size_t kMaxTrackedPages = 256;
    if (cpuMdiPages_.size() >= kMaxTrackedPages) {
        // No tracked feedback means "allow original CPU MDI", not an unsafe
        // inferred decision or a new unbounded allocation.
        ++cpuMdiPageStats_.untracked;
        return nullptr;
    }
    CpuMdiPageEntry entry{};
    entry.lifetime = page;
    entry.seen = cpuMdiPageEpoch_;
    ++cpuMdiPageStats_.created;
    return &cpuMdiPages_.emplace(key, std::move(entry)).first->second;
}

void CpuModelBatches::clearLayouts() {
    // Call between render passes, never while drawModelIndirectBatch borrows
    // entry.commands for its synchronous GPU upload/submission.
    for (size_t phase = 0; phase < 5; ++phase) {
        indirectLayoutsRetired_ += indirectLayoutCache_[phase].size();
        std::vector<IndirectLayoutEntry>().swap(indirectLayoutCache_[phase]);
        indirectLayoutCursor_[phase] = 0;
    }
}

void CpuModelBatches::retireLayoutsFor(const Model* model) {
    if (!model) return;
    // Compare borrowed pointer identity only: never inspect an unloaded Model.
    // A mixed-model indirect layout must be retired if ANY source unloads.
    for (size_t phase = 0; phase < 5; ++phase) {
        auto& entries = indirectLayoutCache_[phase];
        const size_t before = entries.size();
        entries.erase(std::remove_if(entries.begin(), entries.end(),
            [model](const IndirectLayoutEntry& entry) {
                return std::any_of(entry.signature.begin(), entry.signature.end(),
                    [model](const IndirectLayoutItem& item) {
                        return item.model == model;
                    });
            }), entries.end());
        indirectLayoutsRetired_ += before - entries.size();
        if (entries.size() != before) {
            indirectLayoutCursor_[phase] = 0;
            if (entries.size() * 2 < entries.capacity())
                entries.shrink_to_fit();
        }
    }
}

void CpuModelBatches::maintainLayouts() {
    // No renderModels call is needed to age out a scene's old layouts:
    // empty scenes and changed viewports also release inactive entries.
    if (++indirectLayoutSceneEpoch_ == 0) {
        clearLayouts();
        indirectLayoutSceneEpoch_ = 1;
    }
    if (indirectLayoutSceneEpoch_ <= kMdiLayoutIdleScenes) return;
    const uint64_t cutoff = indirectLayoutSceneEpoch_ - kMdiLayoutIdleScenes;
    for (size_t phase = 0; phase < 5; ++phase) {
        auto& entries = indirectLayoutCache_[phase];
        const size_t before = entries.size();
        entries.erase(std::remove_if(entries.begin(), entries.end(),
            [cutoff](const IndirectLayoutEntry& entry) {
                return entry.lastUsedScene < cutoff;
            }), entries.end());
        indirectLayoutsRetired_ += before - entries.size();
        if (entries.size() != before) {
            indirectLayoutCursor_[phase] = 0;
            if (entries.size() * 2 < entries.capacity())
                entries.shrink_to_fit();
        }
    }
}

Renderer3D::IndirectLayoutCacheStats CpuModelBatches::layoutCacheStats() const {
    IndirectLayoutCacheStats stats{};
    stats.retired = indirectLayoutsRetired_;
    for (const auto& entries : indirectLayoutCache_) {
        stats.entries += entries.size();
        stats.retainedBytes += entries.capacity() * sizeof(IndirectLayoutEntry);
        for (const auto& entry : entries) {
            stats.retainedBytes += entry.signature.capacity() * sizeof(IndirectLayoutItem);
            stats.retainedBytes += entry.commands.capacity() *
                sizeof(gfx::DrawIndexedIndirectCommand);
        }
    }
    return stats;
}

void CpuModelBatches::clear() {
    cpuMdiAdaptive_ = {};
    cpuMdiPages_.clear();
    cpuMdiPageEpoch_ = 0;
    cpuMdiPageStats_ = {};
    staticCrossPreflight_.release();
}

void CpuModelBatches::beginScene() {
    // A separate opt-in for pooled static geometry sorting. It uses existing
    // CPU MDI submission and honors the global MDI disable/safety flags.
    static const bool enableStaticCrossModelBatches = [] {
        const char* value = std::getenv("AIVERSE_STATIC_CROSS_MODEL_BATCHES");
        return value && std::strcmp(value, "1") == 0;
    }();
    // Studio may explicitly opt a single Scene viewport in/out without
    // changing the process env or the Game view. Re-evaluate at each
    // beginScene (the view boundary), not during individual draw calls.
    staticCrossModelBatchesEnabled_ =
        staticCrossModelBatchMode_ == StaticCrossModelBatchMode::Enable ||
        (staticCrossModelBatchMode_ == StaticCrossModelBatchMode::Environment &&
         enableStaticCrossModelBatches);
    // Every policy is resolved at the view/scene boundary, not from the
    // inner draw loop. The defaults exactly preserve the old env semantics.
    static const bool envLayoutCacheEnabled = [] {
        const char* flag = std::getenv("AIVERSE_MDI_LAYOUT_CACHE");
        return !flag || (std::strcmp(flag, "off") != 0 &&
                         std::strcmp(flag, "0") != 0);
    }();
    static const bool envGeometrySortEnabled = [] {
        const char* flag = std::getenv("AIVERSE_MDI_GEOMETRY_SORT");
        return flag && std::strcmp(flag, "1") == 0;
    }();
    mdiLayoutCacheEnabled_ =
        mdiLayoutCacheMode_ == CpuMdiPolicyMode::Enable ||
        (mdiLayoutCacheMode_ == CpuMdiPolicyMode::Environment && envLayoutCacheEnabled);
    mdiGeometrySortRequested_ =
        mdiGeometrySortMode_ == CpuMdiPolicyMode::Enable ||
        (mdiGeometrySortMode_ == CpuMdiPolicyMode::Environment &&
         envGeometrySortEnabled);
    // Adaptive feedback affects only the Stage 17 static pooled sort, not
    // ordinary CPU MDI or the separate GPU-authored ICB path.
    static const bool enableCpuMdiAdaptive = [] {
        const char* value = std::getenv("AIVERSE_CPU_MDI_ADAPTIVE");
        return value && std::strcmp(value, "1") == 0;
    }();
    static const double cpuMdiMaxUsPerCommand = [] {
        const char* value = std::getenv("AIVERSE_CPU_MDI_MAX_US_PER_COMMAND");
        if (!value || !*value) return 25.0; // conservative, tunable experiment
        char* end = nullptr;
        const double parsed = std::strtod(value, &end);
        return end != value && *end == '\0' &&
            std::isfinite(parsed) && parsed >= 1.0 && parsed <= 1000.0
            ? parsed : 25.0;
    }();
    cpuMdiAdaptiveEnabled_ = staticCrossModelBatchesEnabled_ &&
        (cpuMdiAdaptiveMode_ == CpuMdiPolicyMode::Enable ||
         (cpuMdiAdaptiveMode_ == CpuMdiPolicyMode::Environment &&
          enableCpuMdiAdaptive));
    cpuMdiAdaptiveBudgetUs_ = cpuMdiAdaptiveBudgetOverrideUs_ > 0.0
        ? cpuMdiAdaptiveBudgetOverrideUs_ : cpuMdiMaxUsPerCommand;
    cpuMdiPageStats_ = {};
    if (cpuMdiAdaptiveEnabled_) {
        ++cpuMdiPageEpoch_;
        // Track shared pages only while their allocation is live/recent.
        // Weak lifetime prevents address-reuse from inheriting old costs.
        if (cpuMdiPageEpoch_ % 64u == 0u) {
            for (auto it = cpuMdiPages_.begin(); it != cpuMdiPages_.end();) {
                if (it->second.lifetime.expired() ||
                    (cpuMdiPageEpoch_ > it->second.seen &&
                     cpuMdiPageEpoch_ - it->second.seen > 128u)) {
                    it = cpuMdiPages_.erase(it);
                    ++cpuMdiPageStats_.evicted;
                } else ++it;
            }
        }
    }
}

} // namespace aiverse::render

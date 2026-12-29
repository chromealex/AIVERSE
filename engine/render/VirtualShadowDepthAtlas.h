// Projection-independent persistent depth-page atlas. The same owner
// serves directional clipmaps or local-light maps via their page policy.
// No projection, light selection, shader sampling or caster traversal here.
#pragma once
#include "VirtualShadowPageCache.h"
#include "engine/gfx/VirtualTexturePageTable.h"
#include "shaders/generated/page_views.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <span>
#include <vector>

namespace nemi::render {
struct VirtualShadowAtlasLayout {
    int capacity = 0, columns = 0, rows = 0;
    static VirtualShadowAtlasLayout make(int count);   // as good as square, invalid for a count that cannot be
    bool valid() const {
        return capacity > 0 && capacity <= kVirtualShadowMaxPhysicalPages &&
            columns > 0 && columns <= 64 && rows > 0 && rows <= 64 &&
            columns * rows >= capacity;
    }
    int width() const { return valid() ? columns * kVirtualShadowPageTexels : 0; }
    int height() const { return valid() ? rows * kVirtualShadowPageTexels : 0; }
    // Conservative D32 estimate; not a query of native allocator overhead.
    size_t depthBytes() const { return size_t(width()) * size_t(height()) * 4; }
    gfx::Rect pageRect(int slot) const {
        if (!valid() || slot < 0 || slot >= capacity) return {};
        // RHI pixel rectangles are always top-left based. The shader must
        // translate this into the sampled render target orientation.
        return {(slot % columns) * kVirtualShadowPageTexels,
                (slot / columns) * kVirtualShadowPageTexels,
                kVirtualShadowPageTexels, kVirtualShadowPageTexels};
    }
};

template<class Bounds>
struct VirtualShadowCasterChange {
    Bounds oldBounds, newBounds;
};
template<class Page,class Bounds>
struct VirtualShadowRasterPage {
    Page page;
    Bounds lightPlane;
    gfx::Rect rect;
};
template<class Frame>
struct VirtualShadowDepthBinding {
    gfx::TextureHandle atlas, table;
    VirtualShadowAtlasLayout layout;
    Frame frame;
    uint64_t frameFence = 0;
    bool renderTargetFlipY = false;
    // Optional independently fenced dynamic layer, with exactly the same
    // physical layout and virtual frame. Only pairDepthBindings may attach it.
    gfx::TextureHandle dynamicAtlas{},dynamicTable{};
    bool split()const{return dynamicAtlas.valid()&&dynamicTable.valid();}
    bool valid() const {
        return atlas.valid() && table.valid() && layout.valid() &&
            frame.valid() && frameFence != 0 &&
            dynamicAtlas.valid()==dynamicTable.valid() &&
            (!split()||(atlas.id!=dynamicAtlas.id&&table.id!=dynamicTable.id));
    }
};
struct VirtualShadowDepthStats {
    size_t poolCapacity = 0, residentPages = 0, pendingPages = 0;
    size_t depthBytesEstimate = 0, tableBytes = 0, chargedBytes = 0;
    size_t requests = 0, requestMisses = 0, jobsScheduled = 0;
    size_t pagesRendered = 0, pagesFailed = 0, pagesPublished = 0;
    size_t deferred = 0, omitted = 0, invalidRequests = 0, tableUploadBytes = 0;
    size_t excludedRequests = 0; // raw requests blocked by missing-source coverage
    uint64_t evictions = 0, frameFence = 0;
    bool tableReady = false, sampleable = false;
    // The sample is asynchronous and belongs to the reported fence, not
    // necessarily to the current frame. No sample is not a zero-ms result.
    bool gpuTimingValid = false;
    uint64_t gpuTimingFence = 0;
    double gpuMs = 0.0;
};

// What an atlas has on the card and the passes that draw pages: engine/fledge/shadow_atlas.fdg.
class VirtualShadowAtlasCard {
public:
    static constexpr size_t kWipeBytes=30;
    // False if something fails; what is there then stays until drop().
    bool make(gfx::Device& device,const VirtualShadowAtlasLayout& layout,int wide,int high,int layers);
    void drop(gfx::Device& device);
    // Inside one checked depth pass. `first`: the whole atlas is wiped, else each page, so that those beside it stay. `page` draws what
    // casts shadows into the page of a slot; good: 1 if it was true. False if no pass can be begun.
    bool pages(gfx::Device& device,std::span<const int> slots,int columns,bool first,std::span<int> good,const std::function<bool(int)>& page);
    gfx::TextureHandle depth()const{return {own_[0]};}
    gfx::TextureHandle table()const{return {own_[1]};}
private:
    std::array<uint32_t,6> own_{};
};

template<class Policy>
class VirtualShadowDepthAtlas {
public:
    using Frame=typename Policy::Frame;
    using Bounds=typename Policy::Bounds;
    using Page=typename Policy::Page;
    using Request=typename Policy::Request;
    using Job=VirtualShadowPageJob<Page>;
    using Binding=VirtualShadowDepthBinding<Frame>;
    using Change=VirtualShadowCasterChange<Bounds>;
    using RasterPage=VirtualShadowRasterPage<Page,Bounds>;
    static constexpr size_t tableBytes=size_t(Policy::tilesX)*Policy::tilesY*Policy::layers*4;
    // The callback is invoked inside a checked depth-only render pass.
    // It must encode ALL relevant casters with the stable light basis and
    // depth interval of frame.spaceRevision, honoring the supplied page rect.
    // It must not open another pass, clear an attachment, or sample this atlas.
    // Return false for any incomplete/unverified caster draw, even when some
    // commands were already encoded. The tile then remains unavailable.
    using DrawPage = std::function<bool(gfx::Device&, const RasterPage&)>;

    VirtualShadowDepthAtlas() = default;
    VirtualShadowDepthAtlas(const VirtualShadowDepthAtlas&) = delete;
    VirtualShadowDepthAtlas& operator=(const VirtualShadowDepthAtlas&) = delete;
    VirtualShadowDepthAtlas(VirtualShadowDepthAtlas&&) = delete;
    VirtualShadowDepthAtlas& operator=(VirtualShadowDepthAtlas&&) = delete;

    // Outside encoders, on the device owner thread. Fixed size until release.
    // Allocation failure is sticky for this owner; partially allocated
    // resources stay owned until the host's explicit GPU-idle shutdown.
    bool initialize(gfx::Device& gpu, int physicalPages) {
        if (device_) return false;
        const auto layout = VirtualShadowAtlasLayout::make(physicalPages);
        if (!layout.valid() || !gpu.gpuHealthy() ||
            !gpu.supportsPersistentDepthAtlas() || !gpu.supportsRenderTargetPasses() ||
            !gpu.supportsTextureDimension(gfx::TextureDimension::Texture2DArray))
            return false;
        auto budget = gpu.acquireGpuAllocationBudget();
        const size_t bytes = layout.depthBytes() + tableBytes +
            VirtualShadowAtlasCard::kWipeBytes;
        if (!budget || !budget->reserve(bytes)) return false;
        device_ = &gpu;
        budget_ = std::move(budget);
        chargedBytes_ = bytes;
        layout_ = layout;
        if (!cache_.initialize(physicalPages) ||
            !table_.initialize(Policy::tilesX,Policy::tilesY,1,Policy::layers))
            return false;
        jobs_.reserve(size_t(physicalPages));
        pending_.reserve(size_t(physicalPages));
        // All rows of the table are uploaded before any binding can escape.
        if (!card_.make(gpu,layout,Policy::tilesX,Policy::tilesY,Policy::layers)) return false;
        ready_ = true;
        snapshotStats();
        return ready_;
    }

    bool ready() const { return ready_; }
    const VirtualShadowDepthStats& stats() const { return stats_; }

    // One update per GPU frame, outside render/compute passes, BEFORE any
    // sampling of this owner in the frame. Metal/Vulkan order atlas writes
    // and page-table transfers on the same graphics queue. Publication also
    // waits for the actual page-writing fence, not elapsed frame counts.
    // Caller must supply a complete invalidation stream; use invalidateAll
    // on any unprovable geometry/caster/light/depth change. A missing page
    // always uses the existing conventional shadow fallback in the consumer.
    Binding update(const Frame& frame,
            std::span<const Request> requests, size_t pageBudget,
            std::span<const Change> changes, bool invalidateAll,
            const DrawPage& draw,std::span<const Bounds> excluded={}) {
        if (!ready_ || !device_ || !device_->gpuHealthy() || !frame.valid())
            return {};
        auto& gpu = *device_;
        const uint64_t fence = gpu.gpuSubmissionFence();
        if (!fence || fence <= lastUpdateFence_) return {};
        lastUpdateFence_ = fence;
        const auto previousTiming = stats_;
        stats_ = {};
        stats_.frameFence = fence;
        stats_.gpuTimingValid = previousTiming.gpuTimingValid;
        stats_.gpuTimingFence = previousTiming.gpuTimingFence;
        stats_.gpuMs = previousTiming.gpuMs;
        collectTiming();
        if (!cache_.setFrame(frame)) { snapshotStats(); return {}; }
        if (invalidateAll) cache_.invalidateAll();
        else cache_.invalidateCasters(changes, [](const Change& c) -> const Bounds& { return c.oldBounds; },
                                      [](const Change& c) -> const Bounds& { return c.newBounds; });

        // Mark missing-source footprints before accepting even already-completed writes.
        if(!cache_.setExcludedBounds(excluded)) { snapshotStats(); return {}; }

        // Mark stale writes before accepting completions from the old view.
        const uint64_t completed = gpu.gpuCompletedFence();
        size_t keep = 0;
        done_.clear(); good_.clear();
        for (const auto& p : pending_) {
            if (p.fence > completed) { pending_[keep++] = p; continue; }
            done_.push_back(p.job); good_.push_back(p.encoded);
        }
        pending_.resize(keep);
        cache_.finish(done_,good_);
        for (uint8_t good : good_) stats_.pagesPublished += good;

        cache_.plan(requests,draw ? pageBudget : 0,jobs_);
        const auto& plan = cache_.planStats();
        stats_.requests = plan.requested;
        stats_.requestMisses = plan.missingBeforePlan; // requested pages, not per-pixel misses
        stats_.jobsScheduled = plan.scheduled;
        stats_.deferred = plan.deferred;
        stats_.omitted = plan.omitted;
        stats_.invalidRequests = plan.invalid;
        stats_.excludedRequests = plan.excluded;

        if (!jobs_.empty()) encodePages(fence,draw);
        // Even when encoding failed, old evicted mappings must disappear.
        // Partial table flush is never sampleable.
        table_.rebuild(cache_.residency());
        if (table_.pendingRows())
            stats_.tableUploadBytes = table_.flush(gpu,card_.table(),tableBytes);
        snapshotStats();
        stats_.tableReady = table_.pendingRows() == 0 && gpu.gpuHealthy();
        stats_.sampleable = stats_.tableReady && atlasInitialized_ && stats_.residentPages > 0;
        if (!stats_.sampleable) return {};
        return {card_.depth(),card_.table(),layout_,frame,fence,gpu.info().renderTargetFlipY};
    }

    // Diagnostic-only: never bind this raw handle for shading. The normal
    // sample path must use the valid binding returned by update().
    gfx::TextureHandle depthForReadback() const { return atlasInitialized_ ? card_.depth() : gfx::TextureHandle{}; }

    // Caller MUST have already established the renderer's device-idle
    // barrier, including pending readback/timing callbacks. No hidden waits.
    void releaseAfterIdle() {
        if (!device_) return;
        auto& gpu = *device_;
        if (timingTag_) gpu.gpuScopeTimingRouter().cancel(timingTag_);
        card_.drop(gpu);
        if (budget_ && chargedBytes_) budget_->retire(chargedBytes_,0);
        budget_.reset();
        chargedBytes_ = 0;
        cache_.resetAfterGpuRetired();
        table_.clear();
        jobs_.clear();
        pending_.clear();
        layout_ = {};
        timingTag_ = timingFence_ = lastUpdateFence_ = 0;
        atlasInitialized_ = ready_ = false;
        stats_ = {};
        device_ = nullptr;
    }

private:
    struct Pending {
        Job job;
        uint64_t fence = 0;
        bool encoded = false;
    };
    void snapshotStats() {
        const auto s = cache_.stats();
        stats_.poolCapacity = s.capacity;
        stats_.residentPages = s.resident;
        stats_.pendingPages = s.pending;
        stats_.evictions = s.evictions;
        stats_.depthBytesEstimate = layout_.depthBytes();
        stats_.tableBytes = card_.table().valid() ? tableBytes : 0;
        stats_.chargedBytes = chargedBytes_;
    }
    void collectTiming() {
        if (!timingTag_) return;
        auto& router = device_->gpuScopeTimingRouter();
        router.poll(*device_);
        if (auto sample = router.take(timingTag_)) {
            stats_.gpuTimingValid = sample->valid &&
                std::isfinite(sample->milliseconds) && sample->milliseconds >= 0;
            stats_.gpuTimingFence = timingFence_;
            stats_.gpuMs = stats_.gpuTimingValid ? sample->milliseconds : 0;
            timingTag_ = timingFence_ = 0;
        } else {
            const auto completed = device_->gpuCompletedFence();
            if (completed > timingFence_ && completed - timingFence_ > 240) {
                router.cancel(timingTag_);
                timingTag_ = timingFence_ = 0;
            }
        }
    }
    void encodePages(uint64_t fence, const DrawPage& draw) {
        auto& gpu = *device_;
        bool timed = false;
        if (!timingTag_) {
            timingTag_ = gpu.gpuScopeTimingRouter().begin(gpu);
            timed = timingTag_ != 0;
            if (timed) timingFence_ = fence;
        }
        // The whole atlas is cleared once, before any page is resident. Later passes keep the depth that is there.
        slots_.clear();
        for (const auto& job : jobs_) slots_.push_back(job.allocation.physicalSlice);
        drawn_.resize(jobs_.size());
        const bool begun = card_.pages(gpu,slots_,layout_.columns,!atlasInitialized_,drawn_,[&](int i) {
            const auto& job = jobs_[size_t(i)];
            try { return draw(gpu,{job.page,Policy::rasterBounds(job.page),layout_.pageRect(job.allocation.physicalSlice)}); }
            catch (...) { return false; }
        });
        if (timed) gpu.endGpuScope();
        if (!begun) {
            if (timed) { gpu.gpuScopeTimingRouter().cancel(timingTag_); timingTag_ = timingFence_ = 0; }
            good_.assign(jobs_.size(),0);
            cache_.finish(jobs_,good_);
            stats_.pagesFailed += jobs_.size();
            return;
        }
        atlasInitialized_ = true;
        // Even a rejected callback may have recorded a partial write.
        // Retain its pending ownership until the same fence completes.
        for (size_t i = 0; i < jobs_.size(); ++i) {
            pending_.push_back({jobs_[i],fence,drawn_[i]!=0});
            if (drawn_[i]) ++stats_.pagesRendered;
            else ++stats_.pagesFailed;
        }
    }
    gfx::Device* device_ = nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    size_t chargedBytes_ = 0;
    VirtualShadowAtlasLayout layout_;
    VirtualShadowPageCache<Policy> cache_;
    gfx::VirtualTexturePageTable table_;
    VirtualShadowAtlasCard card_;
    std::vector<int> slots_,drawn_;
    std::vector<Job> jobs_,done_;
    std::vector<uint8_t> good_;
    std::vector<Pending> pending_;
    VirtualShadowDepthStats stats_;
    uint64_t timingTag_ = 0,timingFence_ = 0,lastUpdateFence_ = 0;
    bool ready_ = false,atlasInitialized_ = false;
};
} // namespace nemi::render

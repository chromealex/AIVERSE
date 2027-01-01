// Projection-independent virtual shadow page residency. Physical allocation,
// LRU and generation ownership remain in the existing RHI VT cache.
// The code is engine/fledge/shadow_pages.fdg: a layer shows a window of 128x128 pages
// of one map. A Policy supplies Page, Frame, Bounds, Request, the number of layers,
// what each layer shows (show), and the layer and place of a page, request and bounds.
#pragma once
#include "engine/gfx/VirtualTexturePages.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::render {
inline constexpr int kVirtualShadowPageTexels=128;
inline constexpr int kVirtualShadowMaxPhysicalPages=4096;
// Fixed per-renderer reservation policy; split directional can hold two
// persistent pools simultaneously. Actual GPU bytes are additionally
// charged to the existing device allocation budget by each atlas.
struct VirtualShadowPoolBudget {
    int total=2304,directionalPerDomain=1024,local=256;
    bool valid()const noexcept{
        return total>0&&total<=kVirtualShadowMaxPhysicalPages&&
            directionalPerDomain>0&&local>0&&
            int64_t(directionalPerDomain)*2+local<=total;
    }
};
inline constexpr size_t kVirtualShadowMaxRequests=65536;
inline constexpr size_t kVirtualShadowMaxExcludedBounds=256;

template<class Page>
struct VirtualShadowPageJob {
    Page page;
    gfx::VirtualPageAllocation allocation;
};
// As in engine/fledge/shadow_pages.fdg.
struct VirtualShadowLayer {
    double cell = 1;       // side of a page in the units of the areas
    int x = 0, y = 0;      // first page of the window
    int rank = 0;          // of pages with the same priority the lower rank goes first; each layer has its own
    bool live = false;
    bool kept = false;     // shows the same map as before
};
struct VirtualShadowPlace { uint64_t generation = 0; int x = 0, y = 0, layer = 0; bool stale = false; };
struct VirtualShadowWish { int layer = -1, x = 0, y = 0, priority = 0; };
struct VirtualShadowArea { double minX = 0, minY = 0, maxX = 0, maxY = 0; int from = 0, to = 0; };
struct VirtualShadowWork { uint64_t generation = 0; int slot = -1, layer = -1, x = 0, y = 0; bool good = false; };

struct VirtualShadowPlanStats {
    size_t requested = 0, readyBeforePlan = 0, missingBeforePlan = 0;
    size_t scheduled = 0, deferred = 0, invalid = 0, omitted = 0, excluded = 0;
};

// The slots of all layers. Mutation/scheduling belongs at an ordered GPU boundary (or
// after retiring previous table readers); a pending write is never evicted/recycled until
// its actual completion/cancellation. No GPU synchronization here.
class VirtualShadowPages {
public:
    bool initialize(int layers, int physicalPages);
    void clear();
    bool empty() const { return places_.empty(); }
    size_t capacity() const { return places_.size(); }
    std::span<VirtualShadowLayer> layers() { return layers_; }
    std::span<const VirtualShadowLayer> layers() const { return layers_; }
    void show();                 // after the layers were set anew: drops what they do not show
    void forget();
    void forget(std::span<const VirtualShadowArea> areas);
    int find(const VirtualShadowWish& page) const;    // slot of a page that can be read, or -1
    void find(std::span<const VirtualShadowWish> pages, std::vector<int>& slots) const;
    std::span<const VirtualShadowWork> plan(std::span<const VirtualShadowArea> excluded, std::span<const VirtualShadowWish> wishes,
                                            size_t budget, VirtualShadowPlanStats& stats);
    void finish(std::span<VirtualShadowWork> work);   // good: drawn; afterwards: can be read
    gfx::VirtualPageAllocation allocation(int slot) const {
        return slot < 0 ? gfx::VirtualPageAllocation{} : gfx::VirtualPageAllocation{slot, places_[size_t(slot)].generation, true, false};
    }
    const gfx::VirtualTexturePageCache& pages() const { return pages_; }
private:
    gfx::VirtualTexturePageCache pages_;
    std::vector<VirtualShadowPlace> places_;
    std::vector<VirtualShadowLayer> layers_;
    std::vector<int> best_;                  // by cell of a window, zero between calls
    std::vector<VirtualShadowWork> work_;
};

template<class Policy>
class VirtualShadowPageCache {
public:
    using Page=typename Policy::Page;
    using Frame=typename Policy::Frame;
    using Bounds=typename Policy::Bounds;
    using Request=typename Policy::Request;
    using Job=VirtualShadowPageJob<Page>;
    bool initialize(int physicalPages) {
        static_assert(Policy::tilesX==128&&Policy::tilesY==128);
        return pages_.empty() && physicalPages >= 1 && physicalPages <= kVirtualShadowMaxPhysicalPages &&
            pages_.initialize(Policy::layers, physicalPages);
    }
    // Only after the GPU owner retired all work referencing this atlas/table.
    void resetAfterGpuRetired() {
        pages_.clear();excluded_.clear();coverageValid_=true;frame_ = {};planStats_ = {};
    }

    bool setFrame(const Frame& f) {
        if (pages_.empty() || !f.valid()) return false;
        Policy::show(frame_,f,pages_.layers());
        frame_ = f;
        pages_.show();
        return true;
    }

    void invalidateAll() { pages_.forget(); }

    // Projection-specific footprints of both old and new caster bounds. Invalid
    // coverage must invalidate conservatively rather than preserve bad depth.
    void invalidateCaster(const Bounds& oldBounds, const Bounds& newBounds) {
        const std::pair<Bounds,Bounds> one{oldBounds,newBounds};
        invalidateCasters(std::span(&one,1),[](const auto& c)->const auto&{return c.first;},[](const auto& c)->const auto&{return c.second;});
    }
    template<class Change,class Old,class New>
    void invalidateCasters(std::span<const Change> changes,Old&& oldBounds,New&& newBounds) {
        areas_.clear();
        for(const auto& c:changes){
            const Bounds& a=oldBounds(c);const Bounds& b=newBounds(c);
            if(!a.valid()||!b.valid()){pages_.forget();return;}
            append(a);append(b);
        }
        pages_.forget(areas_);
    }

    // Apply BEFORE completing outstanding writes. Removing an exclusion
    // permits fresh scheduling, never resurrects its old physical mapping.
    bool setExcludedBounds(std::span<const Bounds> bounds) {
        if(bounds.size()>kVirtualShadowMaxExcludedBounds||
           std::any_of(bounds.begin(),bounds.end(),[](const auto& b){return !b.valid();})){
            invalidateAll();excluded_.clear();coverageValid_=false;return false;
        }
        excluded_.assign(bounds.begin(),bounds.end());coverageValid_=true;
        areas_.clear();
        for(const auto& b:excluded_)append(b);
        pages_.forget(areas_);
        return true;
    }

    gfx::VirtualPageAllocation resolve(const Page& p) const {
        return coverageValid_ ? pages_.allocation(pages_.find(Policy::wish(frame_,p,0))) : gfx::VirtualPageAllocation{};
    }
    // The slot of each request's page, -1 without one.
    void resolve(std::span<const Request> requests,std::vector<int>& slots) const {
        wishes_.clear();
        for(const auto& r:requests)wishes_.push_back(Policy::wish(frame_,r.page,0));
        if(coverageValid_)pages_.find(wishes_,slots);else slots.assign(requests.size(),-1);
    }

    // Requests can be duplicated (filter neighbours, multiple receivers).
    // Count each unique key once; retain highest priority; deterministic ties.
    // Pin the highest-priority visible resident set while reserving misses so
    // a camera pan does not evict pages it is about to reuse.
    void plan(std::span<const Request> requests, size_t pageBudget,
              std::vector<Job>& out) {
        out.clear();
        planStats_ = {};
        if (!coverageValid_ || !frame_.valid() || pages_.empty()) return;
        const size_t count = std::min(requests.size(), kVirtualShadowMaxRequests);
        wishes_.clear();
        for (const auto& r : requests.first(count)) wishes_.push_back(Policy::wish(frame_,r.page,r.priority));
        areas_.clear();
        for (const auto& b : excluded_) append(b);
        for (const auto& w : pages_.plan(areas_,wishes_,pageBudget,planStats_))
            out.push_back({Policy::page(frame_,w.layer,w.x,w.y),{w.slot,w.generation,false,true}});
        planStats_.omitted = requests.size() - count;
    }

    // Called after the corresponding GPU render really completed, or after
    // cancellation guarantees it can no longer write. A dirty pending page
    // cannot publish even if the original render succeeded.
    bool finish(const Job& job, bool success) {
        uint8_t good = success;
        finish(std::span(&job,1),std::span(&good,1));
        return good;
    }
    // good: drawn; afterwards: published.
    void finish(std::span<const Job> jobs, std::span<uint8_t> good) {
        work_.clear();
        for (size_t i = 0; i < jobs.size(); ++i) {
            // A map that is gone was marked stale when its frame was replaced.
            const auto w = Policy::place(jobs[i].page);
            work_.push_back({jobs[i].allocation.generation,jobs[i].allocation.physicalSlice,w.layer,w.x,w.y,good[i]!=0});
        }
        pages_.finish(work_);
        for (size_t i = 0; i < jobs.size(); ++i) good[i] = work_[i].good;
    }

    // The existing VirtualTexturePageTable consumes this exact residency.
    // Projection policy defines logical layers, with one VT mip per layer. Its dirty rows
    // must be fully synchronized before binding a changed table to shaders.
    const gfx::VirtualTexturePageCache& residency() const { return pages_.pages(); }
    gfx::VirtualPageStats stats() const { return pages_.pages().stats(); }
    const VirtualShadowPlanStats& planStats() const { return planStats_; }
    std::span<const VirtualShadowLayer> layers() const { return pages_.layers(); }

private:
    void append(const Bounds& b) {
        const VirtualShadowArea a = Policy::area(frame_,b);
        if (a.from < a.to) areas_.push_back(a);
    }
    VirtualShadowPages pages_;
    mutable std::vector<VirtualShadowWish> wishes_;
    std::vector<VirtualShadowArea> areas_;
    std::vector<VirtualShadowWork> work_;
    std::vector<Bounds> excluded_;
    bool coverageValid_=true;
    Frame frame_;
    VirtualShadowPlanStats planStats_;
};

} // namespace nemi::render

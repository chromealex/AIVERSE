// CPU policy for the directional sun-shadow clipmap. No GPU allocations or
// alternative page allocator: physical slots and generations belong to gfx.
#pragma once

#include "engine/gfx/VirtualTextureFeedback.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <tuple>
#include <vector>

namespace aiverse::render {

inline constexpr int kSunVsmPageTexels = 128;
inline constexpr int kSunVsmPagesPerLevel = 128;
inline constexpr int kSunVsmLevels = 8;
inline constexpr double kSunVsmBaseTexel = 15.0 / 2048.0;
inline constexpr int64_t kSunVsmCoordinateLimit = int64_t{1} << 29;
inline constexpr size_t kSunVsmMaxRequests = 65536;

inline double sunVsmTexel(int level) {
    return level >= 0 && level < kSunVsmLevels
        ? std::ldexp(kSunVsmBaseTexel, level) : 0.0;
}
inline double sunVsmPageSpan(int level) {
    return sunVsmTexel(level) * kSunVsmPageTexels;
}
inline int sunVsmWrap(int64_t v) {
    const auto r = v % kSunVsmPagesPerLevel;
    return int(r < 0 ? r + kSunVsmPagesPerLevel : r);
}

struct SunVsmPage {
    int level = -1;
    int64_t x = 0, y = 0;
    bool valid() const {
        return level >= 0 && level < kSunVsmLevels &&
            x >= -kSunVsmCoordinateLimit && x <= kSunVsmCoordinateLimit &&
            y >= -kSunVsmCoordinateLimit && y <= kSunVsmCoordinateLimit;
    }
    bool operator==(const SunVsmPage&) const = default;
    bool operator<(const SunVsmPage& b) const {
        return std::tie(level, y, x) < std::tie(b.level, b.y, b.x);
    }
    // Clipmap levels are logical layers, not VT mips: cross-level fallback
    // must use the corresponding world coordinate, not a local parent key.
    gfx::VirtualPageKey key() const {
        return valid() ? gfx::VirtualPageKey{0, sunVsmWrap(x), sunVsmWrap(y), level}
                       : gfx::VirtualPageKey{};
    }
};

inline bool sunVsmPageCoordinate(double metres, int level, int64_t& out) {
    const double span = sunVsmPageSpan(level);
    if (!std::isfinite(metres) || span <= 0.0) return false;
    const double cell = std::floor(metres / span);
    if (!std::isfinite(cell) || cell < -double(kSunVsmCoordinateLimit) ||
        cell > double(kSunVsmCoordinateLimit)) return false;
    out = int64_t(cell);
    return true;
}

struct SunVsmWindow {
    int64_t minX = 0, minY = 0;
    bool contains(SunVsmPage p, int guard = 0) const {
        return p.valid() && guard >= 0 && guard < kSunVsmPagesPerLevel / 2 &&
            p.x >= minX + guard && p.x < minX + kSunVsmPagesPerLevel - guard &&
            p.y >= minY + guard && p.y < minY + kSunVsmPagesPerLevel - guard;
    }
};

// Retain this immutable snapshot with each feedback readback. spaceRevision
// identifies the stable light basis AND depth encoding (not camera position).
struct SunVsmFrame {
    std::array<SunVsmWindow, kSunVsmLevels> windows{};
    uint64_t spaceRevision = 0;

    static SunVsmFrame at(double lightX, double lightY, uint64_t revision) {
        SunVsmFrame f;
        if (!revision) return f;
        for (int l = 0; l < kSunVsmLevels; ++l) {
            int64_t x, y;
            if (!sunVsmPageCoordinate(lightX, l, x) ||
                !sunVsmPageCoordinate(lightY, l, y) ||
                x < -kSunVsmCoordinateLimit + kSunVsmPagesPerLevel ||
                x > kSunVsmCoordinateLimit - kSunVsmPagesPerLevel ||
                y < -kSunVsmCoordinateLimit + kSunVsmPagesPerLevel ||
                y > kSunVsmCoordinateLimit - kSunVsmPagesPerLevel) return {};
            f.windows[size_t(l)] = {x - kSunVsmPagesPerLevel / 2,
                                     y - kSunVsmPagesPerLevel / 2};
        }
        f.spaceRevision = revision;
        return f;
    }
    bool valid() const {
        if (!spaceRevision) return false;
        for (const auto& w : windows)
            if (w.minX < -kSunVsmCoordinateLimit ||
                w.minX > kSunVsmCoordinateLimit - kSunVsmPagesPerLevel + 1 ||
                w.minY < -kSunVsmCoordinateLimit ||
                w.minY > kSunVsmCoordinateLimit - kSunVsmPagesPerLevel + 1)
                return false;
        return true;
    }
    bool contains(SunVsmPage p, int guard = 0) const {
        return spaceRevision && p.valid() &&
            windows[size_t(p.level)].contains(p, guard);
    }
    SunVsmPage pageAt(double lightX, double lightY, int level,
                      int guard = 0) const {
        SunVsmPage p{level, 0, 0};
        if (!sunVsmPageCoordinate(lightX, level, p.x) ||
            !sunVsmPageCoordinate(lightY, level, p.y) || !contains(p, guard))
            return {};
        return p;
    }
    SunVsmPage fromKey(gfx::VirtualPageKey k) const {
        if (!spaceRevision || k.mip != 0 || k.layer < 0 || k.layer >= kSunVsmLevels ||
            k.x < 0 || k.x >= kSunVsmPagesPerLevel ||
            k.y < 0 || k.y >= kSunVsmPagesPerLevel) return {};
        const auto& w = windows[size_t(k.layer)];
        const SunVsmPage p{k.layer, w.minX + sunVsmWrap(int64_t(k.x) - w.minX),
                                    w.minY + sunVsmWrap(int64_t(k.y) - w.minY)};
        return contains(p) ? p : SunVsmPage{};
    }
};

inline double sunVsmQualityLimit(double eyeDistance) {
    if (!std::isfinite(eyeDistance) || eyeDistance < 0.0) return 0.0;
    if (eyeDistance <= 50.0) return 0.02;
    if (eyeDistance <= 400.0) return 0.02 + (eyeDistance - 50.0) * (0.04 / 350.0);
    return 0.06 * (eyeDistance / 400.0);
}

struct SunVsmSelection {
    SunVsmPage page;
    double texelMetres = 0.0;
    bool withinQualityLimit = false;
};

// footprint = metres of light-plane footprint per screen pixel, measured from
// reconstructed receiver neighbours. Prefer the coarsest level no larger
// than the footprint/quality bound, but never invent a level outside coverage.
// Reserve one page at the clip edge for neighbour filtering; a coverage-driven
// coarser choice is explicitly identified by withinQualityLimit.
inline SunVsmSelection sunVsmSelect(const SunVsmFrame& f, double x, double y,
                                     double eyeDistance, double footprint) {
    const double limit = sunVsmQualityLimit(eyeDistance);
    if (!f.valid() || limit <= 0.0 || !std::isfinite(footprint) || footprint < 0.0)
        return {};
    const double wanted = std::min(limit, footprint);
    SunVsmSelection finest{}, best{};
    for (int l = 0; l < kSunVsmLevels; ++l) {
        const auto p = f.pageAt(x, y, l, 1);
        if (!p.valid()) continue;
        const double texel = sunVsmTexel(l);
        const SunVsmSelection candidate{p, texel, texel <= limit};
        if (!finest.page.valid()) finest = candidate;
        if (texel <= wanted) best = candidate;
    }
    return best.page.valid() ? best : finest;
}

inline gfx::VirtualTextureFeedbackConfig sunVsmFeedbackConfig(
        size_t maxRequests = kSunVsmMaxRequests) {
    gfx::VirtualTextureFeedbackConfig cfg;
    cfg.tilesX = cfg.tilesY = kSunVsmPagesPerLevel;
    cfg.mipLevels = 1;
    cfg.virtualLayers = kSunVsmLevels;
    cfg.maxUniquePages = cfg.maxVisibleRegions =
        std::clamp(maxRequests, size_t(1), kSunVsmMaxRequests);
    return cfg;
}

struct SunVsmRequest {
    SunVsmPage page;
    int priority = 0;
};

// Decode existing VT feedback regions using the ORIGINAL window, not the
// current window. Reject stale light bases and pages that have left coverage.
inline SunVsmRequest sunVsmFeedbackRequest(const gfx::VirtualTextureVisibleRegion& r,
        const SunVsmFrame& captured, const SunVsmFrame& current) {
    if (!captured.valid() || !current.valid() ||
        captured.spaceRevision != current.spaceRevision ||
        r.desiredMip != 0 || r.layer < 0 || r.layer >= kSunVsmLevels ||
        !std::isfinite(r.u0) || !std::isfinite(r.v0) ||
        r.u0 < 0 || r.u0 >= 1 || r.v0 < 0 || r.v0 >= 1) return {};
    const int x = int(r.u0 * kSunVsmPagesPerLevel);
    const int y = int(r.v0 * kSunVsmPagesPerLevel);
    const auto p = captured.fromKey({0, x, y, r.layer});
    return current.contains(p) ? SunVsmRequest{p, r.priority} : SunVsmRequest{};
}

struct SunVsmBounds {
    double minX = 0, minY = 0, maxX = 0, maxY = 0;
    bool valid() const {
        return std::isfinite(minX) && std::isfinite(minY) &&
            std::isfinite(maxX) && std::isfinite(maxY) &&
            minX <= maxX && minY <= maxY;
    }
    bool touches(SunVsmPage p) const {
        if (!p.valid() || !valid()) return false;
        const double s = sunVsmPageSpan(p.level);
        return maxX >= double(p.x)*s && minX <= double(p.x+1)*s &&
               maxY >= double(p.y)*s && minY <= double(p.y+1)*s;
    }
};

// A bounded list of conservative sun-ray exclusions. Every page at every
// level intersecting an omitted source is unsafe, including filter neighbours.
inline constexpr size_t kSunVsmMaxExcludedBounds=256;
inline bool sunVsmPageExcluded(SunVsmPage page,std::span<const SunVsmBounds> bounds) {
    return std::any_of(bounds.begin(),bounds.end(),[&](const auto& b){return b.touches(page);});
}

struct SunVsmJob {
    SunVsmPage page;
    gfx::VirtualPageAllocation allocation;
};
struct SunVsmPlanStats {
    size_t requested = 0, readyBeforePlan = 0, missingBeforePlan = 0;
    size_t scheduled = 0, deferred = 0, invalid = 0, omitted = 0, excluded = 0;
};

// CPU residency adapter for render-generated pages. The RHI owner MUST call
// mutation/scheduling at an ordered GPU boundary (or after retiring previous
// table readers); a pending write is never evicted/recycled until its actual
// completion/cancellation. The adapter does not provide GPU synchronization.
// Metadata holds only absolute coordinates and invalidation identity;
// physical mappings, pending ownership, LRU and generation IDs are in the
// existing VirtualTexturePageCache.
class SunVsmPageCache {
public:
    bool initialize(int physicalPages) {
        if (pages_.stats().capacity || physicalPages < 1 || physicalPages > 4096)
            return false;
        if (!pages_.initialize(kSunVsmPagesPerLevel, kSunVsmPagesPerLevel,
                               1, kSunVsmLevels, physicalPages)) return false;
        slots_.resize(size_t(physicalPages));
        scratch_.reserve(kSunVsmMaxRequests);
        return true;
    }
    // Only after the GPU owner retired all work referencing this atlas/table.
    void resetAfterGpuRetired() {
        pages_.clear();
        slots_.clear();
        scratch_.clear();
        excluded_.clear();coverageValid_=true;
        frame_ = {};
        planStats_ = {};
    }

    bool setFrame(const SunVsmFrame& f) {
        if (slots_.empty() || !f.valid()) return false;
        const bool changedSpace = frame_.spaceRevision != f.spaceRevision;
        invalidateIf([&](SunVsmPage p) { return changedSpace || !f.contains(p); });
        frame_ = f;
        return true;
    }

    void invalidateAll() { invalidateIf([](SunVsmPage) { return true; }); }

    // Directional-light projection of both old and new caster bounds. Invalid
    // coverage must invalidate conservatively rather than preserve bad depth.
    void invalidateCaster(SunVsmBounds oldBounds, SunVsmBounds newBounds) {
        if (!oldBounds.valid() || !newBounds.valid()) {
            invalidateAll();
            return;
        }
        invalidateIf([&](SunVsmPage p) {
            return oldBounds.touches(p) || newBounds.touches(p);
        });
    }

    // Apply BEFORE completing outstanding writes. Removing an exclusion
    // permits fresh scheduling, never resurrects its old physical mapping.
    bool setExcludedBounds(std::span<const SunVsmBounds> bounds) {
        if(bounds.size()>kSunVsmMaxExcludedBounds||
           std::any_of(bounds.begin(),bounds.end(),[](const auto& b){return !b.valid();})){
            invalidateAll();excluded_.clear();coverageValid_=false;return false;
        }
        excluded_.assign(bounds.begin(),bounds.end());coverageValid_=true;
        if(!excluded_.empty())
            invalidateIf([&](SunVsmPage p){return sunVsmPageExcluded(p,excluded_);});
        return true;
    }

    gfx::VirtualPageAllocation resolve(SunVsmPage p) const {
        if (!coverageValid_||!frame_.contains(p)) return {};
        const auto a = pages_.resolve(p.key());
        if (!a.valid() || size_t(a.physicalSlice) >= slots_.size()) return {};
        const auto& s = slots_[size_t(a.physicalSlice)];
        return s.page == p && s.generation == a.generation && !s.stale
            ? a : gfx::VirtualPageAllocation{};
    }

    // Requests can be duplicated (filter neighbours, multiple receivers).
    // Count each unique key once; retain highest priority; deterministic ties.
    // Pin the highest-priority visible resident set while reserving misses so
    // a camera pan does not evict pages it is about to reuse.
    void plan(std::span<const SunVsmRequest> requests, size_t pageBudget,
              std::vector<SunVsmJob>& out) {
        out.clear();
        scratch_.clear();
        planStats_ = {};
        if (!coverageValid_ || !frame_.valid() || slots_.empty()) return;
        const size_t count = std::min(requests.size(), kSunVsmMaxRequests);
        planStats_.omitted = requests.size() - count;
        for (size_t i = 0; i < count; ++i) {
            const auto& r = requests[i];
            if(!frame_.contains(r.page))++planStats_.invalid;
            else if(sunVsmPageExcluded(r.page,excluded_))++planStats_.excluded;
            else scratch_.push_back(r);
        }
        std::sort(scratch_.begin(), scratch_.end(), [](const auto& a, const auto& b) {
            if (a.page == b.page) return a.priority > b.priority;
            return a.page < b.page;
        });
        scratch_.erase(std::unique(scratch_.begin(), scratch_.end(),
            [](const auto& a, const auto& b) { return a.page == b.page; }), scratch_.end());
        std::sort(scratch_.begin(), scratch_.end(), [](const auto& a, const auto& b) {
            if (a.priority != b.priority) return a.priority > b.priority;
            return a.page < b.page;
        });
        planStats_.requested = scratch_.size();
        const size_t admitted = std::min(scratch_.size(), slots_.size());
        for (size_t i = 0; i < scratch_.size(); ++i) {
            const auto p = scratch_[i].page;
            if (resolve(p).valid()) {
                ++planStats_.readyBeforePlan;
                if (i < admitted) { pages_.touch(p.key()); pages_.pin(p.key()); }
            } else {
                ++planStats_.missingBeforePlan;
            }
        }
        const size_t budget = std::min(pageBudget, slots_.size());
        for (size_t i = 0; i < admitted && out.size() < budget; ++i) {
            const auto p = scratch_[i].page;
            if (resolve(p).valid()) continue;
            const auto a = pages_.reserve(p.key());
            if (!a.valid() || !a.needsUpload) continue;
            slots_[size_t(a.physicalSlice)] = {p, a.generation, false};
            out.push_back({p, a});
        }
        for (size_t i = 0; i < admitted; ++i)
            if (resolve(scratch_[i].page).valid()) pages_.pin(scratch_[i].page.key(), false);
        planStats_.scheduled = out.size();
        // Pre-plan misses that did not become new jobs (including pending).
        planStats_.deferred = planStats_.missingBeforePlan - planStats_.scheduled;
    }

    // Called after the corresponding GPU render really completed, or after
    // cancellation guarantees it can no longer write. A dirty pending page
    // cannot publish even if the original render succeeded.
    bool finish(const SunVsmJob& job, bool success) {
        const auto a = job.allocation;
        if (!a.valid() || !job.page.valid() || size_t(a.physicalSlice) >= slots_.size())
            return false;
        auto& slot = slots_[size_t(a.physicalSlice)];
        if (slot.page != job.page || slot.generation != a.generation) return false;
        const bool publish = success && !slot.stale && frame_.contains(job.page);
        if (!pages_.complete(job.page.key(), a, publish)) return false;
        if (!publish) slot = {};
        return publish;
    }

    // The existing VirtualTexturePageTable consumes this exact residency.
    // Clip levels are layers, with a single VT mip per layer. Its dirty rows
    // must be fully synchronized before binding a changed table to shaders.
    const gfx::VirtualTexturePageCache& residency() const { return pages_; }
    gfx::VirtualPageStats stats() const { return pages_.stats(); }
    const SunVsmPlanStats& planStats() const { return planStats_; }

private:
    struct SlotIdentity {
        SunVsmPage page;
        uint64_t generation = 0;
        bool stale = false;
    };
    template<class Predicate>
    void invalidateIf(Predicate predicate) {
        for (auto& s : slots_) {
            if (!s.generation || !predicate(s.page)) continue;
            if (pages_.evict(s.page.key())) s = {};
            else s.stale = true; // pending: wait for actual completion
        }
    }
    gfx::VirtualTexturePageCache pages_;
    std::vector<SlotIdentity> slots_;
    std::vector<SunVsmRequest> scratch_;
    std::vector<SunVsmBounds> excluded_;
    bool coverageValid_=true;
    SunVsmFrame frame_;
    SunVsmPlanStats planStats_;
};

} // namespace aiverse::render

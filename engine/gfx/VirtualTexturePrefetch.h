// Nemi game-independent virtual texture visibility and prefetch planning.
// CPU-only. No camera geometry, ECS, filesystem or gfx::Device dependency:
// a caller projects visible surfaces to normalized virtual UV rectangles.
#pragma once

#include "VirtualTexturePages.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace nemi::gfx {

struct VirtualTextureVisibleRegion {
    // Normalized atlas UV rectangle, half-open [u0,u1) x [v0,v1).
    // Clamp to [0,1]; reject empty/non-finite regions.
    double u0 = 0, v0 = 0, u1 = 1, v1 = 1;
    int layer = 0;
    int desiredMip = 0; // 0 = highest resolution
    int priority = 0;   // larger is preferred among pages at the same mip
};

struct VirtualTexturePrefetchConfig {
    int tilesX = 0, tilesY = 0;
    int mipLevels = 0, virtualLayers = 1;
    // Strict CPU and work bounds even for viewport-wide mip-zero requests.
    size_t maxRegions = 256;
    size_t maxCandidates = 4096; // nonresident pages held for priority sorting
    size_t maxExaminedPages = 16384; // resident+nonresident key lookups per plan
    size_t maxRequestsPerFrame = 32;
    bool pinCoarsest = true;
};
struct VirtualTexturePrefetchRequest {
    VirtualPageKey key;
    bool pin = false;
    int priority = 0;
};
struct VirtualTexturePrefetchStats {
    size_t invalidRegions = 0;
    size_t uniqueCandidates = 0;
    size_t examinedPages = 0;
    size_t alreadyResident = 0;
    size_t deferredByBudget = 0;
    size_t produced = 0;
    bool candidateLimitReached = false;
};

class VirtualTextureFileStreamer;
struct VirtualTexturePrefetchDispatch;

// The caller owns the mapping from 3D visibility, camera, landscape, UI etc.
// to UV coverage. This planner has no game-module or engine-world dependencies.
// Request plans are stable for identical input, independent of hash order.
class VirtualTexturePrefetchPlanner {
public:
    using ExactResidentFn = std::function<bool(VirtualPageKey)>;

    bool initialize(VirtualTexturePrefetchConfig cfg) {
        reset();
        if (cfg.tilesX < 1 || cfg.tilesY < 1 ||
            cfg.tilesX > (1 << 20) || cfg.tilesY > (1 << 20) ||
            cfg.mipLevels < 1 || cfg.mipLevels > 30 ||
            cfg.virtualLayers < 1 || cfg.virtualLayers > 65536 ||
            cfg.maxRegions == 0 || cfg.maxRegions > 4096 ||
            cfg.maxCandidates == 0 || cfg.maxCandidates > (size_t(1) << 20) ||
            cfg.maxExaminedPages == 0 || cfg.maxExaminedPages > (size_t(1) << 20) ||
            cfg.maxRequestsPerFrame == 0 ||
            cfg.maxRequestsPerFrame > cfg.maxCandidates)
            return false;
        const int necessaryMipLevels = [&] {
            int n = 1;
            // Rounded-up halving, as the page pyramid and the archive writer
            // count tiles (ceil(tiles / 2^mip)): 35 tiles need 7 levels, not 6.
            for (int side = std::max(cfg.tilesX,cfg.tilesY); side > 1; side = (side + 1) / 2)
                ++n;
            return n;
        }();
        if (cfg.mipLevels > necessaryMipLevels) return false;
        config_ = cfg;
        initialized_ = true;
        return true;
    }

    void reset() {
        initialized_ = false;
        config_ = {};
        stats_ = {};
    }

    // Plan work on the device/streaming owner thread. Use a callback that
    // checks EXACT tile residency, not the parent-fallback sampleability.
    std::vector<VirtualTexturePrefetchRequest> plan(
        const std::vector<VirtualTextureVisibleRegion>& regions,
        const ExactResidentFn& exactResident = {});

    const VirtualTexturePrefetchStats& stats() const { return stats_; }
    const VirtualTexturePrefetchConfig& config() const { return config_; }
    bool ready() const { return initialized_; }

private:
    friend VirtualTexturePrefetchDispatch prefetchVisibleVirtualPages(VirtualTextureFileStreamer&, VirtualTexturePrefetchPlanner&,
                                                                      const std::vector<VirtualTextureVisibleRegion>&);
    bool initialized_ = false;
    VirtualTexturePrefetchConfig config_;
    VirtualTexturePrefetchStats stats_;
};

} // namespace nemi::gfx

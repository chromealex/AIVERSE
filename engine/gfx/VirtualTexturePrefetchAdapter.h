// Nemi virtual-texture demand-driven prefetch adapter.
// Converts generic UV visibility into bounded asynchronous page requests.
// Must run on the VirtualTextureFileStreamer owner/render thread.
#pragma once

#include "VirtualTexturePrefetch.h"
#include "VirtualTexturePrefetchWrap.h"
#include "VirtualTextureFileStreamer.h"

#include <vector>

namespace nemi::gfx {

struct VirtualTexturePrefetchDispatch {
    VirtualTexturePrefetchStats planning;
    size_t submittedNewRequests = 0;
    size_t refusedRequests = 0;
    bool wrapRejected = false; // all-or-nothing malformed/overbudget UV expansion
    std::vector<VirtualDiskPageTicket> tickets;
};

// View projection is supplied by the game/editor (any game); this wrapper
// does not estimate geometry visibility or execute GPU work. It only queues
// physical page-file reads and delegates GPU uploads to streamer.pump().
// The code is `see` of engine/fledge/page_loader.fdg.
VirtualTexturePrefetchDispatch prefetchVisibleVirtualPages(VirtualTextureFileStreamer& streamer, VirtualTexturePrefetchPlanner& planner,
                                                           const std::vector<VirtualTextureVisibleRegion>& views);

// Optional per-material wrapped visibility entry point. The normal planner
// and deduplication still apply after bounded normalized-region expansion.
inline VirtualTexturePrefetchDispatch prefetchWrappedVirtualPages(
    VirtualTextureFileStreamer& streamer,
    VirtualTexturePrefetchPlanner& planner,
    const std::vector<VirtualTextureVisibleRegion>& views,
    SamplerAddressMode addressU, SamplerAddressMode addressV) {
    std::vector<VirtualTextureVisibleRegion> normalized;
    if (!normalizeWrappedVirtualTextureRegions(
            views,addressU,addressV,normalized,planner.config().maxRegions)) {
        VirtualTexturePrefetchDispatch rejected;
        rejected.wrapRejected=true;
        return rejected;
    }
    return prefetchVisibleVirtualPages(streamer,planner,normalized);
}

} // namespace nemi::gfx

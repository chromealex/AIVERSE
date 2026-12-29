// Nemi disk-backed physical virtual texture streaming facade.
// A single worker reads page files; only pump() on the graphics-device
// thread touches gfx::Device or publishes a virtual page-table mapping.
// Presentation state only; never authoritative gameplay/ECS state.
// The code is engine/fledge/page_loader.fdg.
#pragma once

#include "engine/gfx/VirtualTextureDiskQueue.h"
#include "engine/gfx/VirtualTextureStreamer.h"

#include <array>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace nemi::gfx {

struct VirtualTexturePrefetchDispatch;
class VirtualTexturePrefetchPlanner;
struct VirtualTextureVisibleRegion;

struct VirtualTextureFileStats {
    VirtualDiskPageStats disk;
    VirtualPageStats pages;
    TextureStreamStats gpu;
    size_t gpuPendingPages = 0, trackedRequests = 0;
};

// Optional per-publication validator of the exact physical page about to enter
// the atlas. A rejection terminates that disk request and leaves the existing
// mapping untouched. Install at initialization, before any page can be resident.
struct VirtualTexturePageValidator {
    virtual ~VirtualTexturePageValidator()=default;
    virtual bool accepts(VirtualPageKey key,std::span<const uint8_t> rgba) const noexcept=0;
};

class VirtualTextureFileStreamer {
public:
    using CompletionFn = std::function<void(VirtualDiskPageTicket, VirtualPageKey,
                                            bool, const std::string&)>;
    explicit VirtualTextureFileStreamer(Device& device,
                                        TextureStreamConfig gpuUploadBudget = {})
        : device_(&device), atlas_(device, gpuUploadBudget) {}
    ~VirtualTextureFileStreamer() { shutdown(); }
    VirtualTextureFileStreamer(const VirtualTextureFileStreamer&) = delete;
    VirtualTextureFileStreamer& operator=(const VirtualTextureFileStreamer&) = delete;

    bool initialize(VirtualTextureStreamConfig atlas, VirtualDiskPageConfig disk, size_t maxBufferedDiskPages = 8,
                    std::shared_ptr<const VirtualTexturePageValidator> validator = {});

    // Caller requests coarse fallback pages first if it wants them pinned.
    // Existing resident pages and duplicate in-flight keys are not re-read.
    // A request accepted here has exactly one completion or explicit cancel.
    VirtualDiskPageTicket requestPage(VirtualPageKey key, bool pin = false);

    // Cancel only while the request is pending in disk/CPU or staging GPU
    // queue. No in-flight GPU command is canceled behind the driver's back.
    bool cancel(VirtualDiskPageTicket ticket);

    // Poll the disk worker (no GPU calls there), stage a bounded set of
    // completed disk reads, then drain GPU uploads and publish the atlas
    // page-table after successful updates. Events are emitted only after
    // both upload and page-table publication have finished on this thread.
    size_t pump(size_t maxNewGpuPages = 8, const CompletionFn& callback = {});
    void shutdown();

    const VirtualTexturePageValidator* pageValidator() const noexcept {return pageValidator_.get();}
    bool ready() const { return atlas_.streams_.loaderOn() && atlas_.ready(); }
    const VirtualTextureStreamer& atlasStreamer() const { return atlas_; }
    const Device* device() const noexcept {return device_;}
    uint64_t resourceEpoch() const noexcept {return resourceEpoch_;}
    TextureHandle indexedMipPageTableTexture() const {
        return ready() ? atlas_.indexedMipPageTableTexture() : TextureHandle{};
    }
    int indexedMipTableLevels() const {
        return ready() ? atlas_.indexedMipTableLevels() : 0;
    }
    // Read-only exact residency / in-flight status for prefetch planning.
    // Parent fallback from resolve() is NOT sufficient: detail mip
    // requests must still reach the streaming worker.
    bool exactResidentPage(VirtualPageKey key) const {
        return ready() && atlas_.resolveExact(key).valid();
    }
    bool pendingPage(VirtualPageKey key) const;
    bool pinPage(VirtualPageKey key, bool pinned = true);
    TextureHandle physicalAtlas() const { return ready()?atlas_.physicalAtlas():TextureHandle{}; }
    TextureHandle pageTableTexture() const { return ready()?atlas_.pageTableTexture():TextureHandle{}; }
    VirtualPageAllocation resolve(VirtualPageKey key) const {
        return ready()?atlas_.resolve(key):VirtualPageAllocation{};
    }
    std::array<uint8_t,4> encodedPageTable(int x,int y,int layer) const {
        return ready()?atlas_.encodedPageTable(x,y,layer):std::array<uint8_t,4>{};
    }
    VirtualTextureFileStats stats() const;
    std::string lastError() const { return atlas_.lastError(); }

private:
    friend VirtualTexturePrefetchDispatch prefetchVisibleVirtualPages(VirtualTextureFileStreamer&, VirtualTexturePrefetchPlanner&,
                                                                      const std::vector<VirtualTextureVisibleRegion>&);
    TextureStreams& streams() { return atlas_.streams_; }

    Device* device_ = nullptr;
    uint64_t resourceEpoch_ = 0;
    std::shared_ptr<const VirtualTexturePageValidator> pageValidator_;
    VirtualTextureStreamer atlas_;
};

} // namespace nemi::gfx

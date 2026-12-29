// Nemi portable physical virtual-texture page streaming coordinator.
// Composes the existing CPU page cache, RGBA8Array page table, and owned
// frame-budgeted GPU upload queue. No GPU feedback or disk IO worker here.
// The code is engine/fledge/page_stream.fdg.
#pragma once

#include "engine/gfx/TextureStreaming.h"
#include "engine/gfx/VirtualTexturePhysicalMips.h"
#include "engine/gfx/VirtualTexturePageTable.h"

#include <array>
#include <functional>
#include <string>
#include <vector>

namespace nemi::gfx {

struct VirtualTextureStreamConfig {
    int tilesX = 0, tilesY = 0;
    int mipLevels = 0, virtualLayers = 1;
    int physicalPages = 0;
    int physicalPageSize = 128; // including caller-provided edge gutters
    int physicalMipLevels = 1; // opt-in complete mip chain per physical array slice
    bool indexedMipTable = false; // opt-in per-virtual-mip page-table array layers
    PixelFormat physicalFormat = PixelFormat::RGBA8;
    size_t pageTableBytesPerFlush = size_t(4) << 20;
};

// Memory bounded by physicalPages * pageSize^2 * bytesPerPixel, NOT
// by the logical virtual texture's full virtual resolution.
class VirtualTextureStreamer {
public:
    using CompletionFn = std::function<void(VirtualPageKey key, bool ok)>;
    explicit VirtualTextureStreamer(Device& device,
                                    TextureStreamConfig budget = {})
        : streams_(&device, budget) {}
    ~VirtualTextureStreamer() { shutdown(); }
    VirtualTextureStreamer(const VirtualTextureStreamer&) = delete;
    VirtualTextureStreamer& operator=(const VirtualTextureStreamer&) = delete;

    bool initialize(VirtualTextureStreamConfig cfg);

    // Atomic *publication* across every authored mip of a physical page.
    // View memory is snapshotted immediately by TextureStreamQueue::enqueue.
    // The first returned ticket identifies the entire mip batch for cancel().
    // No physical slice becomes sampleable until all its subresources succeed.
    TextureUploadTicket stageMipChain(VirtualPageKey key, const std::vector<VirtualTextureMipView>& levels, bool pin = false);

    // Compatibility API: existing one-mip pages work without changes.
    // With physicalMipLevels>1 the supplied *guttered* RGBA8 physical page
    // gets a complete alpha-correct CPU mip chain before enqueue. For authored
    // mips use stageMipChain() directly instead.
    TextureUploadTicket stage(VirtualPageKey key, const void* packed, size_t bytes, bool pin = false);

    // Returns submitted subresource GPU transfers, not complete pages.
    // Exactly one page event is published only after *every* mip succeeds.
    size_t drain(const CompletionFn& onCompletion = {});

    // Cancels every as-yet-unsubmitted mip in the batch. Earlier updates
    // completed on the device thread but have not been published in the table.
    bool cancel(TextureUploadTicket rootTicket);

    // Does not reclaim GPU memory per page; whole physical atlas has fixed
    // storage. LRU reuses slices. Explicit eviction makes a key invalid in
    // the GPU page table before that slice becomes reusable.
    bool evict(VirtualPageKey key) { return ready() && mark(key, 3); }
    bool pin(VirtualPageKey key, bool pinned = true) { return mark(key, pinned ? 1 : 2); }
    bool touch(VirtualPageKey key) { return mark(key, 0); }
    VirtualPageAllocation resolve(VirtualPageKey key) const {
        return ready() ? streams_.resolve(key, true) : VirtualPageAllocation{};
    }
    // Exact resident page lookup without the coarser fallback. The
    // disk-backed coordinator must still request missing detail pages,
    // even when an ancestor makes the virtual sample temporarily valid.
    VirtualPageAllocation resolveExact(VirtualPageKey key) const {
        return ready() ? streams_.resolve(key, false) : VirtualPageAllocation{};
    }
    std::array<uint8_t, 4> encodedPageTable(int x, int y, int layer) const { return encodedPageTableForMip(x, y, layer, 0); }
    std::array<uint8_t, 4> encodedPageTableForMip(int x, int y, int layer, int mip) const {
        const VirtualTextureStreamConfig& c = config_;
        const int selectors = c.indexedMipTable ? c.mipLevels : 1;
        if (x < 0 || y < 0 || layer < 0 || mip < 0 || x >= c.tilesX || y >= c.tilesY || layer >= c.virtualLayers || mip >= selectors) return {};
        const uint32_t v = streams_.cell((size_t(layer * selectors + mip) * size_t(c.tilesY) + size_t(y)) * size_t(c.tilesX) + size_t(x));
        return {uint8_t(v), uint8_t(v >> 8), uint8_t(v >> 16), uint8_t(v >> 24)};
    }
    TextureHandle physicalAtlas() const {
        return ready() ? streams_.atlas() : TextureHandle{};
    }
    TextureHandle pageTableTexture() const {
        // With indexedMipTable, this handle contains virtualLayers*mipLevels
        // table slices; legacy shader bindings MUST use the mip=0 slice offset.
        return ready() && !config_.indexedMipTable ? streams_.table() : TextureHandle{};
    }
    TextureHandle indexedMipPageTableTexture() const {
        return ready() && config_.indexedMipTable ? streams_.table() : TextureHandle{};
    }
    int indexedMipTableLevels() const {
        return ready() && config_.indexedMipTable ? config_.mipLevels : 0;
    }
    VirtualPageStats pageStats() const { return streams_.pages(); }
    TextureStreamStats streamStats() const { return streams_.stats(true); }
    // Includes the direct RHI page table allocation which is not owned by
    // TextureStreamQueue::stats().gpuAllocatedBytes. Estimates exclude driver
    // padding/alignment, sparse allocation and transient uploads.
    size_t estimatedGpuAllocatedBytes() const;
    bool ready() const { return streams_.atlasReady(); }
    const std::string& lastError() const { return streams_.error; }
    const VirtualTextureStreamConfig& configuration() const { return config_; }
    void shutdown();

private:
    friend class VirtualTextureFileStreamer;   // the pages of its files go into the same object
    bool mark(VirtualPageKey key, int what);
    static void fill(int64_t* row, const VirtualTextureStreamConfig& cfg);

    mutable TextureStreams streams_;
    VirtualTextureStreamConfig config_;
};

} // namespace nemi::gfx

// Nemi virtual texture CPU page cache.
// Physical storage is a user-created Texture2DArray atlas: each slice is one
// fixed-size page. The cache owns *mapping only*, never GPU texture storage.
// Upload through TextureStreamQueue (arrayLayer = physicalSlice). Pending
// pages cannot be evicted; a stale async completion cannot publish a new page.
#pragma once

#include "Gfx.h"
#include <array>
#include <cstdint>
#include <tuple>
#include <vector>

namespace nemi::gfx {

struct VirtualPageKey {
    int mip = -1, x = -1, y = -1, layer = -1;
    bool operator==(const VirtualPageKey&) const = default;
    bool operator<(const VirtualPageKey& other) const {
        return std::tie(mip, layer, y, x) <
               std::tie(other.mip, other.layer, other.y, other.x);
    }
};
struct VirtualPageAllocation {
    int physicalSlice = -1;
    uint64_t generation = 0;
    bool ready = false;
    bool needsUpload = false;
    bool valid() const { return physicalSlice >= 0 && generation != 0; }
};
struct VirtualPageStats {
    size_t capacity = 0, resident = 0, pending = 0, pinned = 0, free = 0;
    uint64_t evictions = 0;
};

class VirtualTexturePageCache {
public:
    // virtualTilesX/Y count pages at mip 0, not pixels. Physical slots are
    // array layers; choose a value accepted by Device::createTexture.
    bool initialize(int virtualTilesX, int virtualTilesY, int mipLevels,
                    int virtualLayers, int physicalSlots);

    // Build the compatible physical atlas descriptor. It allocates only the
    // 2DArray storage; shader page-table indirection is a separate consumer.
    TextureDesc atlasDescriptor(int pageSize, PixelFormat format) const {
        TextureDesc d;
        if (!slots_.empty() && pageSize > 0) {
            d.width = pageSize;
            d.height = pageSize;
            d.dimension = TextureDimension::Texture2DArray;
            d.arrayLayers = int(slots_.size());
            d.mipLevels = 1;
            d.format = format;
            d.filter = Filter::Linear;
        }
        return d;
    }

    // An in-flight page already has an upload owner: a repeated reserve gives
    // its slot without needsUpload. Eviction takes the page used longest ago.
    VirtualPageAllocation reserve(VirtualPageKey key, bool pin = false);

    // Publish only once the corresponding GPU upload actually succeeded.
    // A failed upload retires the page and makes its slice reusable.
    bool complete(VirtualPageKey key, VirtualPageAllocation allocation, bool ok);

    // Call ONLY after canceling the corresponding pending GPU upload; never
    // reuse an in-flight physical page slice that can still receive writes.
    bool abandon(VirtualPageKey key, VirtualPageAllocation allocation) {
        return complete(key, allocation, false);
    }

    bool touch(VirtualPageKey key);
    bool pin(VirtualPageKey key, bool pinned = true);
    bool evict(VirtualPageKey key);
    VirtualPageAllocation resolve(VirtualPageKey key) const;

    // Sample an available coarser ancestor from the SAME virtual layer.
    // Return invalid when no resident parent or pinned fallback exists;
    // the application must use an explicit fallback material in that case.
    VirtualPageAllocation resolveWithCoarseFallback(VirtualPageKey key) const;

    int baseTilesX() const { return int(head_[0]); }
    int baseTilesY() const { return int(head_[1]); }
    int mipLevels() const { return int(head_[2]); }
    int virtualLayers() const { return int(head_[3]); }
    uint64_t mappingRevision() const { return uint64_t(head_[7]); }

    // Bounded change-log for incremental page table refresh. Returns false
    // when the caller's revision fell out of history or the work cap was
    // exceeded; consumers MUST perform a full table rebuild then.
    bool mappingChangesSince(uint64_t revision,
                             std::vector<VirtualPageKey>& output,
                             size_t maxKeys=128) const;

    VirtualPageStats stats() const;

    // Clear page maps but NEVER recycle logical generation IDs. A completion
    // from an earlier atlas cannot publish a page in the new atlas.
    void clear();

private:
    friend class VirtualTexturePageTable;
    friend struct VirtualTexturePageMemory; // engine/render/fledge/Shadows.cpp: the pages of shadow maps
    // The memory of engine/fledge/virtual_pages.fdg, which has the code.
    struct Slot {
        int64_t key = -1, generation = 0, lastUsed = 0;
        bool ready = false, pinned = false;
    };
    struct Memory;
    bool mark(VirtualPageKey key, int what);

    std::array<int64_t, 9> head_{}; // tiles x y, mips, layers, clock, generation, evictions, revision, oldest known change
    std::vector<Slot> slots_;
    std::vector<int32_t> index_;    // places of the keys
    std::vector<int64_t> changes_;
};

} // namespace nemi::gfx

#pragma once
// The object behind the classes that stream textures: engine/fledge/stream_object.fdg. For those headers only.
#include "engine/gfx/VirtualTexturePages.h"
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <vector>

struct Sent;   // of the generated header

namespace nemi::gfx {

struct VirtualTextureVisibleRegion;

struct TextureStreamConfig {
    size_t gpuBudgetBytes = size_t(512) << 20;
    size_t stagingBudgetBytes = size_t(64) << 20;
    size_t uploadBytesPerFrame = size_t(8) << 20;
    size_t uploadsPerFrame = 64;
};
struct TextureStreamStats {
    uint64_t gpuAllocatedBytes = 0;
    uint64_t stagedBytes = 0;
    uint64_t pendingUploads = 0;
    uint64_t liveResources = 0;
    uint64_t completedUploads = 0;
    uint64_t failedUploads = 0;
    uint64_t cancelledUploads = 0;
};
static_assert(sizeof(TextureStreamStats) == 7 * sizeof(int64_t));   // texture_stream.fdg writes them

class TextureStreams {
public:
    // Without a device only for the reading of files.
    TextureStreams(Device* device, const TextureStreamConfig& limits);
    ~TextureStreams();
    TextureStreams(const TextureStreams&) = delete;
    TextureStreams& operator=(const TextureStreams&) = delete;

    int64_t call(int op, int64_t a = 0, int64_t b = 0, const void* p = nullptr);
    // For the operations that take no memory: see _call of stream_object.fdg.
    int64_t quick(int op, int64_t a = 0, int64_t b = 0, const void* p = nullptr);
    // A call that can fail: 0 and `error`.
    int64_t ask(int op, int64_t a = 0, int64_t b = 0, const void* p = nullptr) {
        const int64_t r = call(op, a, b, p);
        if (r) error.clear();
        return r;
    }
    int64_t* row = nullptr;          // numbers of a call
    std::string error;               // of the last call that can fail
    std::function<bool(int64_t key, std::span<const uint8_t>)> accepts;

    bool atlasReady() const { return seen_[0]; }
    bool loaderOn() const { return seen_[1]; }
    TextureHandle atlas() const { return {uint32_t(seen_[2])}; }
    TextureHandle table() const { return {uint32_t(seen_[3])}; }
    VirtualPageAllocation resolve(VirtualPageKey key, bool orCoarser) const;
    uint32_t cell(size_t i) const { return i < cellCount_ ? cells_[i] : 0; }   // of the table
    VirtualPageStats pages() const;
    const TextureStreamStats& stats(bool ofAtlas) const { return *reinterpret_cast<const TextureStreamStats*>(ofAtlas ? atlas_ : total_); }
    const ::Sent* sent() const;   // how the parts of the last drain ended
    int64_t ring() const { return total_[7]; }   // its bytes

    // The places of the textures; -1 for an id that is unknown.
    int64_t place(uint64_t id) const {
        const int64_t at = int64_t(id & 0xFFFFF);
        return id && at < places_ && uint64_t(names_[2 * at]) == id ? at : -1;
    }
    TextureHandle texture(uint64_t id) const {
        const int64_t at = place(id);
        return {at < 0 ? 0u : uint32_t(names_[2 * at + 1])};
    }
    bool failed(uint64_t id) const {
        const int64_t at = place(id);
        return at < 0 || names_[2 * at + 1] >> 32;
    }
    int64_t top(uint64_t id) const {   // as texture_levels.fdg has it, 0 for an id that is unknown
        const int64_t at = place(id);
        return at < 0 ? 0x10000 : tops_[at];
    }

    std::span<const VirtualTextureVisibleRegion> regions;   // for LOADER_SEE, and the tickets that it gave
    std::vector<int64_t> tickets;

    // One thread that reads files. False and `error` if there is none.
    bool startReader(std::string directory, size_t pageBytes);
    void stopReader();

private:
    struct Reader;
    struct Self;
    std::unique_ptr<Self> self_;
    std::unique_ptr<Reader> reader_;
    const int64_t* seen_ = nullptr;
    const int64_t *total_ = nullptr, *names_ = nullptr, *tops_ = nullptr, *atlas_ = nullptr;
    int64_t places_ = 0;
    const uint32_t* cells_ = nullptr;
    size_t cellCount_ = 0;
};

int64_t virtualPageNumber(VirtualPageKey key);   // as virtual_pages.fdg has it; -1 for what cannot be a page
VirtualPageKey virtualPageKey(int64_t number);

} // namespace nemi::gfx

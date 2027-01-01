// Nemi bounded asynchronous virtual texture disk-page source.
// A single I/O worker reads immutable packed RGBA8 page files. The render
// thread polls ready results and submits them to VirtualTextureStreamer.
// No GPU calls, Editor state, ECS authority, or background renderer work here.
// Its thread only reads files; who asked for what is in engine/fledge/page_files.fdg, on the render thread.
#pragma once
#include "engine/gfx/fledge/TextureStreams.h"
#include <cstdint>
#include <filesystem>
#include <limits>
#include <string>
#include <vector>

namespace nemi::gfx {

struct VirtualDiskPageTicket {
    uint64_t id = 0;
    bool valid() const { return id != 0; }
    bool operator==(const VirtualDiskPageTicket&) const = default;
};

struct VirtualDiskPageConfig {
    std::filesystem::path assetRoot;
    int tilesX = 0, tilesY = 0, mipLevels = 0, virtualLayers = 1;
    int pageSize = 128; // including gutters; packed RGBA8, bytes=pageSize^2*4
    size_t maxOutstanding = 128;
    size_t maxReadyBytes = size_t(16) << 20;
};

struct VirtualDiskPageResult {
    VirtualDiskPageTicket ticket;
    VirtualPageKey key;
    std::vector<uint8_t> rgba; // exactly pageSize*pageSize*4 bytes on success
    std::string error;
    bool success() const { return error.empty() && !rgba.empty(); }
};

struct VirtualDiskPageStats {
    size_t queued = 0, active = 0, ready = 0;
    size_t readyBytes = 0, outstanding = 0;
    uint64_t delivered = 0, failed = 0, cancelled = 0;
};

// Request a page using an indexed layout under an application-selected trusted
// asset directory: m<MIP>/l<LAYER>/x<X>_y<Y>.rgba. All path components are
// integer values validated against configured virtual texture dimensions;
// untrusted callers cannot inject a relative filename such as "../../".
// App must create this asset layout at build/import time.
class VirtualTextureDiskQueue {
public:
    VirtualTextureDiskQueue() : streams_(nullptr, {}) {}
    ~VirtualTextureDiskQueue() { shutdown(); }
    VirtualTextureDiskQueue(const VirtualTextureDiskQueue&) = delete;
    VirtualTextureDiskQueue& operator=(const VirtualTextureDiskQueue&) = delete;
    VirtualTextureDiskQueue(VirtualTextureDiskQueue&&) = delete;
    VirtualTextureDiskQueue& operator=(VirtualTextureDiskQueue&&) = delete;

    bool start(VirtualDiskPageConfig config);

    static std::filesystem::path relativePath(VirtualPageKey key);

    // Returns the same ticket for an already-queued/active/ready page.
    // Consumers requesting the same page must coordinate that ticket: one
    // cancellation cancels the shared request for all consumers.
    VirtualDiskPageTicket request(VirtualPageKey key);

    // Cancels queued, in-flight, or already-completed-but-not-polled work.
    // An in-flight blocking file read may finish; its stale result is dropped
    // at the worker's final ticket check, never published to the render thread.
    bool cancel(VirtualDiskPageTicket ticket);

    // Poll only on the render thread. Each result is moved out of the bounded
    // ready buffer; the caller owns its bytes and can pass them to
    // VirtualTextureStreamer::stage(key,rgba.data(),rgba.size()).
    // A budget smaller than one ready page leaves that page in the queue.
    size_t takeReady(std::vector<VirtualDiskPageResult>& out, size_t maxBytes = std::numeric_limits<size_t>::max(), size_t maxResults = 64);
    VirtualDiskPageStats stats() const;
    std::string lastError() const { return streams_.error; }
    size_t pageBytes() const { return pageBytes_; }

    // Blocks until any in-flight filesystem read finishes; no callbacks run.
    // Safe to call before releasing VirtualTextureStreamer / GPU resources.
    void shutdown();

private:
    mutable TextureStreams streams_;
    size_t pageBytes_ = 0;
};

} // namespace nemi::gfx

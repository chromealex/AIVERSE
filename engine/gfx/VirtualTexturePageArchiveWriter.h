// Nemi virtual-texture RGBA8 page archive writer (runtime/offline), in Fledge: engine/fledge/page_store.fdg.
// Creates the SAME m<MIP>/l<LAYER>/x<X>_y<Y>.rgba layout as the Python
// tools/virtual_texture_pack.py and gfx::VirtualTextureDiskQueue.
// Game-independent. No GPU calls. Call on a job worker with immutable
// source images, then initialize the disk streamer on the render thread.
// Archives are versioned and atomically published: never mutate an archive
// while another worker/streamer is reading it.
#pragma once

#include "VirtualTextureFileStreamer.h"
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <span>
#include <string>

namespace nemi::gfx {

struct VirtualTextureArchiveLayer {
    int width = 0;
    int height = 0;
    std::span<const uint8_t> rgba; // top-left rows, tightly packed RGBA8
};
struct VirtualTextureArchivePackConfig {
    int pageSize = 128;  // including gutters
    int gutter = 2;
    // Optional per-axis address mode for source mips and physical gutters.
    // ClampToBorder is unavailable in the current virtual page-table shader.
    SamplerAddressMode addressU = SamplerAddressMode::ClampToEdge;
    SamplerAddressMode addressV = SamplerAddressMode::ClampToEdge;
    size_t maxSourceBytes = size_t(64) << 20;
    size_t maxArchiveBytes = size_t(512) << 20;
    size_t maxPages = 262144;
};
struct VirtualTextureArchiveVersion {
    std::filesystem::path directory;
    uint64_t revision = 0;
    uint64_t contentHash = 0;
    int width = 0, height = 0;
    int baseTilesX = 0, baseTilesY = 0;
    int mipLevels = 0, virtualLayers = 0;
    int pageSize = 0, gutter = 0;
    // Immutable shader sampling policy; part of revision identity.
    SamplerAddressMode addressU = SamplerAddressMode::ClampToEdge;
    SamplerAddressMode addressV = SamplerAddressMode::ClampToEdge;
    size_t pageCount = 0, archiveBytes = 0;
    bool valid() const {
        return !directory.empty() && width > 0 && height > 0 &&
               baseTilesX > 0 && baseTilesY > 0 && mipLevels > 0 &&
               virtualLayers > 0 && pageSize > 0 &&
               addressU <= SamplerAddressMode::MirrorRepeat &&
               addressV <= SamplerAddressMode::MirrorRepeat;
    }
    VirtualDiskPageConfig diskConfig(size_t outstanding = 128,
                                     size_t readyBytes = size_t(16)<<20) const {
        VirtualDiskPageConfig result;
        result.assetRoot = directory;
        result.tilesX = baseTilesX;
        result.tilesY = baseTilesY;
        result.mipLevels = mipLevels;
        result.virtualLayers = virtualLayers;
        result.pageSize = pageSize;
        result.maxOutstanding = outstanding;
        result.maxReadyBytes = readyBytes;
        return result;
    }
    VirtualTextureStreamConfig streamConfig(int physicalPages = 128,
                                            bool indexedMipTable = false,
                                            int physicalMipLevels = 1) const {
        VirtualTextureStreamConfig result;
        result.tilesX = baseTilesX;
        result.tilesY = baseTilesY;
        result.mipLevels = mipLevels;
        result.virtualLayers = virtualLayers;
        result.physicalPageSize = pageSize;
        result.physicalPages = physicalPages;
        result.physicalFormat = PixelFormat::RGBA8;
        result.indexedMipTable = indexedMipTable;
        result.physicalMipLevels = physicalMipLevels;
        return result;
    }
};

class VirtualTexturePageArchiveWriter {
public:
    // Write into versionsRoot/v<revision>-<hash> and return its metadata.
    // If exactly the same immutable revision was already packed, return it
    // without rewriting. A revision with a different hash gets a new path.
    // Failures leave the previous versions untouched and delete staging.
    static bool pack(const std::filesystem::path& versionsRoot,
                     uint64_t revision,
                     std::span<const VirtualTextureArchiveLayer> layers,
                     const VirtualTextureArchivePackConfig& cfg,
                     VirtualTextureArchiveVersion& out,
                     std::string& error);
};

} // namespace nemi::gfx

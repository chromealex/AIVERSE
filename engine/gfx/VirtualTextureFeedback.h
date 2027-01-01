// Nemi virtual texture feedback color-buffer contract.
// A separate app shader writes lossless packed IDs into an RGBA8 UNORM
// offscreen target; Device::readTextureAsync returns the pixels later.
// CPU-only decoding is game-independent and never calls gfx::Device.
#pragma once

#include "VirtualTexturePrefetch.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <string>
#include <vector>

namespace nemi::gfx {

// Fixed 32-bit feedback ID layout: bit 31 valid, bits 0..10 x,
// 11..21 y, 22..26 mip, 27..30 virtual layer. Supports at most
// 2048x2048 base tiles, 16 virtual layers and 31 mip levels.
struct VirtualTextureFeedbackConfig {
    int tilesX = 0, tilesY = 0, mipLevels = 0, virtualLayers = 1;
    size_t maxReadbackPixels = size_t(4) << 20;
    size_t maxUniquePages = 4096;
    size_t maxVisibleRegions = 256;
};
struct VirtualTextureFeedbackStats {
    size_t sampledPixels = 0;
    size_t invalidIds = 0;
    size_t uniquePages = 0;
    size_t omittedUniquePages = 0;
    size_t outputRegions = 0;
    size_t omittedRegions = 0;
};

// Zero marks an unused fragment: initialize the feedback target to RGBA(0).
// Clear blend, MSAA, color grading, sRGB, dithering, and postprocessing.
inline uint32_t encodeVirtualTextureFeedback(VirtualPageKey k) {
    if (k.x < 0 || k.x >= 2048 || k.y < 0 || k.y >= 2048 ||
        k.mip < 0 || k.mip >= 31 || k.layer < 0 || k.layer >= 16)
        return 0;
    return 0x80000000u | uint32_t(k.x) | (uint32_t(k.y)<<11) |
           (uint32_t(k.mip)<<22) | (uint32_t(k.layer)<<27);
}
inline VirtualPageKey decodeVirtualTextureFeedbackId(uint32_t word) {
    if ((word & 0x80000000u) == 0) return {};
    return {int((word>>22)&31u),int(word&2047u),
            int((word>>11)&2047u),int((word>>27)&15u)};
}

class VirtualTextureFeedbackDecoder {
public:
    bool initialize(VirtualTextureFeedbackConfig config) {
        reset();
        if (config.tilesX < 1 || config.tilesY < 1 ||
            config.tilesX > 2048 || config.tilesY > 2048 ||
            config.mipLevels < 1 || config.mipLevels > 31 ||
            config.virtualLayers < 1 || config.virtualLayers > 16 ||
            config.maxReadbackPixels < 1 ||
            config.maxReadbackPixels > (size_t(16) << 20) ||
            config.maxUniquePages < 1 || config.maxUniquePages > 65536 ||
            config.maxVisibleRegions < 1 ||
            config.maxVisibleRegions > config.maxUniquePages)
            return false;
        config_ = config;
        ready_ = true;
        return true;
    }
    void reset() { ready_=false;config_={};stats_={}; }
    bool ready() const {return ready_;}
    const VirtualTextureFeedbackStats& stats() const {return stats_;}

    // Convert an accepted (asynchronous) RHI color readback into per-page
    // visible regions for VirtualTexturePrefetchPlanner. Each unique page's
    // pixel frequency becomes its stable priority. The next step is:
    // prefetchVisibleVirtualPages(streamer,planner,regions).
    bool decode(const TextureReadbackResult& image,
                std::vector<VirtualTextureVisibleRegion>& out,
                std::string& error);
private:
    bool ready_=false;
    VirtualTextureFeedbackConfig config_;
    VirtualTextureFeedbackStats stats_;
};

// Match the shader page selection for material/terrain feedback. UVs are
// normalized, with the upper edge clamped to the last valid page. Reject
// invalid topology/coordinates rather than aliasing a different page.
VirtualPageKey virtualTextureFeedbackPageAtUV(
    double u, double v, int mip, int layer, int tilesX, int tilesY,
    SamplerAddressMode addressU, SamplerAddressMode addressV);
// Legacy normalized-only API intentionally keeps rejecting out-of-range UVs.
inline VirtualPageKey virtualTextureFeedbackPageAtUV(
    double u, double v, int mip, int layer, int tilesX, int tilesY) {
    if (!std::isfinite(u) || !std::isfinite(v) ||
        u < 0 || u > 1 || v < 0 || v > 1) return {};
    return virtualTextureFeedbackPageAtUV(u,v,mip,layer,tilesX,tilesY,
        SamplerAddressMode::ClampToEdge,SamplerAddressMode::ClampToEdge);
}

// The shaders have the same in engine/render/shaders/page_feedback.fdg.

} // namespace nemi::gfx

// Nemi physical virtual-page mip generation. Pure CPU, no RHI or game coupling.
// RGBA8 mipmaps are downsampled in premultiplied-alpha linear light to avoid
// dark fringes and sRGB gamma artifacts. The input page already includes gutters;
// consumers must ensure gutter texels correspond to neighbor/edge content.
#pragma once
#include "Gfx.h"
#include <cstddef>
#include <cstdint>
#include <vector>

namespace nemi::gfx {
struct VirtualTextureMipView {
    const void* data = nullptr;
    size_t bytes = 0;
};
struct VirtualTextureMipLevel {
    int width = 0, height = 0;
    std::vector<uint8_t> rgba;
};

// Bytes of a complete chain, 0 for a size or a number of levels that cannot be.
size_t virtualTexturePhysicalMipChainBytes(int side, int mipLevels);

bool buildVirtualTexturePhysicalMips(const void* base, size_t baseBytes, int physicalPageSize, int levels, bool srgb,
                                     std::vector<VirtualTextureMipLevel>& output);
} // namespace nemi::gfx

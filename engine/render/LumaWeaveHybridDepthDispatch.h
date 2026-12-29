#pragma once
#include "../gfx/Gfx.h"
#include <cstdint>
namespace nemi::render::hybrid {
// Caller owns textures and pipelines, and invokes outside a render pass.
// Separate source/destination levels avoid read/write aliasing.
bool dispatchDepthLevel(gfx::Device& dev, gfx::ComputeHandle pipeline,
    gfx::TextureHandle source, gfx::TextureHandle destination,
    uint32_t width, uint32_t height, bool reversedZ, bool reduce, uint32_t shift=1);   // engine/fledge/mixed_screen.fdg
}

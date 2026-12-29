#pragma once
// Renderer-owned RHI resource lower-bound accounting. Read-only: never maps,
// reads back, synchronizes, retires, or releases a GPU resource.
// Each owner submits only resources it allocates, never borrowed assets.
#include "engine/gfx/Gfx.h"
#include <cstdint>
#include <vector>

namespace nemi::render {
struct GpuOwnedMemoryStats {
    uint64_t textureKnownBytes = 0;
    uint64_t bufferKnownBytes = 0;
    size_t textures = 0, buffers = 0;
    size_t unknownTextures = 0, unknownBuffers = 0;
    size_t multiVersionBuffers = 0;
    uint64_t knownBytes() const;
};

// Collects the ids; engine/fledge/gpu_owned.fdg asks the device about each once.
class GpuOwnedMemoryCounter {
public:
    explicit GpuOwnedMemoryCounter(const gfx::Device& device) : device_(device) {}
    void texture(gfx::TextureHandle h) { if (h.valid()) textures_.push_back(int32_t(h.id)); }
    void buffer(gfx::BufferHandle h) { if (h.valid()) buffers_.push_back(int32_t(h.id)); }
    GpuOwnedMemoryStats stats() const;
    // At most the largest number.
    static uint64_t saturatingAdd(uint64_t a, uint64_t b);

private:
    const gfx::Device& device_;
    std::vector<int32_t> textures_, buffers_;
};
} // namespace nemi::render

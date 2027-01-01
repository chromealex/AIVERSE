#pragma once
#include "GpuSceneDrawCommands.h"
#include "../gfx/metal/MetalIndirectInstances.h"
#include <array>
#include <cstddef>
#include <span>

namespace nemi::render {

// One owner can require two indirect commands (near and far). Each bit
// represents an offset from slot. Replay only the slots that actually used
// the partition. A failed submission retries the same unpartitioned command,
// retaining its GPU-generated LOD mask. Never submit a successful slot twice.
struct GpuOcclusionSpan {
    static constexpr uint32_t batchMask=UINT32_MAX,batchSize=32,orderedMask=UINT32_MAX-1;
    uint32_t item=0, slot=0, mask=1;
    struct Result { uint32_t issued=0, partitioned=0; };
    template<class Draw>
    Result submit(gfx::BufferHandle partition, gfx::BufferHandle original, Draw draw) const {
        Result result{};
        for (uint32_t n=0;n<2;++n) {
            const uint32_t bit=1u<<n;
            if (!(mask&bit)) continue;
            const size_t offset=(size_t(slot)+n)*sizeof(gfx::DrawIndexedIndirectCommand);
            if (partition.valid() && draw(partition,offset)) result.partitioned|=bit;
            else if (!original.valid() || !draw(original,offset)) continue;
            result.issued|=bit;
        }
        return result;
    }
    static uint32_t count(uint32_t mask) { return (mask&1u)+((mask>>1)&1u); }
};

// Draws hidden behind others, in two passes: engine/fledge/draw_hiding.fdg.
class GpuTwoPassOcclusion {
    static_assert(offsetof(GpuPrimitiveDrawRecord, boundsMin) == 64);
    static_assert(offsetof(GpuPrimitiveDrawRecord, boundsMax) == 80);
    static_assert(sizeof(GpuPrimitiveDrawRecord) == 176);
    static_assert(sizeof(gfx::DrawIndexedIndirectCommand) == 20);
    std::array<int64_t, 12> row_{};
    std::array<int64_t, 18> levels_{};
    std::array<int64_t, 97> waiting_{};
    std::array<float, 32> cameras_{};

public:
    static uint32_t packable(size_t count);
    bool packed(uint32_t slot) const;
    bool drawPacked(gfx::Device& d, gfx::BufferHandle args, uint32_t slot) const;
    // The ordered queue completes earlier draws before the upload and the writes of the kernel.
    bool begin(gfx::Device& d, const GpuSceneDrawCommands& commands, size_t submission, size_t count, const mat4& vp, uint32_t width,
               uint32_t height, std::span<const float> instances = {});
    gfx::BufferHandle early() const;
    // Diagnostics (tests, Studio): the last partition's command buffers and their length. Read them only with
    // readBufferAsync after the frame; instances == 0 marks a command the depth test held back.
    struct Debug { gfx::BufferHandle early, late; uint32_t count = 0; uint64_t frame = 0; };
    Debug debug() const;
    // Build from the early opaque pass. If this fails, the list still contains
    // every postponed command, so the caller must still submit it.
    gfx::BufferHandle finish(gfx::Device& d, gfx::TextureHandle depth);
    GpuOwnedMemoryStats memory(const gfx::Device& d) const;
    void releaseAfterIdle(gfx::Device& d);
};
}

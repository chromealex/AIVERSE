// The living particles without gaps, packed on the GPU, with a draw of so many (engine/fledge/particle_draw.fdg). Only Metal draws with arguments
// that a kernel wrote; elsewhere, and if anything fails, all slots are drawn. Nothing is read back.
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include "../gfx/Gfx.h"
#include "SpectraFxGpuEvolution.h"

namespace nemi::fx {

// An order of slots in a picture, for the frame that made it. release() goes before the end of the device.
class SpectraFxGpuOrder {
public:
    static constexpr size_t kBufferedFrames = 3;
    SpectraFxGpuOrder() = default;
    SpectraFxGpuOrder(const SpectraFxGpuOrder&) = delete;
    SpectraFxGpuOrder& operator=(const SpectraFxGpuOrder&) = delete;

    bool preparedFor(const SpectraFxGpuEvolution& particles) const;
    bool ready() const { return row_[2] != 0; }
    uint32_t capacity() const { return uint32_t(row_[0]); }
    uint64_t nominalGpuBytes() const;
    const std::string& lastError() const { return error_; }
    void release();

protected:
    bool make(gfx::Device& device, uint32_t count, bool sorts, gfx::ComputeHandle shared);
    bool done(int code);
    uint32_t frame(int what) const; // of this one, 0 for none
    friend class SpectraFxGpuBillboardRenderer;
    gfx::Device* device_ = nullptr;
    std::array<int64_t, 19> row_{}; // an order of particle_draw.fdg
    std::string error_;
};

class SpectraFxGpuCompaction : public SpectraFxGpuOrder {
public:
    bool init(gfx::Device& device, uint32_t capacity, gfx::ComputeHandle sharedCompute = {}) { return make(device, capacity, false, sharedCompute); }
    // After a step, in a frame and outside of its passes.
    bool prepare(const SpectraFxGpuEvolution& particles);
    gfx::TextureHandle denseIndexTexture() const { return {frame(0)}; }
    gfx::BufferHandle indirectArguments() const { return {frame(2)}; }
};

} // namespace nemi::fx

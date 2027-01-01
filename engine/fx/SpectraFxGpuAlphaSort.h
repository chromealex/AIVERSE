// The slots of particles from far to near, sorted on the GPU of Metal for what is not added up (engine/fledge/particle_draw.fdg).
#pragma once
#include "SpectraFxGpuCompaction.h"

namespace nemi::fx {

class SpectraFxGpuAlphaSort : public SpectraFxGpuOrder {
public:
    static constexpr uint32_t kMaxParticles = 4096;
    bool init(gfx::Device& device, uint32_t count, gfx::ComputeHandle sharedCompute = {}) { return make(device, count, true, sharedCompute); }
    // After a step, in a frame and outside of its passes.
    bool prepare(const SpectraFxGpuEvolution& particles, render::float3 cameraEye, render::float3 cameraForward);
    gfx::TextureHandle sortedIndexTexture() const { return {frame(0)}; }
};

} // namespace nemi::fx

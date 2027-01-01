// Runs programs of particles on the graphics card without an emitter (engine/fledge/program_alone.fdg; the kernel is `run_alone` of
// engine/compute/shaders/emitter_code.fdg). The caller has the buffer of particles, 64 bytes each, and calls before the pass that draws them.
#pragma once
#include "SpectraGpuProgram.h"
#include "SpectraGpuSourceParameters.h"
#include "engine/gfx/Gfx.h"
#include <string>

namespace nemi::spectra::gpu_program {

class VmPass final {
public:
    VmPass() = default;
    ~VmPass() { shutdown(); }
    VmPass(const VmPass&) = delete;
    VmPass& operator=(const VmPass&) = delete;
    bool init(gfx::Device* device, const Payload& program, uint32_t maxParticleSlots = 4096);
    // All particles have the same values.
    bool dispatch(gfx::BufferHandle particleStates, uint32_t particleCount, program::Stage stage, float dt, const std::array<float, 8>& values);
    // Each has those of its source; its place there is its place in the buffer.
    bool dispatchSources(gfx::BufferHandle particleStates, uint32_t particleCount, program::Stage stage, float dt, const SourceParameters& sources);
    bool ready() const { return device_ && kept_[0] && kept_[1] && kept_[2] && kept_[3]; }
    const std::string& reason() const { return reason_; }
    // How many expressions went wrong is counted on the card; that it was told to run says nothing about it.
    gfx::BufferHandle errorCounter() const { return {uint32_t(kept_[2])}; }
    // For tests, between frames. Not read is not none.
    bool readErrors(uint32_t& count);
    void shutdown();

private:
    bool run(gfx::BufferHandle states, uint32_t count, program::Stage stage, float dt, const std::array<float, 8>& values, const SourceParameters* sources);
    gfx::Device* device_ = nullptr;
    std::array<int32_t, 6> kept_{}; // the row of a pass
    std::vector<ParticleParams> told_;
    std::string reason_;
};

} // namespace nemi::spectra::gpu_program

// Places of particles on the graphics card and the values of their sources (engine/fledge/program_alone.fdg). For each particle: acquire, write
// it into the buffer, let the program of its birth run, then those of each step, release when the card is done with it.
#pragma once
#include "SpectraGpuSourceParameters.h"

namespace nemi::spectra::gpu_program {

struct ParticleId {
    uint32_t slot = ~0u;
    uint32_t generation = 0;
    bool valid() const { return generation != 0 && slot != ~0u; }
};

class ParticleSlots final {
public:
    explicit ParticleSlots(uint32_t sourceCapacity = 256, uint32_t particleCapacity = 4096);
    SourceParameters& parameters() { return parameters_; }
    const SourceParameters& parameters() const { return parameters_; }
    ParticleId acquire(SourceId source);
    bool alive(ParticleId id) const;
    bool needsSpawn(ParticleId id) const;
    // Only notes that the commands were given.
    bool markSpawnSubmitted(ParticleId id);
    bool release(ParticleId id);
    uint32_t activeCount() const { return uint32_t(counts_[1]); }
    uint32_t physicalPrefix() const { return uint32_t(counts_[2]); }
    uint32_t capacity() const { return uint32_t(free_.size()); }

private:
    SourceParameters parameters_;
    std::vector<uint32_t> places_;
    std::vector<int32_t> free_;
    std::array<int32_t, 3> counts_{};
};

} // namespace nemi::spectra::gpu_program

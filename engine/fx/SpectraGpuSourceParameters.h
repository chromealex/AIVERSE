// Sources of particles and the values that each particle got at its birth, as programs on the graphics card read them
// (engine/fledge/program_alone.fdg). Presentation only.
#pragma once
#include "SpectraParticleProgram.h"
#include <array>
#include <cstdint>
#include <vector>

namespace nemi::spectra::gpu_program {

struct alignas(16) ParticleParams {
    std::array<float, 8> values{};
    uint32_t sourceSlot = 0;
    uint32_t generation = 0;
    uint32_t active = 0;
    uint32_t reserved = 0; // 1: its birth was not told to the card
};
static_assert(sizeof(ParticleParams) == 48 && alignof(ParticleParams) == 16);

// A place and its generation, so that a name from before is never good again.
struct SourceId {
    uint32_t slot = ~0u;
    uint32_t generation = 0;
    bool valid() const { return generation != 0 && slot != ~0u; }
};

class SourceParameters final {
public:
    explicit SourceParameters(uint32_t sourceCapacity = 256, uint32_t particleCapacity = 4096)
        : sources_(sourceCapacity * size_t(kSource)), particles_(particleCapacity) {}
    SourceId create(const std::array<float, 8>& initial = {});
    bool contains(SourceId id) const;
    // Its particles live on with their values.
    bool retire(SourceId id);
    bool spawn(uint32_t particleSlot, SourceId id);
    // After the card was told of the birth; does not wait for it.
    bool acknowledgeSpawn(uint32_t particleSlot);
    bool kill(uint32_t particleSlot);
    bool set(SourceId id, uint32_t parameterSlot, float value, bool affectExisting = false);
    bool setAll(SourceId id, const std::array<float, 8>& values, bool affectExisting = false);
    const ParticleParams* particle(uint32_t slot) const { return slot < particles_.size() && particles_[slot].active ? &particles_[slot] : nullptr; }
    const std::array<float, 8>* values(SourceId id) const;
    const std::vector<ParticleParams>& particleBuffer() const { return particles_; }
    uint64_t revision() const { return uint64_t(changes_); }
    uint32_t particleCapacity() const { return uint32_t(particles_.size()); }
    uint32_t sourceCapacity() const { return uint32_t(sources_.size() / kSource); }
    void clearParticles();

private:
    friend class ParticleSlots;
    static constexpr uint32_t kSource = 10; // words of one
    std::vector<uint32_t> sources_;
    std::vector<ParticleParams> particles_;
    int64_t changes_ = 0;
};

} // namespace nemi::spectra::gpu_program

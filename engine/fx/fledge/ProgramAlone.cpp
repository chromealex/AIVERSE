// The C++ side of engine/fledge/program_alone.fdg.
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/emitter_code.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraGpuParticleSlots.h"
#include "engine/fx/SpectraGpuVmDispatch.h"

namespace nemi::spectra::gpu_program {
using namespace fledge::detail;

namespace {
fl_arr_u32 words(const std::vector<uint32_t>& v) { return {const_cast<uint32_t*>(v.data()), int64_t(v.size())}; }
fl_arr_u32 words(const std::vector<ParticleParams>& v) {
    return {reinterpret_cast<uint32_t*>(const_cast<ParticleParams*>(v.data())), int64_t(v.size() * sizeof(ParticleParams) / 4)};
}
template<size_t N> fl_arr_f32 eight(const std::array<float, N>& v) { return {const_cast<float*>(v.data()), int64_t(N)}; }
template<class V> fl_arr_int ints(V& v) { return {v.data(), int64_t(v.size())}; }
} // namespace

SourceId SourceParameters::create(const std::array<float, 8>& initial) {
    const SmallMemory memory;
    const int at = nemi_fdg_alone_create(words(sources_), words(particles_), {&changes_, 1}, eight(initial));
    return at < 0 ? SourceId{} : SourceId{uint32_t(at), sources_[size_t(at) * kSource + 8]};
}

bool SourceParameters::contains(SourceId id) const {
    const SmallMemory memory;
    return nemi_fdg_alone_is_source(words(sources_), id.slot, id.generation);
}

bool SourceParameters::retire(SourceId id) {
    const SmallMemory memory;
    return nemi_fdg_alone_retire(words(sources_), {&changes_, 1}, id.slot, id.generation);
}

bool SourceParameters::spawn(uint32_t particleSlot, SourceId id) {
    const SmallMemory memory;
    return nemi_fdg_alone_spawn(words(sources_), words(particles_), {&changes_, 1}, particleSlot, id.slot, id.generation);
}

bool SourceParameters::acknowledgeSpawn(uint32_t particleSlot) {
    const SmallMemory memory;
    return nemi_fdg_alone_born(words(particles_), {&changes_, 1}, particleSlot);
}

bool SourceParameters::kill(uint32_t particleSlot) {
    const SmallMemory memory;
    return nemi_fdg_alone_kill(words(particles_), {&changes_, 1}, particleSlot);
}

bool SourceParameters::set(SourceId id, uint32_t parameterSlot, float value, bool affectExisting) {
    const SmallMemory memory;
    return nemi_fdg_alone_set(words(sources_), words(particles_), {&changes_, 1}, id.slot, id.generation, parameterSlot, {&value, 1}, affectExisting);
}

bool SourceParameters::setAll(SourceId id, const std::array<float, 8>& values, bool affectExisting) {
    const SmallMemory memory;
    return nemi_fdg_alone_set(words(sources_), words(particles_), {&changes_, 1}, id.slot, id.generation, 0, eight(values), affectExisting);
}

const std::array<float, 8>* SourceParameters::values(SourceId id) const {
    return contains(id) ? reinterpret_cast<const std::array<float, 8>*>(&sources_[size_t(id.slot) * kSource]) : nullptr;
}

void SourceParameters::clearParticles() {
    const SmallMemory memory;
    nemi_fdg_alone_clear(words(particles_), {&changes_, 1});
}

ParticleSlots::ParticleSlots(uint32_t sourceCapacity, uint32_t particleCapacity)
    : parameters_(sourceCapacity, particleCapacity), places_(particleCapacity * size_t(2)), free_(particleCapacity) {
    const SmallMemory memory;
    nemi_fdg_alone_begin(words(places_), ints(free_), ints(counts_));
}

ParticleId ParticleSlots::acquire(SourceId source) {
    const SmallMemory memory;
    auto& p = parameters_;
    const int at = nemi_fdg_alone_acquire(words(places_), ints(free_), ints(counts_), words(p.sources_), words(p.particles_), {&p.changes_, 1}, source.slot,
                                          source.generation);
    return at < 0 ? ParticleId{} : ParticleId{uint32_t(at), places_[size_t(at) * 2]};
}

bool ParticleSlots::alive(ParticleId id) const {
    const SmallMemory memory;
    return nemi_fdg_alone_is_alive(words(places_), id.slot, id.generation, false);
}

bool ParticleSlots::needsSpawn(ParticleId id) const {
    const SmallMemory memory;
    return nemi_fdg_alone_is_alive(words(places_), id.slot, id.generation, true);
}

bool ParticleSlots::markSpawnSubmitted(ParticleId id) {
    const SmallMemory memory;
    return nemi_fdg_alone_told(words(places_), words(parameters_.particles_), {&parameters_.changes_, 1}, id.slot, id.generation);
}

bool ParticleSlots::release(ParticleId id) {
    const SmallMemory memory;
    return nemi_fdg_alone_release(words(places_), ints(free_), ints(counts_), words(parameters_.particles_), {&parameters_.changes_, 1}, id.slot, id.generation);
}

bool VmPass::init(gfx::Device* device, const Payload& program, uint32_t maxParticleSlots) {
    shutdown();
    if (!device) {
        reason_ = "SpectraFX VM needs compute with storage buffers";
        return false;
    }
    static const compute::Kernel kernel = compute::emitter_code::runAlone();
    static_assert(sizeof(Payload) == 2564 * 4);
    gfx::DeviceDoor door(*device);
    const SmallMemory memory;
    reason_ = text(nemi_fdg_alone_open(door.door(), ints(kept_), const_cast<compute::Kernel*>(&kernel),
                                       {reinterpret_cast<uint32_t*>(const_cast<Payload*>(&program)), int64_t(sizeof(Payload) / 4)}, maxParticleSlots));
    if (!reason_.empty()) return false;
    device_ = device;
    told_.resize(maxParticleSlots);
    return true;
}

bool VmPass::run(gfx::BufferHandle states, uint32_t count, program::Stage stage, float dt, const std::array<float, 8>& values, const SourceParameters* sources) {
    if (!ready()) {
        reason_ = sources && count ? "GPU VM source snapshots exceed allocated particle slots" : "GPU VM not initialized or state buffer missing";
        return false;
    }
    gfx::DeviceDoor door(*device_);
    const SmallMemory memory;
    const auto wrong = nemi_fdg_alone_run(door.door(), ints(kept_), int32_t(states.id), count, int32_t(stage), dt, eight(values), sources != nullptr,
                                          sources ? words(sources->particleBuffer()) : fl_arr_u32{}, words(told_));
    reason_ = text(wrong);
    return reason_.empty();
}

bool VmPass::dispatch(gfx::BufferHandle particleStates, uint32_t particleCount, program::Stage stage, float dt, const std::array<float, 8>& values) {
    return run(particleStates, particleCount, stage, dt, values, nullptr);
}

bool VmPass::dispatchSources(gfx::BufferHandle particleStates, uint32_t particleCount, program::Stage stage, float dt, const SourceParameters& sources) {
    return run(particleStates, particleCount, stage, dt, {}, &sources);
}

bool VmPass::readErrors(uint32_t& count) {
    return ready() && device_->canUpdateSharedBuffers() && device_->readBuffer(errorCounter(), &count, sizeof(count));
}

void VmPass::shutdown() {
    reason_.clear();
    told_.clear();
    if (!device_) return;
    gfx::DeviceDoor door(*device_);
    const SmallMemory memory;
    nemi_fdg_alone_close(door.door(), ints(kept_));
    device_ = nullptr;
}

} // namespace nemi::spectra::gpu_program

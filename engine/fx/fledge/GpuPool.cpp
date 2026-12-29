// The C++ side of engine/fledge/particle_pool.fdg.
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fledge/Call.h"
#include "engine/fx/SpectraFxGpuParticleSlots.h"
#include <new>

namespace nemi::fx {
using fledge::detail::SmallMemory;
using fledge::detail::text;

const int64_t SpectraFxGpuEvolution::kNothing[32] = {};
static_assert(sizeof(SpectraFxGpuSeed) == 32 && sizeof(SpectraFxGpuEvolution::TwinImpact) == 16 && sizeof(render::float4) == 16);

struct SpectraFxGpuEvolution::State {
    struct Inside {
        explicit Inside(fl_memory* m) : before(nemi_fdg_memory_use(m)) {}
        ~Inside() { nemi_fdg_memory_use(before); }
        fl_memory* before;
    };
    explicit State(gfx::Device& d) : device(d) {
        if (!memory) throw std::bad_alloc();
    }
    ~State() { nemi_fdg_memory_free(memory); }
    gfx::Device& device;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_particle_pool({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {})) pool{};
};

namespace {
std::string told(int64_t code, const gfx::Device& device) {
    const SmallMemory memory;
    std::string s = text(nemi_fdg_pool_error(int32_t(code)));
    return code < 20 ? s : s + device.lastError();
}

struct Numbers {
    float v[10];
    explicit Numbers(const SpectraFxGpuSeed& s) : v{s.position.x, s.position.y, s.position.z, s.velocity.x, s.velocity.y, s.velocity.z, s.age, s.lifetime} {}
    Numbers(float dt, const SpectraFxGpuEnvironment& e)
        : v{dt, e.acceleration.x, e.acceleration.y, e.acceleration.z, e.damping, e.groundHeight, e.restitution, e.tangentRetention, e.collideGround ? 1.f : 0.f,
            e.reportImpacts ? 1.f : 0.f} {}
};
} // namespace

SpectraFxGpuEvolution::SpectraFxGpuEvolution() = default;
SpectraFxGpuEvolution::~SpectraFxGpuEvolution() = default;

int64_t SpectraFxGpuEvolution::call(int what, int64_t slot, int64_t number, const float* numbers) {
    if (!state_) return 0;
    gfx::DeviceDoor door(state_->device);
    const State::Inside inside(state_->memory);
    const int64_t r = state_->pool.fn(state_->pool.ctx, PoolDo(what), door.door(), slot, number, const_cast<float*>(numbers));
    if (now_[19]) error_ = told(now_[19], state_->device);
    return r;
}

bool SpectraFxGpuEvolution::make(gfx::Device& device, uint32_t count, const SpectraFxGpuSeed* seeds, bool feedback, gfx::ComputeHandle shared, bool twin,
                                 bool names, bool slots) {
    shutdown();
    error_.clear();
    gfx::DeviceDoor door(device);
    if (const int code = nemi_fdg_pool_refusal(door.door(), count, feedback, twin)) {
        error_ = told(code, device);
        return false;
    }
    const auto kernel = device.info().backend == gfx::Backend::GLES3 ? compute::particles::moveToBuffer() : compute::particles::moveToImage();
    state_ = std::make_unique<State>(device);
    {
        const State::Inside inside(state_->memory);
        state_->pool = nemi_fdg_particle_pool(door.door(), int32_t(count), feedback, twin, names, slots, const_cast<compute::Kernel*>(&kernel),
                                              int32_t(shared.id), generation_, const_cast<SpectraFxGpuSeed*>(seeds), seeds != nullptr);
        now_ = reinterpret_cast<const int64_t*>(state_->pool.fn(state_->pool.ctx, PoolDo_FACTS, door.door(), 0, 0, nullptr));
    }
    if (ready()) return true;
    error_ = told(now_[19], device);
    now_ = kNothing;
    state_.reset();
    return false;
}

bool SpectraFxGpuEvolution::initCapacity(gfx::Device& device, uint32_t capacity, bool feedback, gfx::ComputeHandle shared, bool twin, bool names) {
    if (capacity == 0 || capacity > kMaxParticles) {
        error_ = told(1, device);
        return false;
    }
    return make(device, capacity, nullptr, feedback, shared, twin, names, false);
}

bool SpectraFxGpuEvolution::init(gfx::Device& device, const std::vector<SpectraFxGpuSeed>& seeds, bool feedback, gfx::ComputeHandle shared, bool twin,
                                 bool names) {
    return make(device, uint32_t(seeds.size()), seeds.data(), feedback, shared, twin, names, false);
}

void SpectraFxGpuEvolution::shutdown() {
    if (!state_) return;
    generation_ = now_[22];
    call(PoolDo_CLOSE);
    now_ = kNothing;
    state_.reset();
}

bool SpectraFxGpuEvolution::writeSlot(uint32_t slot, const SpectraFxGpuSeed& seed) { return call(PoolDo_WRITE, slot, 0, Numbers(seed).v); }
bool SpectraFxGpuEvolution::flushWrites() { return !pendingWrites() || call(PoolDo_FLUSH); }
bool SpectraFxGpuEvolution::repackTwin() { return call(PoolDo_PACK); }

bool SpectraFxGpuEvolution::step(float dt, const SpectraFxGpuEnvironment& env) {
    if (state_) return call(PoolDo_STEP, 0, 0, Numbers(dt, env).v);
    const SmallMemory memory;
    error_ = text(nemi_fdg_pool_error(8));
    return false;
}

void SpectraFxGpuEvolution::setTwinSortView(render::float3 eye, render::float3 forward) {
    const float v[6] = {eye.x, eye.y, eye.z, forward.x, forward.y, forward.z};
    call(PoolDo_VIEW, 0, 0, v);
}

uint64_t SpectraFxGpuEvolution::nominalGpuBytes() const { return uint64_t(nemi_fdg_pool_bytes({const_cast<int64_t*>(now_), 32})); }

bool SpectraFxGpuParticleSlots::init(gfx::Device& device, uint32_t capacity, bool feedback, gfx::ComputeHandle shared, bool twin, bool names) {
    shutdown();
    if (capacity == 0 || capacity > SpectraFxGpuEvolution::kMaxParticles) return evolution_.initCapacity(device, capacity);
    return evolution_.make(device, capacity, nullptr, feedback, shared, twin, names, true);
}

SpectraFxGpuParticleHandle SpectraFxGpuParticleSlots::emit(const SpectraFxGpuSeed& seed) {
    const int64_t r = evolution_.call(PoolDo_EMIT, 0, 0, Numbers(seed).v);
    return {uint32_t(r >> 32), uint32_t(r)};
}

bool SpectraFxGpuParticleSlots::kill(SpectraFxGpuParticleHandle h) { return evolution_.call(PoolDo_KILL, h.index, h.generation); }

bool SpectraFxGpuParticleSlots::step(float dt, const SpectraFxGpuEnvironment& env) {
    return evolution_.call(PoolDo_STEP_SLOTS, 0, 0, Numbers(dt, env).v);
}
} // namespace nemi::fx

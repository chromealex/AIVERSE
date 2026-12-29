// The C++ side of engine/fledge/fx_emitter.fdg.
#include "EmitterRows.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fx/SpectraFxHybridEmitter.h"
#include <algorithm>
#include <cmath>
#include <new>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
// The questions ASK_ of fx_emitter.fdg in their order.
enum EmitterAsk { EmitterAsk_DRAW, EmitterAsk_DROP, EmitterAsk_NUMBER, EmitterAsk_PLAY, EmitterAsk_MOVE, EmitterAsk_END };

float3 vec(const float* v) { return {v[0], v[1], v[2]}; }
} // namespace

struct SpectraFxHybridEmitter::State {
    State(gfx::Device& d, ParticleSystem& p, const Config& c, SpectraFxGpuBillboardRenderer* shared)
        : host{&answer, nullptr, this}, device(d), cpu(p), effect(c.cpuEffect), look(c.appearance), lent(shared) {
        if (!memory) throw std::bad_alloc();
    }
    ~State() { nemi_fdg_memory_free(memory); }
    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        auto& s = *static_cast<State*>(door->self);
        const FxHandle handle{uint32_t(a)};
        const auto* v = more ? static_cast<const float*>(more->data) : nullptr;
        switch (what) {
            case EmitterAsk_DRAW:
                if (s.lent && s.lent->ready() && s.lent->prepareAppearance(s.look)) return int64_t(intptr_t(s.lent->numbers()));
                if (s.own.init(s.device) && s.own.prepareAppearance(s.look)) return int64_t(intptr_t(s.own.numbers()));
                s.own.release();
                return 0;
            case EmitterAsk_DROP: return s.own.release(), 1;
            case EmitterAsk_NUMBER: return rows::number(a != 0);
            case EmitterAsk_PLAY: return s.cpu.play(s.effect, vec(v), vec(v + 3)).id;
            case EmitterAsk_MOVE: return s.cpu.move(handle, vec(v), vec(v + 3)), 1;
            case EmitterAsk_END: return b ? s.cpu.kill(handle) : s.cpu.stop(handle), 1;
        }
        return 0;
    }
    fledge::AskDoor host;
    gfx::Device& device;
    gfx::DeviceDoor door{device}; // it keeps the hits that were asked for
    ParticleSystem& cpu;
    std::string effect;
    SpectraFxGpuBillboardRenderer::Appearance look;
    SpectraFxGpuBillboardRenderer* lent;
    SpectraFxGpuBillboardRenderer own;
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_emitter({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {})) emitter{};
};

SpectraFxHybridEmitter::SpectraFxHybridEmitter() = default;
SpectraFxHybridEmitter::~SpectraFxHybridEmitter() = default;

SpectraFxBackendRequest SpectraFxHybridEmitter::effectiveRequest(const Config& config) {
    auto request = config.backend;
    request.required = SpectraFxFeature(
        nemi_fdg_fx_emitter_needs(int64_t(request.required), config.appearance.additive, config.gpuSortAlpha, config.allowUnsortedAlpha));
    return request;
}

int64_t SpectraFxHybridEmitter::call(int what, int64_t a, int64_t b, const void* numbers) const {
    if (!state_) return 0;
    const int64_t before = now_[7];
    int64_t r = 0;
    {
        const rows::Inside inside(state_->memory);
        r = state_->emitter.fn(state_->emitter.ctx, EmitterDo(what), state_->door.door(), a, b, const_cast<void*>(numbers));
    }
    if (now_[7] != before) say();
    return r;
}

void SpectraFxHybridEmitter::say() const {
    const SmallMemory memory;
    const auto code = int32_t(now_[7]);
    status_ = text(nemi_fdg_fx_emitter_status(code));
    if (code == 11) status_ += decision_.reason;
    if (code == 4) {
        if (now_[8]) status_ += text(nemi_fdg_pool_error(int32_t(now_[8])));
        if (now_[8] >= 20) status_ += state_->device.lastError();
        status_ += state_->own.lastError();
    }
}

bool SpectraFxHybridEmitter::begin(gfx::Device& device, ParticleSystem& cpu, Config config, float3 origin, float3 direction,
                                   SpectraFxGpuBillboardRenderer* sharedRenderer, gfx::ComputeHandle sharedEvolution, gfx::ComputeHandle sharedAlphaSort,
                                   gfx::ComputeHandle sharedCompaction) {
    stop();
    auto look = rows::look(config.appearance);
    auto env = rows::surroundings(config.environment);
    std::array<int64_t, 31> wish{int64_t(config.backend.preference), int64_t(config.backend.required), config.backend.particles, config.backend.allowCpuFallback,
                                 !config.cpuEffect.empty(), config.cpuFallback == Config::CpuFallback::Effect, config.gpuSortAlpha,
                                 config.gpuIndirectCompaction, config.allowUnsortedAlpha, config.autoSpawnGpu, int64_t(config.quality)};
    std::ranges::copy(rows::births(config.spawning), wish.begin() + 11);
    std::ranges::copy(rows::distances(config.lod), wish.begin() + 21);
    const float place[6] = {origin.x, origin.y, origin.z, direction.x, direction.y, direction.z};
    std::transform(place, place + 6, wish.begin() + 25, rows::bits);
    const auto move = device.info().backend == gfx::Backend::GLES3 ? compute::particles::moveToBuffer() : compute::particles::moveToImage();
    const auto sort = compute::particles::sortByDepth();
    const auto pack = compute::particles::packSeen();
    const auto kernel = [](const compute::Kernel& k) { return const_cast<compute::Kernel*>(&k); };
    state_ = std::make_unique<State>(device, cpu, config, sharedRenderer);
    {
        const rows::Inside inside(state_->memory);
        state_->emitter = nemi_fdg_fx_emitter(state_->door.door(), &state_->host, kernel(move), kernel(sort), kernel(pack), int32_t(sharedEvolution.id),
                                              int32_t(sharedAlphaSort.id), int32_t(sharedCompaction.id), items(std::span(wish)), items(std::span(look)),
                                              items(std::span(env)), items(std::span(rest_)));
        now_ = reinterpret_cast<const int64_t*>(state_->emitter.fn(state_->emitter.ctx, EmitterDo_FACTS, state_->door.door(), 0, 0, nullptr));
    }
    if (now_[7] != 1) { // a wrong wish leaves the one before for who asks
        config_ = std::move(config);
        origin_ = origin;
        const int chosen = int32_t(now_[9]);
        const bool gpu = nemi_fdg_fx_backend_is_gpu(chosen);
        decision_ = {gpu ? SpectraFxExecutionBackend::Gpu : SpectraFxExecutionBackend::Cpu,
                     gpu || config_.backend.preference == SpectraFxExecutionPreference::Cpu || config_.backend.allowCpuFallback, spectraFxBackendReason(chosen)};
    }
    say();
    if (now_[0]) return true;
    stop();
    return false;
}

void SpectraFxHybridEmitter::stop(bool killCpu) {
    externalAcceleration_ = {0, 0, 0};
    if (!state_) return;
    call(EmitterDo_CLOSE, killCpu);
    rest_ = {};
    std::copy(now_ + 25, now_ + kFacts, rest_.begin() + 25);
    now_ = rest_.data();
    state_.reset();
}

SpectraFxGpuParticleHandle SpectraFxHybridEmitter::emitGpu(const SpectraFxGpuSeed& s) {
    const float v[8] = {s.position.x, s.position.y, s.position.z, s.velocity.x, s.velocity.y, s.velocity.z, s.age, s.lifetime};
    const int64_t r = call(EmitterDo_EMIT, 0, 0, v);
    return {uint32_t(r >> 32), uint32_t(r)};
}
bool SpectraFxHybridEmitter::killGpu(SpectraFxGpuParticleHandle h) { return call(EmitterDo_KILL, h.index, h.generation); }
bool SpectraFxHybridEmitter::updateGpu(float dt) { return call(EmitterDo_UPDATE, int64_t(globalQuality_), 0, &dt); }

void SpectraFxHybridEmitter::setSortView(render::float3 eye, render::float3 forward) {
    const float v[6] = {eye.x, eye.y, eye.z, forward.x, forward.y, forward.z};
    call(EmitterDo_SORT_VIEW, 0, 0, v);
}
bool SpectraFxHybridEmitter::prepareRenderView(render::float3 eye, render::float3 forward) {
    const float v[6] = {eye.x, eye.y, eye.z, forward.x, forward.y, forward.z};
    return !state_ || call(EmitterDo_SEE, 0, 0, v);
}
void SpectraFxHybridEmitter::setExternalSpawnScale(float scale) {
    if (!std::isfinite(scale)) return;
    scale = std::clamp(scale, 0.0f, 1.0f);
    call(EmitterDo_SCALE, 0, 0, &scale);
}
bool SpectraFxHybridEmitter::setExternalAcceleration(float3 a) {
    for (const float v : {a.x, a.y, a.z})
        if (!(std::abs(v) <= 1000.f)) return false;
    externalAcceleration_ = a;
    call(EmitterDo_PULL, 0, 0, &externalAcceleration_);
    return true;
}
void SpectraFxHybridEmitter::updateLod(render::float3 eye) { call(EmitterDo_GO_TO, 0, 0, &eye); }
void SpectraFxHybridEmitter::moveOrigin(float3 pos, float3 direction) {
    origin_ = pos;
    const float v[6] = {pos.x, pos.y, pos.z, direction.x, direction.y, direction.z};
    call(EmitterDo_MOVE, 0, 0, v);
}

int SpectraFxHybridEmitter::nextImpact(SpectraFxGpuImpact& hit) {
    const int found = int(call(EmitterDo_HIT));
    if (found == 2) hit = {{uint32_t(now_[20]), uint32_t(now_[21])}, vec(reinterpret_cast<const float*>(now_[19]))};
    return found;
}
SpectraFxGpuImpactStats SpectraFxHybridEmitter::impactStats() const {
    call(EmitterDo_POLL);
    return {uint64_t(now_[30]), uint64_t(now_[31]), uint64_t(now_[32]), uint64_t(now_[33])};
}
void SpectraFxHybridEmitter::invalidateGpuImpacts() { call(EmitterDo_FORGET_HITS); }

bool SpectraFxHybridEmitter::renderGpu(const render::mat4& viewProj, render::float3 right, render::float3 up) {
    return call(EmitterDo_SHOW, 0, 0, rows::view(viewProj, right, up).data());
}

std::optional<LiveSpawnEmissionTarget> SpectraFxHybridEmitter::liveSpawnEmissionTarget() const {
    if (!config_.autoSpawnGpu || !slotsActive() || suspended() || !state_->device.gpuHealthy() || !now_[15]) return {};
    const auto value = rows::flowOf(reinterpret_cast<const float*>(now_[12]));
    if (!value.valid()) return {};
    return LiveSpawnEmissionTarget{uint64_t(now_[15]), uint64_t(now_[16]), value, now_[2] ? "Dedicated CPU twin scheduler" : "Dedicated GPU scheduler"};
}
bool SpectraFxHybridEmitter::publishLiveSpawnEmission(uint64_t publication, uint64_t version, const LiveSpawnEmission& value) noexcept {
    return call(EmitterDo_SET_FLOW, int64_t(publication), int64_t(version), rows::flow(value).data());
}
std::optional<LiveFxTarget> SpectraFxHybridEmitter::liveAppearanceTarget() const {
    if (!slotsActive() || suspended() || !now_[17] || !now_[13] || !gpuActiveParticles()) return {};
    return LiveFxTarget{-1, uint64_t(now_[13]), uint64_t(now_[14]), rows::tintOf(reinterpret_cast<const float*>(now_[11])), gpuActiveParticles(),
                        now_[2] ? "Dedicated CPU twin billboard" : "Dedicated GPU billboard"};
}
bool SpectraFxHybridEmitter::publishLiveAppearance(uint64_t publication, uint64_t version, const LiveFxAppearance& value) noexcept {
    return call(EmitterDo_SET_LOOK, int64_t(publication), int64_t(version), rows::tint(value).data());
}

bool SpectraFxHybridEmitter::collectDeferredGpuRelease() { return call(EmitterDo_COLLECT); }
void SpectraFxHybridEmitter::stopCpuOnly(bool killCpu) { call(EmitterDo_STOP_EFFECT, killCpu); }
uint64_t SpectraFxHybridEmitter::nominalGpuBytes() const { return uint64_t(call(EmitterDo_BYTES)); }
} // namespace nemi::fx

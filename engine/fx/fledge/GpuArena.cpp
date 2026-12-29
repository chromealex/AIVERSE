// The C++ side of engine/fledge/fx_arena.fdg and fx_backend.fdg.
#include "EmitterRows.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fx/SpectraFxExecutionPolicy.h"
#include "engine/fx/SpectraFxGpuSharedArena.h"
#include <algorithm>
#include <cmath>
#include <new>

namespace nemi::fx {
using namespace fledge::detail;

const char* spectraFxBackendReason(int chosen) {
    static const auto reasons = [] {
        std::array<std::string, 16> all;
        const SmallMemory memory;
        for (size_t i = 0; i < all.size(); ++i) all[i] = text(nemi_fdg_fx_backend_text(int32_t(i)));
        return all;
    }();
    return reasons[size_t(chosen)].c_str();
}
SpectraFxBackendDecision chooseSpectraFxBackend(const gfx::Device& device, const SpectraFxBackendRequest& request) {
    gfx::DeviceDoor door(const_cast<gfx::Device&>(device));
    const int chosen = nemi_fdg_fx_backend(door.door(), int32_t(request.preference), int64_t(request.required), request.particles);
    const bool gpu = nemi_fdg_fx_backend_is_gpu(chosen);
    return {gpu ? SpectraFxExecutionBackend::Gpu : SpectraFxExecutionBackend::Cpu,
            gpu || request.preference == SpectraFxExecutionPreference::Cpu || request.allowCpuFallback, spectraFxBackendReason(chosen)};
}

const int64_t SpectraFxGpuSharedArena::kNothing[32] = {0, 0, 1};

// The questions ASK_ of fx_arena.fdg in their order.
namespace {
enum ArenaAsk { ArenaAsk_DRAW, ArenaAsk_DROP, ArenaAsk_NUMBER, ArenaAsk_RESERVE, ArenaAsk_RETIRE };
}

struct SpectraFxGpuSharedArena::State {
    State(gfx::Device& d, const Config& c) : host{&answer, nullptr, this}, device(d), config(c) {
        if (!memory) throw std::bad_alloc();
    }
    ~State() { nemi_fdg_memory_free(memory); }
    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More*) {
        auto& s = *static_cast<State*>(door->self);
        switch (what) {
            case ArenaAsk_DRAW:
                if (s.renderer.init(s.device) && s.renderer.prepareAppearance(s.config.appearance)) return int64_t(intptr_t(s.renderer.numbers()));
                s.wrong = s.renderer.lastError();
                s.renderer.release();
                return 0;
            case ArenaAsk_DROP: return s.renderer.release(), 1;
            case ArenaAsk_NUMBER: return rows::number(a != 0);
            case ArenaAsk_RESERVE:
                s.budget = s.device.acquireGpuAllocationBudget();
                return s.budget && s.budget->reserve(size_t(a));
            case ArenaAsk_RETIRE:
                s.budget->retire(size_t(a), uint64_t(b));
                if (b) s.budget->collect(s.device.gpuCompletedFence());
                return 1;
        }
        return 0;
    }
    fledge::AskDoor host;
    gfx::Device& device;
    Config config;
    SpectraFxGpuBillboardRenderer renderer;
    std::shared_ptr<gfx::GpuAllocationBudget> budget;
    std::string wrong; // with what draws
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_arena({}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {})) arena{};
};

SpectraFxGpuSharedArena::SpectraFxGpuSharedArena() = default;
SpectraFxGpuSharedArena::~SpectraFxGpuSharedArena() = default;

int64_t SpectraFxGpuSharedArena::call(int what, int64_t a, int64_t b, const void* numbers) const {
    if (!state_) return 0;
    gfx::DeviceDoor door(state_->device);
    int64_t r = 0;
    {
        const rows::Inside inside(state_->memory);
        r = state_->arena.fn(state_->arena.ctx, ArenaDo(what), door.door(), a, b, const_cast<void*>(numbers));
    }
    if (what != ArenaDo_FACTS && now_[3]) {
        const SmallMemory memory;
        error_ = text(nemi_fdg_fx_arena_error(int32_t(now_[3])));
    }
    return r;
}

bool SpectraFxGpuSharedArena::init(gfx::Device& device, Config config, gfx::ComputeHandle sharedEvolution, gfx::ComputeHandle sharedCompaction) {
    shutdown();
    error_.clear();
    state_ = std::make_unique<State>(device, config);
    const auto move = device.info().backend == gfx::Backend::GLES3 ? compute::particles::moveToBuffer() : compute::particles::moveToImage();
    const auto pack = compute::particles::packSeen();
    auto look = rows::look(config.appearance);
    auto env = rows::surroundings(config.environment);
    {
        gfx::DeviceDoor door(device);
        const rows::Inside inside(state_->memory);
        state_->arena = nemi_fdg_fx_arena(door.door(), &state_->host, int32_t(std::min<uint32_t>(config.particles, INT32_MAX)), config.environment.reportImpacts,
                                          config.gpuIndirectCompaction, const_cast<compute::Kernel*>(&move), const_cast<compute::Kernel*>(&pack),
                                          int32_t(sharedEvolution.id), int32_t(sharedCompaction.id), items(std::span(look)), items(std::span(env)));
    }
    const int64_t said = [&] {
        // What was said of the start, before the next call forgets it.
        gfx::DeviceDoor door(device);
        const rows::Inside inside(state_->memory);
        now_ = reinterpret_cast<const int64_t*>(state_->arena.fn(state_->arena.ctx, ArenaDo_FACTS, door.door(), 0, 0, nullptr));
        return now_[3];
    }();
    if (ready()) return true;
    {
        const SmallMemory memory;
        error_ = said == 3 ? state_->wrong : text(nemi_fdg_fx_arena_error(int32_t(said)));
    }
    now_ = kNothing;
    state_.reset();
    return false;
}

void SpectraFxGpuSharedArena::shutdown() {
    if (!state_) return;
    call(ArenaDo_CLOSE);
    count(before_);
    now_ = kNothing;
    state_.reset();
}

bool SpectraFxGpuSharedArena::addEmitter(uint64_t key, EmitterConfig config, render::float3 position, render::float3 direction) {
    std::array<int64_t, 22> row{int64_t(key), int64_t(config.quality)};
    std::ranges::copy(rows::births(config.spawn), row.begin() + 2);
    std::ranges::copy(rows::distances(config.lod), row.begin() + 12);
    const float place[6] = {position.x, position.y, position.z, direction.x, direction.y, direction.z};
    std::transform(place, place + 6, row.begin() + 16, rows::bits);
    return call(ArenaDo_ADD, 0, 0, row.data());
}
bool SpectraFxGpuSharedArena::moveEmitter(uint64_t key, render::float3 position, render::float3 direction) {
    const float place[6] = {position.x, position.y, position.z, direction.x, direction.y, direction.z};
    return call(ArenaDo_MOVE, int64_t(key), 0, place);
}
bool SpectraFxGpuSharedArena::removeEmitter(uint64_t key, bool killExisting) { return call(ArenaDo_REMOVE, int64_t(key), killExisting); }

void SpectraFxGpuSharedArena::setExternalSpawnScale(float scale) {
    if (std::isfinite(scale)) externalSpawnScale_ = std::clamp(scale, 0.0f, 1.0f);
}

bool SpectraFxGpuSharedArena::update(float dt, render::float3 eye) {
    const float v[5] = {dt, externalSpawnScale_, eye.x, eye.y, eye.z};
    return call(ArenaDo_UPDATE, int64_t(globalQuality_), 0, v);
}
bool SpectraFxGpuSharedArena::prepareLiveAppearanceFrame() { return !state_ || call(ArenaDo_PREPARE); }
bool SpectraFxGpuSharedArena::render(const render::mat4& viewProj, render::float3 right, render::float3 up) {
    return call(ArenaDo_SHOW, 0, 0, rows::view(viewProj, right, up).data());
}

std::optional<LiveFxTarget> SpectraFxGpuSharedArena::look(int what, int64_t which) const {
    if (!call(what, which)) return {};
    return LiveFxTarget{-1, uint64_t(now(6)), uint64_t(now(7)), rows::tintOf(reinterpret_cast<const float*>(now(5))), uint32_t(now(8)),
                        "Shared GPU billboard source"};
}
std::optional<LiveSpawnEmissionTarget> SpectraFxGpuSharedArena::flow(int what, int64_t which) const {
    if (!call(what, which)) return {};
    return LiveSpawnEmissionTarget{uint64_t(now(6)), uint64_t(now(7)), rows::flowOf(reinterpret_cast<const float*>(now(5))), "Shared GPU scheduler source"};
}
std::vector<LiveSpawnEmissionTarget> SpectraFxGpuSharedArena::liveSpawnEmissionTargets() const {
    std::vector<LiveSpawnEmissionTarget> all;
    for (size_t i = 0; i < emitterCount(); ++i)
        if (auto t = flow(ArenaDo_FLOW_AT, int64_t(i))) all.push_back(std::move(*t));
    return all;
}
std::vector<LiveFxTarget> SpectraFxGpuSharedArena::liveAppearanceTargets() const {
    std::vector<LiveFxTarget> all;
    for (size_t i = 0; i < emitterCount(); ++i)
        if (auto t = look(ArenaDo_LOOK_AT, int64_t(i))) all.push_back(std::move(*t));
    return all;
}
std::optional<LiveSpawnEmissionTarget> SpectraFxGpuSharedArena::liveSpawnEmissionTarget(uint64_t p) const { return flow(ArenaDo_FLOW_OF, int64_t(p)); }
std::optional<LiveFxTarget> SpectraFxGpuSharedArena::liveAppearanceTarget(uint64_t p) const { return look(ArenaDo_LOOK_OF, int64_t(p)); }
bool SpectraFxGpuSharedArena::publishLiveSpawnEmission(uint64_t publication, uint64_t version, const LiveSpawnEmission& value) noexcept {
    return call(ArenaDo_SET_FLOW, int64_t(publication), int64_t(version), rows::flow(value).data());
}
bool SpectraFxGpuSharedArena::publishLiveAppearance(uint64_t publication, uint64_t version, const LiveFxAppearance& value) {
    return call(ArenaDo_SET_LOOK, int64_t(publication), int64_t(version), rows::tint(value).data());
}

uint64_t SpectraFxGpuSharedArena::nominalGpuBytes() const { return uint64_t(call(ArenaDo_BYTES)); }

void SpectraFxGpuSharedArena::count(Stats& to) const {
    uint64_t* all[] = {&to.created, &to.removed, &to.submitted, &to.rejected, &to.gpuSteps, &to.gpuCompacted, &to.indirectUnavailable, &to.appearanceUploads,
                       &to.appearanceUploadFailures};
    for (size_t i = 0; i < std::size(all); ++i) *all[i] += uint64_t(now(9 + int(i)));
}
SpectraFxGpuSharedArena::Stats SpectraFxGpuSharedArena::stats() const {
    Stats s = before_;
    count(s);
    return s;
}
} // namespace nemi::fx

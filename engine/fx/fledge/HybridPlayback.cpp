// The C++ side of engine/fledge/fx_playback.fdg: owns the emitters and pools, their settings and names.
#include "EmitterRows.h"
#include "engine/compute/Pipeline.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/particles.h"
#include "engine/fledge/AskDoor.h"
#include "engine/fx/SpectraFxHybridPlayback.h"
#include <algorithm>
#include <chrono>
#include <new>
#include <unordered_map>

namespace nemi::fx {
using namespace fledge::detail;

namespace {
// The questions ASK_ of fx_playback.fdg in their order.
enum PlaybackAsk {
    PlaybackAsk_LOAD, PlaybackAsk_LIKENESS, PlaybackAsk_KEEP, PlaybackAsk_RENDERER, PlaybackAsk_START, PlaybackAsk_STATE, PlaybackAsk_SLOTS,
    PlaybackAsk_BYTES, PlaybackAsk_QUALITY, PlaybackAsk_COLLECT, PlaybackAsk_SCALE, PlaybackAsk_PULL, PlaybackAsk_UPDATE, PlaybackAsk_MOVE,
    PlaybackAsk_LOOK, PlaybackAsk_SEE, PlaybackAsk_SHOW, PlaybackAsk_FORGET, PlaybackAsk_STOP_EFFECT, PlaybackAsk_STOP, PlaybackAsk_HITS,
    PlaybackAsk_POOL, PlaybackAsk_POOL_ADD, PlaybackAsk_POOL_MOVE, PlaybackAsk_POOL_REMOVE, PlaybackAsk_POOL_UPDATE, PlaybackAsk_POOL_EMITTERS,
    PlaybackAsk_POOL_ALIVE, PlaybackAsk_POOL_SCALE, PlaybackAsk_POOL_QUALITY, PlaybackAsk_POOL_BYTES, PlaybackAsk_POOL_SHOW, PlaybackAsk_POOL_LOOKS,
    PlaybackAsk_POOL_PREPARE, PlaybackAsk_POOL_STOP, PlaybackAsk_SHARE, PlaybackAsk_BEFORE
};
enum StartFlag { StartFlag_CPU = 1, StartFlag_TWIN = 2, StartFlag_EFFECT = 4, StartFlag_MOVE = 8, StartFlag_SORT = 16, StartFlag_PACK = 32 };
constexpr int kMoveKernel = 40, kSortKernel = 41, kPackKernel = 42, kSnapshot = 56;

float number(int64_t bits) { return std::bit_cast<float>(int32_t(uint32_t(bits))); }
render::float3 vec(const float* v) { return {v[0], v[1], v[2]}; }

template<class T> int64_t keep(std::vector<std::unique_ptr<T>>& all, std::unique_ptr<T> one) {
    auto place = std::ranges::find_if(all, [](const auto& held) { return !held; });
    if (place == all.end()) place = all.emplace(all.end());
    *place = std::move(one);
    return place - all.begin() + 1;
}
} // namespace

struct SpectraFxHybridPlayback::State {
    using Emitter = SpectraFxHybridEmitter;
    using Fallback = Emitter::Config::CpuFallback;

    State(gfx::Device& d, ParticleSystem& p, SpectraFxGpuEmitterLibrary& l, SpectraFxGpuBudgetGovernor& b)
        : host{&answer, nullptr, this}, device(d), cpu(p), library(l), governor(b) {
        if (!memory) throw std::bad_alloc();
    }
    ~State() { nemi_fdg_memory_free(memory); }

    static int64_t answer(fledge::AskDoor* door, int32_t what, int64_t a, int64_t b, const fledge::AskDoor::More* more) {
        return static_cast<State*>(door->self)->of(what, a, b, more ? more->to() : nullptr);
    }

    int64_t start(int64_t flags, int64_t source, const float* pose) {
        auto config = source < 0 ? entry->config : kept[size_t(source)];
        if (flags & StartFlag_CPU) config.backend.preference = SpectraFxExecutionPreference::Cpu;
        if (flags & StartFlag_TWIN) config.cpuFallback = Fallback::Twin;
        if (flags & StartFlag_EFFECT) config.cpuFallback = Fallback::Effect;
        auto next = std::make_unique<Emitter>();
        // Drawing that could not be made is not lent: the emitter tries its own.
        if (!next->begin(device, cpu, std::move(config), vec(pose), vec(pose + 3), renderer.ready() ? &renderer : nullptr,
                         lent(flags, StartFlag_MOVE, kMoveKernel), lent(flags, StartFlag_SORT, kSortKernel), lent(flags, StartFlag_PACK, kPackKernel)))
            return 0;
        return keep(emitters, std::move(next));
    }
    gfx::ComputeHandle lent(int64_t flags, int flag, int kernel) const { return {flags & flag ? uint32_t(now[kernel]) : 0u}; }

    int64_t pool(int64_t particles, int64_t flags) {
        const auto& effect = entry->config;
        SpectraFxGpuSharedArena::Config config;
        config.particles = uint32_t(particles);
        config.appearance = effect.appearance;
        config.environment = effect.environment;
        config.gpuIndirectCompaction = effect.gpuIndirectCompaction;
        auto arena = std::make_unique<SpectraFxGpuSharedArena>();
        if (!arena->init(device, config, lent(flags, StartFlag_MOVE, kMoveKernel), lent(flags, StartFlag_PACK, kPackKernel))) return 0;
        return keep(arenas, std::move(arena));
    }

    int64_t load(int64_t* row) {
        const auto loaded = library.load(playing->asset);
        entry = library.find(playing->asset);
        if (!loaded.valid || !entry) return 0;
        const auto& c = entry->config;
        const int64_t all[12] = {int64_t(c.backend.preference), int64_t(Emitter::effectiveRequest(c).required), c.backend.particles,
                                 c.backend.allowCpuFallback, !c.cpuEffect.empty(), c.cpuFallback == Fallback::Effect, c.gpuSortAlpha,
                                 c.gpuIndirectCompaction, c.autoSpawnGpu, !c.impactEffect.empty(), c.appearance.additive, c.environment.reportImpacts};
        std::ranges::copy(all, row);
        return 1;
    }

    int64_t hits(Emitter& e, bool plays, const int64_t* row) {
        int64_t good = 0, lost = 0;
        const auto& name = e.config().impactEffect;
        if (plays && name.empty()) return 0;
        e.drainGpuImpacts([&](const SpectraFxGpuImpact& hit) {
            bool ok;
            if (plays) ok = cpu.play(name, hit.position).valid();
            else {
                SpectraFxEmitterEventRecord record;
                record.emitterKey = uint64_t(row[0]);
                record.type = SpectraFxEmitterEvent::Impact;
                record.marker = hit.particle.index;
                record.position = hit.position;
                ok = router->publish(record);
            }
            ++(ok ? good : lost);
        }, size_t(row[1]));
        return good | lost << 32;
    }

    void pull(Emitter& e) const {
        render::float3 value{};
        if (sampler && !sampler(e.origin(), value)) value = {0, 0, 0};
        // Never the weather of before.
        if (!e.setExternalAcceleration(value)) e.setExternalAcceleration({0, 0, 0});
    }

    int64_t of(int32_t what, int64_t a, int64_t b, void* data) {
        const auto* v = static_cast<const float*>(data);
        const auto emitter = [&]() -> Emitter& { return *emitters[size_t(a)]; };
        const auto arena = [&]() -> SpectraFxGpuSharedArena& { return *arenas[size_t(a)]; };
        switch (what) {
            case PlaybackAsk_LOAD: return load(static_cast<int64_t*>(data));
            case PlaybackAsk_LIKENESS: {
                auto* to = static_cast<float*>(data);
                to = std::ranges::copy(rows::look(entry->config.appearance), to).out;
                std::ranges::copy(rows::surroundings(entry->config.environment), to);
                return 1;
            }
            case PlaybackAsk_KEEP:
                if (size_t(a) >= kept.size()) kept.resize(size_t(a) + 1);
                return kept[size_t(a)] = entry->config, 1;
            case PlaybackAsk_RENDERER: return renderer.init(device);
            case PlaybackAsk_START: return start(a, b, v);
            case PlaybackAsk_STATE: {
                const auto& e = emitter();
                return e.gpuResourcesHeld() | e.slotsActive() << 1 | e.gpuActive() << 2 | e.cpuTwinActive() << 3 | e.cpuActive() << 4 | e.suspended() << 5;
            }
            case PlaybackAsk_SLOTS: return emitter().gpuResourcesHeld() ? emitter().config().backend.particles : 0;
            case PlaybackAsk_BYTES: return int64_t(emitter().nominalGpuBytes());
            case PlaybackAsk_QUALITY: return emitter().setGlobalQuality(FxQuality(b)), 1;
            case PlaybackAsk_COLLECT: return emitter().collectDeferredGpuRelease();
            case PlaybackAsk_SCALE: return emitter().setExternalSpawnScale(number(b)), 1;
            case PlaybackAsk_PULL: return pull(emitter()), 1;
            case PlaybackAsk_UPDATE: return emitter().updateGpu(number(b));
            case PlaybackAsk_MOVE: return emitter().moveOrigin(vec(v), vec(v + 3)), 1;
            case PlaybackAsk_LOOK:
                emitter().updateLod(eye);
                if (render::length(forward) > 1e-6f) emitter().setSortView(eye, forward);
                return 1;
            case PlaybackAsk_SEE: return emitter().prepareRenderView(eye, forward);
            case PlaybackAsk_SHOW: return emitter().renderGpu(*viewProj, right, up);
            case PlaybackAsk_FORGET: return emitter().invalidateGpuImpacts(), 1;
            case PlaybackAsk_STOP_EFFECT: return emitter().stopCpuOnly(b != 0), 1;
            case PlaybackAsk_STOP: return emitter().stop(b != 0), emitters[size_t(a)].reset(), 1;
            case PlaybackAsk_HITS: return hits(emitter(), b != 0, static_cast<const int64_t*>(data));
            case PlaybackAsk_POOL: return pool(a, b);
            case PlaybackAsk_POOL_ADD: {
                const auto& c = entry->config;
                return arena().addEmitter(uint64_t(b), {c.spawning, c.lod, c.quality}, vec(v), vec(v + 3));
            }
            case PlaybackAsk_POOL_MOVE: return arena().moveEmitter(uint64_t(b), vec(v), vec(v + 3));
            case PlaybackAsk_POOL_REMOVE: return arena().removeEmitter(uint64_t(b) >> 1, b & 1);
            case PlaybackAsk_POOL_UPDATE: return arena().update(number(b), lastEye);
            case PlaybackAsk_POOL_EMITTERS: return int64_t(arena().emitterCount());
            case PlaybackAsk_POOL_ALIVE: return arena().aliveParticles();
            case PlaybackAsk_POOL_SCALE: return arena().setExternalSpawnScale(number(b)), 1;
            case PlaybackAsk_POOL_QUALITY: return arena().setGlobalQuality(FxQuality(b)), 1;
            case PlaybackAsk_POOL_BYTES: return int64_t(arena().nominalGpuBytes());
            case PlaybackAsk_POOL_SHOW: return arena().render(*viewProj, right, up);
            case PlaybackAsk_POOL_LOOKS: return arena().liveAppearanceReady();
            case PlaybackAsk_POOL_PREPARE: return arena().prepareLiveAppearanceFrame();
            case PlaybackAsk_POOL_STOP: return arena().shutdown(), arenas[size_t(a)].reset(), 1;
            case PlaybackAsk_SHARE:
                governor.observe(float(device.gpuFrameMs()), number(a));
                return rows::bits(governor.spawnScale());
            case PlaybackAsk_BEFORE: return names[size_t(a) - 1] < names[size_t(b) - 1];
        }
        return 0;
    }

    int64_t named(const std::string& name) {
        if (name.empty()) return 0;
        const auto at = std::ranges::find(names, name) - names.begin();
        if (size_t(at) == names.size()) names.push_back(name);
        return at + 1;
    }

    fledge::AskDoor host;
    gfx::Device& device;
    ParticleSystem& cpu;
    SpectraFxGpuEmitterLibrary& library;
    SpectraFxGpuBudgetGovernor& governor;
    const int64_t* now = nullptr;
    compute::Kernel move = compute::particles::moveToImage(), sort = compute::particles::sortByDepth(), pack = compute::particles::packSeen();
    std::unordered_map<uint32_t, Route> routes;
    std::vector<std::string> names; // of pools
    std::vector<std::unique_ptr<Emitter>> emitters;
    std::vector<std::unique_ptr<SpectraFxGpuSharedArena>> arenas;
    std::vector<Emitter::Config> kept; // of the sources of pools
    SpectraFxGpuBillboardRenderer renderer;
    AccelerationSampler sampler;
    // Of this call
    const Route* playing = nullptr;
    const SpectraFxGpuEmitterLibrary::Entry* entry = nullptr;
    SpectraFxEmitterEventRouter* router = nullptr;
    const render::mat4* viewProj = nullptr;
    render::float3 eye{}, forward{}, right{}, up{}, lastEye{};
    fl_memory* memory = nemi_fdg_memory_new(0);
    decltype(nemi_fdg_fx_playback({}, {}, {}, {})) playback{};
};

SpectraFxHybridPlayback::SpectraFxHybridPlayback(gfx::Device& device, ParticleSystem& cpu, SpectraFxGpuEmitterLibrary& library)
    : state_(std::make_unique<State>(device, cpu, library, gpuGovernor_)) {
    static_assert(sizeof(Stats) == 39 * sizeof(int64_t));
    {
        const rows::Inside inside(state_->memory);
        state_->playback = nemi_fdg_fx_playback(&state_->host, &state_->move, &state_->sort, &state_->pack);
    }
    now_ = reinterpret_cast<int64_t*>(call(PlaybackDo_FACTS));
    state_->now = now_;
    call(PlaybackDo_QUALITY, int64_t(globalQuality_));
}
SpectraFxHybridPlayback::~SpectraFxHybridPlayback() {
    reset(); // whoever borrows goes before what is lent
    state_->renderer.release();
    call(PlaybackDo_FREE_KERNELS);
}

int64_t SpectraFxHybridPlayback::call(int what, int64_t a, int64_t b, const void* numbers) const {
    gfx::DeviceDoor door(state_->device);
    const rows::Inside inside(state_->memory);
    return state_->playback.fn(state_->playback.ctx, PlaybackDo(what), door.door(), a, b, const_cast<void*>(numbers));
}

void SpectraFxHybridPlayback::route(uint32_t cueId, Route value) { state_->routes[cueId] = std::move(value); }
void SpectraFxHybridPlayback::unroute(uint32_t cueId) { state_->routes.erase(cueId); }
void SpectraFxHybridPlayback::clearRoutes() { state_->routes.clear(); }
void SpectraFxHybridPlayback::setGlobalQuality(FxQuality quality) { call(PlaybackDo_QUALITY, int64_t(globalQuality_ = quality)); }
void SpectraFxHybridPlayback::setForceCpuTwin(bool enabled) { call(PlaybackDo_FORCE_TWIN, forceCpuTwin_ = enabled); }
void SpectraFxHybridPlayback::setAccelerationSampler(AccelerationSampler sampler) {
    state_->sampler = std::move(sampler);
    call(PlaybackDo_FIELD, bool(state_->sampler));
}
bool SpectraFxHybridPlayback::hasAccelerationSampler() const { return bool(state_->sampler); }

bool SpectraFxHybridPlayback::dispatch(const SpectraFxCue& cue) {
    const float pose[6] = {cue.position.x, cue.position.y, cue.position.z, cue.direction.x, cue.direction.y, cue.direction.z};
    switch (cue.action) {
        case SpectraFxCue::Action::Move: return call(PlaybackDo_MOVE, int64_t(cue.key), 0, pose);
        case SpectraFxCue::Action::Stop: return call(PlaybackDo_STOP, int64_t(cue.key));
        case SpectraFxCue::Action::Kill: return call(PlaybackDo_KILL, int64_t(cue.key));
        case SpectraFxCue::Action::Play: break;
    }
    int64_t row[11]{};
    const auto found = state_->routes.find(cue.id);
    if (found != state_->routes.end()) {
        const Route& r = found->second;
        row[0] = r.enabled && SpectraFxGpuEmitterLibrary::validName(r.asset);
        row[1] = rows::bits(r.oneShotSeconds);
        row[2] = state_->named(r.sharedPool);
        row[3] = SpectraFxGpuEmitterLibrary::validName(r.sharedPool);
        row[4] = r.sharedPoolCapacity;
        state_->playing = &r;
    }
    std::transform(pose, pose + 6, row + 5, rows::bits);
    return call(PlaybackDo_PLAY, int64_t(cue.key), 0, row);
}

namespace {
// Adds the time that commands took to samples, the sum and the longest.
struct Timed {
    using Clock = std::chrono::steady_clock;
    int64_t* to;
    Clock::time_point start = Clock::now();
    ~Timed() {
        if (!to) return;
        const int64_t us = std::max<int64_t>(0, std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count());
        ++to[0];
        to[2] += us;
        to[4] = std::max(to[4], us);
    }
};
} // namespace

void SpectraFxHybridPlayback::updateGpu(float dt) {
    const Timed timed{cpuEncodeProfiling_ && dt >= 0 && dt <= 0.1f ? now_ + 33 : nullptr};
    call(PlaybackDo_UPDATE, rows::bits(dt), 0);
}
void SpectraFxHybridPlayback::updateGpu(float dt, render::float3 cameraEye, render::float3 cameraForward) {
    const Timed timed{cpuEncodeProfiling_ && dt >= 0 && dt <= 0.1f ? now_ + 33 : nullptr};
    state_->lastEye = state_->eye = cameraEye;
    state_->forward = cameraForward;
    call(PlaybackDo_UPDATE, rows::bits(dt), 1);
}
bool SpectraFxHybridPlayback::prepareRenderView(render::float3 eye, render::float3 forward) {
    state_->eye = eye;
    state_->forward = forward;
    return call(PlaybackDo_SEE);
}
void SpectraFxHybridPlayback::renderGpu(const render::mat4& viewProj, render::float3 cameraRight, render::float3 cameraUp) {
    const Timed timed{cpuEncodeProfiling_ ? now_ + 34 : nullptr};
    state_->viewProj = &viewProj;
    state_->right = cameraRight;
    state_->up = cameraUp;
    call(PlaybackDo_SHOW);
}

void SpectraFxHybridPlayback::publishGpuImpacts(SpectraFxEmitterEventRouter& router, size_t maxEvents) {
    state_->router = &router;
    call(PlaybackDo_TELL_HITS, int64_t(std::min<size_t>(maxEvents, INT32_MAX)));
}
void SpectraFxHybridPlayback::playGpuImpactEffects(size_t maxEffects) { call(PlaybackDo_PLAY_HITS, int64_t(std::min<size_t>(maxEffects, INT32_MAX))); }

bool SpectraFxHybridPlayback::resetPresentation() { return call(PlaybackDo_CLEAR); }
void SpectraFxHybridPlayback::reset() { call(PlaybackDo_RESET); }

template<class Visit> void SpectraFxHybridPlayback::live(Visit&& visit) const {
    for (int64_t i = 0;; ++i) {
        const int64_t owner = call(PlaybackDo_LIVE, i);
        if (owner < 0) return;
        const auto at = size_t(uint32_t(owner));
        if (owner >> 32 ? visit(*state_->arenas[at]) : visit(*state_->emitters[at])) return;
    }
}
namespace {
template<class T> void add(std::vector<T>& all, std::optional<T> one) {
    if (one) all.push_back(std::move(*one));
}
template<class T> void add(std::vector<T>& all, std::vector<T> more) {
    for (auto& t : more) all.push_back(std::move(t));
}
template<class T> std::vector<T> first(std::vector<T> all, size_t limit) {
    std::ranges::sort(all, {}, &T::publication);
    if (all.size() > limit) all.resize(limit);
    return all;
}
template<class T> std::optional<T> only(std::optional<T> one, uint64_t publication) {
    return one && one->publication == publication ? std::move(one) : std::nullopt;
}
template<class Owner> constexpr bool kIsPool = std::is_same_v<Owner, SpectraFxGpuSharedArena>;
} // namespace

std::vector<LiveFxTarget> SpectraFxHybridPlayback::liveAppearanceTargets(size_t limit) const {
    std::vector<LiveFxTarget> all;
    live([&]<class Owner>(Owner& o) {
        if constexpr (kIsPool<Owner>) add(all, o.liveAppearanceTargets());
        else add(all, o.liveAppearanceTarget());
        return false;
    });
    return first(std::move(all), limit);
}
std::optional<LiveFxTarget> SpectraFxHybridPlayback::liveAppearanceTarget(uint64_t publication) const {
    std::optional<LiveFxTarget> found;
    if (publication) live([&]<class Owner>(Owner& o) {
        if constexpr (kIsPool<Owner>) found = o.liveAppearanceTarget(publication);
        else found = only(o.liveAppearanceTarget(), publication);
        return found.has_value();
    });
    return found;
}
bool SpectraFxHybridPlayback::publishLiveAppearance(uint64_t publication, uint64_t version, const LiveFxAppearance& value) {
    bool done = false;
    if (publication) live([&](auto& o) { return done = o.publishLiveAppearance(publication, version, value); });
    return done;
}
std::vector<LiveSpawnEmissionTarget> SpectraFxHybridPlayback::liveSpawnEmissionTargets(size_t limit) const {
    std::vector<LiveSpawnEmissionTarget> all;
    live([&]<class Owner>(Owner& o) {
        if constexpr (kIsPool<Owner>) add(all, o.liveSpawnEmissionTargets());
        else add(all, o.liveSpawnEmissionTarget());
        return false;
    });
    return first(std::move(all), limit);
}
std::optional<LiveSpawnEmissionTarget> SpectraFxHybridPlayback::liveSpawnEmissionTarget(uint64_t publication) const {
    std::optional<LiveSpawnEmissionTarget> found;
    if (publication) live([&]<class Owner>(Owner& o) {
        if constexpr (kIsPool<Owner>) found = o.liveSpawnEmissionTarget(publication);
        else found = only(o.liveSpawnEmissionTarget(), publication);
        return found.has_value();
    });
    return found;
}
bool SpectraFxHybridPlayback::publishLiveSpawnEmission(uint64_t publication, uint64_t version, const LiveSpawnEmission& value) noexcept {
    bool done = false;
    if (publication) live([&](auto& o) { return done = o.publishLiveSpawnEmission(publication, version, value); });
    return done;
}
bool SpectraFxHybridPlayback::prepareLiveAppearanceFrame() { return call(PlaybackDo_PREPARE); }
bool SpectraFxHybridPlayback::liveAppearanceFrameReady() const { return call(PlaybackDo_LOOKS_READY); }

SpectraFxHybridPlayback::BackendSnapshot SpectraFxHybridPlayback::backendSnapshot() const {
    call(PlaybackDo_SNAPSHOT);
    const auto* v = now_ + kSnapshot;
    return {size_t(v[0]), size_t(v[1]), size_t(v[2]), size_t(v[3]), size_t(v[4]), size_t(v[5]), uint64_t(v[6]), uint64_t(v[7]), uint64_t(v[8])};
}
uint64_t SpectraFxHybridPlayback::usedGpuSlots() const { return uint64_t(call(PlaybackDo_USED)); }
void SpectraFxHybridPlayback::resetStats() { std::fill_n(now_, sizeof(Stats) / sizeof(int64_t), 0); }

} // namespace nemi::fx

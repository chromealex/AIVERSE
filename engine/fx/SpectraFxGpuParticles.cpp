// The C++ side of engine/fledge/gpu_particles.fdg and effect_budget.fdg: births for the GPU, its particles on the CPU, and how many
// effects there may be.
#include "SpectraFxEvolutionKernel.h"
#include "SpectraFxGpuBudgetGovernor.h"
#include "SpectraFxGpuLod.h"
#include "SpectraFxGpuSpawnScheduler.h"
#include "SpectraFxSignificance.h"
#include "engine/fledge/Call.h"
#include <algorithm>
#include <cstddef>
#include <vector>

namespace nemi::fx {
using namespace fledge::detail;

static_assert(sizeof(SpectraFxGpuBirthRun) == sizeof(GpuBirthRun) && offsetof(SpectraFxGpuBirthRun, last) == offsetof(GpuBirthRun, x)
              && offsetof(SpectraFxGpuBirthRun, chance) == offsetof(GpuBirthRun, chance));
static_assert(sizeof(SpectraFxGpuBorn) == sizeof(GpuBorn));

namespace {
GpuBirths row(const SpectraFxGpuSpawnSettings& s) {
    return {s.particlesPerSecond, s.particlesPerMeter, s.startupBurst, s.lifetime, s.speed, s.spread, s.seed, s.maxSpawnsPerFrame,
            int32_t(s.shape), s.radius};
}
} // namespace

bool SpectraFxGpuSpawnScheduler::valid(const SpectraFxGpuSpawnSettings& settings) {
    const GpuBirths set = row(settings);
    const SmallMemory memory;
    return nemi_fdg_gpu_is_births(items(std::span(&set, 1)));
}

bool SpectraFxGpuSpawnScheduler::births(SpectraFxGpuSpawnState& state, float dt, float3 position, float3 direction, float spawnScale,
                                        std::span<const SpectraFxGpuBorn>& born) {
    static thread_local std::vector<SpectraFxGpuBorn> room;
    const GpuBirths set = row(state.settings_);
    if (room.size() < set.most) room.resize(set.most);
    int count = 0;
    {
        const SmallMemory memory;
        count = nemi_fdg_gpu_births(items(std::span(&set, 1)), items(std::span(&state.run_, 1)), dt, position.x, position.y, position.z,
                                    direction.x, direction.y, direction.z, spawnScale, items(std::span(room)));
    }
    if (count < 0) return false;
    const uint64_t wished = uint64_t(state.run_.wished);
    state.stats_.requested += wished;
    state.stats_.dropped += wished - uint64_t(count);
    born = std::span(room).first(size_t(count));
    return true;
}

namespace {
fl_arr_f32 fours(std::span<const float4> v) { return {const_cast<float*>(&v.data()->x), int64_t(v.size() * 4)}; }
} // namespace

size_t spectraFxMoveParticles(std::span<float4> places, std::span<float4> speeds, const SpectraFxEvolutionParams& p, std::span<uint32_t> hits) {
    const SmallMemory memory;
    return size_t(nemi_fdg_gpu_step(fours(places), fours(speeds), p.dt, p.damping, p.acceleration.x, p.acceleration.y, p.acceleration.z, p.groundHeight,
                                    p.restitution, p.tangentRetention, p.collideGround, items(hits)));
}

size_t spectraFxDrawnParticles(std::span<const float4> places, std::span<const float4> speeds, float3 eye, float3 forward,
                               std::span<uint32_t> order, std::span<float4> to) {
    const ThreadMemory memory;
    return size_t(nemi_fdg_gpu_drawn(fours(places), fours(speeds), eye.x, eye.y, eye.z, forward.x, forward.y, forward.z, items(order), fours(to)));
}

bool spectraFxEvolveParticle(float4& place, float4& speed, const SpectraFxEvolutionParams& p, float& remaining) {
    uint32_t number = 0;
    const bool hit = spectraFxMoveParticles({&place, 1}, {&speed, 1}, p, {&number, 1}) != 0;
    float4 drawn{};
    const bool lives = spectraFxDrawnParticles({&place, 1}, {&speed, 1}, {}, {}, {&number, 1}, {&drawn, 1}) != 0;
    remaining = lives ? drawn.w : 0.0f;
    return hit;
}

bool SpectraFxGpuLodSettings::validate() const { return nemi_fdg_emitter_is_distance(nearDistance, farDistance, farSpawnScale); }

float SpectraFxGpuLodSettings::spawnScale(float distance) const {
    return nemi_fdg_emitter_share_at(nearDistance, farDistance, farSpawnScale, cullBeyondFar, distance);
}

bool SpectraFxGpuBudgetGovernor::configure(const Config& cfg) {
    if (!nemi_fdg_effect_is_budget(cfg.targetFrameMs, cfg.minSpawnScale, cfg.throttlePerSecond, cfg.recoverPerSecond, cfg.smoothSeconds)) return false;
    config_ = cfg;
    reset();
    return true;
}

void SpectraFxGpuBudgetGovernor::observe(float gpuFrameMs, float dt) {
    const SmallMemory memory;
    const int what = nemi_fdg_effect_observe(config_.targetFrameMs, config_.minSpawnScale, config_.throttlePerSecond, config_.recoverPerSecond,
                                             config_.smoothSeconds, items(std::span(state_)), gpuFrameMs, dt);
    if (what == 0) return;
    if (what == 1) {
        ++stats_.invalidSamples;
        return;
    }
    ++stats_.samples;
    stats_.throttles += what == 3;
    stats_.recoveries += what == 4;
    stats_.filteredFrameMs = state_[0];
    stats_.spawnScale = state_[1];
}

bool SpectraFxSignificance::configure(const Config& cfg) {
    if (!nemi_fdg_effect_is_weights(cfg.nearDistance, cfg.farDistance, cfg.targetRadiusPixels, cfg.peripheralMultiplier, cfg.behindMultiplier)) return false;
    config_ = cfg;
    return true;
}

float SpectraFxSignificance::score(const SpectraFxCue& cue, const SpectraFxView& view) const {
    static_assert(offsetof(SpectraFxView, up) == 9 * sizeof(float));
    const float own = weights_.empty() ? 1.0f : eventWeight(cue.id);
    const SmallMemory memory;
    return nemi_fdg_effect_weight(config_.nearDistance, config_.farDistance, config_.targetRadiusPixels, config_.peripheralMultiplier, config_.behindMultiplier,
                                  items(std::span(&view.eye.x, 12)), view.projectionYScale, float(view.width), float(view.height), cue.position.x,
                                  cue.position.y, cue.position.z, cue.scale, own);
}

} // namespace nemi::fx

// SpectraFX GPU emitter scheduler. Presentation-only, independent of the game,
// ECS authority and graphics backends. The caller provides a safe-point spawn
// callback; failed GPU allocations are dropped rather than replayed later.
#pragma once

#include <cstdint>
#include <span>
#include <utility>
#include "../render/Math3D.h"
#include "ParticleSystem.h"
#include "FxLiveEmission.h"
#include <optional>

namespace nemi::fx {

struct SpectraFxGpuSpawnSettings {
    float particlesPerSecond=0;
    float particlesPerMeter=0;
    uint32_t startupBurst=0;
    float lifetime=1;
    float speed=1;
    float spread=0;
    uint32_t seed=1;
    // Each frame's burst/rate emission is capped before GPU allocation.
    uint32_t maxSpawnsPerFrame=256;
    FxShape shape=FxShape::Point;
    float radius=0;
};

struct SpectraFxGpuSpawnStats {
    uint64_t requested=0,accepted=0,dropped=0;
};

// What a spawner keeps between two steps, read in place by Fledge (gpu_particles.fdg).
struct SpectraFxGpuBirthRun {
    double byTime=0,byWay=0,wished=0; // the parts of particles that are due; the wishes of the last step
    render::float3 last{};
    uint32_t chance=1,started=0;
};

struct SpectraFxGpuBorn {
    render::float3 position,velocity;
};

struct SpectraFxGpuSpawnState {
    SpectraFxGpuSpawnSettings settings_{};
    LiveSpawnEmissionData liveRevision_{};
    SpectraFxGpuSpawnStats stats_{};
    SpectraFxGpuBirthRun run_{};
};

// Standalone callers own one value. Arena systems pass the live component
// directly to the same functions, including RNG and fractional carries.
class SpectraFxGpuSpawnScheduler {
    SpectraFxGpuSpawnState state_{};
public:
    // Constructor does not perform actual GPU uploads.
    bool configure(const SpectraFxGpuSpawnSettings& settings) {return configureState(state_,settings);}
    static bool configureState(SpectraFxGpuSpawnState& state,const SpectraFxGpuSpawnSettings& settings) {
        if(!valid(settings))return false;
        state.settings_=settings;
        resetState(state);
        LiveSpawnEmissionRevision::activate(state.liveRevision_);
        return true;
    }
    void reset() {resetState(state_);}
    static void resetState(SpectraFxGpuSpawnState& state) {
        state.liveRevision_={};
        state.stats_={};
        state.run_={};
        state.run_.chance=state.settings_.seed ? state.settings_.seed : 1u;
    }
    LiveSpawnEmission liveEmissionValue()const noexcept {return emissionValue(state_);}
    static LiveSpawnEmission emissionValue(const SpectraFxGpuSpawnState& state) noexcept {
        const auto& settings_=state.settings_;
        return {settings_.particlesPerSecond,settings_.particlesPerMeter,settings_.lifetime,settings_.speed,settings_.spread};
    }
    std::optional<LiveSpawnEmissionTarget> liveEmissionTarget(std::string name)const {
        return emissionTarget(state_,std::move(name));
    }
    static std::optional<LiveSpawnEmissionTarget> emissionTarget(const SpectraFxGpuSpawnState& state,std::string name){
        const auto& revision=state.liveRevision_;
        if(!revision.publication_||!emissionValue(state).valid())return {};
        return LiveSpawnEmissionTarget{revision.publication_,revision.version_,emissionValue(state),std::move(name)};
    }
    bool publishLiveEmission(uint64_t publication,uint64_t version,const LiveSpawnEmission& value)noexcept{
        return publishEmission(state_,publication,version,value);
    }
    static bool publishEmission(SpectraFxGpuSpawnState& state,uint64_t publication,uint64_t version,const LiveSpawnEmission& value)noexcept{
        if(!value.valid()||!LiveSpawnEmissionRevision::advance(state.liveRevision_,publication,version))return false;
        auto& settings_=state.settings_;
        // Never call configure/reset here. Carries (fractional particle
        // units), RNG, previous pose, started flag and counters stay intact.
        settings_.particlesPerSecond=value.particlesPerSecond;
        settings_.particlesPerMeter=value.particlesPerMeter;
        settings_.lifetime=value.particleLifetime;
        settings_.speed=value.particleSpeed;
        settings_.spread=value.spread;
        return true;
    }
    void invalidateLiveEmission()noexcept{state_.liveRevision_={};}
    void pauseDistanceTracking(render::float3 pos) {
        state_.run_.last=pos;
        state_.run_.started=1;
    }

    template<class Emit>
    bool tick(float dt,render::float3 position,render::float3 direction,
              float spawnScale,Emit&& emit) {
        return tickState(state_,dt,position,direction,spawnScale,std::forward<Emit>(emit));
    }
    template<class Emit>
    static bool tickState(SpectraFxGpuSpawnState& state,float dt,render::float3 position,
                          render::float3 direction,float spawnScale,Emit&& emit) {
        std::span<const SpectraFxGpuBorn> born;
        if(!births(state,dt,position,direction,spawnScale,born))return false;
        const float life=state.settings_.lifetime;
        for(const auto& b:born) {
            if(emit(b.position,b.velocity,life)) ++state.stats_.accepted;
            else ++state.stats_.dropped;
        }
        return true;
    }
    // The births of a step; they stay until the next call on this thread. False for wrong numbers.
    static bool births(SpectraFxGpuSpawnState& state,float dt,render::float3 position,render::float3 direction,
                       float spawnScale,std::span<const SpectraFxGpuBorn>& born);
    static bool valid(const SpectraFxGpuSpawnSettings& settings);

    const SpectraFxGpuSpawnStats& stats() const {return state_.stats_;}
    const SpectraFxGpuSpawnSettings& settings() const {return state_.settings_;}
};

inline float spectraFxSpawnQualityScale(FxQuality quality) {
    switch(quality) {
    case FxQuality::Off: return 0;
    case FxQuality::Low: return 0.4f;
    case FxQuality::Medium: return 0.7f;
    case FxQuality::High: return 1.0f;
    }
    return 0;
}

} // namespace nemi::fx

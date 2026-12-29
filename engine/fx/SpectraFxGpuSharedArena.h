// SpectraFX opt-in homogeneous shared GPU particle arena (engine/fledge/fx_arena.fdg).
//
// Several independent presentation emitters share ONE GPU particle storage pool, ONE evolution dispatch and ONE billboard draw. Each emitter
// still owns a spawn scheduler, pose and generation-safe slots. Only effects with identical authored appearance and physical environment can
// inhabit an arena; heterogeneous effects remain in HybridPlayback. No authoritative ECS or network/save state is read or modified.
#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "SpectraFxGpuBillboardRenderer.h"
#include "SpectraFxGpuLod.h"
#include "SpectraFxGpuParticleSlots.h"
#include "SpectraFxGpuSpawnScheduler.h"

namespace nemi::fx {

class SpectraFxGpuSharedArena {
public:
    static constexpr size_t kMaxEmitterSources = 64;
    struct Config {
        uint32_t particles = 8192;
        SpectraFxGpuEnvironment environment{};
        SpectraFxGpuBillboardRenderer::Appearance appearance{};
        bool gpuIndirectCompaction = false;
    };
    struct EmitterConfig {
        SpectraFxGpuSpawnSettings spawn{};
        SpectraFxGpuLodSettings lod{};
        FxQuality quality = FxQuality::High;
    };
    struct Stats {
        uint64_t created = 0, removed = 0;
        uint64_t submitted = 0, rejected = 0;
        uint64_t gpuSteps = 0, gpuCompacted = 0, indirectUnavailable = 0;
        uint64_t appearanceUploads = 0, appearanceUploadFailures = 0;
    };

    SpectraFxGpuSharedArena();
    SpectraFxGpuSharedArena(const SpectraFxGpuSharedArena&) = delete;
    SpectraFxGpuSharedArena& operator=(const SpectraFxGpuSharedArena&) = delete;
    ~SpectraFxGpuSharedArena(); // call shutdown before device destruction

    bool init(gfx::Device& device, Config config, gfx::ComputeHandle sharedEvolution = {}, gfx::ComputeHandle sharedCompaction = {});
    bool addEmitter(uint64_t generationSafeKey, EmitterConfig config, render::float3 position = {}, render::float3 direction = {0, 1, 0});
    bool moveEmitter(uint64_t key, render::float3 position, render::float3 direction = {0, 1, 0});
    // Without killExisting the old particles finish naturally. Kill needs a point where shared buffers may change, outside of encoders.
    bool removeEmitter(uint64_t key, bool killExisting = false);

    // Only scales new births.
    void setGlobalQuality(FxQuality quality) { globalQuality_ = quality; }
    FxQuality globalQuality() const { return globalQuality_; }
    void setExternalSpawnScale(float scale);

    // Once in each frame after beginFrame, before the scene pass: one dispatch for all.
    bool update(float dt, render::float3 cameraEye);

    std::vector<LiveSpawnEmissionTarget> liveSpawnEmissionTargets() const;
    std::optional<LiveSpawnEmissionTarget> liveSpawnEmissionTarget(uint64_t publication) const;
    bool publishLiveSpawnEmission(uint64_t publication, uint64_t version, const LiveSpawnEmission& value) noexcept;
    std::vector<LiveFxTarget> liveAppearanceTargets() const;
    std::optional<LiveFxTarget> liveAppearanceTarget(uint64_t publication) const;
    bool publishLiveAppearance(uint64_t publication, uint64_t version, const LiveFxAppearance& value);
    // Outside of encoders; also while the presentation is paused, without a step.
    bool prepareLiveAppearanceFrame();
    bool liveAppearanceReady() const noexcept { return now(2) != 0; }

    // One draw for all sources.
    bool render(const render::mat4& viewProj, render::float3 cameraRight, render::float3 cameraUp);

    bool ready() const { return state_ && now(0); }
    size_t emitterCount() const { return state_ ? size_t(now(1)) : 0; }
    uint32_t aliveParticles() const { return pool(20); }
    uint32_t capacity() const { return pool(0); }
    uint64_t nominalGpuBytes() const;
    Stats stats() const;
    const std::string& lastError() const { return error_; }
    void shutdown();

private:
    struct State;
    static const int64_t kNothing[32];
    int64_t now(int what) const { return now_[what]; }
    uint32_t pool(int what) const { return state_ ? uint32_t(reinterpret_cast<const int64_t*>(now_[4])[what]) : 0u; }
    int64_t call(int what, int64_t a = 0, int64_t b = 0, const void* numbers = nullptr) const;
    std::optional<LiveFxTarget> look(int what, int64_t which) const;
    std::optional<LiveSpawnEmissionTarget> flow(int what, int64_t which) const;
    void count(Stats& to) const;
    std::unique_ptr<State> state_;
    const int64_t* now_ = kNothing; // the numbers of fx_arena.fdg
    Stats before_{}; // of the times before the last init
    float externalSpawnScale_ = 1.0f;
    FxQuality globalQuality_ = FxQuality::High;
    mutable std::string error_;
};

} // namespace nemi::fx

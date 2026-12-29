// SpectraFX opt-in hybrid presentation emitter (engine/fledge/fx_emitter.fdg).
// Selects exactly one owner (CPU ParticleSystem or GPU slot pool) for a batch. A backend failure is explicit: no silent dual-simulation or
// mid-frame migration of authoritative state. Call only on the device/render thread.
#pragma once
#include <array>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "ParticleSystem.h"
#include "SpectraFxExecutionPolicy.h"
#include "SpectraFxGpuBillboardRenderer.h"
#include "SpectraFxGpuLod.h"
#include "SpectraFxGpuParticleSlots.h"
#include "SpectraFxGpuSpawnScheduler.h"

namespace nemi::fx {

// A visual hit of a particle on the ground, never one of the game.
struct SpectraFxGpuImpact {
    SpectraFxGpuParticleHandle particle;
    render::float3 position{};
};
struct SpectraFxGpuImpactStats {
    uint64_t requested=0,delivered=0,discarded=0,unsupported=0;
};

class SpectraFxHybridEmitter {
public:
    struct Config {
        SpectraFxBackendRequest backend;
        std::string cpuEffect;
        // Optional authored CPU sub-effect on visual GPU ground impact.
        // Requires environment.reportImpacts and is rate-capped by playback.
        std::string impactEffect;
        SpectraFxGpuBillboardRenderer::Appearance appearance{};
        SpectraFxGpuEnvironment environment{};
        SpectraFxGpuSpawnSettings spawning{};
        SpectraFxGpuLodSettings lod{};
        FxQuality quality=FxQuality::High;
        bool autoSpawnGpu=true;
        // Experimental Metal-only GPU live-slot compaction + indirect draw.
        // False by default until GPU/Metal acceptance; legacy draw is fallback.
        bool gpuIndirectCompaction=false;
        // Explicit experimental opt-in for alpha effects that can tolerate
        // unsorted GPU drawing. Otherwise alpha requires CPU sorting.
        bool allowUnsortedAlpha=false;
        // Explicit Metal GPU back-to-front alpha sort. CPU remains default.
        bool gpuSortAlpha=false;
        // How the emitter runs when the GPU backend is not selected:
        // Twin   = the SAME asset on the CPU twin of the compute kernel,
        //          drawn by the same billboard renderer (default);
        // Effect = legacy: play the separately authored cpuEffect.
        enum class CpuFallback : uint8_t { Twin, Effect };
        CpuFallback cpuFallback=CpuFallback::Twin;
    };

    SpectraFxHybridEmitter();
    ~SpectraFxHybridEmitter(); // stop() goes before the end of the device
    SpectraFxHybridEmitter(const SpectraFxHybridEmitter&) = delete;
    SpectraFxHybridEmitter& operator=(const SpectraFxHybridEmitter&) = delete;

    // With the sorting that alpha blending wants, unless the author allows it unsorted.
    static SpectraFxBackendRequest effectiveRequest(const Config& config);

    // No particles yet: GPU emits are explicit or by the scheduler at buffer-safe points, the CPU fallback plays an authored effect. What is
    // shared stays with its owner, who outlives this.
    bool begin(gfx::Device& device, ParticleSystem& cpu, Config config, float3 origin = {0, 0, 0}, float3 direction = {0, 1, 0},
               SpectraFxGpuBillboardRenderer* sharedRenderer = nullptr, gfx::ComputeHandle sharedEvolution = {}, gfx::ComputeHandle sharedAlphaSort = {},
               gfx::ComputeHandle sharedCompaction = {});

    SpectraFxGpuParticleHandle emitGpu(const SpectraFxGpuSeed& seed);
    bool killGpu(SpectraFxGpuParticleHandle handle);

    // Between beginFrame/endFrame and outside rendering passes. For CPU effects the caller updates the shared ParticleSystem once for the scene.
    bool updateGpu(float dt);
    void setSortView(render::float3 eye, render::float3 forward);
    // Per view, after the once-per-frame update and BEFORE the target's render pass opens. No spawn/age/compute step.
    bool prepareRenderView(render::float3 eye, render::float3 forward);

    // Only scale new visual spawns.
    void setGlobalQuality(FxQuality quality) {globalQuality_=quality;}
    FxQuality globalQuality() const {return globalQuality_;}
    void setExternalSpawnScale(float scale);
    // Applied equally to the compute kernel and its CPU twin; false for numbers beyond 1000.
    bool setExternalAcceleration(float3 acceleration);
    float3 origin() const {return origin_;}
    float3 externalAcceleration() const {return externalAcceleration_;}

    void updateLod(render::float3 cameraEye);
    void moveOrigin(float3 pos, float3 direction = {0, 1, 0});
    SpectraFxGpuSpawnStats spawnStats() const {return {uint64_t(now_[22]),uint64_t(now_[23]),uint64_t(now_[24])};}
    // Hits on the ground, on the RHI owner thread; never of a slot that was taken again.
    template<class Callback>
    void drainGpuImpacts(Callback&& callback, size_t maxEvents = 128) {
        SpectraFxGpuImpact hit;
        for (size_t i = 0; i < maxEvents; ++i) {
            const int found = nextImpact(hit);
            if (!found) return;
            if (found == 2) callback(hit);
        }
    }
    SpectraFxGpuImpactStats impactStats() const;
    // On Stop/Kill/rollback: nothing that was asked for before is told any more.
    void invalidateGpuImpacts();

    // Inside the scene render pass after updateGpu completed.
    bool renderGpu(const render::mat4& viewProj, render::float3 cameraRight, render::float3 cameraUp);

    // Stop emission and destroy owned GPU resources before the RHI device. Does NOT stop or clear unrelated CPU effects.
    void stop(bool killCpu = true);

    std::optional<LiveSpawnEmissionTarget> liveSpawnEmissionTarget() const;
    bool publishLiveSpawnEmission(uint64_t publication, uint64_t version, const LiveSpawnEmission& value) noexcept;
    std::optional<LiveFxTarget> liveAppearanceTarget() const;
    bool publishLiveAppearance(uint64_t publication, uint64_t version, const LiveFxAppearance& value) noexcept;

    // Slot path (GPU compute OR its CPU twin) owns the particles.
    bool slotsActive() const {return now_[0]&&(now_[1]||now_[2])&&gpuResourcesHeld();}
    bool gpuActive() const {return slotsActive()&&!now_[2];}
    bool cpuTwinActive() const {return slotsActive()&&now_[2];}
    bool cpuActive() const {return now_[0]&&!now_[1]&&now_[3];}
    bool suspended() const {return now_[4]!=0;}
    SpectraFxExecutionBackend backend() const {return now_[1]?SpectraFxExecutionBackend::Gpu:SpectraFxExecutionBackend::Cpu;}
    const SpectraFxBackendDecision& decision() const {return decision_;}
    const Config& config() const {return config_;}
    // True even after a GPU->CPU transition until the old GPU buffers have been safely retired. Include these slots in playback budgets.
    bool gpuResourcesHeld() const {return pool(31)!=0;}
    bool hasDeferredGpuRelease() const {return now_[5]!=0;}
    uint64_t deferredGpuSince() const {return uint64_t(now_[6]);}
    // At an outside-pass safe point once each frame: three newer frames free what the GPU may have read. Without frame numbers it waits for stop().
    bool collectDeferredGpuRelease();
    // Keeps the GPU resources that still wait.
    void stopCpuOnly(bool killCpu = true);
    uint64_t deferredGpuReleases() const {return uint64_t(now_[29]);}
    uint64_t gpuRuntimeFallbacks() const {return uint64_t(now_[28]);}
    uint64_t gpuSortedFrames() const {return uint64_t(now_[25]);}
    uint64_t gpuCompactedFrames() const {return uint64_t(now_[26]);}
    uint64_t gpuCompactionFallbacks() const {return uint64_t(now_[27]);}
    const std::string& status() const {return status_;}
    uint32_t gpuActiveParticles() const {return uint32_t(pool(20));}
    uint64_t nominalGpuBytes() const;

private:
    struct State;
    static constexpr size_t kFacts = 35;
    int64_t call(int what, int64_t a = 0, int64_t b = 0, const void* numbers = nullptr) const;
    int nextImpact(SpectraFxGpuImpact& hit);
    int64_t pool(int what) const {return now_[10]?reinterpret_cast<const int64_t*>(now_[10])[what]:0;}
    void say() const;
    std::unique_ptr<State> state_;
    std::array<int64_t, kFacts> rest_{}; // the numbers of the time before
    const int64_t* now_ = rest_.data(); // the numbers of fx_emitter.fdg
    Config config_{};
    SpectraFxBackendDecision decision_{};
    float3 origin_{};
    float3 externalAcceleration_{};
    FxQuality globalQuality_ = FxQuality::High;
    mutable std::string status_;
};
} // namespace nemi::fx

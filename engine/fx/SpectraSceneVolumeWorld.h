// Volumes of gas, of shapes and of both that a scene shows. They know nothing of entities or of a game; which begin and end, how they follow
// and when they tick is decided in engine/fledge/volume_scene.fdg.
#pragma once
#include "SpectraFunctionalBatch.h"
#include "SpectraGpuVolumeRenderer.h"
#include "SpectraGraphRuntime.h"
#include "SpectraSceneVolumetricParticles.h"
#include "SpectraVolumeGraph.h"
#include <array>
#include <map>
#include <memory>
#include <set>
#include <string>

namespace nemi::spectra::volume {
// A renderer for the main view and one for each of a few others.
class VolumeViewRenderers {
public:
    static constexpr size_t secondaryCapacity = 4;
    GpuVolumeRenderer* acquire(uint64_t key); // 0: the main view; nullptr if there are too many
    void retain(const std::set<uint64_t>& live);
    void shutdown();
    size_t allocatedBytes() const;

private:
    struct View {
        uint64_t key = 0;
        std::unique_ptr<GpuVolumeRenderer> renderer;
    };
    GpuVolumeRenderer primary_;
    std::array<View, secondaryCapacity> others_{};
};

class VolumeInstance final {
public:
    bool init(gfx::Device& device, const Asset& asset, float3 anchor = {}, const fx::SdfResourceReader& reader = {}, float scale = 1.f,
              const functional::SceneFunctionalAsset* analytic = nullptr);
    // "follow" carries the whole gas along, "trail" only its sources and lamps, "world" nothing.
    bool follow(float3 anchor);
    void shutdown();
    bool step();
    bool clear(bool retrigger);
    bool trigger();
    // A source for the next tick that is accepted.
    bool deposit(const Source& source);
    // The weather of a game; without it the gas has the wind and the gravity of its asset.
    void applyEnvironment(const DataInterfaceRegistry* registry);
    bool hasImpulse() const { return bool(asset_.impulse); }
    bool published() const { return grid_ && grid_->published(); }
    const std::string& error() const { return error_; }
    float3 center() const;
    size_t bytes() const { return (grid_ ? grid_->stats().allocatedBytes : 0) + renderer_.allocatedBytes(); }
    GpuGasGrid* grid() { return grid_.get(); }
    gfx::TextureHandle draw(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth, uint64_t viewKey = 0);
    // With shapes: what each gives adds up, neither changes the other.
    gfx::TextureHandle drawMixed(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                                 const functional::SceneFunctionalAsset& source, float seconds, uint64_t viewKey = 0);
    void retainViews(const std::set<uint64_t>& live) { renderer_.retain(live); }
    const RenderSettings& renderSettings() const { return settings_; }
    bool setRenderSettings(const RenderSettings& settings);
    std::optional<fx::LiveFxTarget> liveAppearanceTarget(const std::string& name) const;
    bool publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value);
    const fx::LiveFxAppearance& liveAppearance() const noexcept { return liveAppearance_.value(); }

private:
    bool fail(const std::string& why);
    GpuVolumeRenderer* rendererFor(uint64_t viewKey, Material& material);
    std::unique_ptr<GpuGasGrid> grid_;
    std::optional<functional::SceneFunctionalAsset> analytic_;
    uint64_t analyticTicks_ = 0;
    VolumeViewRenderers renderer_;
    Asset asset_;
    fx::LiveGpuFxAppearanceState liveAppearance_{};
    std::vector<Source> deposits_;
    RenderSettings settings_;
    float3 anchor_{};
    std::string error_;
};

struct SceneHybridDefinition {
    Json graph;
    ParticleVolumeCoupling coupling;
    bool particleDepthAware = false;
};
struct SceneVolumeSource {
    std::string identity, effect;
    uint32_t revision = 0;
    float3 anchor{};
    const Asset* asset = nullptr; // the pointers only while `synchronize` runs
    const SceneHybridDefinition* hybrid = nullptr;
    float3 direction{0, 1, 0};
    std::map<std::string, float> parameters;
    float scale = 1.f;
    const functional::SceneFunctionalAsset* analytic = nullptr;
};
// A change of colors is one change for the gas and its particles: it is shown when both were drawn with it.
struct LiveVolumeAppearanceDrawGate {
    bool gasPending = false, particlesPending = false;
    void begin(bool coupled) noexcept { gasPending = true, particlesPending = coupled; }
    void gasDrawn(bool ok) noexcept { gasPending = gasPending && !ok; }
    void particlesDrawn(bool ok) noexcept { particlesPending = particlesPending && !ok; }
    bool ready() const noexcept { return !gasPending && !particlesPending; }
};

// A volume begins again when its revision changes, not when its owner moves.
class SceneVolumeWorld final {
public:
    static constexpr size_t capacity = 4;
    void clear();
    bool active() const { return !entries_.empty() || functional_.size() != 0; }
    bool renderable() const;
    bool hasDepthParticles() const;
    const std::string& error() const { return error_; }
    // What last went wrong with each effect, until it is drawn again; hosts show it. Fields without a gas are one entry.
    static constexpr const char* kFunctionalBatchKey = "(functional batch)";
    const std::map<std::string, std::string>& effectErrors() const { return effectErrors_; }
    size_t size() const { return entries_.size(); }
    size_t bytes() const;
    bool registerFunctionalAsset(const std::string& name, const functional::SceneFunctionalAsset& asset) { return functional_.registerAsset(name, asset); }
    bool hasFunctionalAsset(const std::string& name) const { return functional_.hasAsset(name); }
    const functional::SceneFunctionalAsset* functionalAsset(const std::string& name) const { return functional_.asset(name); }
    void unregisterFunctionalAsset(const std::string& name) { functional_.unregisterAsset(name); }
    bool synchronizeFunctional(const std::vector<functional::SceneFunctionalSource>& rows);
    const functional::SceneFunctionalStats& functionalStats() const { return functionalStats_; }
    // For all fields without a gas.
    bool setFunctionalSettings(const Material& material, const RenderSettings& settings);
    void synchronize(gfx::Device& device, const std::vector<SceneVolumeSource>& rows, const fx::SdfResourceReader& reader);
    std::vector<fx::LiveFxTarget> liveAppearanceTargets() const;
    std::optional<fx::LiveFxTarget> liveAppearanceTarget(uint64_t publication) const;
    bool publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value);
    bool liveAppearanceFrameReady() const noexcept;
    // Into the volume of that identity, in the world.
    bool deposit(const std::string& identity, const Source& source);
    GpuVolumeView view(const std::string& identity);
    void applyEnvironment(const DataInterfaceRegistry* registry);
    void setView(const fx::SpectraFxView& view);
    void drawParticles(const fx::FxFog& fog = {}, render::Renderer3D* renderer = nullptr);
    void step(float dt);
    void retainViews(const std::set<uint64_t>& live);
    // The picture with all volumes, or none if there is nothing to add.
    gfx::TextureHandle compose(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth, uint64_t viewKey = 0);

private:
    struct Entry {
        std::string effect;
        uint32_t revision;
        float phase;
        std::unique_ptr<VolumeInstance> instance;
        std::unique_ptr<GraphRuntime> particles;
        ParticleVolumeCoupling coupling;
        bool failed;
        float scale;
        bool particleDepthAware, hasAnalytic;
        LiveVolumeAppearanceDrawGate gate{};
        bool edited() const { return gate.particlesPending || instance->liveAppearance() != fx::LiveFxAppearance{}; }
        bool readsDepth() const { return particles && particleDepthAware && !failed; }
    };
    static std::optional<fx::LiveFxTarget> target(const Entry& e);
    bool admit(gfx::Device& device, const SceneVolumeSource& row, const fx::SdfResourceReader& reader);
    bool fail(const std::string& effect, const std::string& why);
    gfx::TextureHandle addFields(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth, uint64_t viewKey);
    gfx::TextureHandle addParticles(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth);
    std::map<std::string, Entry> entries_;
    functional::SceneFunctionalScheduler functional_;
    VolumeViewRenderers functionalRenderer_;
    Material functionalMaterial_{};
    RenderSettings functionalSettings_ = [] {
        RenderSettings s;
        s.screenQuality.enabled = true;
        return s;
    }();
    functional::SceneFunctionalStats functionalStats_{};
    VolumetricParticleDepthTarget depthTarget_;
    std::map<std::string, std::string> effectErrors_;
    std::string error_;
};
} // namespace nemi::spectra::volume

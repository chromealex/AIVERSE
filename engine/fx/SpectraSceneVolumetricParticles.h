// Clouds of particles that a scene shows. Who they are comes from its owner, and what the graphics card has of them never goes back to the
// simulation. Which begin and end is decided in engine/fledge/volume_scene.fdg.
#pragma once
#include "SpectraGraphRuntime.h"
#include "engine/render/Prisma.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace nemi::spectra {

struct SceneVolumetricParticleSource {
    std::string identity, effect;
    uint32_t revision = 0;
    render::float3 position{}, direction{0, 1, 0};
    const Json* graph = nullptr; // only while `synchronize` runs
    std::map<std::string, float> parameters;
    float scale = 1.f;
    bool depthAware = false;
};

// A copy of the picture of a scene to draw onto while its depth is read, after the pass that made it (engine/fledge/volume_pictures.fdg).
class VolumetricParticleDepthTarget final {
public:
    void clear();
    const std::string& error() const { return error_; }
    // `draw` gets the depth and says whether it drew. No picture if anything fails.
    gfx::TextureHandle compose(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth,
                               const std::function<bool(gfx::TextureHandle)>& draw);

private:
    gfx::Device* device_ = nullptr;
    std::shared_ptr<gfx::GpuAllocationBudget> budget_;
    std::array<int64_t, 32> row_{}; // of volume_pictures.fdg
    std::string error_;
};

class SceneVolumetricParticleWorld final {
public:
    static constexpr size_t capacity = 16;
    void clear();
    bool active() const { return !entries_.empty(); }
    bool hasDepth() const;
    const std::string& error() const { return error_; }
    // One that is there stays where it began until its revision changes.
    void synchronize(gfx::Device& device, const std::vector<SceneVolumetricParticleSource>& sources, const fx::SdfResourceReader& reader);
    void prepare(const fx::SpectraFxView& view, float dt);
    std::vector<fx::LiveFxTarget> liveAppearanceTargets() const;
    std::optional<fx::LiveFxTarget> liveAppearanceTarget(uint64_t publication) const;
    bool publishLiveAppearance(uint64_t publication, uint64_t version, const fx::LiveFxAppearance& value);
    // Whether the last frame has shown every change.
    bool liveAppearanceFrameReady() const noexcept;
    void drawInline(const fx::FxFog& fog = {}, render::Renderer3D* renderer = nullptr);
    gfx::TextureHandle composeDepth(gfx::Device& device, const render::PostFrame& frame, gfx::TextureHandle color, gfx::TextureHandle depth);

private:
    struct Entry {
        std::string effect;
        uint32_t revision;
        bool depthAware;
        std::unique_ptr<GraphRuntime> runtime;
        fx::LiveGpuFxAppearanceState appearance{};
        bool pending = false; // a change that no frame has shown
        bool edited() const { return pending || appearance.value() != fx::LiveFxAppearance{}; }
    };
    static std::optional<fx::LiveFxTarget> target(const Entry& e);
    std::map<std::string, Entry> entries_;
    VolumetricParticleDepthTarget depthTarget_;
    bool appearanceFrameReady_ = true;
    std::string error_;
};
} // namespace nemi::spectra

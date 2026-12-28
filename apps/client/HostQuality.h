// Picture quality of the actor and voxel hosts on phones and tablets: the same per-GPU defaults and the same
// QualityGovernor ladder (tiers, then the render resolution where the platform can change it) as GameClient.
// Desktop pictures stay as they are. AIVERSE_ADAPTIVE=off keeps the starting tiers.
#pragma once
#include "engine/platform/Platform.h"
#include "engine/render/QualityGovernor.h"
#include "engine/render/Renderer3D.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace aiverse::client {

class HostQuality {
public:
    // After Renderer3D::init and the host's own shadow tier, which stays the ceiling.
    void start(render::Renderer3D& renderer, const gfx::Device& device) {
        active_ = platform::isTouchDevice();
        if (!active_) return;
        const auto shadows = std::min(renderer.shadowQuality(), render::Renderer3D::defaultQualityFor(device, true));
        const auto lights = render::LightSystem::defaultQualityFor(device, true);
        const auto materials = render::Renderer3D::defaultMaterialQualityFor(device, true);
        governor_.reset(int(shadows), int(lights), int(materials));
        const char* resolution = std::getenv("AIVERSE_RESOLUTION_GOVERNOR");
        governor_.setResolutionSteps(!(resolution && *resolution == '0') && platform::setRenderScaleFactor(1.0f)
                                         ? render::QualityGovernor::kResolutionLevels - 1 : 0);
        apply(renderer, "start");
    }
    // Once per frame of play; frames of loading must not count.
    void update(render::Renderer3D& renderer, double dt) {
        if (active_ && governor_.update(dt)) apply(renderer, governor_.lastChangeDown() ? "down" : "up");
    }

private:
    void apply(render::Renderer3D& renderer, const char* what) {
        renderer.setShadowQuality(render::ShadowQuality(governor_.shadows()));
        renderer.lights.setQuality(render::LightQuality(governor_.lights()));
        renderer.setMaterialQuality(render::MaterialQuality(governor_.materials()));
        if (governor_.resolutionSteps() > 0) platform::setRenderScaleFactor(governor_.resolutionScale());
        std::printf("[quality] %s: shadows %d lights %d materials %d resolution %.3f (window %.1f ms)\n", what, governor_.shadows(),
                    governor_.lights(), governor_.materials(), double(governor_.resolutionScale()), double(governor_.windowMeanMs()));
        std::fflush(stdout);
    }
    render::QualityGovernor governor_;
    bool active_ = false;
};

} // namespace aiverse::client

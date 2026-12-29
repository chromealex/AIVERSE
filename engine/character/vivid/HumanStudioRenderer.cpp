// The light of a studio in the renderer: in a file of its own, so that a program without the renderer can use the rest.
#include "HumanStudioRig.h"

#include <algorithm>
#include <stdexcept>

namespace nemi::vivid {
using render::float3;

void applyHumanStudioLighting(render::Renderer3D& renderer, const HumanStudioLighting& settings, float3 foot, float height) {
    // Shadows cover the stage of the person, whatever the camera shows: with stretched out arms and the floor nearby, not the room.
    const float sh = std::max(.01f, height);
    renderer.setShadowBounds(foot + float3{-.75f, -.05f, -.75f} * sh, foot + float3{.75f, 1.15f, .75f} * sh);
    studio::Rig r;
    if (!nemi_fdg_people_studio_set_up(fledge::detail::given(settings.preset), settings.rotation, settings.gain, render::given(foot), height, r.list())) throw std::invalid_argument("Unknown studio light preset");
    renderer.lighting = render::Lighting{};
    auto& l = renderer.lighting;
    l.fogDensity = 0;
    l.sunDir = r.three(0), l.sunColor = r.three(3), l.sunIntensity = r.n[6];
    l.skyColor = r.three(7), l.groundColor = r.three(10);
    // Portraits have a broad soft key. The contact hardening of the renderer is for a small emitter and made the shadow of a nose hard.
    l.shadowContactHardening = false, l.shadowSoftness = .012f * height;
    renderer.lights.setQuality(render::LightQuality::High);
    for (std::size_t i = 0; i < 3; ++i) {
        auto light = r.lamp(i);
        light.key = std::uint32_t(0x564900 + i);
        renderer.lights.add(light);
    }
}
} // namespace nemi::vivid

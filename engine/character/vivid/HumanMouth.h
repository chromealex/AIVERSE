#pragma once
// VIVID mouth occlusion for imported heads (MetaHuman teeth / gums / tongue): the mouth interior is seen
// through a narrow opening, so it receives a fraction of the room's light. Without that term the teeth glow
// white through parted lips. MetaHuman's own shader uses a mouth-occlusion map; exports do not carry it, so
// VIVID bakes a cavity occlusion into COLOR_0 alpha (Material::vertexOcclusion): darkest at the back of the
// mouth, brightest - still shaded - at the front incisors, by depth behind the most forward tooth vertex
// along the head's forward axis (+Z of the model, the renderbench / glTF facing). Teeth are tinted ivory and
// rougher (no wet plastic glint). Deterministic, CPU, before upload; presentation only.
// The arithmetic is Fledge: engine/fledge/mouth_shade.fdg.
#include "engine/render/Model.h"
#include <functional>

namespace nemi::vivid {

struct HumanMouthSettings {
    float frontOcclusion = 0.55f;   // AO at the front incisors (lips and cheeks still shade them)
    float backOcclusion = 0.08f;    // AO at the back of the mouth
    float depthMeters = 0.045f;     // depth over which AO falls from front to back
    float unitsPerMeter = 1.0f;     // model units per metre (centimetre exports: 100)
    render::float3 ivory{0.93f, 0.88f, 0.79f};
    float minRoughness = 0.45f;
};

// Returns the number of vertices whose occlusion was baked. Requires the CPU vertices and bindWorld.
int occludeHumanMouth(render::Model& m, const std::function<bool(const render::Material&)>& isMouth, const HumanMouthSettings& s = {});

} // namespace nemi::vivid

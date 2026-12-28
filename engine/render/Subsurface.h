// Universal subsurface scattering / translucency block of a material (docs/subsurface.md): leaves, grass, skin, ears, wax, marble, jade, snow,
// ice, curtains, paper, lampshades, plastic, fruit. The code is engine/fledge/subsurface.fdg.
//
// Modes:
//   None    no scattering; the material stays on the ordinary shader permutation (zero cost)
//   Wrap    wrapped diffuse + artistic backlight (no depth)
//   Thin    thin sheet: thinTransmission of the diffuse light goes to the far side (plus optional wrap)
//   Volume  wrap + light transmitted through the object, attenuated by the path length measured in the
//           sun shadow map (local lights: thickness constant or thickness texture), Beer-Lambert with mfp
// Every mode may combine a thin fraction, a phase function (anisotropy g) and a Fresnel loss (ior).
#pragma once
#include "../data/Json.h"
#include "Math3D.h"
#include "SubsurfaceBlock.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace nemi::render {

// The one list of keys, types and ranges: material JSON parsing, MCP validation, Studio panels and docs read it.
struct SubsurfaceParameter {
    std::string key;
    std::string type; // "number", "color", "mode", "bool", "texture", "channel", "preset"
    float min, max, def;
    std::string description;
};
const std::vector<SubsurfaceParameter>& subsurfaceParameters();
const SubsurfaceParameter* subsurfaceParameter(const std::string& key);

// engine/assets/materials/subsurface-presets.json as text, and read.
const std::string& subsurfacePresetText();
const Json& subsurfacePresetCatalog();
std::vector<std::string> subsurfacePresetNames();
// The named preset, or false (s unchanged) when the catalog has no such name.
bool subsurfacePreset(const std::string& name, Subsurface& s);
Subsurface subsurfacePreset(const std::string& name);

// Scales the amount of scattering (strength and wrap width) by a factor, for parameterised sources such
// as an authored scattering distance. Thin transmission, tints and the lobe shape stay.
inline Subsurface scaledSubsurface(Subsurface s, float amount) {
    amount = std::isfinite(amount) ? std::max(amount, 0.0f) : 0.0f;
    s.strength *= amount;
    s.wrap = std::clamp(s.wrap * amount, 0.0f, 1.0f);
    return s;
}

using SubsurfaceWarning = std::function<void(const std::string&)>;
using SubsurfaceTextureLoader = std::function<int(const std::string&)>;
// Keys of subsurfaceParameters(); a string value is a preset name. "preset" is applied first, the other keys
// override it. Unknown keys and out-of-range values are reported through warn (values are clamped).
bool applySubsurfaceJson(Subsurface& s, const Json& o, const SubsurfaceWarning& warn = {}, const SubsurfaceTextureLoader& loadTexture = {});
// Plain JSON of the block (preset name kept as provenance; every value written so the result does not depend
// on the catalog version). Textures are written by their owners (paths are not known here).
Json subsurfaceToJson(const Subsurface& s);

// The block that a reader of models gives as bytes (`More.Scatter` in engine/fledge/exports/render.fdg).
Subsurface subsurfaceFrom(std::string_view bytes);

// The block of the older fields of a Material, for which it gives the same frame.
Subsurface legacySubsurface(float thinTransmission, float sssStrength, float3 sssColor, float sssScale, float sssThickness);

// Five vec4 appended to the model material block U2 (only in the SUBSURFACE permutation, model_draw.fdg):
//   sss0 color.rgb, strength          sss1 transmissionTint.rgb, wrap
//   sss2 thickness / mfp (rgb), thickness
//   sss3 thin * 255 (integer), backlightFalloff, anisotropy, ior
//   sss4 backlight, thickness source (0 none, 1 occlusion slot tex4, 2 metallic-roughness slot tex2), channel,
//        flags (1 local lights, 2 ambient transmission, 4 occlusion on scatter)
struct SubsurfaceGpuRows { float v[5][4]; };
SubsurfaceGpuRows gpuPackSubsurface(const Subsurface& s, int thicknessSource = 0);

} // namespace nemi::render

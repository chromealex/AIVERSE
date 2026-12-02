// Universal subsurface scattering / translucency block of a material (docs/subsurface.md).
//
// One parameter set for every translucent surface: leaves, grass, skin, ears, wax, marble, jade, snow, ice,
// curtains, paper, lampshades, plastic, fruit. Nothing here knows which feature made the material: TerraWeave,
// VIVID, glTF import or a library material only fill these fields or pick a preset from the data catalog
// engine/assets/materials/subsurface-presets.json (embedded as SubsurfacePresetsData.h).
//
// Modes:
//   None    no scattering; the material stays on the ordinary shader permutation (zero cost)
//   Wrap    wrapped diffuse + artistic backlight (no depth)
//   Thin    thin sheet: thinTransmission of the diffuse light goes to the far side (plus optional wrap)
//   Volume  wrap + light transmitted through the object, attenuated by the path length measured in the
//           sun shadow map (local lights: thickness constant or thickness texture), Beer-Lambert with mfp
// Every mode may combine a thin fraction, a phase function (anisotropy g) and a Fresnel loss (ior).
//
// The pre-block fields of Material (thinTransmission, sss*) are kept for old data: an empty block is
// derived from them by legacySubsurface() so the same values produce the same frame (MaterialSubsurface.h).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include "Math3D.h"
#include "../data/Json.h"
#include "SubsurfacePresetsData.h"
#include "SubsurfaceBlock.h"

namespace aiverse::render {

// ------------------------------------------------------------------ parameter catalog
// The one list of keys, types and ranges: material JSON parsing, MCP validation, Studio panels and docs read it.
struct SubsurfaceParameter {
    const char* key;
    const char* type;      // "number", "color", "mode", "bool", "texture", "channel", "preset"
    float min, max, def;
    const char* description;
};
inline const std::vector<SubsurfaceParameter>& subsurfaceParameters() {
    static const std::vector<SubsurfaceParameter> p = {
        {"preset", "preset", 0, 0, 0, "catalog preset to start from (engine/assets/materials/subsurface-presets.json)"},
        {"mode", "mode", 0, 0, 0, "none | wrap | thin | volume"},
        {"color", "color", 0, 4, 1, "linear tint of the scattered light [r,g,b]"},
        {"mfp", "color", 0.0001f, 10, 0.1f, "mean free path, world units: a number or [r,g,b] (volume attenuation)"},
        {"strength", "number", 0, 4, 0, "wrapped-diffuse scatter amount"},
        {"backlight", "number", 0, 8, 0, "backlight amount relative to strength"},
        {"backlightFalloff", "number", 0, 64, 0, "backlight lobe exponent, 0 = from wrap"},
        {"wrap", "number", 0, 1, 0.5f, "wrap width"},
        {"thinTransmission", "number", 0, 1, 0, "fraction of the diffuse light leaving through the far side"},
        {"transmissionTint", "color", 0, 4, 1, "linear tint of transmitted light [r,g,b]"},
        {"thickness", "number", 0, 100, 0, "world units: volume max path and local-light path, 0 = artistic"},
        {"thicknessMap", "texture", 0, 0, 0, "texture whose channel scales thickness (shares the occlusion slot)"},
        {"thicknessChannel", "channel", 0, 3, 1, "r | g | b | a of thicknessMap (glTF: g)"},
        {"anisotropy", "number", -0.95f, 0.95f, 0, "phase g: > 0 forward scattering (leaves, snow, ice)"},
        {"ior", "number", 1, 3, 1, "index of refraction for the Fresnel loss of transmitted light, 1 = none"},
        {"localLights", "bool", 0, 1, 1, "point, spot and grid lights transmit too"},
        {"ambientTransmission", "bool", 0, 1, 1, "thin sheets pass ambient / GI light from the far side"},
        {"occlusionAffectsScatter", "bool", 0, 1, 0, "ambient occlusion also darkens the sun scatter"},
    };
    return p;
}
inline const SubsurfaceParameter* subsurfaceParameter(const std::string& key) {
    for (const auto& p : subsurfaceParameters()) if (key == p.key) return &p;
    return nullptr;
}

// ------------------------------------------------------------------ presets (data)
inline const Json& subsurfacePresetCatalog() {
    static const Json catalog = Json::parse(kSubsurfacePresetsJson);
    return catalog;
}
inline std::vector<std::string> subsurfacePresetNames() {
    std::vector<std::string> out;
    for (const auto& [name, value] : subsurfacePresetCatalog()["presets"].members()) out.push_back(name);
    return out;
}

using SubsurfaceWarning = std::function<void(const std::string&)>;
using SubsurfaceTextureLoader = std::function<int(const std::string&)>;
inline bool applySubsurfaceJson(Subsurface& s, const Json& o, const SubsurfaceWarning& warn = {},
                                const SubsurfaceTextureLoader& loadTexture = {});

// The named preset, or false (s unchanged) when the catalog has no such name.
inline bool subsurfacePreset(const std::string& name, Subsurface& s) {
    const Json& entry = subsurfacePresetCatalog()["presets"][name];
    if (!entry.isObject()) return false;
    Subsurface p;
    applySubsurfaceJson(p, entry);
    p.preset = name;
    s = p;
    return true;
}
inline Subsurface subsurfacePreset(const std::string& name) {
    Subsurface s;
    subsurfacePreset(name, s);
    return s;
}
// Scales the amount of scattering (strength and wrap width) by a factor, for parameterised sources such
// as an authored scattering distance. Thin transmission, tints and the lobe shape stay.
inline Subsurface scaledSubsurface(Subsurface s, float amount) {
    amount = std::isfinite(amount) ? std::max(amount, 0.0f) : 0.0f;
    s.strength *= amount;
    s.wrap = std::clamp(s.wrap * amount, 0.0f, 1.0f);
    return s;
}

// ------------------------------------------------------------------ JSON
inline float subsurfaceClamp(const char* key, float v) {
    const auto* p = subsurfaceParameter(key);
    if (!std::isfinite(v)) return p ? p->def : 0.0f;
    return p ? std::clamp(v, p->min, p->max) : v;
}

// Keys of subsurfaceParameters(); a string value is a preset name. "preset" is applied first, the other keys
// override it. Unknown keys and out-of-range values are reported through warn (values are clamped).
inline bool applySubsurfaceJson(Subsurface& s, const Json& o, const SubsurfaceWarning& warn,
                                const SubsurfaceTextureLoader& loadTexture) {
    auto fail = [&](const std::string& message) { if (warn) warn("subsurface: " + message); return false; };
    if (o.isString()) {
        if (o.str() == "none") { s = Subsurface{}; return true; }
        if (!subsurfacePreset(o.str(), s)) return fail("unknown preset '" + o.str() + "'");
        return true;
    }
    if (o.isNull()) return true;
    if (!o.isObject()) return fail("expected a preset name or an object");
    bool ok = true;
    if (o.has("preset")) {
        const std::string name = o.getStr("preset");
        if (!subsurfacePreset(name, s)) ok = fail("unknown preset '" + name + "'");
    }
    auto number = [&](const char* key, float& out) {
        const Json& v = o[key];
        if (v.isNull()) return;
        if (!v.isNumber()) { ok = fail(std::string(key) + " must be a number"); return; }
        const float raw = float(v.toDouble());
        out = subsurfaceClamp(key, raw);
        if (out != raw) ok = fail(std::string(key) + " out of range");
    };
    auto color = [&](const char* key, float3& out, bool scalarAllowed) {
        const Json& v = o[key];
        if (v.isNull()) return;
        if (scalarAllowed && v.isNumber()) {
            const float c = subsurfaceClamp(key, float(v.toDouble()));
            out = {c, c, c};
            return;
        }
        if (!v.isArray() || v.size() < 3 || !v[0].isNumber() || !v[1].isNumber() || !v[2].isNumber()) {
            ok = fail(std::string(key) + " must be [r, g, b]");
            return;
        }
        const float r = float(v[0].toDouble()), g = float(v[1].toDouble()), b = float(v[2].toDouble());
        out = {subsurfaceClamp(key, r), subsurfaceClamp(key, g), subsurfaceClamp(key, b)};
        if (out.x != r || out.y != g || out.z != b) ok = fail(std::string(key) + " out of range");
    };
    auto flag = [&](const char* key, bool& out) {
        const Json& v = o[key];
        if (v.isNull()) return;
        if (v.type() != Json::Type::Bool) { ok = fail(std::string(key) + " must be true or false"); return; }
        out = v.boolean();
    };
    for (const auto& [key, value] : o.members())
        if (key != "description" && !subsurfaceParameter(key)) ok = fail("unknown key '" + key + "'");
    if (o.has("mode")) {
        SubsurfaceMode mode;
        if (parseSubsurfaceMode(o.getStr("mode"), mode)) s.mode = mode;
        else ok = fail("mode must be none, wrap, thin or volume");
    }
    color("color", s.color, false);
    color("mfp", s.mfp, true);
    number("strength", s.strength);
    number("backlight", s.backlight);
    number("backlightFalloff", s.backlightFalloff);
    number("wrap", s.wrap);
    number("thinTransmission", s.thinTransmission);
    color("transmissionTint", s.transmissionTint, false);
    number("thickness", s.thickness);
    number("anisotropy", s.anisotropy);
    number("ior", s.ior);
    flag("localLights", s.localLights);
    flag("ambientTransmission", s.ambientTransmission);
    flag("occlusionAffectsScatter", s.occlusionAffectsScatter);
    if (o.has("thicknessChannel")) {
        const Json& c = o["thicknessChannel"];
        const std::string name = c.isString() ? c.str() : "";
        static const char* names[] = {"r", "g", "b", "a"};
        int channel = -1;
        for (int i = 0; i < 4; ++i) if (name == names[i]) channel = i;
        if (c.isNumber()) channel = int(c.toDouble());
        if (channel < 0 || channel > 3) ok = fail("thicknessChannel must be r, g, b or a");
        else s.thicknessChannel = uint8_t(channel);
    }
    if (o.has("thicknessMap")) {
        const std::string path = o.getStr("thicknessMap");
        if (path.empty()) s.thicknessTex = -1;
        else if (!loadTexture) ok = fail("thicknessMap needs a texture loader here");
        else {
            const int tex = loadTexture(path);
            if (tex < 0) ok = fail("thicknessMap '" + path + "' could not be loaded");
            else s.thicknessTex = tex;
        }
    }
    return ok;
}

// Plain JSON of the block (preset name kept as provenance; every value written so the result does not depend
// on the catalog version). Textures are written by their owners (paths are not known here).
inline Json subsurfaceToJson(const Subsurface& s) {
    Json o = Json::object();
    auto rgb = [](float3 c) {
        Json a = Json::array();
        a.push(Json::number(double(c.x), 6)); a.push(Json::number(double(c.y), 6)); a.push(Json::number(double(c.z), 6));
        return a;
    };
    auto num = [](float v) { return Json::number(double(v), 6); };
    if (!s.preset.empty()) o.set("preset", Json::string(s.preset));
    o.set("mode", Json::string(subsurfaceModeName(s.mode)));
    o.set("color", rgb(s.color));
    o.set("mfp", rgb(s.mfp));
    o.set("strength", num(s.strength));
    o.set("backlight", num(s.backlight));
    o.set("backlightFalloff", num(s.backlightFalloff));
    o.set("wrap", num(s.wrap));
    o.set("thinTransmission", num(s.thinTransmission));
    o.set("transmissionTint", rgb(s.transmissionTint));
    o.set("thickness", num(s.thickness));
    static const char* names[] = {"r", "g", "b", "a"};
    o.set("thicknessChannel", Json::string(names[s.thicknessChannel & 3]));
    o.set("anisotropy", num(s.anisotropy));
    o.set("ior", num(s.ior));
    o.set("localLights", Json::fromBool(s.localLights));
    o.set("ambientTransmission", Json::fromBool(s.ambientTransmission));
    o.set("occlusionAffectsScatter", Json::fromBool(s.occlusionAffectsScatter));
    return o;
}

// ------------------------------------------------------------------ legacy fields
// The block equivalent of the pre-block Material fields, numerically matched to the former shader path:
//   thin sheet split (thinTransmission), wrap + backlight (sssStrength, sssColor, sssScale) and the depth
//   transmission exp(-3 path / sssThickness) cut at sssThickness. No local lights, no ambient transmission,
//   the sun scatter multiplied by ambient occlusion: exactly what those fields did.
inline Subsurface legacySubsurface(float thinTransmission, float sssStrength, float3 sssColor, float sssScale,
                                   float sssThickness) {
    Subsurface s;
    const float thin = std::isfinite(thinTransmission) ? std::clamp(thinTransmission, 0.0f, 1.0f) : 0.0f;
    const float strength = std::isfinite(sssStrength) ? std::clamp(sssStrength, 0.0f, 1.0f) : 0.0f;
    if (thin <= 0 && strength <= 0) return s;
    const float wrap = std::isfinite(sssScale) ? std::clamp(sssScale, 0.0f, 1.0f) : 0.0f;
    const float depth = std::isfinite(sssThickness) ? std::clamp(sssThickness, 0.0f, 0.999f) : 0.0f;
    // The former pack stored round(thin * 255) + depth in one float: read the depth back the same way.
    const float packed = std::round(thin * 255.0f) + depth;
    s.mode = strength > 0 ? (depth > 0 ? SubsurfaceMode::Volume : SubsurfaceMode::Wrap) : SubsurfaceMode::Thin;
    s.color = sssColor;
    s.strength = strength;
    s.wrap = wrap;
    s.backlight = wrap * 0.5f;
    s.backlightFalloff = 0;
    s.thinTransmission = std::round(thin * 255.0f) / 255.0f;
    s.thickness = packed - std::floor(packed);
    s.mfp = s.thickness > 0 ? float3{s.thickness / 3.0f, s.thickness / 3.0f, s.thickness / 3.0f} : float3{0.1f, 0.1f, 0.1f};
    s.localLights = false;
    s.ambientTransmission = false;
    s.occlusionAffectsScatter = true;
    return s;
}

// ------------------------------------------------------------------ GPU rows
// Five vec4 appended to the model material block U2 (only in the SUBSURFACE permutation, ModelShaders.h):
//   sss0 color.rgb, strength          sss1 transmissionTint.rgb, wrap
//   sss2 thickness / mfp (rgb), thickness
//   sss3 thin * 255 (integer), backlightFalloff, anisotropy, ior
//   sss4 backlight, thickness source (0 none, 1 occlusion slot tex4, 2 metallic-roughness slot tex2), channel,
//        flags (1 local lights, 2 ambient transmission, 4 occlusion on scatter)
struct SubsurfaceGpuRows { float v[5][4]; };
inline SubsurfaceGpuRows gpuPackSubsurface(const Subsurface& s, int thicknessSource = 0) {
    SubsurfaceGpuRows r{};
    auto fin = [](float v, float lo, float hi, float def) { return std::isfinite(v) ? std::clamp(v, lo, hi) : def; };
    r.v[0][0] = fin(s.color.x, 0, 4, 1); r.v[0][1] = fin(s.color.y, 0, 4, 1); r.v[0][2] = fin(s.color.z, 0, 4, 1);
    r.v[0][3] = fin(s.strength, 0, 4, 0);
    r.v[1][0] = fin(s.transmissionTint.x, 0, 4, 1); r.v[1][1] = fin(s.transmissionTint.y, 0, 4, 1);
    r.v[1][2] = fin(s.transmissionTint.z, 0, 4, 1); r.v[1][3] = fin(s.wrap, 0, 1, 0.5f);
    // A mapped thin sheet absorbs across its authored thickness, while the
    // shadow-distance scatter path remains exclusive to volumetric materials.
    const bool volume=s.mode==SubsurfaceMode::Volume;
    const bool mappedSheet=s.mode==SubsurfaceMode::Thin && thicknessSource>0;
    const float thickness=(volume||mappedSheet)?fin(s.thickness,0,100,0):0.0f;
    const float mx = fin(s.mfp.x, 1e-4f, 10, 0.1f), my = fin(s.mfp.y, 1e-4f, 10, 0.1f), mz = fin(s.mfp.z, 1e-4f, 10, 0.1f);
    // thickness / mfp; a ratio within 1e-5 of an integer is stored exactly (legacySubsurface: 3).
    auto ratio = [&](float m) {
        if (thickness <= 0) return 0.0f;
        const float q = thickness / m, k = std::round(q);
        return k > 0 && std::fabs(q - k) <= 1e-5f * k ? k : q;
    };
    r.v[2][0] = ratio(mx); r.v[2][1] = ratio(my); r.v[2][2] = ratio(mz); r.v[2][3] = volume?thickness:0.0f;
    r.v[3][0] = std::round(fin(s.thinTransmission, 0, 1, 0) * 255.0f);
    r.v[3][1] = fin(s.backlightFalloff, 0, 64, 0);
    r.v[3][2] = fin(s.anisotropy, -0.95f, 0.95f, 0);
    r.v[3][3] = fin(s.ior, 1, 3, 1);
    r.v[4][0] = fin(s.backlight, 0, 8, 0);
    r.v[4][1] = float(std::clamp(thicknessSource, 0, 2));
    r.v[4][2] = float(s.thicknessChannel & 3);
    r.v[4][3] = (s.localLights ? 1.0f : 0.0f) + (s.ambientTransmission ? 2.0f : 0.0f) + (s.occlusionAffectsScatter ? 4.0f : 0.0f);
    return r;
}

} // namespace aiverse::render

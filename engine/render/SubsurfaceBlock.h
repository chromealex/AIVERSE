// The subsurface block stored in every Material (Model.h). Only the data: the parameter catalog, presets, JSON
// and GPU packing live in Subsurface.h, the material resolution in MaterialSubsurface.h (docs/subsurface.md).
#pragma once
#include <cstdint>
#include <string>
#include "Math3D.h"

namespace aiverse::render {

enum class SubsurfaceMode : uint8_t { None, Wrap, Thin, Volume };

struct Subsurface {
    SubsurfaceMode mode = SubsurfaceMode::None;
    std::string preset;                        // provenance only (catalog name), never read by the renderer
    float3 color{1, 1, 1};                     // linear tint of the scattered light (wrap and backlight)
    float3 mfp{0.1f, 0.1f, 0.1f};              // mean free path per channel, world units (volume attenuation)
    float strength = 0;                        // wrapped-diffuse scatter amount, 0 = only thin transmission
    float backlight = 0;                       // backlight amount relative to strength (legacy: wrap / 2)
    float backlightFalloff = 0;                // exponent of the backlight lobe, 0 = from wrap (mix(8, 2, wrap))
    float wrap = 0.5f;                         // wrap width [0, 1]
    float thinTransmission = 0;                // fraction of diffuse light leaving through the far side [0, 1]
    float3 transmissionTint{1, 1, 1};          // linear tint of transmitted light (thin and backlight)
    float thickness = 0;                       // world units: volume max path / local-light path, 0 = artistic
    int thicknessTex = -1;                     // Model::images index; must be the material's occlusion or
                                               // metallic-roughness image, or the occlusion slot must be free
    uint8_t thicknessChannel = 1;              // 0 r, 1 g (KHR_materials_volume), 2 b, 3 a
    float anisotropy = 0;                      // Henyey-Greenstein g [-0.95, 0.95], > 0 forward scattering
    float ior = 1;                             // > 1: Fresnel loss of transmitted light (1 = none)
    bool localLights = true;                   // point / spot / grid lights transmit too
    bool ambientTransmission = true;           // thin sheets pass sky / probe / GI light from the far side
    bool occlusionAffectsScatter = false;      // multiply the sun scatter by ambient occlusion (legacy wrap)
    bool operator==(const Subsurface& o) const {
        auto same = [](float3 a, float3 b) { return a.x == b.x && a.y == b.y && a.z == b.z; };
        return mode == o.mode && preset == o.preset && same(color, o.color) && same(mfp, o.mfp) &&
               strength == o.strength && backlight == o.backlight && backlightFalloff == o.backlightFalloff &&
               wrap == o.wrap && thinTransmission == o.thinTransmission && same(transmissionTint, o.transmissionTint) &&
               thickness == o.thickness && thicknessTex == o.thicknessTex && thicknessChannel == o.thicknessChannel &&
               anisotropy == o.anisotropy && ior == o.ior && localLights == o.localLights &&
               ambientTransmission == o.ambientTransmission && occlusionAffectsScatter == o.occlusionAffectsScatter;
    }
    bool operator!=(const Subsurface& o) const { return !(*this == o); }
};

inline bool subsurfaceActive(const Subsurface& s) {
    return s.mode != SubsurfaceMode::None && (s.strength > 0 || s.thinTransmission > 0);
}

inline const char* subsurfaceModeName(SubsurfaceMode m) {
    switch (m) {
    case SubsurfaceMode::Wrap: return "wrap";
    case SubsurfaceMode::Thin: return "thin";
    case SubsurfaceMode::Volume: return "volume";
    default: return "none";
    }
}
inline bool parseSubsurfaceMode(const std::string& s, SubsurfaceMode& out) {
    if (s == "none") out = SubsurfaceMode::None;
    else if (s == "wrap") out = SubsurfaceMode::Wrap;
    else if (s == "thin") out = SubsurfaceMode::Thin;
    else if (s == "volume") out = SubsurfaceMode::Volume;
    else return false;
    return true;
}

} // namespace aiverse::render

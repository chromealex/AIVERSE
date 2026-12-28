// Colour-space helpers of the UI layer (no GPU, no RmlUi).
//
// "Linear UI blending" (game.json "ui": {"blend": "linear"}) makes translucent UI blend the way a Unity
// project in linear colour space does: vertex colours and images are decoded from sRGB to linear light,
// blended in linear light into an sRGB-encoded layer, and composited over the scene in linear light.
// Alpha is linear in both modes; font atlases are coverage (alpha only), never gamma-decoded.
#pragma once
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <string>

#include "engine/data/Json.h"

namespace nemi::ui {

enum class UiBlend { Srgb, Linear };   // Srgb: today's behaviour (blending on sRGB-encoded values)

// The exact sRGB curves (IEC 61966-2-1) that the shaders and GPU formats use: engine/fledge/ui_colour.fdg.
float srgbToLinear(float c);
float linearToSrgb(float l);
inline uint8_t linearToSrgb8(float l) { return static_cast<uint8_t>(std::lround(linearToSrgb(l) * 255.0f)); }

// Straight-alpha sRGB RGBA8 pixels -> colour premultiplied in LINEAR light, stored sRGB-encoded
// (rgb' = enc(dec(rgb) * a)), for an RGBA8_sRGB texture: the GPU decodes before filtering, so filtering
// happens on premultiplied linear values (no fringes) and the shader gets exactly dec(rgb) * a.
void premultiplyLinearSrgb8(uint8_t* rgba, size_t pixels);

// game.json "ui": {"blend": "srgb" | "linear"}. Unknown values keep the default and report it in `error`.
inline UiBlend parseUiBlend(const Json& manifest, std::string* error = nullptr) {
    const Json& ui = manifest["ui"];
    if (!ui.isObject() || !ui.has("blend")) return UiBlend::Srgb;
    const std::string v = ui["blend"].str();
    if (v == "linear") return UiBlend::Linear;
    if (v != "srgb" && error) *error = "game.json ui.blend: unknown value '" + v + "' (expected \"srgb\" or \"linear\")";
    return UiBlend::Srgb;
}

} // namespace nemi::ui

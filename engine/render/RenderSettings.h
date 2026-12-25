// Scene lighting, height field and quality tiers shared by the renderer, its modules and the hosts.
#pragma once
#include "Math3D.h"
#include "../gfx/Gfx.h"
#include <cstdint>

namespace aiverse::render {

struct Lighting {
    float3 sunDir{0.55f, 1.0f, 0.35f};    // towards the sun
    float sunIntensity = 1.05f;
    float3 sunColor{1.0f, 0.93f, 0.80f};
    float3 skyColor{0.50f, 0.58f, 0.70f};
    float3 groundColor{0.33f, 0.29f, 0.23f};
    float3 fogColor{0.62f, 0.70f, 0.80f};
    float fogDensity = 0.0025f;
    float shadowSoftness = 0.22f;          // maximum penumbra radius in world units; medium/high harden at contact
    bool shadowContactHardening = true;    // medium/high: sharper contacts; false keeps a fixed radius
    bool tonemap = true;                   // false: lit shaders clamp instead of the ACES fit (flat / unlit art styles)
    bool srgbModels = false;               // true: model shaders encode their output with the exact sRGB curve (as a
                                           // linear-colour-space Unity project) instead of the engine's sqrt (gamma 2)
    // traced terrain shadows (trace tier): how far the sun ray is marched over the height field and
    // how fast the penumbra widens with the distance to the occluder (tangent of the half angle)
    float terrainShadowDistance = 96.0f;
    float terrainShadowSoftness = 0.05f;
    // Gradient sky dome (Renderer3D::drawSkyDome, game.json lighting.skyDome): drawn first in the main pass behind all
    // geometry instead of the flat clear colour. Horizon = fogColor (distant geometry fades into it), zenith above it,
    // additive sun glow lobes and an optional sun disc. Colours are display values like fogColor. Off by default.
    bool skyDome = false;
    float3 zenithColor{0.39f, 0.568f, 0.67f};
    float zenithHeight = 0.73f;            // sin(elevation) where the zenith colour is reached (smoothstep from 0)
    float3 sunGlowColor{1.0f, 0.702f, 0.318f};
    float sunGlow = 1.0f;                  // glow intensity (0 = none); the day/night driver fades it at night
    bool sunDisc = true;
    // Seasonal snow coat on PBR models (0 = none .. 1 = full winter): upward faces and green foliage whiten, broken by
    // a world-space noise. The game view sets it from the PHYSIS snow cover (terrain.cover "level": "physis",
    // "models"); draws with kDrawNoSnowCoat keep their colour.
    float snowCoat = 0.0f;
};

// Height field of the drawn terrain for traced shadows (Renderer3D::setHeightField): a 16-bit
// height map (RGBA8: R high byte, G low byte) over the rectangle [origin, origin + extent] in world xz.
struct HeightField {
    gfx::TextureHandle tex;
    float originX = 0, originZ = 0, extentX = 1, extentZ = 1;
    float heightMin = 0, heightRange = 0;   // range <= 0: nothing bound
};

enum class ShadowQuality { Off, Low, Medium, High };
// Model materials: Low = Blinn-Phong with material factors and base colour texture only;
// Medium = GGX + metallic-roughness, normal and emissive maps; High = + occlusion maps.
enum class MaterialQuality { Low, Medium, High };
enum class BakedQuality { Off, Low, High };

// Browser builds start with the single-compare sun shadow filter (Renderer3D::setMobileShadowFilter).
#ifdef __EMSCRIPTEN__
inline constexpr bool kMobileShadowFilterDefault = true;
#else
inline constexpr bool kMobileShadowFilterDefault = false;
#endif

} // namespace aiverse::render

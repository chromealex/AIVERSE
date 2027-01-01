// The light in and through thin and waxy materials, for the hits of ray tracing (RtHitShading.h, Rt*Shaders.h). What a model shows itself is
// engine/render/shaders/model_inner.fdg with the same formulas: change both.
//
//   * sun: thin sheet split (diffuse * ((1 - thin) N.L + thin back-N.L * through)), wrapped diffuse and the backlight lobe, weaker by the
//     way through the object (Beer-Lambert with the mean free path of each channel);
//   * local lights (point, spot, static light grid with its baked cube shadows) through the same lobe, the path being half the thickness;
//   * the light from the far side for thin sheets;
//   * "through" = transmissionTint * Henyey-Greenstein phase (normalised to 1 for g = 0) * Fresnel loss.
//
// The rows of a material: Subsurface.h gpuPackSubsurface.
#pragma once
#include "engine/gfx/MetalShaderSource.h"

// Shared GLSL core (RT hit shading, RtHitShading.h): the block rows
// (Subsurface.h gpuPackSubsurface) as one struct, and every subsurface formula once.
#define NEMI_GLSL_SUBSURFACE_CORE R"(
// ---- subsurface block (SubsurfaceShaders.h): c0 color.rgb strength, c1 tint.rgb wrap,
// c2 thickness/mfp.rgb thickness, c3 thin*255 falloff g ior, c4 backlight source channel flags
struct NemiSss { vec4 c0; vec4 c1; vec4 c2; vec4 c3; vec4 c4; };
// Light that crossed the material towards the viewer: tint * phase * Fresnel loss.
vec3 nemiSssThrough(NemiSss s, vec3 L, vec3 V, float ndv) {
    vec3 through = s.c1.rgb;
    float g = s.c3.z;
    if (g != 0.0) {
        float c = dot(-L, V);
        float k = 1.0 + g * g - 2.0 * g * c;
        through *= min((1.0 - g * g) / (k * sqrt(k)), 16.0);
    }
    if (s.c3.w > 1.0001) {
        float f0 = (s.c3.w - 1.0) / (s.c3.w + 1.0); f0 *= f0;
        through *= 1.0 - (f0 + (1.0 - f0) * pow(1.0 - clamp(ndv, 0.0, 1.0), 5.0));
    }
    return through;
}
// Backlight lobe towards the far side of the light direction L.
float nemiSssBack(NemiSss s, vec3 n, vec3 L) {
    float wrap = clamp(s.c1.w, 0.0, 1.0);
    return pow(max(dot(-n, L), 0.0), s.c3.y > 0.0 ? s.c3.y : mix(8.0, 2.0, wrap));
}
// Sun scatter (before diffuse * color * sun): wrapped diffuse past the terminator (shadowed by sh) plus the
// backlight attenuated by `transmission` (volume path) and `through`.
vec3 nemiSssSunScatter(NemiSss s, vec3 n, vec3 L, float ndl, float sh, float back, vec3 transmission, vec3 through) {
    float wrap = clamp(s.c1.w, 0.0, 1.0);
    float wrapped = max((dot(n, L) + wrap) / (1.0 + wrap), 0.0);
    return (max(wrapped - ndl, 0.0) * sh + back * s.c4.x * transmission * through) * s.c0.w;
}
// Far-side response to one local light direction L (thin split + backlight lobe through `depth`).
vec3 nemiSssLobe(NemiSss s, vec3 n, vec3 L, vec3 V, float thin, float depth, vec3 color) {
    float backNdl = max(-dot(n, L), 0.0);
    if (backNdl <= 0.0) return vec3(0.0);
    vec3 through = nemiSssThrough(s, L, V, max(dot(n, V), 1e-4));
    vec3 r = vec3(thin * backNdl);
    if (s.c0.w > 0.0) {
        float back = nemiSssBack(s, n, L);
        vec3 transmission = s.c2.w > 0.0 ? exp(-s.c2.rgb * depth / s.c2.w) : vec3(1.0);
        r += color * (back * s.c4.x * s.c0.w) * transmission;
    }
    return r * through;
}
bool nemiSssActive(NemiSss s) { return s.c0.w > 0.0 || s.c3.x > 0.0; }
float nemiSssThin(NemiSss s, float metallic) { return clamp(s.c3.x / 255.0, 0.0, 1.0) * (1.0 - metallic); }
// Terms the block ADDS to an ordinary diffuse surface lit by the sun when no sun shadow map is available
// (ray-traced hits): thin split of the sun, wrap + backlight with the constant path thickness / 2, ambient of the
// far hemisphere. visFront / visBack: sun visibility of the lit / far side; ambBack: ambient around -n.
vec3 nemiSssSunAmbient(NemiSss s, vec3 diff, float metallic, vec3 n, vec3 V, vec3 L, vec3 sun,
                          float visFront, float visBack, vec3 amb, vec3 ambBack, float occlusion) {
    float thin = nemiSssThin(s, metallic);
    float ndl = max(dot(n, L), 0.0), backNdl = max(-dot(n, L), 0.0), ndv = max(dot(n, V), 1e-4);
    vec3 through = nemiSssThrough(s, L, V, ndv);
    vec3 col = diff * sun * (thin * (backNdl * visBack * through - vec3(ndl * visFront)));
    if (s.c0.w > 0.0) {
        float back = nemiSssBack(s, n, L);
        vec3 transmission = s.c2.w > 0.0 ? exp(-s.c2.rgb * 0.5) : vec3(1.0);
        vec3 scatter = nemiSssSunScatter(s, n, L, ndl, visFront, back * visBack, transmission, through);
        col += diff * s.c0.rgb * sun * scatter * (mod(s.c4.w, 8.0) >= 4.0 ? occlusion : 1.0);
    }
    if (thin > 0.0 && mod(s.c4.w, 4.0) >= 2.0) col += diff * thin * (ambBack * through - amb) * occlusion;
    return col;
}
)"
// Local lights behind the surface with the conventions of dynLight (LightShaders.h): the static light grid with
// its baked cube shadows when present, otherwise the per-pixel lights. Needs the light block declarations.
#define NEMI_GLSL_SUBSURFACE_LOCAL R"(
vec3 nemiSssLocal(NemiSss s, vec3 wpos, vec3 n, vec3 V, float thin, float depth, vec3 color) {
    vec3 sum = vec3(0.0);
    if (l_gridSize.x > 0.0) {
        vec3 cell = floor((wpos - l_gridOrigin.xyz) * l_gridOrigin.w);
        if (cell.x < 0.0 || cell.y < 0.0 || cell.z < 0.0 || cell.x >= l_gridSize.x || cell.y >= l_gridSize.y || cell.z >= l_gridSize.z) return sum;
        int index = int(cell.x + l_gridSize.x * (cell.y + l_gridSize.y * cell.z));
        vec4 header = gridFetch(index);
        for (int i = 0; i < int(header.y); ++i) {
            vec4 source = gridFetch(int(header.x) + i * 2);
            vec3 delta = source.xyz - wpos;
            float d2 = dot(delta, delta);
            if (d2 >= source.w * source.w) continue;
            vec3 L = delta * inversesqrt(max(d2, 1e-6));
            float backNdl = max(-dot(n, L), 0.0);
            if (backNdl <= 0.0) continue;
            float a = 1.0 - d2 / (source.w * source.w);
            vec4 energy = gridFetch(int(header.x) + i * 2 + 1);
            float emission = 1.0;
            if (energy.w > 0.0) {
                vec4 meta = gridFetch(int(energy.w));
                if (meta.z > 0.5) emission = max(dot(gridFetch(int(meta.w)).xyz, -L), 0.0);
            }
            if (emission <= 0.0) continue;
            float visibility = gridVisibility(int(energy.w), -delta, -n, backNdl, 1);
            if (visibility <= 0.0) continue;
            sum += energy.rgb * l_giPoint.rgb * ((a * a / (1.0 + d2)) * visibility * emission) * nemiSssLobe(s, n, L, V, thin, depth, color);
        }
        return sum;
    }
    int cnt = int(l_info.x);
    for (int i = 0; i < 8; ++i) {
        if (i >= cnt) break;
        vec3 d = l_pos[i].xyz - wpos;
        float d2 = dot(d, d);
        float a = clamp(1.0 - d2 / (l_pos[i].w * l_pos[i].w), 0.0, 1.0);
        a *= a;
        vec3 L = d * inversesqrt(max(d2, 1e-6));
        if (l_spot[i].w > -1.5) { float sp = smoothstep(l_spot[i].w, l_col[i].w, dot(-L, l_spot[i].xyz)); a *= sp * sp; }
        if (a <= 0.0) continue;
        a *= NEMI_LIGHT_SHADOW(wpos, L, sqrt(d2));
        sum += l_col[i].rgb * (a * 0.6) * nemiSssLobe(s, n, L, V, thin, depth, color);
    }
    return sum;
}
)"

#define NEMI_MSL_SUBSURFACE_CORE NEMI_MSL_SOURCE(R"(
// ---- subsurface block (SubsurfaceShaders.h), same formulas as NEMI_GLSL_SUBSURFACE_CORE
struct NemiSss { float4 c0; float4 c1; float4 c2; float4 c3; float4 c4; };
static float3 nemiSssThrough(NemiSss s, float3 L, float3 V, float ndv) {
    float3 through = s.c1.rgb;
    float g = s.c3.z;
    if (g != 0.0f) {
        float c = dot(-L, V);
        float k = 1.0f + g * g - 2.0f * g * c;
        through *= min((1.0f - g * g) / (k * sqrt(k)), 16.0f);
    }
    if (s.c3.w > 1.0001f) {
        float f0 = (s.c3.w - 1.0f) / (s.c3.w + 1.0f); f0 *= f0;
        through *= 1.0f - (f0 + (1.0f - f0) * pow(1.0f - clamp(ndv, 0.0f, 1.0f), 5.0f));
    }
    return through;
}
static float nemiSssBack(NemiSss s, float3 n, float3 L) {
    float wrap = clamp(s.c1.w, 0.0f, 1.0f);
    return pow(max(dot(-n, L), 0.0f), s.c3.y > 0.0f ? s.c3.y : mix(8.0f, 2.0f, wrap));
}
static float3 nemiSssSunScatter(NemiSss s, float3 n, float3 L, float ndl, float sh, float back, float3 transmission, float3 through) {
    float wrap = clamp(s.c1.w, 0.0f, 1.0f);
    float wrapped = max((dot(n, L) + wrap) / (1.0f + wrap), 0.0f);
    return (max(wrapped - ndl, 0.0f) * sh + back * s.c4.x * transmission * through) * s.c0.w;
}
static float3 nemiSssLobe(NemiSss s, float3 n, float3 L, float3 V, float thin, float depth, float3 color) {
    float backNdl = max(-dot(n, L), 0.0f);
    if (backNdl <= 0.0f) return float3(0.0f);
    float3 through = nemiSssThrough(s, L, V, max(dot(n, V), 1e-4f));
    float3 r = float3(thin * backNdl);
    if (s.c0.w > 0.0f) {
        float back = nemiSssBack(s, n, L);
        float3 transmission = s.c2.w > 0.0f ? exp(-s.c2.rgb * depth / s.c2.w) : float3(1.0f);
        r += color * (back * s.c4.x * s.c0.w) * transmission;
    }
    return r * through;
}
static bool nemiSssActive(NemiSss s) { return s.c0.w > 0.0f || s.c3.x > 0.0f; }
static float nemiSssThin(NemiSss s, float metallic) { return clamp(s.c3.x / 255.0f, 0.0f, 1.0f) * (1.0f - metallic); }
static float3 nemiSssSunAmbient(NemiSss s, float3 diff, float metallic, float3 n, float3 V, float3 L, float3 sun,
                                   float visFront, float visBack, float3 amb, float3 ambBack, float occlusion) {
    float thin = nemiSssThin(s, metallic);
    float ndl = max(dot(n, L), 0.0f), backNdl = max(-dot(n, L), 0.0f), ndv = max(dot(n, V), 1e-4f);
    float3 through = nemiSssThrough(s, L, V, ndv);
    float3 col = diff * sun * (thin * (backNdl * visBack * through - float3(ndl * visFront)));
    if (s.c0.w > 0.0f) {
        float back = nemiSssBack(s, n, L);
        float3 transmission = s.c2.w > 0.0f ? exp(-s.c2.rgb * 0.5f) : float3(1.0f);
        float3 scatter = nemiSssSunScatter(s, n, L, ndl, visFront, back * visBack, transmission, through);
        col += diff * s.c0.rgb * sun * scatter * (fmod(s.c4.w, 8.0f) >= 4.0f ? occlusion : 1.0f);
    }
    if (thin > 0.0f && fmod(s.c4.w, 4.0f) >= 2.0f) col += diff * thin * (ambBack * through - amb) * occlusion;
    return col;
}
)")
#define NEMI_MSL_SUBSURFACE_LOCAL NEMI_MSL_SOURCE(R"(
static float3 nemiSssLocal(NemiSss s, constant LightU& l, texture2d<float> lm, float3 wpos, float3 n, float3 V,
                              float thin, float depth, float3 color) {
    float3 sum = float3(0.0f);
    if (l.gridSize.x > 0.0f) {
        int width = int(l.gridSize.w);
        float3 cell = floor((wpos - l.gridOrigin.xyz) * l.gridOrigin.w);
        if (cell.x < 0.0 || cell.y < 0.0 || cell.z < 0.0 || cell.x >= l.gridSize.x || cell.y >= l.gridSize.y || cell.z >= l.gridSize.z) return sum;
        int index = int(cell.x + l.gridSize.x * (cell.y + l.gridSize.y * cell.z));
        float4 header = gridFetch(lm, index, width);
        for (int i = 0; i < int(header.y); ++i) {
            float4 source = gridFetch(lm, int(header.x) + i * 2, width);
            float3 delta = source.xyz - wpos;
            float d2 = dot(delta, delta);
            if (d2 >= source.w * source.w) continue;
            float3 L = delta * rsqrt(max(d2, 1e-6f));
            float backNdl = max(-dot(n, L), 0.0f);
            if (backNdl <= 0.0f) continue;
            float a = 1.0f - d2 / (source.w * source.w);
            float4 energy = gridFetch(lm, int(header.x) + i * 2 + 1, width);
            float emission = 1.0f;
            if (energy.w > 0.0f) {
                float4 meta = gridFetch(lm, int(energy.w), width);
                if (meta.z > 0.5f) emission = max(dot(gridFetch(lm, int(meta.w), width).xyz, -L), 0.0f);
            }
            if (emission <= 0.0f) continue;
            float visibility = gridVisibility(lm, width, int(energy.w), -delta, -n, backNdl, 1);
            if (visibility <= 0.0f) continue;
            sum += energy.rgb * l.giPoint.rgb * ((a * a / (1.0f + d2)) * visibility * emission) * nemiSssLobe(s, n, L, V, thin, depth, color);
        }
        return sum;
    }
    int cnt = int(l.info.x);
    for (int i = 0; i < 8; ++i) {
        if (i >= cnt) break;
        float3 d = l.pos[i].xyz - wpos;
        float d2 = dot(d, d);
        float a = clamp(1.0f - d2 / (l.pos[i].w * l.pos[i].w), 0.0f, 1.0f);
        a *= a;
        float3 L = d * rsqrt(max(d2, 1e-6f));
        if (l.spot[i].w > -1.5f) { float sp = smoothstep(l.spot[i].w, l.col[i].w, dot(-L, l.spot[i].xyz)); a *= sp * sp; }
        if (a <= 0.0f) continue;
        sum += l.col[i].rgb * (a * 0.6f) * nemiSssLobe(s, n, L, V, thin, depth, color);
    }
    return sum;
}
)")

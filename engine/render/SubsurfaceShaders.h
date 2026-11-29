// SUBSURFACE permutation of the model colour shaders (ModelShaders.h, GLSL + MSL kept in sync).
//
// Materials whose subsurface block is active (MaterialSubsurface.h) get this text injected into the ordinary
// model fragment shader at build time; every other material compiles the unchanged ModelShaders.h source
// (no #if blocks were added there, so non-subsurface permutations are byte-for-byte the former programs).
//
// One path for every translucent material, replacing the former thin-sheet, wrap/backlight and VIVID skin
// formulas in that permutation:
//   * sun: thin sheet split (diffuse * ((1 - thin) N.L + thin back-N.L * through)), wrapped diffuse and the
//     backlight lobe, attenuated in volume mode by the path length through the object read from the sun
//     shadow map (Beer-Lambert with the per-channel mean free path);
//   * local lights (point, spot, static light grid with its baked cube shadows) through the same lobe, the
//     path being half the thickness (thickness map or constant);
//   * ambient / probes / environment / dynamic GI from the far side for thin sheets;
//   * "through" = transmissionTint * Henyey-Greenstein phase (normalised to 1 for g = 0) * Fresnel loss.
// With the rows produced by legacySubsurface() the sun terms evaluate the same expressions as the former code.
//
// U2 rows (Subsurface.h gpuPackSubsurface): m_sss0..m_sss4 after m_eyeOptics.
#pragma once
#include <string>

namespace aiverse::render::subsurface {

namespace detail {
inline bool replaceOnce(std::string& source, const std::string& from, const std::string& to) {
    const auto at = source.find(from);
    if (at == std::string::npos || source.find(from, at + from.size()) != std::string::npos) return false;
    source.replace(at, from.size(), to);
    return true;
}
// Replaces [start, end-of(end)] — both unique — with `to`.
inline bool replaceRange(std::string& source, const std::string& start, const std::string& end, const std::string& to) {
    const auto a = source.find(start);
    if (a == std::string::npos || source.find(start, a + start.size()) != std::string::npos) return false;
    const auto b = source.find(end, a);
    if (b == std::string::npos) return false;
    source.replace(a, b + end.size() - a, to);
    return true;
}
inline bool insertBefore(std::string& source, const std::string& marker, const std::string& text) {
    const auto at = source.find(marker);
    if (at == std::string::npos || source.find(marker, at + marker.size()) != std::string::npos) return false;
    source.insert(at, text);
    return true;
}
} // namespace detail

// ---------------------------------------------------------------- GLSL
inline const char* kGlslRows = "vec4 m_eyeOptics; vec4 m_sss0; vec4 m_sss1; vec4 m_sss2; vec4 m_sss3; vec4 m_sss4; };";

inline const char* kGlslFunctions = R"(
// ---- subsurface block (SubsurfaceShaders.h)
// Light that crossed the material towards the viewer: tint * phase * Fresnel loss.
vec3 aiverseSssThrough(vec3 L, vec3 V, float ndv) {
    vec3 through = m_sss1.rgb;
    float g = m_sss3.z;
    if (g != 0.0) {
        float c = dot(-L, V);
        float k = 1.0 + g * g - 2.0 * g * c;
        through *= min((1.0 - g * g) / (k * sqrt(k)), 16.0);
    }
    if (m_sss3.w > 1.0001) {
        float f0 = (m_sss3.w - 1.0) / (m_sss3.w + 1.0); f0 *= f0;
        through *= 1.0 - (f0 + (1.0 - f0) * pow(1.0 - clamp(ndv, 0.0, 1.0), 5.0));
    }
    return through;
}
// Far-side response to one local light direction L (thin split + backlight lobe through `depth`).
vec3 aiverseSssLobe(vec3 n, vec3 L, vec3 V, float thin, float depth, vec3 color) {
    float backNdl = max(-dot(n, L), 0.0);
    if (backNdl <= 0.0) return vec3(0.0);
    vec3 through = aiverseSssThrough(L, V, max(dot(n, V), 1e-4));
    vec3 r = vec3(thin * backNdl);
    if (m_sss0.w > 0.0) {
        float wrap = clamp(m_sss1.w, 0.0, 1.0);
        float back = pow(backNdl, m_sss3.y > 0.0 ? m_sss3.y : mix(8.0, 2.0, wrap));
        vec3 transmission = m_sss2.w > 0.0 ? exp(-m_sss2.rgb * depth / m_sss2.w) : vec3(1.0);
        r += color * (back * m_sss4.x * m_sss0.w) * transmission;
    }
    return r * through;
}
// Local lights behind the surface, with the conventions of dynLight (LightShaders.h): the static light grid
// with its baked cube shadows when present, otherwise the per-pixel lights.
vec3 aiverseSssLocal(vec3 wpos, vec3 n, vec3 V, float thin, float depth, vec3 color) {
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
            sum += energy.rgb * l_giPoint.rgb * ((a * a / (1.0 + d2)) * visibility * emission) * aiverseSssLobe(n, L, V, thin, depth, color);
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
        a *= AIVERSE_LIGHT_SHADOW(wpos, L, sqrt(d2));
        sum += l_col[i].rgb * (a * 0.6) * aiverseSssLobe(n, L, V, thin, depth, color);
    }
    return sum;
}
)";

inline const char* kGlslSurface = R"(    // Subsurface block inputs (Shader Graph outputs subsurfaceColor / thickness / transmission override them).
    vec3 sss_color = m_sss0.rgb;
    float sss_transmission = clamp(m_sss3.x/255.0,0.0,1.0);
    float sss_thickness = 1.0;
#if AIVERSE_Q >= 1
    if (m_sss4.y > 0.5) {
        vec4 sssT = m_sss4.y > 1.5 ? texture(tex2, v_uv) : texture(tex4, v_uv);
        sss_thickness = dot(sssT, vec4(equal(ivec4(0, 1, 2, 3), ivec4(int(m_sss4.z + 0.5)))));
    }
#endif
)";

inline const char* kGlslThinOld = R"(    float thin = m_uv1.y > 0.5 ? 0.0 : clamp(floor(m_light.w)/255.0,0.0,1.0)*(1.0-metallic);
    float sssDepth = fract(m_light.w);
)";
inline const char* kGlslThinNew = R"(    float thin = (m_uv1.y > 0.5 && m_uv1.y < 1.5) ? 0.0 : clamp(sss_transmission,0.0,1.0)*(1.0-metallic);
    float sssDepth = m_sss2.w * clamp(sss_thickness, 0.0, 1.0);
)";

inline const char* kGlslDirectOld = "    if(thin>0.0) direct = sun * ((1.0-thin)*ndl+thin*backNdl) * sh;\n";
inline const char* kGlslDirectNew = R"(    vec3 sss_through = aiverseSssThrough(L, V, ndv);
    if(thin>0.0) direct = sun * ((1.0-thin)*ndl+thin*backNdl*sss_through) * sh;
)";

inline const char* kGlslScatterStart = "    if (m_uv1.z > 0.0 && m_uv1.y < 0.5) {\n";
inline const char* kGlslScatterEnd = "        col += diff * m_light.rgb * sun * scatter * ao;\n    }\n";
inline const char* kGlslScatterNew = R"(    if (m_sss0.w > 0.0) {
        float wrap = clamp(m_sss1.w, 0.0, 1.0);
        float wrapped = max((dot(n, L) + wrap) / (1.0 + wrap), 0.0);
        float back = pow(max(dot(-n, L), 0.0), m_sss3.y > 0.0 ? m_sss3.y : mix(8.0, 2.0, wrap));
        vec3 transmission = vec3(1.0);
        if (sssDepth > 0.0) {
            transmission = vec3(0.0);
            if (back > 0.0 && v_draw.x > 0.5 && u_quality.y > 0.5) {
                vec4 lp = u_lightViewProj * vec4(v_wpos, 1.0);
                vec3 p = lp.xyz / lp.w;
                vec2 uv = p.xy * 0.5 + 0.5;
                if (u_shadow.x > 0.5) uv.y = 1.0 - uv.y;
                float d = p.z * u_shadow.y + u_shadow.z;
                if (uv.x > 0.0 && uv.x < 1.0 && uv.y > 0.0 && uv.y < 1.0 && d > 0.0 && d < 1.0) {
                    float entry = sunDepth(uv);
                    float depthPerWorld = length(vec3(u_lightViewProj[0].z, u_lightViewProj[1].z, u_lightViewProj[2].z)) * u_shadow.y;
                    float path = (d - entry) / max(depthPerWorld, 1e-6);
                    if (entry < 0.9999 && path > 0.0001 && path < sssDepth)
                        transmission = exp(-m_sss2.rgb * path / m_sss2.w);
                }
            }
        }
        vec3 scatter = (max(wrapped - ndl, 0.0) * sh + back * m_sss4.x * transmission * sss_through) * m_sss0.w;
        col += diff * sss_color * sun * scatter * (mod(m_sss4.w, 8.0) >= 4.0 ? ao : 1.0);
    }
    if (mod(m_sss4.w, 2.0) >= 1.0) col += diff * aiverseSssLocal(v_wpos, n, V, thin, sssDepth * 0.5, sss_color);
    if (thin > 0.0 && mod(m_sss4.w, 4.0) >= 2.0) {
        // Thin sheets: ambient light of the far hemisphere, split like the direct light.
        vec3 ambBack = mix(ground, sky, -n.y * 0.5 + 0.5);
#if defined(AIVERSE_MODEL_ENVIRONMENT)
        ambBack = environmentBand(-n, 4.0) * ambientVisibility;
#endif
#if defined(PROBES) || defined(LIGHTMAP)
        ambBack = amb;
#endif
        vec3 backGi = ambBack * sss_through - amb;
#if defined(DYNAMIC_GI)
        backGi += dynamicGiAt(v_wpos, -n) * sss_through - dynamicGiAt(v_wpos, n);
#endif
        col += diff * thin * backGi * ao;
    }
)";

inline const char* kGlslSkinStart = "        float scatter = clamp(m_uv1.z, 0.0, 1.0);\n";
inline const char* kGlslSkinEnd = "transmitted * scatter * 0.12);\n";
inline const char* kGlslSkinNew = "        // skin scattering: subsurface block (SubsurfaceShaders.h), preset \"skin\"\n";

// The vertex stage declares the same U2 block (GL/Vulkan link the two declarations).
inline bool injectGlslVertex(std::string& vs) {
    return detail::replaceOnce(vs, "vec4 m_eyeOptics; };", kGlslRows);
}
inline bool injectGlsl(std::string& fs) {
    using namespace detail;
    return replaceOnce(fs, "vec4 m_eyeOptics; };", kGlslRows) &&
           insertBefore(fs, "void main() {", kGlslFunctions) &&
           insertBefore(fs, "    // SG_SURFACE\n", kGlslSurface) &&
           replaceOnce(fs, kGlslThinOld, kGlslThinNew) &&
           replaceOnce(fs, kGlslDirectOld, kGlslDirectNew) &&
           replaceRange(fs, kGlslScatterStart, kGlslScatterEnd, kGlslScatterNew) &&
           replaceRange(fs, kGlslSkinStart, kGlslSkinEnd, kGlslSkinNew);
}

// ---------------------------------------------------------------- MSL (same expressions; rows passed explicitly)
inline const char* kMslRows = "float4 eyeOptics; float4 sss0; float4 sss1; float4 sss2; float4 sss3; float4 sss4; };";

inline const char* kMslFunctions = R"(
// ---- subsurface block (SubsurfaceShaders.h)
static float3 aiverseSssThrough(thread const MU2& m, float3 L, float3 V, float ndv) {
    float3 through = m.sss1.rgb;
    float g = m.sss3.z;
    if (g != 0.0f) {
        float c = dot(-L, V);
        float k = 1.0f + g * g - 2.0f * g * c;
        through *= min((1.0f - g * g) / (k * sqrt(k)), 16.0f);
    }
    if (m.sss3.w > 1.0001f) {
        float f0 = (m.sss3.w - 1.0f) / (m.sss3.w + 1.0f); f0 *= f0;
        through *= 1.0f - (f0 + (1.0f - f0) * pow(1.0f - clamp(ndv, 0.0f, 1.0f), 5.0f));
    }
    return through;
}
static float3 aiverseSssLobe(thread const MU2& m, float3 n, float3 L, float3 V, float thin, float depth, float3 color) {
    float backNdl = max(-dot(n, L), 0.0f);
    if (backNdl <= 0.0f) return float3(0.0f);
    float3 through = aiverseSssThrough(m, L, V, max(dot(n, V), 1e-4f));
    float3 r = float3(thin * backNdl);
    if (m.sss0.w > 0.0f) {
        float wrap = clamp(m.sss1.w, 0.0f, 1.0f);
        float back = pow(backNdl, m.sss3.y > 0.0f ? m.sss3.y : mix(8.0f, 2.0f, wrap));
        float3 transmission = m.sss2.w > 0.0f ? exp(-m.sss2.rgb * depth / m.sss2.w) : float3(1.0f);
        r += color * (back * m.sss4.x * m.sss0.w) * transmission;
    }
    return r * through;
}
static float3 aiverseSssLocal(thread const MU2& m, constant LightU& l, texture2d<float> lm, float3 wpos, float3 n, float3 V,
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
            sum += energy.rgb * l.giPoint.rgb * ((a * a / (1.0f + d2)) * visibility * emission) * aiverseSssLobe(m, n, L, V, thin, depth, color);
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
        sum += l.col[i].rgb * (a * 0.6f) * aiverseSssLobe(m, n, L, V, thin, depth, color);
    }
    return sum;
}
)";

inline const char* kMslSurface = R"(    // Subsurface block inputs (Shader Graph outputs subsurfaceColor / thickness / transmission override them).
    float3 sss_color = m.sss0.rgb;
    float sss_transmission = clamp(m.sss3.x/255.0f,0.0f,1.0f);
    float sss_thickness = 1.0f;
#if AIVERSE_Q >= 1
    if (m.sss4.y > 0.5f) {
        float4 sssT = m.sss4.y > 1.5f ? tex2.sample(s2, in.uv) : tex4.sample(s4, in.uv);
        sss_thickness = dot(sssT, select(float4(0.0f), float4(1.0f), int4(0, 1, 2, 3) == int4(int(m.sss4.z + 0.5f))));
    }
#endif
)";

inline const char* kMslThinOld = R"(    float thin = m.uv1.y > 0.5 ? 0.0 : clamp(floor(m.light.w)/255.0f,0.0f,1.0f)*(1.0f-metallic);
    float sssDepth = fract(m.light.w);
)";
inline const char* kMslThinNew = R"(    float thin = (m.uv1.y > 0.5 && m.uv1.y < 1.5) ? 0.0 : clamp(sss_transmission,0.0f,1.0f)*(1.0f-metallic);
    float sssDepth = m.sss2.w * clamp(sss_thickness, 0.0f, 1.0f);
)";

inline const char* kMslDirectOld = "    if(thin>0.0) direct = sun * ((1.0-thin)*ndl+thin*backNdl) * sh;\n";
inline const char* kMslDirectNew = R"(    float3 sss_through = aiverseSssThrough(m, L, V, ndv);
    if(thin>0.0) direct = sun * ((1.0-thin)*ndl+thin*backNdl*sss_through) * sh;
)";

inline const char* kMslScatterStart = "    if (m.uv1.z > 0.0 && m.uv1.y < 0.5) {\n";
inline const char* kMslScatterEnd = "        col += diff * m.light.rgb * sun * scatter * ao;\n    }\n";
inline const char* kMslScatterNew = R"(    if (m.sss0.w > 0.0f) {
        float wrap = clamp(m.sss1.w, 0.0f, 1.0f);
        float wrapped = max((dot(n, L) + wrap) / (1.0f + wrap), 0.0f);
        float back = pow(max(dot(-n, L), 0.0f), m.sss3.y > 0.0f ? m.sss3.y : mix(8.0f, 2.0f, wrap));
        float3 transmission = float3(1.0f);
        if (sssDepth > 0.0f) {
            transmission = float3(0.0f);
            if (back > 0.0f && in.draw.x > 0.5f && f.quality.y > 0.5f) {
                float4 lp = f.lightViewProj * float4(in.wpos, 1.0f);
                float3 p = lp.xyz / lp.w;
                float2 uv = p.xy * 0.5f + 0.5f;
                if (f.shadow.x > 0.5f) uv.y = 1.0f - uv.y;
                float d = p.z * f.shadow.y + f.shadow.z;
                if (uv.x > 0.0f && uv.x < 1.0f && uv.y > 0.0f && uv.y < 1.0f && d > 0.0f && d < 1.0f) {
                    float entry = sunDepth(tex0, uv);
                    float depthPerWorld = length(float3(f.lightViewProj[0].z, f.lightViewProj[1].z, f.lightViewProj[2].z)) * f.shadow.y;
                    float path = (d - entry) / max(depthPerWorld, 1e-6f);
                    if (entry < 0.9999f && path > 0.0001f && path < sssDepth)
                        transmission = exp(-m.sss2.rgb * path / m.sss2.w);
                }
            }
        }
        float3 scatter = (max(wrapped - ndl, 0.0f) * sh + back * m.sss4.x * transmission * sss_through) * m.sss0.w;
        col += diff * sss_color * sun * scatter * (fmod(m.sss4.w, 8.0f) >= 4.0f ? ao : 1.0f);
    }
    if (fmod(m.sss4.w, 2.0f) >= 1.0f) col += diff * aiverseSssLocal(m, lu, tex9, in.wpos, n, V, thin, sssDepth * 0.5f, sss_color);
    if (thin > 0.0f && fmod(m.sss4.w, 4.0f) >= 2.0f) {
        float3 ambBack = mix(ground, sky, -n.y * 0.5f + 0.5f);
#if defined(AIVERSE_MODEL_ENVIRONMENT)
        ambBack = environmentBand(tex13, s13, environment, -n, 4.0f) * ambientVisibility;
#endif
#if defined(PROBES) || defined(LIGHTMAP)
        ambBack = amb;
#endif
        float3 backGi = ambBack * sss_through - amb;
#if defined(DYNAMIC_GI)
        backGi += dynamicGiAt(DYNAMIC_GI_TEXTURE, dgi, in.wpos, -n) * sss_through - dynamicGiAt(DYNAMIC_GI_TEXTURE, dgi, in.wpos, n);
#endif
        col += diff * thin * backGi * ao;
    }
)";

inline const char* kMslSkinStart = "        float scatter = clamp(m.uv1.z, 0.0, 1.0);\n";
inline const char* kMslSkinEnd = "transmitted * scatter * 0.12);\n";
inline const char* kMslSkinNew = "        // skin scattering: subsurface block (SubsurfaceShaders.h), preset \"skin\"\n";

inline bool injectMsl(std::string& msl) {
    using namespace detail;
    return replaceOnce(msl, "float4 eyeOptics; };", kMslRows) &&
           insertBefore(msl, "fragment float4 fs_main(", kMslFunctions) &&
           insertBefore(msl, "    // SG_SURFACE\n", kMslSurface) &&
           replaceOnce(msl, kMslThinOld, kMslThinNew) &&
           replaceOnce(msl, kMslDirectOld, kMslDirectNew) &&
           replaceRange(msl, kMslScatterStart, kMslScatterEnd, kMslScatterNew) &&
           replaceRange(msl, kMslSkinStart, kMslSkinEnd, kMslSkinNew);
}

} // namespace aiverse::render::subsurface

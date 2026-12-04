// Shared surface G-buffer (rt/materials stage 3): world normal (octahedral) + roughness + metallic of
// the frontmost opaque model surface, written by the opaque model pass as a second colour attachment
// (MRT) ONLY while some consumer requested it (PostProcess::wantsSurfaceGBuffer or
// Renderer3D::setSurfaceGBufferRequested). Without a request no texture exists, no pass is split and
// every model shader source is byte-for-byte the previous one: the MRT variant is derived here by
// text injection at build time, never by #if blocks in ModelShaders.h.
//
// Format (RGBA16F, cleared to 0, linear, same size as the scene target):
//   xy = octahedral world normal in [-1, 1] (aiverseOctEncode), z = perceptual roughness in
//   [0.045, 1] (z < kSurfaceGBufferValidMin: no model surface, e.g. sky, terrain, lit meshes,
//   unlit materials: consumers fall back to their own normal), w = metallic in [0, 1].
// Consumers: PRISMA SSR (screenSpaceReflections.surfaceGBuffer = 1), the RT reflection pass (stage 4).
// The normal includes normal maps, Shader Graph "normal" outputs and back-face flipping exactly as
// the visible PBR shading. Not LumaWeave's format (signed xyz normal + roughness): LumaWeave keeps
// its own receiver pass (see docs/handoffs/rt-materials-2026-11-29.md, "LumaWeave adapter").
#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>

namespace aiverse::render::gbuffer {

constexpr float kSurfaceGBufferValidMin = 0.02f;

// ---- C++ reference of the shader encoding (tests, CPU tools). Same math as the GLSL/MSL below.
struct OctNormal { float x = 0, y = 0; };
inline OctNormal octEncode(float nx, float ny, float nz) {
    const float l1 = std::fabs(nx) + std::fabs(ny) + std::fabs(nz);
    if (!(l1 > 0.0f)) return {0.0f, 0.0f};
    nx /= l1; ny /= l1; nz /= l1;
    if (nz >= 0.0f) return {nx, ny};
    return {(1.0f - std::fabs(ny)) * (nx >= 0.0f ? 1.0f : -1.0f), (1.0f - std::fabs(nx)) * (ny >= 0.0f ? 1.0f : -1.0f)};
}
inline void octDecode(OctNormal e, float& nx, float& ny, float& nz) {
    nx = e.x; ny = e.y; nz = 1.0f - std::fabs(e.x) - std::fabs(e.y);
    const float t = std::max(-nz, 0.0f);
    nx += nx >= 0.0f ? -t : t;
    ny += ny >= 0.0f ? -t : t;
    const float l = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (l > 0.0f) { nx /= l; ny /= l; nz /= l; }
}

// ---- Shader helpers. GLSL subset valid for GLSL ES 3.00, GLSL 3.30 and the Vulkan translator.
inline const char* kGlslHelpers = R"(
vec2 aiverseOctEncode(vec3 n) {
    n /= max(abs(n.x) + abs(n.y) + abs(n.z), 1e-8);
    vec2 s = vec2(n.x >= 0.0 ? 1.0 : -1.0, n.y >= 0.0 ? 1.0 : -1.0);
    return n.z >= 0.0 ? n.xy : (1.0 - abs(n.yx)) * s;
}
vec3 aiverseOctDecode(vec2 e) {
    vec3 n = vec3(e, 1.0 - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0);
    n.x += n.x >= 0.0 ? -t : t;
    n.y += n.y >= 0.0 ? -t : t;
    return normalize(n);
}
vec4 aiverseGbufferEncode(vec3 n, float rough, float metallic) {
    return vec4(aiverseOctEncode(normalize(n)), clamp(rough, 0.045, 1.0), clamp(metallic, 0.0, 1.0));
}
)";
inline const char* kMslHelpers = R"(
static float2 aiverseOctEncode(float3 n) {
    n /= max(abs(n.x) + abs(n.y) + abs(n.z), 1e-8f);
    float2 s = float2(n.x >= 0.0f ? 1.0f : -1.0f, n.y >= 0.0f ? 1.0f : -1.0f);
    return n.z >= 0.0f ? n.xy : (1.0f - abs(n.yx)) * s;
}
static float3 aiverseOctDecode(float2 e) {
    float3 n = float3(e, 1.0f - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0f);
    n.x += n.x >= 0.0f ? -t : t;
    n.y += n.y >= 0.0f ? -t : t;
    return normalize(n);
}
static float4 aiverseGbufferEncode(float3 n, float rough, float metallic) {
    return float4(aiverseOctEncode(normalize(n)), clamp(rough, 0.045f, 1.0f), clamp(metallic, 0.0f, 1.0f));
}
struct AiverseGbufferOut { float4 color [[color(0)]]; float4 gbuffer [[color(1)]]; };
)";

// PRISMA helper subset (PF_FN = "" in GLSL, "static" in MSL; vec types are aliased by PRISMA).
inline const char* kPrismaHelpers = R"(
PF_FN vec3 pxOctDecode(vec2 e) {
    vec3 n = vec3(e, 1.0 - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0);
    n.x += n.x >= 0.0 ? -t : t;
    n.y += n.y >= 0.0 ? -t : t;
    return normalize(n);
}
)";

// ---- Model shader MRT variant (Renderer3DModels.cpp modelPipeline, gbuffer pass only).
// Anchors that must exist in the final (graph/VT-injected) model sources. Tests assert them.
inline const char* kGlslOutputAnchor = "out vec4 o_color;";
inline const char* kGlslMainAnchor = "void main() {";
inline const char* kSurfaceAnchor = "#if defined(LUMAWEAVE_SURFACE)";
inline const char* kMslEntryAnchor = "fragment float4 fs_main(";

namespace detail {
inline bool insertBefore(std::string& s, const std::string& anchor, const std::string& text, size_t from = 0) {
    const size_t at = s.find(anchor, from);
    if (at == std::string::npos) return false;
    s.insert(at, text);
    return true;
}
// Skips // and /* */ comments; returns npos when the brace never closes.
inline size_t matchingBrace(const std::string& s, size_t open) {
    int depth = 0;
    for (size_t i = open; i < s.size(); ++i) {
        if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '/') { i = s.find('\n', i); if (i == std::string::npos) return i; continue; }
        if (s[i] == '/' && i + 1 < s.size() && s[i + 1] == '*') { i = s.find("*/", i + 2); if (i == std::string::npos) return i; ++i; continue; }
        if (s[i] == '{') ++depth;
        else if (s[i] == '}' && --depth == 0) return i;
    }
    return std::string::npos;
}
inline bool identifierChar(char c) { return std::isalnum(static_cast<unsigned char>(c)) || c == '_'; }
} // namespace detail

// GLSL fragment: explicit locations for both outputs, cleared G-buffer, encoded after SG_SURFACE.
// The unlit model (m_uv1.y == 1) keeps the cleared value, like LumaWeave's receivers.
inline bool injectModelGlsl(std::string& fs) {
    const size_t out = fs.find(kGlslOutputAnchor);
    if (out == std::string::npos || fs.find(kSurfaceAnchor) == std::string::npos) return false;
    fs.replace(out, std::string(kGlslOutputAnchor).size(),
               std::string("layout(location = 0) out vec4 o_color;\nlayout(location = 1) out vec4 o_gbuffer;\n") + kGlslHelpers);
    const size_t main = fs.find(kGlslMainAnchor, out);
    if (main == std::string::npos) return false;
    fs.insert(main + std::string(kGlslMainAnchor).size(), "\n    o_gbuffer = vec4(0.0);");
    return detail::insertBefore(fs, kSurfaceAnchor,
        // VIVID materials (skin, eyes, hair: m_uv1.y > 1.5) take no screen-space reflection, like the forward
        // model SSR (m_uv1.y < 0.5 only): roughness 1 in the G-buffer puts them past every SSR cutoff.
        "if (!(m_uv1.y > 0.5 && m_uv1.y < 1.5)) o_gbuffer = aiverseGbufferEncode(n, m_uv1.y > 1.5 ? 1.0 : rough, metallic);\n", main);
}

// MSL fragment: fs_main returns AiverseGbufferOut; every `return X;` of its body becomes
// { color = X, gbuffer = aiverseGbuf_ }. Early returns (debug views) keep the cleared G-buffer.
inline bool injectModelMsl(std::string& msl) {
    const size_t entry = msl.find(kMslEntryAnchor);
    if (entry == std::string::npos) return false;
    const size_t open = msl.find(") {", entry);
    if (open == std::string::npos) return false;
    const size_t bodyOpen = open + 2;
    const size_t bodyClose = detail::matchingBrace(msl, bodyOpen);
    if (bodyClose == std::string::npos) return false;
    const size_t surface = msl.find(kSurfaceAnchor, bodyOpen);
    if (surface == std::string::npos || surface > bodyClose) return false;
    std::string body = msl.substr(bodyOpen + 1, bodyClose - bodyOpen - 1);
    std::string rewritten;
    rewritten.reserve(body.size() + 4096);
    for (size_t i = 0; i < body.size();) {
        if (body.compare(i, 2, "//") == 0) { size_t e = body.find('\n', i); e = e == std::string::npos ? body.size() : e; rewritten.append(body, i, e - i); i = e; continue; }
        if (body.compare(i, 2, "/*") == 0) { size_t e = body.find("*/", i + 2); e = e == std::string::npos ? body.size() : e + 2; rewritten.append(body, i, e - i); i = e; continue; }
        if (body.compare(i, 6, "return") == 0 && (i == 0 || !detail::identifierChar(body[i - 1])) &&
            i + 6 < body.size() && !detail::identifierChar(body[i + 6])) {
            const size_t semi = body.find(';', i + 6);
            if (semi == std::string::npos) return false;
            const std::string expr = body.substr(i + 6, semi - i - 6);
            if (expr.find_first_not_of(" \t\n") == std::string::npos) return false;   // void return in a float4 entry
            rewritten += "{ AiverseGbufferOut aiverseOut_; aiverseOut_.color = (" + expr +
                         "); aiverseOut_.gbuffer = aiverseGbuf_; return aiverseOut_; }";
            i = semi + 1;
            continue;
        }
        rewritten += body[i++];
    }
    const std::string marker = kSurfaceAnchor;
    const size_t local = rewritten.find(marker);
    if (local == std::string::npos) return false;
    rewritten.insert(local, "if (!(m.uv1.y > 0.5 && m.uv1.y < 1.5)) aiverseGbuf_ = aiverseGbufferEncode(n, m.uv1.y > 1.5 ? 1.0 : rough, metallic);\n");   // VIVID: no SSR (GLSL note)
    msl.replace(bodyOpen + 1, bodyClose - bodyOpen - 1, "\n    float4 aiverseGbuf_ = float4(0.0);" + rewritten);
    msl.replace(entry, std::string(kMslEntryAnchor).size(), "fragment AiverseGbufferOut fs_main(");
    msl.insert(entry, std::string("#define AIVERSE_SURFACE_GBUFFER 1\n") + kMslHelpers);
    return true;
}

// ---- Specular G-buffer (rt/reflections stage 6): two more MRT outputs of the same opaque pass,
// written ONLY while RT reflections are requested (PostProcess::wantsRayTracedReflections):
//   location 2 / [[color(2)]] o_rtSpecular    rgb = W, the weight the model shader applied to its
//                                             environment radiance: split-sum (F0 * A + B) (Q0:
//                                             F0 * (1 - rough) * 0.5) x the scalar specular occlusion it
//                                             used (giOcc, a reflection-probe mix, ...) x ao; a = 1
//   location 3 / [[color(3)]] o_rtEnvSpecular rgb = E, the environment specular radiance the model
//                                             added to the pixel (ambSpec * ao), a = 1
// so the RT composite replaces exactly that term: scene + (L_rt * W - E) * weight. E is captured where
// the shader consumes ambSpec (kSpecularAnchor: the `col = ... + ambSpec * ao;` line), so whatever
// produced ambSpec before it (global environment, hemisphere, box-projected reflection probes of
// museum/probes) is replaced consistently; the scalar occlusion is recovered as
// luma(ambSpec) / luma(L_env * W). Unlit and non-model surfaces keep the cleared 0 (a = 0: the
// composite leaves them alone). Without the anchor the injection fails (pipeline reports it).
inline const char* kSpecularAnchor = "+ sun * spec * sh + ambSpec * ao;";
inline const char* kGlslSpecularWrite = R"(    if (!(m_uv1.y > 0.5 && m_uv1.y < 1.5)) {
#if AIVERSE_Q == 0
        vec3 rtW = F0 * (1.0 - rough) * 0.5;
        vec3 rtL = amb;
#else
        vec3 rtW = F0 * AB.x + AB.y;
        vec3 rtL = env;
#endif
        float rtOcc = clamp(dot(ambSpec, vec3(0.2126, 0.7152, 0.0722)) /
                            max(dot(rtL * rtW, vec3(0.2126, 0.7152, 0.0722)), 1e-6), 0.0, 1.0);
        o_rtSpecular = vec4(rtW * rtOcc * ao, 1.0);
        o_rtEnvSpecular = vec4(ambSpec * ao, 1.0);
    }
)";
inline const char* kMslSpecularWrite = R"(    if (!(m.uv1.y > 0.5 && m.uv1.y < 1.5)) {
#if AIVERSE_Q == 0
        float3 rtW = F0 * (1.0 - rough) * 0.5;
        float3 rtL = amb;
#else
        float3 rtW = F0 * AB.x + AB.y;
        float3 rtL = env;
#endif
        float rtOcc = clamp(dot(ambSpec, float3(0.2126, 0.7152, 0.0722)) /
                            max(dot(rtL * rtW, float3(0.2126, 0.7152, 0.0722)), 1e-6), 0.0, 1.0);
        aiverseSpec_ = float4(rtW * rtOcc * ao, 1.0);
        aiverseEnvSpec_ = float4(ambSpec * ao, 1.0);
    }
)";
namespace detail {
// Inserts `text` at the start of the line that contains `anchor` (after `from`).
inline bool insertBeforeLineOf(std::string& s, const std::string& anchor, const std::string& text, size_t from) {
    const size_t at = s.find(anchor, from);
    if (at == std::string::npos) return false;
    const size_t line = s.rfind('\n', at);
    s.insert(line == std::string::npos ? 0 : line + 1, text);
    return true;
}
} // namespace detail
// After injectModelGlsl: two more outputs, cleared at entry, captured at the anchor.
inline bool injectSpecularGlsl(std::string& fs) {
    const std::string decl = "layout(location = 1) out vec4 o_gbuffer;\n";
    const size_t at = fs.find(decl);
    if (at == std::string::npos) return false;
    fs.insert(at + decl.size(), "layout(location = 2) out vec4 o_rtSpecular;\nlayout(location = 3) out vec4 o_rtEnvSpecular;\n");
    const std::string clear = "\n    o_gbuffer = vec4(0.0);";
    const size_t c = fs.find(clear);
    if (c == std::string::npos) return false;
    fs.insert(c + clear.size(), " o_rtSpecular = vec4(0.0); o_rtEnvSpecular = vec4(0.0);");
    return detail::insertBeforeLineOf(fs, kSpecularAnchor, kGlslSpecularWrite, c);
}
// After injectModelMsl: AiverseGbufferOut gains color(2)/color(3), every rewritten return fills them.
inline bool injectSpecularMsl(std::string& msl) {
    const std::string decl = "struct AiverseGbufferOut { float4 color [[color(0)]]; float4 gbuffer [[color(1)]]; };";
    const size_t d = msl.find(decl);
    if (d == std::string::npos) return false;
    msl.replace(d, decl.size(), "struct AiverseGbufferOut { float4 color [[color(0)]]; float4 gbuffer [[color(1)]]; "
                                "float4 rtSpecular [[color(2)]]; float4 rtEnvSpecular [[color(3)]]; };");
    const std::string local = "float4 aiverseGbuf_ = float4(0.0);";
    const size_t l = msl.find(local);
    if (l == std::string::npos) return false;
    msl.insert(l + local.size(), " float4 aiverseSpec_ = float4(0.0); float4 aiverseEnvSpec_ = float4(0.0);");
    const std::string ret = "aiverseOut_.gbuffer = aiverseGbuf_; return aiverseOut_;";
    const std::string retSpec = "aiverseOut_.gbuffer = aiverseGbuf_; aiverseOut_.rtSpecular = aiverseSpec_; "
                                "aiverseOut_.rtEnvSpecular = aiverseEnvSpec_; return aiverseOut_;";
    size_t r = 0, count = 0;
    while ((r = msl.find(ret, r)) != std::string::npos) { msl.replace(r, ret.size(), retSpec); r += retSpec.size(); ++count; }
    if (!count) return false;
    return detail::insertBeforeLineOf(msl, kSpecularAnchor, kMslSpecularWrite, l);
}

// ---- PRISMA screenSpaceReflections with the G-buffer (TEX2). The depth-reconstructed normal stays
// the fallback per pixel (z < valid min); the G-buffer adds per-pixel roughness fade and metallic.
// p3 = (roughFadeStart, roughCutoff, metallic weight, 1; 0 = model pixels already reflected by the forward
// model SSR this frame: skipped). Built from the CURRENT kSsr text so the
// recipe of the depth path is never duplicated. Empty string: anchors missing (variant disabled).
inline const char* kSsrNormalAnchor = "vec3 N = normalize(cross(ddx, ddy));";
inline const char* kSsrReflectanceAnchor = "float reflectance = p0.x * mix(1.0, schlick, p1.y);";
inline std::string prismaSsrBody(const std::string& ssr) {
    std::string body = ssr;
    const size_t n = body.find(kSsrNormalAnchor);
    if (n == std::string::npos) return {};
    body.insert(n + std::string(kSsrNormalAnchor).size(),
        "\n    vec4 pxG = TEX2(uv);\n"
        "    bool pxGValid = pxG.z > 0.02;\n"
        "    if (pxGValid) N = pxOctDecode(pxG.xy);\n"
        "    if (pxGValid && pxG.z >= p3.y) RETURN(color);\n"
        // p3.w < 0.5: the renderer's forward model SSR already reflected every model pixel this frame.
        "    if (pxGValid && p3.w < 0.5) RETURN(color);");
    const size_t r = body.find(kSsrReflectanceAnchor);
    if (r == std::string::npos) return {};
    body.insert(r + std::string(kSsrReflectanceAnchor).size(),
        "\n    if (pxGValid) reflectance = mix(reflectance, p0.x, pxG.w * p3.z) * (1.0 - smoothstep(p3.x, p3.y, pxG.z));"
        // Glossy blur from the surface's own roughness (the recipe roughness is the floor): a polished
        // floor (0.3..0.4) reflects blurred, a mirror stays sharp.
        "\n    float pxConeR = pxGValid ? max(p2.z, pxG.z) : p2.z;");
    const size_t cone = body.find("float cone = p2.z * p2.z * hitD * 0.5;", r);
    const size_t fadeAt = body.find("fade *= 1.0 - 0.5 * p2.z;", r);
    if (cone == std::string::npos || fadeAt == std::string::npos) return {};
    body.replace(fadeAt, std::string("fade *= 1.0 - 0.5 * p2.z;").size(), "fade *= 1.0 - 0.5 * pxConeR;");
    body.replace(cone, std::string("float cone = p2.z * p2.z * hitD * 0.5;").size(), "float cone = pxConeR * pxConeR * hitD * 0.5;");
    return body;
}

// Optional third MRT: exact ordinary PBR ambient diffuse (before AO),
// attenuated by the SAME fog transmittance as the visible HDR fragment.
// Baked/probe GI and specialized BRDFs keep the invalid alpha sentinel.
inline const char* kGlslIndirectDiffuseWrite = R"(
#if AIVERSE_HDR && !defined(LIGHTMAP) && !defined(PROBES)
    if (m_uv1.y >= 0.0 && m_uv1.y < 0.5 && m_uv1.z <= 0.0 && aiverseLitDiffuse_.w == 0.0 && ao >= 0.0 && ao <= 1.0 &&
        base.a * v_tint.a >= 0.99 && u_fog.w >= 0.0 && all(greaterThanEqual(col, vec3(0.0))) &&
        all(lessThanEqual(col, vec3(65504.0)))) {
        vec3 lobe = aiverseLitDiffuse_.xyz * exp(-dist * u_fog.w);
        if (all(greaterThanEqual(lobe, vec3(0.0))) && all(lessThanEqual(lobe, vec3(65504.0))))
            o_indirectDiffuse = vec4(lobe, ao);
    }
#endif
)";
inline const char* kMslIndirectDiffuseWrite = R"(
#if AIVERSE_HDR && !defined(LIGHTMAP) && !defined(PROBES)
    if (m.uv1.y >= 0.0f && m.uv1.y < 0.5f && m.uv1.z <= 0.0f && aiverseLitDiffuse_.w == 0.0f && ao >= 0.0f && ao <= 1.0f &&
        base.a * in.tint.a >= 0.99f && f.fog.w >= 0.0f && all(col >= float3(0.0f)) &&
        all(col <= float3(65504.0f))) {
        float3 lobe = aiverseLitDiffuse_.xyz * exp(-dist * f.fog.w);
        if (all(lobe >= float3(0.0f)) && all(lobe <= float3(65504.0f)))
            aiverseIndirectDiffuse_ = float4(lobe, ao);
    }
#endif
)";
inline bool injectIndirectDiffuseGlsl(std::string& fs, bool ordinaryBrdf) {
    const std::string decl = "layout(location = 1) out vec4 o_gbuffer;\n";
    const auto at=fs.find(decl);
    if(at==std::string::npos)return false;
    fs.insert(at+decl.size(),"layout(location = 2) out vec4 o_indirectDiffuse;\n");
    const std::string clear="\n    o_gbuffer = vec4(0.0);";
    const auto pos=fs.find(clear,at);
    if(pos==std::string::npos)return false;
    fs.insert(pos+clear.size()," o_indirectDiffuse = vec4(0.0,0.0,0.0,-1.0);");
    if(!ordinaryBrdf)return true;
    // The fogged output is shared with Unlit, but the BRDF locals only
    // exist inside the lit branch. Carry its lobe and transmission together.
    fs.insert(pos+clear.size()," vec4 aiverseLitDiffuse_ = vec4(0.0,0.0,0.0,-1.0);");
    return detail::insertBeforeLineOf(fs,"} // lit material","    aiverseLitDiffuse_ = vec4(diff * amb, thin);\n",pos) &&
           detail::insertBeforeLineOf(fs,"col = rtsToneScene(col,",kGlslIndirectDiffuseWrite,pos);
}
inline bool injectIndirectDiffuseMsl(std::string& msl, bool ordinaryBrdf) {
    const std::string decl="struct AiverseGbufferOut { float4 color [[color(0)]]; float4 gbuffer [[color(1)]]; };";
    const auto at=msl.find(decl);
    if(at==std::string::npos)return false;
    msl.replace(at,decl.size(),"struct AiverseGbufferOut { float4 color [[color(0)]]; float4 gbuffer [[color(1)]]; float4 indirectDiffuse [[color(2)]]; };");
    const std::string clear="\n    float4 aiverseGbuf_ = float4(0.0);";
    const auto pos=msl.find(clear,at);
    if(pos==std::string::npos)return false;
    msl.insert(pos+clear.size()," float4 aiverseIndirectDiffuse_ = float4(0.0,0.0,0.0,-1.0);");
    const std::string old="aiverseOut_.gbuffer = aiverseGbuf_; return aiverseOut_;";
    const std::string next="aiverseOut_.gbuffer = aiverseGbuf_; aiverseOut_.indirectDiffuse = aiverseIndirectDiffuse_; return aiverseOut_;";
    size_t cursor=pos; unsigned replaced=0;
    while((cursor=msl.find(old,cursor))!=std::string::npos){
        msl.replace(cursor,old.size(),next);cursor+=next.size();++replaced;
    }
    if(!replaced)return false;
    if(!ordinaryBrdf)return true;
    msl.insert(pos+clear.size()," float4 aiverseLitDiffuse_ = float4(0.0,0.0,0.0,-1.0);");
    return detail::insertBeforeLineOf(msl,"} // lit material","    aiverseLitDiffuse_ = float4(diff * amb, thin);\n",pos) &&
           detail::insertBeforeLineOf(msl,"col = rtsToneScene(col,",kMslIndirectDiffuseWrite,pos);
}

// Fourth MRT is available only in the native diffuse variant. The tag is
// emitted by the exact visible PBR fragment, not a second approximate draw.
inline bool injectAoMotionIdentityGlsl(std::string& fs) {
    const std::string decl="layout(location = 2) out vec4 o_indirectDiffuse;\n";
    auto d=fs.find(decl);if(d==std::string::npos)return false;
    fs.insert(d+decl.size(),"layout(location = 3) out vec4 o_aoMotionIdentity;\n");
    const std::string clear="o_indirectDiffuse = vec4(0.0,0.0,0.0,-1.0);";
    auto l=fs.find(clear,d);if(l==std::string::npos)return false;
    fs.insert(l+clear.size()," o_aoMotionIdentity = vec4(0.0);");
    return detail::insertBeforeLineOf(fs,"col = rtsToneScene(col,",R"AO(
#if !defined(MATERIAL_INSTANCE_PALETTE)
    if(o_indirectDiffuse.a>=0.0 && v_lod.z>=1.0 && v_lod.z<=1048575.0)
        o_aoMotionIdentity=vec4(mod(v_lod.z,1024.0),floor(v_lod.z/1024.0),1.0,0.0);
#endif
)AO",l);
}
inline bool injectAoMotionIdentityMsl(std::string& msl) {
    const std::string decl="float4 indirectDiffuse [[color(2)]]; };";
    auto d=msl.find(decl);if(d==std::string::npos)return false;
    msl.replace(d,decl.size(),"float4 indirectDiffuse [[color(2)]]; float4 aoMotionIdentity [[color(3)]]; };");
    const std::string clear="float4 aiverseIndirectDiffuse_ = float4(0.0,0.0,0.0,-1.0);";
    auto l=msl.find(clear,d);if(l==std::string::npos)return false;
    msl.insert(l+clear.size()," float4 aiverseAoMotionIdentity_ = float4(0.0);");
    const std::string old="aiverseOut_.indirectDiffuse = aiverseIndirectDiffuse_; return aiverseOut_;";
    const std::string next="aiverseOut_.indirectDiffuse = aiverseIndirectDiffuse_; aiverseOut_.aoMotionIdentity = aiverseAoMotionIdentity_; return aiverseOut_;";
    size_t cursor=l,count=0;while((cursor=msl.find(old,cursor))!=std::string::npos){msl.replace(cursor,old.size(),next);cursor+=next.size();++count;}
    return count&&detail::insertBeforeLineOf(msl,"col = rtsToneScene(col,",R"AO(
#if !defined(MATERIAL_INSTANCE_PALETTE)
    if(aiverseIndirectDiffuse_.a>=0.0f && in.lod.z>=1.0f && in.lod.z<=1048575.0f)
        aiverseAoMotionIdentity_=float4(fmod(in.lod.z,1024.0f),floor(in.lod.z/1024.0f),1.0f,0.0f);
#endif
)AO",l);
}

// Optional high precision fourth MRT: prior world XYZ plus an EXACT
// numeric 24-bit integer (12-bit row, 2x6-bit oct normal). Negative row
// means a seed/rigid row, zero invalid. Never bitcast NaNs into an RT.
inline bool aoReplaceOne(std::string& s,const std::string& from,const std::string& to){
    const auto p=s.find(from);if(p==std::string::npos||s.find(from,p+from.size())!=std::string::npos)return false;
    s.replace(p,from.size(),to);return true;
}
inline void aoReplaceAll(std::string& s,const std::string& from,const std::string& to){
    size_t p=0;while((p=s.find(from,p))!=std::string::npos){s.replace(p,from.size(),to);p+=to.size();}
}
inline bool injectAoMotionFloat32Glsl(std::string& vs,std::string& fs,bool deform){
    const std::string output="o_aoMotionIdentity=vec4(mod(v_lod.z,1024.0),floor(v_lod.z/1024.0),1.0,0.0);";
    if(!aoReplaceOne(fs,output,"o_aoMotionIdentity=vec4(0.0,0.0,0.0,-v_lod.z);"))return false;
    if(!deform)return true;
    const auto fn=vs.find("void deform(Inst I, inout vec4 p, inout vec3 n, inout vec3 t) {");
    if(fn==std::string::npos)return false;
    const auto close=detail::matchingBrace(vs,vs.find('{',fn));if(close==std::string::npos)return false;
    std::string prior=vs.substr(fn,close-fn+1);
    aoReplaceAll(prior,"void deform(","void aoPreviousDeform(");aoReplaceAll(prior,"u_joints","aoPriorJoints");
    aoReplaceAll(prior,"u_morphW","aoPriorWeights");aoReplaceAll(prior,"u_morphChannel","aoPriorChannels");
    aoReplaceAll(prior,"u_morphInfo2","aoPriorInfo2");aoReplaceAll(prior,"u_morphInfo","aoPriorInfo");
    // morphTexel uses the current atlas width, certified identical by CPU.
    vs.insert(close+1,R"AO(
layout(std140) uniform U6 {mat4 aoPriorWorld;vec4 aoPriorAnim;vec4 aoPriorFlags;vec4 aoPriorJoints[240];};
layout(std140) uniform U7 {vec4 aoPriorWeights[16];vec4 aoPriorChannels[16];vec4 aoPriorInfo;vec4 aoPriorInfo2;};
out vec3 v_aoPriorPosition;out vec3 v_aoPriorNormal;flat out float v_aoPriorValid;
)AO"+prior+"\n");
    if(!aoReplaceOne(vs,"    Inst I = INSTANCE;",R"AO(    Inst I = INSTANCE;
    v_aoPriorPosition=vec3(0.0);v_aoPriorNormal=vec3(0.0);v_aoPriorValid=aoPriorFlags.x;
    if(v_aoPriorValid==1.0){
        Inst pi=I;pi.anim=aoPriorAnim;
        vec4 pp=vec4(a_pos,1.0);vec3 pn=a_nrm,pt=a_tan.xyz;
        aoPreviousDeform(pi,pp,pn,pt);
        vec3 a=aoPriorWorld[0].xyz,b=aoPriorWorld[1].xyz,c=aoPriorWorld[2].xyz;
        v_aoPriorPosition=(aoPriorWorld*pp).xyz;
        v_aoPriorNormal=mat3(cross(b,c),cross(c,a),cross(a,b))*pn*(dot(a,cross(b,c))<0.0?-1.0:1.0);
    }
)AO"))return false;
    if(!aoReplaceOne(fs,"flat in vec4 v_lod;","flat in vec4 v_lod;\nin vec3 v_aoPriorPosition;in vec3 v_aoPriorNormal;flat in float v_aoPriorValid;"))return false;
    return aoReplaceOne(fs,"o_aoMotionIdentity=vec4(0.0,0.0,0.0,-v_lod.z);",R"AO({
        o_aoMotionIdentity=vec4(0.0,0.0,0.0,-v_lod.z);
        float len=length(v_aoPriorNormal);
        if(v_aoPriorValid==1.0&&gl_FrontFacing&&len>1e-8&&len<1e10&&all(lessThanEqual(abs(v_aoPriorPosition),vec3(1e6)))){
            vec3 pn=v_aoPriorNormal/len;pn/=abs(pn.x)+abs(pn.y)+abs(pn.z);
            vec2 oct=pn.xy;
            if(pn.z<0.0)oct=(1.0-abs(oct.yx))*vec2(oct.x>=0.0?1.0:-1.0,oct.y>=0.0?1.0:-1.0);
            vec2 q=floor(clamp(oct*0.5+0.5,0.0,1.0)*63.0+0.5);
            o_aoMotionIdentity=vec4(v_aoPriorPosition,v_lod.z+4096.0*(q.x+64.0*q.y));
        }
    })AO");
}
inline bool injectAoMotionFloat32Msl(std::string& msl,bool deform){
    const std::string output="aiverseAoMotionIdentity_=float4(fmod(in.lod.z,1024.0f),floor(in.lod.z/1024.0f),1.0f,0.0f);";
    if(!aoReplaceOne(msl,output,"aiverseAoMotionIdentity_=float4(0.0f,0.0f,0.0f,-in.lod.z);"))return false;
    if(!deform)return true;
    if(!aoReplaceOne(msl,"struct VOut {\n    float4 pos [[position]];","struct AoPreviousPose{float4x4 world;float4 anim,flags;MU3 joints;};\nstruct VOut {\n    float4 pos [[position]];\n    float3 aoPriorPosition,aoPriorNormal;float aoPriorValid [[flat]];"))return false;
    if(!aoReplaceOne(msl,"vertex VOut vs_main(VERTEX_ARGS) {","vertex VOut vs_main(VERTEX_ARGS,constant AoPreviousPose& aoPrior [[buffer(7)]],constant MU4& aoMorph [[buffer(8)]]) {"))return false;
    if(!aoReplaceOne(msl,"    VOut o;\n    float3 c0 = I.model[0].xyz",R"AO(    VOut o;
    o.aoPriorPosition=float3(0.0f);o.aoPriorNormal=float3(0.0f);o.aoPriorValid=aoPrior.flags.x;
    if(o.aoPriorValid==1.0f){
        Inst pi=I;pi.anim=aoPrior.anim;
        Deformed prev=deform(in,vid,pi
#if defined(SKINNED)
            ,aoPrior.joints
#elif defined(BAKED)
            ,sk
#endif
#if defined(BAKED)
            ,tex7
#endif
#if defined(MORPH)
            ,aoMorph,tex8
#endif
        );
        float3 a=aoPrior.world[0].xyz,b=aoPrior.world[1].xyz,c=aoPrior.world[2].xyz;
        o.aoPriorPosition=(aoPrior.world*prev.p).xyz;
        o.aoPriorNormal=float3x3(cross(b,c),cross(c,a),cross(a,b))*prev.n*(dot(a,cross(b,c))<0.0f?-1.0f:1.0f);
    }
    float3 c0 = I.model[0].xyz)AO"))return false;
    return aoReplaceOne(msl,"aiverseAoMotionIdentity_=float4(0.0f,0.0f,0.0f,-in.lod.z);",R"AO({
        aiverseAoMotionIdentity_=float4(0.0f,0.0f,0.0f,-in.lod.z);
        float len=length(in.aoPriorNormal);
        if(in.aoPriorValid==1.0f&&frontFacing&&len>1e-8f&&len<1e10f&&all(abs(in.aoPriorPosition)<=float3(1e6f))){
            float3 pn=in.aoPriorNormal/len;pn/=abs(pn.x)+abs(pn.y)+abs(pn.z);
            float2 oct=pn.xy;
            if(pn.z<0.0f)oct=(1.0f-abs(oct.yx))*float2(oct.x>=0.0f?1.0f:-1.0f,oct.y>=0.0f?1.0f:-1.0f);
            float2 q=floor(clamp(oct*0.5f+0.5f,0.0f,1.0f)*63.0f+0.5f);
            aiverseAoMotionIdentity_=float4(in.aoPriorPosition,in.lod.z+4096.0f*(q.x+64.0f*q.y));
        }
    })AO");
}
} // namespace aiverse::render::gbuffer

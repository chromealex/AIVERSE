// RT reflections, stage 4: the ray-query reflection kernel (GLSL, Vulkan GL_EXT_ray_query compute).
// The Metal kernel with the same bindings, uniforms and outputs is in RtReflectionShadersMetal.h.
//
// Per reflection texel (resolutionScale of the scene size; one full-resolution source texel each):
//   depth + surface G-buffer (SurfaceGBuffer.h) -> world position, normal, roughness;
//   roughness > maxRoughness or no model surface -> nothing (a = 0, the composite keeps raster);
//   hybrid: SSR hit (rgb, a = confidence) from PRISMA's kSsrHit pass; a >= ssrAccept: no ray;
//   ray: mirror below roughness 0.05, else GGX VNDF (Heitz 2018) with an interleaved-gradient
//   noise sequence rotated per frame (R2 offsets); origin offset along the normal (view-distance
//   scaled); rayQuery against the scene TLAS with mask opaque | alpha-tested (alpha-tested
//   candidates are tested against the material, RtHitShading.h); hit -> RtInstance (custom index =
//   RtScene row), vertices / indices through buffer device addresses, RtMaterial + bindless table,
//   rtrShadeHit (sun + GGX sun lobe + environment/hemisphere ambient + split-sum environment
//   specular + emissive, optional shadow ray); miss -> a = 0 (the raster environment specular is
//   already the miss radiance, so nothing changes).
// Outputs (RGBA16F storage images, same texel grid as the scene target):
//   image0: rgb = reflected radiance (scene-linear), a = confidence [0, 1]
//   image1: x = hit distance (world units, 0 = miss / no ray, -1 = SSR only), y = roughness,
//           z = view distance of the source texel (bilateral upsample), w = ray segments per sample when
//           rays were traced (1 with bounces = 1; 1..4 with more bounces), 0 = no ray.
// Interface for a denoiser (stage 5): image1.x / y and the history in Prisma (rtViews_).
//
// Bindings (VulkanComputeLayout::TextureResourcesRayQuery + texture table):
//   storage 0/1 (bindings 0/1) outputs; sampled slots 2..5 (bindings 6..9): depth, surface G-buffer,
//   SSR hit, environment atlas; storage buffers 0/1 (bindings 12/13): RtMaterialGpu[], RtInstanceGpu[];
//   uniform block binding 16 (RtReflectionUniforms); TLAS binding 17; set 1: bindless texture table.
#pragma once

#include "GiDynamicShaders.h"
#include "LightShaders.h"
#include "ReflectionProbeShaders.h"
#include "RtHitShading.h"

#include <string>

namespace aiverse::render::rtrefl {

// std140, mirrored by the GLSL / MSL block `RtrU` (mat4 + 11 vec4 = 240 bytes).
struct Uniforms {
    float invViewProj[16];
    float eye[4];        // xyz camera, w = flip (1: texel row 0 = screen top, Metal)
    float size[4];       // reflection w, h, scene w, h
    float params0[4];    // maxRoughness, rayDistance, frame index, mirror roughness
    float params1[4];    // zeroToOne (1 Metal/Vulkan clip [0,1]; 0 GL), mode (0 hybrid, 1 full), spp, shadow rays
    float sunDir[4];     // towards the sun, w = intensity
    float sunColor[4];   // linear rgb, w = ambient scale
    float skyColor[4];   // linear rgb, w = environment intensity
    float groundColor[4];// linear rgb, w = environment rotation
    float env[4];        // x = environment atlas bound, y = SSR accept threshold, z = normal bias, w = view bias
    float ssr[4];        // x = SSR hit image bound as the miss fallback (full mode with an authored SSR effect),
                         // y = bounces (1..4), z = bounce max roughness, w = minimum path throughput
    float lights[4];     // x = raster light block bound (LightShaders.h dynLight), y = dynamic GI overlay bound,
                         // z = box reflection probes bound (ReflectionProbeShaders.h)
    float fog[4];        // linear fog colour, w = density (the model shader's exponential fog, applied along the ray)
};
static_assert(sizeof(Uniforms) == 256, "RT reflection uniforms are std140 256 bytes");

// Sampled / storage / buffer slots shared by both backends (Metal texture(n) / buffer(n)).
constexpr int kOutReflection = 0, kOutAux = 1;
constexpr int kTexDepth = 2, kTexGbuffer = 3, kTexSsrHit = 4, kTexEnvironment = 5;
constexpr int kBufMaterials = 0, kBufInstances = 1;
// Hit lighting (raster data, same functions): light block (LightUniforms) + light texture (static grid /
// light map), dynamic GI overlay block (GiDynamicShaders.h U6) + atlas.
constexpr int kBufLights = 2, kBufDynamicGi = 3, kTexLights = 6, kTexDynamicGi = 7;
// Probe constants: Vulkan = tail of the dynamic GI buffer; Metal = own buffer(4). Probe atlas: Vulkan sampled
// slot 0 (binding 4); Metal texture(8) (textures 0/1 are the storage outputs there).
constexpr int kBufProbesMetal = 4, kTexProbeAtlasVulkan = 0, kTexProbeAtlasMetal = 8;
// Vulkan accepts only TLAS slot 0 (binding 17); Metal slot 0 = [[buffer(10)]] is the texture table,
// so the Metal kernel reads the TLAS from slot 1 = [[buffer(11)]].
constexpr int kAccelSlotVulkan = 0, kAccelSlotMetal = 1;

// The raster light / dynamic GI shader text with its uniform blocks moved to storage buffers and its
// samplers to explicit compute bindings (the functions themselves are the raster ones, not copies).
inline std::string rtReplaceOnce(std::string s, const std::string& from, const std::string& to) {
    const size_t at = s.find(from);
    return at == std::string::npos ? std::string() : s.replace(at, from.size(), to);
}
inline std::string rtHitLightingGlsl() {
    std::string lights = rtReplaceOnce(AIVERSE_GLSL_LIGHTS_AT("RtLightBlock", "rtLightTex"),
        "layout(std140) uniform RtLightBlock {", "layout(set = 0, binding = 14, std430) readonly buffer RtLightBlock {");
    lights = rtReplaceOnce(lights, "uniform highp sampler2D rtLightTex;", "layout(set = 0, binding = 10) uniform highp sampler2D rtLightTex;");
    std::string gi = rtReplaceOnce(AIVERSE_GLSL_DYNAMIC_GI_AT("rtGiTex"),
        "layout(std140) uniform U6 {", "layout(set = 0, binding = 15, std430) readonly buffer RtGiBlock {");
    gi = rtReplaceOnce(gi, "uniform highp sampler2D rtGiTex;", "layout(set = 0, binding = 11) uniform highp sampler2D rtGiTex;");
    // Box reflection probes (museum/probes): their constants follow the dynamic GI block in the same storage
    // buffer, the atlas is sampled slot 0 (binding 4); the probe functions are the model shader's.
    gi = rtReplaceOnce(gi, "vec4 u_dynamicGiCascades[6]; };", "vec4 u_dynamicGiCascades[6]; vec4 u_reflectionProbe[25]; };");
    const std::string probes = std::string("layout(set = 0, binding = 4) uniform highp sampler2D rtProbeAtlas;\n"
                                           "#define REFLECTION_PROBE_ATLAS rtProbeAtlas\n") + AIVERSE_GLSL_REFLECTION_PROBES;
    if (lights.empty() || gi.empty()) return {};
    return lights + gi + probes;   // empty pieces make the kernel fail to compile (reported), never silently unlit
}

// Everything except main(): bindings, records, vertex fetch, traversal, sampling, hit shading.
// Tests append their own main() (RT hit probes); glslKernel() appends the reflection main().
inline std::string glslKernelCommon(uint32_t textureCapacity) {
    std::string s;
    s += "#extension GL_EXT_nonuniform_qualifier : require\n"
         "#extension GL_EXT_buffer_reference : require\n"
         "#extension GL_EXT_buffer_reference_uvec2 : require\n";
    s += "#define AIVERSE_TEXTURE_TABLE_CAPACITY " + std::to_string(textureCapacity) + "\n";
    s += R"(
layout(local_size_x = 64, local_size_y = 1, local_size_z = 1) in;
layout(set = 0, binding = 0, rgba16f) uniform writeonly image2D outReflection;
layout(set = 0, binding = 1, rgba16f) uniform writeonly image2D outAux;
layout(set = 0, binding = 6) uniform sampler2D sceneDepth;
layout(set = 0, binding = 7) uniform sampler2D surfaceGbuffer;
layout(set = 0, binding = 8) uniform sampler2D ssrHit;
layout(set = 0, binding = 9) uniform sampler2D rtEnvironment;
layout(set = 0, binding = 16, std140) uniform RtrU {
    mat4 invViewProj; vec4 eye; vec4 size; vec4 params0; vec4 params1;
    vec4 sunDir; vec4 sunColor; vec4 skyColor; vec4 groundColor; vec4 env; vec4 pad0; vec4 pad1; vec4 fog;
} cb;
layout(set = 0, binding = 17) uniform accelerationStructureEXT scene;
layout(set = 1, binding = 0) uniform sampler2D aiverseTextureTable[AIVERSE_TEXTURE_TABLE_CAPACITY];
#define RT_TEXTURE_LOD(i, uv, l) textureLod(aiverseTextureTable[nonuniformEXT(i)], uv, l)
#define tex13 rtEnvironment
#define u_environment vec4(cb.groundColor.w, cb.skyColor.w, 0.0, 0.0)
#define RT_HIT_ENVIRONMENT 1
// Point / spot lights, static light grid (baked shadows + indirect), light map: the raster dynLight
// (LightShaders.h), its block read from a storage buffer (all vec4: std430 == std140). Optional shadow
// ray for the per-pixel lights through the TLAS (shadowRays), hooked by AIVERSE_LIGHT_SHADOW.
float rtrLightShadow(vec3 p, vec3 l, float d);
#define AIVERSE_LIGHT_SHADOW(p, l, d) rtrLightShadow(p, l, d)
#define DYNAMIC_GI 1
#define AIVERSE_REFLECTION_PROBES 1
)";
    s += rtHitLightingGlsl();
    s += rt::kRtHitGlsl;
    s += R"(
layout(set = 0, binding = 12, std430) readonly buffer RtMaterials { RtMaterial rtMaterials[]; };
layout(set = 0, binding = 13, std430) readonly buffer RtInstances { RtInstance rtInstances[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer RtU32 { uint v[]; };
layout(buffer_reference, std430, buffer_reference_align = 4) readonly buffer RtF32 { float v[]; };

const uint RT_INST_MESH = 2u;
const float RT_PI = 3.14159265359;

struct RtVertexData { vec3 n; vec2 uv; vec4 t; vec4 c; };

uint rtrIndex(RtInstance inst, uint prim, uint k) {
    return RtU32(inst.indexAddress).v[inst.firstIndex + prim * 3u + k];
}
// Vertex attributes interpolated at barycentrics b (ModelVertex 60 B or MeshVertex 28 B).
RtVertexData rtrFetch(RtInstance inst, uint prim, vec2 bc) {
    vec3 w = vec3(1.0 - bc.x - bc.y, bc.x, bc.y);
    RtF32 vf = RtF32(inst.vertexAddress);
    RtU32 vu = RtU32(inst.vertexAddress);
    uint strideWords = inst.vertexStride / 4u;
    bool mesh = (inst.flags & RT_INST_MESH) != 0u;
    RtVertexData d;
    d.n = vec3(0.0); d.uv = vec2(0.0); d.t = vec4(0.0); d.c = vec4(0.0);
    for (uint k = 0u; k < 3u; ++k) {
        uint base = (inst.baseVertex + rtrIndex(inst, prim, k)) * strideWords;
        d.n += w[k] * vec3(vf.v[base + 3u], vf.v[base + 4u], vf.v[base + 5u]);
        if (mesh) {
            d.c += w[k] * unpackUnorm4x8(vu.v[base + 6u]);
        } else {
            d.uv += w[k] * vec2(vf.v[base + 6u], vf.v[base + 7u]);
            d.t += w[k] * vec4(vf.v[base + 8u], vf.v[base + 9u], vf.v[base + 10u], vf.v[base + 11u]);
            d.c += w[k] * unpackUnorm4x8(vu.v[base + 12u]);
        }
    }
    if (dot(d.n, d.n) < 1e-12) d.n = vec3(0.0, 1.0, 0.0);
    if (dot(d.t.xyz, d.t.xyz) < 1e-12) d.t = vec4(1.0, 0.0, 0.0, 1.0);
    d.t.w = d.t.w < 0.0 ? -1.0 : 1.0;
    return d;
}
vec2 rtrUv(RtInstance inst, uint prim, vec2 bc) {
    if ((inst.flags & RT_INST_MESH) != 0u) return vec2(0.0);
    vec3 w = vec3(1.0 - bc.x - bc.y, bc.x, bc.y);
    RtF32 vf = RtF32(inst.vertexAddress);
    uint strideWords = inst.vertexStride / 4u;
    vec2 uv = vec2(0.0);
    for (uint k = 0u; k < 3u; ++k) {
        uint base = (inst.baseVertex + rtrIndex(inst, prim, k)) * strideWords;
        uv += w[k] * vec2(vf.v[base + 6u], vf.v[base + 7u]);
    }
    return uv;
}

struct RtrHit { bool hit; float t; uint custom; uint prim; vec2 bc; bool front; };

// Nearest hit. Non-opaque candidates (alpha-tested instances, mask bit2) are accepted only when
// their material passes the alpha test at the candidate point.
RtrHit rtrTrace(vec3 o, vec3 d, float tMax, uint cullMask, bool anyHit) {
    rayQueryEXT q;
    uint flags = anyHit ? gl_RayFlagsTerminateOnFirstHitEXT : gl_RayFlagsNoneEXT;
    rayQueryInitializeEXT(q, scene, flags, cullMask, o, 0.0, d, tMax);
    while (rayQueryProceedEXT(q)) {
        if (rayQueryGetIntersectionTypeEXT(q, false) == gl_RayQueryCandidateIntersectionTriangleEXT) {
            uint c = uint(rayQueryGetIntersectionInstanceCustomIndexEXT(q, false));
            RtInstance inst = rtInstances[c];
            bool accept = inst.materialIndex != 0xFFFFFFFFu;
            if (accept) {
                RtMaterial m = rtMaterials[inst.materialIndex];
                uint prim = uint(rayQueryGetIntersectionPrimitiveIndexEXT(q, false));
                vec2 bc = rayQueryGetIntersectionBarycentricsEXT(q, false);
                accept = rtAlphaTest(m, inst, rtrUv(inst, prim, bc), 0.0);
            }
            if (accept) rayQueryConfirmIntersectionEXT(q);
        }
    }
    RtrHit h;
    h.hit = rayQueryGetIntersectionTypeEXT(q, true) != gl_RayQueryCommittedIntersectionNoneEXT;
    h.t = h.hit ? rayQueryGetIntersectionTEXT(q, true) : 0.0;
    h.custom = h.hit ? uint(rayQueryGetIntersectionInstanceCustomIndexEXT(q, true)) : 0u;
    h.prim = h.hit ? uint(rayQueryGetIntersectionPrimitiveIndexEXT(q, true)) : 0u;
    h.bc = h.hit ? rayQueryGetIntersectionBarycentricsEXT(q, true) : vec2(0.0);
    h.front = h.hit ? rayQueryGetIntersectionFrontFaceEXT(q, true) : true;
    return h;
}

float rtShadowVisibility(vec3 p, vec3 l) {
    return rtrTrace(p, l, 1.0e4, 5u, true).hit ? 0.0 : 1.0;
}

// Interleaved gradient noise (Jimenez 2014) + R2 sequence offset per frame.
float rtrIgn(vec2 p) { return fract(52.9829189 * fract(dot(p, vec2(0.06711056, 0.00583715)))); }
vec2 rtrNoise(uvec2 p, float frame, float sampleIndex) {
    float f = frame + sampleIndex * 7.0;
    vec2 q = vec2(p) + vec2(5.588238 * f, 5.588238 * f * 0.7548776662);
    return fract(vec2(rtrIgn(q), rtrIgn(q.yx + vec2(17.0, 59.0))) + f * vec2(0.7548776662, 0.5698402910));
}
// GGX visible-normal sample (Heitz 2018), tangent space, alpha = roughness^2.
vec3 rtrSampleVndf(vec3 Ve, float alpha, vec2 xi) {
    vec3 Vh = normalize(vec3(alpha * Ve.x, alpha * Ve.y, Ve.z));
    float lensq = Vh.x * Vh.x + Vh.y * Vh.y;
    vec3 T1 = lensq > 0.0 ? vec3(-Vh.y, Vh.x, 0.0) * inversesqrt(lensq) : vec3(1.0, 0.0, 0.0);
    vec3 T2 = cross(Vh, T1);
    float r = sqrt(xi.x), phi = 2.0 * RT_PI * xi.y;
    float t1 = r * cos(phi), t2 = r * sin(phi);
    float s = 0.5 * (1.0 + Vh.z);
    t2 = (1.0 - s) * sqrt(max(1.0 - t1 * t1, 0.0)) + s * t2;
    vec3 Nh = t1 * T1 + t2 * T2 + sqrt(max(0.0, 1.0 - t1 * t1 - t2 * t2)) * Vh;
    return normalize(vec3(alpha * Nh.x, alpha * Nh.y, max(Nh.z, 1e-6)));
}
vec3 rtrReflectDir(vec3 N, vec3 V, float rough, vec2 xi, float mirror) {
    vec3 R = reflect(-V, N);
    if (rough < mirror) return R;
    vec3 up = abs(N.z) < 0.999 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0);
    vec3 T = normalize(cross(up, N)), B = cross(N, T);
    vec3 Ve = vec3(dot(V, T), dot(V, B), dot(V, N));
    vec3 H = rtrSampleVndf(Ve, rough * rough, xi);
    vec3 L = reflect(-V, T * H.x + B * H.y + N * H.z);
    return dot(L, N) > 1e-4 ? normalize(L) : R;
}
vec3 rtrOct(vec2 e) {
    vec3 n = vec3(e, 1.0 - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0);
    n.x += n.x >= 0.0 ? -t : t;
    n.y += n.y >= 0.0 ? -t : t;
    return normalize(n);
}
float rtrLightShadow(vec3 p, vec3 l, float d) {
    if (cb.params1.w < 0.5) return 1.0;
    return rtrTrace(p + l * 0.02, l, max(d - 0.05, 0.0), 5u, true).hit ? 0.0 : 1.0;
}
// The model shader's local light terms at a hit: dynLight (point / spot lights, static grid with its baked
// shadows and indirect, light map) as `col += diff * dd + (F0 + 0.15 (1 - rough)(1 - metallic)) * ds`, the
// dynamic GI overlay as `col += diff * dynamicGiAt(P, n) * occlusion`, and dynLight's ambient visibility
// (the grid's sky visibility) that scales the hemisphere / environment exactly as in the model shader.
vec3 rtrLocalLights(RtSurface s, vec3 P, vec3 V, out float ambientVisibility) {
    ambientVisibility = 1.0;
    vec3 col = vec3(0.0);
    vec3 diff = s.base * (1.0 - s.metallic);
    if (cb.pad1.x > 0.5) {
        vec3 dd, ds;
        dynLight(P, s.normal, V, s.roughness, dd, ds, ambientVisibility, s.occlusion);
        vec3 F0 = mix(vec3(0.04), s.base, s.metallic);
        col += diff * dd + (F0 + 0.15 * (1.0 - s.roughness) * (1.0 - s.metallic)) * ds;
    }
    if (cb.pad1.y > 0.5) col += diff * dynamicGiAt(P, s.normal) * s.occlusion;
    return col;
}
vec3 rtrFog(vec3 col, float t) {
    return cb.fog.w > 0.0 ? mix(col, cb.fog.rgb, 1.0 - exp(-t * cb.fog.w)) : col;
}
vec3 rtrEnvironment(vec3 d, float rough) {
    float band = clamp(rough, 0.0, 1.0) * 3.0, lo = floor(band);
    return mix(environmentBand(d, lo), environmentBand(d, min(lo + 1.0, 3.0)), fract(band));
}
// Radiance towards the ray origin: the PBR model shader's terms without shadow maps, point lights
// and baked GI (one bounce, no recursion). V points from the hit to the ray origin.
vec3 rtrShadeHit(RtSurface s, vec3 P, vec3 V, bool shadowRay) {
    vec3 n = s.normal;
    // Local lights / GI first: dynLight's ambient visibility scales sky and ground as in the model shader.
    float ambVis;
    vec3 local = rtrLocalLights(s, P, V, ambVis);
    vec3 skyC = cb.skyColor.rgb * ambVis, groundC = cb.groundColor.rgb * ambVis;
    vec3 L = normalize(cb.sunDir.xyz);
    float ndl = max(dot(n, L), 0.0), ndv = max(dot(n, V), 1e-4);
    float vis = 1.0;
    if (shadowRay && ndl > 0.0) vis = rtShadowVisibility(P + n * 0.02, L);
    vec3 sun = cb.sunColor.rgb * cb.sunDir.w;
    bool envOn = cb.env.x > 0.5;
    vec3 amb = envOn ? environmentBand(n, 4.0) : mix(groundC, skyC, n.y * 0.5 + 0.5);
    amb *= cb.sunColor.w;
    if (envOn) amb *= ambVis;
    vec3 diff = s.base * (1.0 - s.metallic);
    vec3 F0 = mix(vec3(0.04), s.base, s.metallic);
    float rough = s.roughness;
    vec3 H = normalize(L + V);
    float ndh = max(dot(n, H), 0.0);
    float a = rough * rough, a2 = a * a;
    float dd = ndh * ndh * (a2 - 1.0) + 1.0;
    float D = a2 / (RT_PI * dd * dd);
    float k = (rough + 1.0) * (rough + 1.0) * 0.125;
    float gv = 0.25 / ((ndl * (1.0 - k) + k) * (ndv * (1.0 - k) + k));
    vec3 F = F0 + (1.0 - F0) * pow(1.0 - max(dot(L, H), 0.0), 5.0);
    vec3 spec = D * gv * F * ndl * RT_PI;
    vec4 c0 = vec4(-1.0, -0.0275, -0.572, 0.022), c1 = vec4(1.0, 0.0425, 1.04, -0.04);
    vec4 r = rough * c0 + c1;
    float a004 = min(r.x * r.x, exp2(-9.28 * ndv)) * r.x + r.y;
    vec2 AB = vec2(-1.04, 1.04) * a004 + r.zw;
    vec3 R = reflect(-V, n);
    vec3 env = mix(mix(groundC, skyC, clamp(R.y * 0.5 + 0.5, 0.0, 1.0)), amb, rough);
    if (envOn) { env = rtrEnvironment(R, rough) * cb.sunColor.w * ambVis; AB = environmentBrdf(ndv, rough, AB); }
    // Box reflection probes at the hit (the model shader's env = mix(env, probe, coverage)).
    if (cb.pad1.z > 0.5) {
        float probeTotal;
        vec3 probeSpec = reflectionProbeSpecular(P, R, rough, probeTotal);
        if (probeTotal > 0.0) env = mix(env, probeSpec, probeTotal);
    }
    vec3 col = diff * (amb * s.occlusion + sun * ndl * vis) + sun * spec * vis + env * (F0 * AB.x + AB.y) * s.occlusion;
    col += amb * s.occlusion * s.base * pow(1.0 - ndv, 3.0) * 0.25;   // the model shader's rim term
    return col + local + s.emissive;
}

// Multi-bounce (bounces > 1): rtrShadeHit split into what a continuation ray cannot replace (sun diffuse +
// sun lobe, diffuse ambient, rim, emissive: returned) and the split-sum environment specular
// envSpec = env * Ws with Ws = (F0 A + B) * occlusion, the share a continuation ray replaces.
// bounces = 1 keeps calling rtrShadeHit (the stage-4 result, byte for byte).
vec3 rtrShadeHitParts(RtSurface s, vec3 P, vec3 V, bool shadowRay, out vec3 envSpec, out vec3 Ws) {
    vec3 n = s.normal;
    // Local lights / GI first: dynLight's ambient visibility scales sky and ground as in the model shader.
    float ambVis;
    vec3 local = rtrLocalLights(s, P, V, ambVis);
    vec3 skyC = cb.skyColor.rgb * ambVis, groundC = cb.groundColor.rgb * ambVis;
    vec3 L = normalize(cb.sunDir.xyz);
    float ndl = max(dot(n, L), 0.0), ndv = max(dot(n, V), 1e-4);
    float vis = 1.0;
    if (shadowRay && ndl > 0.0) vis = rtShadowVisibility(P + n * 0.02, L);
    vec3 sun = cb.sunColor.rgb * cb.sunDir.w;
    bool envOn = cb.env.x > 0.5;
    vec3 amb = envOn ? environmentBand(n, 4.0) : mix(groundC, skyC, n.y * 0.5 + 0.5);
    amb *= cb.sunColor.w;
    if (envOn) amb *= ambVis;
    vec3 diff = s.base * (1.0 - s.metallic);
    vec3 F0 = mix(vec3(0.04), s.base, s.metallic);
    float rough = s.roughness;
    vec3 H = normalize(L + V);
    float ndh = max(dot(n, H), 0.0);
    float a = rough * rough, a2 = a * a;
    float dd = ndh * ndh * (a2 - 1.0) + 1.0;
    float D = a2 / (RT_PI * dd * dd);
    float k = (rough + 1.0) * (rough + 1.0) * 0.125;
    float gv = 0.25 / ((ndl * (1.0 - k) + k) * (ndv * (1.0 - k) + k));
    vec3 F = F0 + (1.0 - F0) * pow(1.0 - max(dot(L, H), 0.0), 5.0);
    vec3 spec = D * gv * F * ndl * RT_PI;
    vec4 c0 = vec4(-1.0, -0.0275, -0.572, 0.022), c1 = vec4(1.0, 0.0425, 1.04, -0.04);
    vec4 r = rough * c0 + c1;
    float a004 = min(r.x * r.x, exp2(-9.28 * ndv)) * r.x + r.y;
    vec2 AB = vec2(-1.04, 1.04) * a004 + r.zw;
    vec3 R = reflect(-V, n);
    vec3 env = mix(mix(groundC, skyC, clamp(R.y * 0.5 + 0.5, 0.0, 1.0)), amb, rough);
    if (envOn) { env = rtrEnvironment(R, rough) * cb.sunColor.w * ambVis; AB = environmentBrdf(ndv, rough, AB); }
    // Box reflection probes at the hit (the model shader's env = mix(env, probe, coverage)).
    if (cb.pad1.z > 0.5) {
        float probeTotal;
        vec3 probeSpec = reflectionProbeSpecular(P, R, rough, probeTotal);
        if (probeTotal > 0.0) env = mix(env, probeSpec, probeTotal);
    }
    Ws = (F0 * AB.x + AB.y) * s.occlusion;
    envSpec = env * Ws;
    vec3 col = diff * (amb * s.occlusion + sun * ndl * vis) + sun * spec * vis;
    col += amb * s.occlusion * s.base * pow(1.0 - ndv, 3.0) * 0.25;
    return col + local + s.emissive;
}

// Path from the first hit (surface sf at HP, reached along rd; dist = view distance + path length so far).
// At every hit: radiance += throughput * (direct + diffuse ambient + rim + emissive); when the path goes on
// (segments left, a lit hit surface at most bounceMaxRoughness rough) the environment specular keeps the share
// 1 - wc and a new ray (mirror below the mirror roughness, else GGX VNDF with its own noise dimension) replaces
// the share wc = 1 - smoothstep(0.75 bmr, bmr, roughness): throughput *= Ws * wc (split-sum F of the hit
// material x roughness fade, never above 1 -> energy cannot grow with the bounce count). Miss / last segment /
// throughput below the minimum: the environment specular of the surface (what bounces = 1 shows there).
vec3 rtrPath(uvec2 p, float sampleIndex, RtSurface sf0, uint flags0, vec3 HP0, vec3 rd0, float dist0, out float segments) {
    int bounces = clamp(int(cb.pad0.y + 0.5), 1, 4);
    float bmr = cb.pad0.z;
    bool shadow = cb.params1.w > 0.5;
    RtSurface sf = sf0;
    uint flags = flags0;
    vec3 HP = HP0, rd = rd0, radiance = vec3(0.0), thr = vec3(1.0);
    float dist = dist0;
    segments = 1.0;
    for (int b = 1; b < 4; ++b) {
        vec3 envSpec, Ws;
        radiance += thr * rtrShadeHitParts(sf, HP, -rd, shadow, envSpec, Ws);
        float wc = 0.0;
        if (b < bounces && (flags & RT_MAT_UNLIT) == 0u && sf.roughness <= bmr)
            wc = 1.0 - smoothstep(bmr * 0.75, bmr, sf.roughness);
        vec3 thrNext = thr * Ws * wc;
        if (wc <= 0.0 || max(thrNext.r, max(thrNext.g, thrNext.b)) < cb.pad0.w) return radiance + thr * envSpec;
        vec3 Nh = dot(sf.normal, rd) > 0.0 ? -sf.normal : sf.normal;
        vec2 xi = rtrNoise(p, cb.params0.z, sampleIndex + 4.0 * float(b));
        vec3 R2 = rtrReflectDir(Nh, -rd, sf.roughness, xi, cb.params0.w);
        vec3 o2 = HP + Nh * (cb.env.z + cb.env.w * dist);
        RtrHit h2 = rtrTrace(o2, R2, cb.params0.y, 5u, false);
        segments += 1.0;
        if (!h2.hit) return radiance + thr * envSpec;
        RtInstance inst2 = rtInstances[h2.custom];
        if (inst2.materialIndex == 0xFFFFFFFFu) return radiance + thr * envSpec;
        radiance += thr * envSpec * (1.0 - wc);
        RtMaterial m2 = rtMaterials[inst2.materialIndex];
        RtVertexData vd = rtrFetch(inst2, h2.prim, h2.bc);
        HP = o2 + R2 * h2.t;
        dist += h2.t;
        rd = R2;
        sf = rtEvaluateMaterial(m2, inst2, vd.uv, vd.n, vd.t, vd.c, h2.front, 0.0);
        flags = m2.flags;
        thr = thrNext;
    }
    vec3 envSpec, Ws;
    radiance += thr * rtrShadeHitParts(sf, HP, -rd, shadow, envSpec, Ws);
    return radiance + thr * envSpec;
}

)";
    return s;
}

inline std::string glslKernel(uint32_t textureCapacity) {
    return glslKernelCommon(textureCapacity) + R"(
void main() {
    uvec2 p = gl_GlobalInvocationID.xy;
    if (p.x >= uint(cb.size.x) || p.y >= uint(cb.size.y)) return;
    ivec2 full = ivec2(cb.size.zw);
    ivec2 fp = clamp(ivec2((vec2(p) + 0.5) * cb.size.zw / cb.size.xy), ivec2(0), full - 1);
    vec4 outR = vec4(0.0), outA = vec4(0.0);
    float d = texelFetch(sceneDepth, fp, 0).r;
    vec4 g = texelFetch(surfaceGbuffer, fp, 0);
    float rough = g.z;
    if (d < 0.99999 && rough > 0.02 && rough <= cb.params0.x) {
        vec2 sp = (vec2(fp) + 0.5) / vec2(full);
        if (cb.eye.w > 0.5) sp.y = 1.0 - sp.y;
        float z = cb.params1.x > 0.5 ? d : d * 2.0 - 1.0;
        vec4 h4 = cb.invViewProj * vec4(sp * 2.0 - 1.0, z, 1.0);
        vec3 P = h4.xyz / h4.w;
        vec3 N = rtrOct(g.xy);
        vec3 toEye = cb.eye.xyz - P;
        float viewDist = length(toEye);
        vec3 V = toEye / max(viewDist, 1e-4);
        if (dot(N, V) < 0.0) N = -N;
        outA.yz = vec2(rough, viewDist);
        vec4 ssr = vec4(0.0);
        bool hybrid = cb.params1.y < 0.5;
        bool ssrOn = hybrid || cb.pad0.x > 0.5;   // full mode: SSR only where every ray missed
        if (ssrOn) ssr = texelFetch(ssrHit, fp, 0);
        if (hybrid && ssr.a >= cb.env.y) {
            outR = vec4(ssr.rgb, 1.0);
            outA.x = -1.0;
        } else {
            vec3 origin = P + N * (cb.env.z + cb.env.w * viewDist);
            int spp = clamp(int(cb.params1.z + 0.5), 1, 4);
            vec3 sum = vec3(0.0);
            float hits = 0.0, tSum = 0.0, segTotal = 0.0;
            bool multi = cb.pad0.y > 1.5;
            for (int i = 0; i < 4; ++i) {
                if (i >= spp) break;
                vec2 xi = rtrNoise(p, cb.params0.z, float(i));
                vec3 R = rtrReflectDir(N, V, rough, xi, cb.params0.w);
                RtrHit h = rtrTrace(origin, R, cb.params0.y, 5u, false);
                segTotal += 1.0;
                if (!h.hit) continue;
                RtInstance inst = rtInstances[h.custom];
                if (inst.materialIndex == 0xFFFFFFFFu) continue;
                RtMaterial m = rtMaterials[inst.materialIndex];
                RtVertexData vd = rtrFetch(inst, h.prim, h.bc);
                vec3 HP = origin + R * h.t;
                RtSurface sf = rtEvaluateMaterial(m, inst, vd.uv, vd.n, vd.t, vd.c, h.front, 0.0);
                if (multi) {
                    float segs = 1.0;
                    sum += rtrFog(rtrPath(p, float(i), sf, m.flags, HP, R, viewDist + h.t, segs), h.t);
                    segTotal += segs - 1.0;
                } else {
                    sum += rtrFog(rtrShadeHit(sf, HP, -R, cb.params1.w > 0.5), h.t);
                }
                hits += 1.0;
                tSum += h.t;
            }
            if (hits > 0.0) {
                // Misses keep the raster environment: the traced share replaces only its rays.
                vec3 traced = sum / hits;
                float coverage = hits / float(spp);
                outR = vec4(traced, coverage);
                outA.x = tSum / hits;
            } else if (ssrOn && ssr.a > 0.0) {
                // Every ray missed the TLAS but SSR found a surface: geometry that is drawn yet not
                // traced (terrain, skinned characters, particles) -- keep the screen-space result.
                outR = vec4(ssr.rgb, ssr.a);
                outA.x = -1.0;
            }
            // w: ray segments per sample (1 = one bounce; PRISMA reports the mean path length).
            outA.w = multi ? segTotal / float(spp) : 1.0;
        }
    }
    imageStore(outReflection, ivec2(p), outR);
    imageStore(outAux, ivec2(p), outA);
}
)";
}

} // namespace aiverse::render::rtrefl

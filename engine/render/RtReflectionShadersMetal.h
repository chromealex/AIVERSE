// RT reflections, stage 4: Metal ray-query reflection kernel (<metal_raytracing>, MSL 2.4+ for
// intersection_query, MSL 3 / macOS 13 for buffer GPU addresses read through `ulong`). Same algorithm,
// uniforms (rtrefl::Uniforms) and outputs as the GLSL kernel in RtReflectionShaders.h.
// NOT COMPILED ON LINUX -- VERIFY ON A MAC: the device compiles it at run time
// (Device::createCompute); a failure is reported by PRISMA as
// "rayTracedReflections: kernel unavailable: <Metal error>" and the effect stays off.
//
// Bindings: texture(0) / texture(1) outputs (bindComputeStorageTexture 0/1), texture(2) depth,
// texture(3) surface G-buffer, texture(4) SSR hit, texture(5) environment atlas,
// buffer(0) RtMaterialGpu[], buffer(1) RtInstanceGpu[], buffer(8) uniforms,
// buffer(10) bindless texture table (bindComputeTextureTable), buffer(11) TLAS (bindComputeAccel slot 1).
// Vertex / index buffers addressed by the instance records are made resident with
// Device::useComputeBuffers before the dispatch.
#pragma once

#include "GiDynamicShaders.h"
#include "LightShaders.h"
#include "ReflectionProbeShaders.h"
#include "RtHitShading.h"

#include <cstdint>
#include <string>

namespace aiverse::render::rtrefl {

inline std::string mslKernel(uint32_t textureCapacity) {
    std::string s = "#include <metal_stdlib>\n#include <metal_raytracing>\nusing namespace metal;\n"
                    "using namespace metal::raytracing;\n";
    s += "#define AIVERSE_TEXTURE_TABLE_CAPACITY " + std::to_string(textureCapacity) + "\n#define RT_HIT_ENVIRONMENT 1\n";
    s += rt::kRtHitMsl;
    // Raster lighting at hits: the model shader's light block, dynamic GI overlay and box probes (same functions).
    // The probe functions read only U1::reflectionProbe, so U1 here holds just the probe constants.
    s += "#define DYNAMIC_GI 1\n#define AIVERSE_REFLECTION_PROBES 1\n";
    s += AIVERSE_MSL_LIGHTS;
    s += AIVERSE_MSL_DYNAMIC_GI;
    s += "struct U1 { float4 reflectionProbe[25]; };\n";
    s += AIVERSE_MSL_REFLECTION_PROBES;
    s += R"(
struct RtrU {
    float4x4 invViewProj; float4 eye; float4 size; float4 params0; float4 params1;
    float4 sunDir; float4 sunColor; float4 skyColor; float4 groundColor; float4 env; float4 pad0; float4 pad1; float4 fog;
};
// Same 112-byte record as RtInstance, read with Metal 3 GPU-address pointers (MTLBuffer.gpuAddress written by
// the CPU into vertexAddress / indexAddress).
struct RtInstanceRef {
    float4 normalRow[3];
    float4 tint;
    const device float* vertex; const device uint* index;
    uint materialIndex; uint mask; uint firstIndex; uint indexCount;
    uint baseVertex; uint vertexStride; uint flags; uint reserved;
};
constant uint RT_INST_MESH = 2u;
constant float RT_PI = 3.14159265359f;
struct RtVertexData { float3 n; float2 uv; float4 t; float4 c; };
#define RTR_SCENE instance_acceleration_structure tlas, const device RtMaterial* materials, \
    const device RtInstance* instances, constant AiverseTextureTable& table, sampler smp, \
    constant LightU& lights, texture2d<float> lightTex, constant GiDynamicU& gi, texture2d<float> giTex, \
    constant U1& probes, texture2d<float> probeAtlas
#define RTR_SCENE_ARGS tlas, materials, instances, table, smp, lights, lightTex, gi, giTex, probes, probeAtlas

static uint rtrIndex(const device RtInstanceRef& r, uint prim, uint k) {
    return r.index[r.firstIndex + prim * 3u + k];
}
static RtVertexData rtrFetch(const device RtInstanceRef& r, uint prim, float2 bc) {
    float3 w = float3(1.0f - bc.x - bc.y, bc.x, bc.y);
    const device uint* vu = reinterpret_cast<const device uint*>(r.vertex);
    uint strideWords = r.vertexStride / 4u;
    bool mesh = (r.flags & RT_INST_MESH) != 0u;
    RtVertexData d;
    d.n = float3(0.0f); d.uv = float2(0.0f); d.t = float4(0.0f); d.c = float4(0.0f);
    for (uint k = 0u; k < 3u; ++k) {
        uint base = (r.baseVertex + rtrIndex(r, prim, k)) * strideWords;
        d.n += w[k] * float3(r.vertex[base + 3u], r.vertex[base + 4u], r.vertex[base + 5u]);
        if (mesh) {
            d.c += w[k] * unpack_unorm4x8_to_float(vu[base + 6u]);
        } else {
            d.uv += w[k] * float2(r.vertex[base + 6u], r.vertex[base + 7u]);
            d.t += w[k] * float4(r.vertex[base + 8u], r.vertex[base + 9u], r.vertex[base + 10u], r.vertex[base + 11u]);
            d.c += w[k] * unpack_unorm4x8_to_float(vu[base + 12u]);
        }
    }
    if (dot(d.n, d.n) < 1e-12f) d.n = float3(0.0f, 1.0f, 0.0f);
    if (dot(d.t.xyz, d.t.xyz) < 1e-12f) d.t = float4(1.0f, 0.0f, 0.0f, 1.0f);
    d.t.w = d.t.w < 0.0f ? -1.0f : 1.0f;
    return d;
}
static float2 rtrUv(const device RtInstanceRef& r, uint prim, float2 bc) {
    if ((r.flags & RT_INST_MESH) != 0u) return float2(0.0f);
    float3 w = float3(1.0f - bc.x - bc.y, bc.x, bc.y);
    uint strideWords = r.vertexStride / 4u;
    float2 uv = float2(0.0f);
    for (uint k = 0u; k < 3u; ++k) {
        uint base = (r.baseVertex + rtrIndex(r, prim, k)) * strideWords;
        uv += w[k] * float2(r.vertex[base + 6u], r.vertex[base + 7u]);
    }
    return uv;
}
static const device RtInstanceRef& rtrRef(const device RtInstance* instances, uint row) {
    return reinterpret_cast<const device RtInstanceRef*>(instances)[row];
}
struct RtrHit { bool hit; float t; uint custom; uint prim; float2 bc; bool front; };
static RtrHit rtrTrace(RTR_SCENE, float3 o, float3 d, float tMax, uint mask, bool anyHit) {
    ray r(o, d, 0.0f, tMax);
    intersection_params params;
    params.assume_geometry_type(geometry_type::triangle);
    params.accept_any_intersection(anyHit);
    intersection_query<triangle_data, instancing> q;
    q.reset(r, tlas, mask, params);
    while (q.next()) {
        if (q.get_candidate_intersection_type() == intersection_type::triangle) {
            uint row = q.get_candidate_user_instance_id();
            RtInstance inst = instances[row];
            bool accept = inst.materialIndex != 0xFFFFFFFFu;
            if (accept) {
                RtMaterial m = materials[inst.materialIndex];
                float2 bc = q.get_candidate_triangle_barycentric_coord();
                accept = rtAlphaTest(table, smp, m, inst, rtrUv(rtrRef(instances, row), q.get_candidate_primitive_id(), bc), 0.0f);
            }
            if (accept) q.commit_triangle_intersection();
        }
    }
    RtrHit h;
    h.hit = q.get_committed_intersection_type() == intersection_type::triangle;
    h.t = h.hit ? q.get_committed_distance() : 0.0f;
    h.custom = h.hit ? q.get_committed_user_instance_id() : 0u;
    h.prim = h.hit ? q.get_committed_primitive_id() : 0u;
    h.bc = h.hit ? q.get_committed_triangle_barycentric_coord() : float2(0.0f);
    h.front = h.hit ? q.is_committed_triangle_front_facing() : true;
    return h;
}
static float rtrIgn(float2 p) { return fract(52.9829189f * fract(dot(p, float2(0.06711056f, 0.00583715f)))); }
static float2 rtrNoise(uint2 p, float frame, float sampleIndex) {
    float f = frame + sampleIndex * 7.0f;
    float2 q = float2(p) + float2(5.588238f * f, 5.588238f * f * 0.7548776662f);
    return fract(float2(rtrIgn(q), rtrIgn(q.yx + float2(17.0f, 59.0f))) + f * float2(0.7548776662f, 0.5698402910f));
}
static float3 rtrSampleVndf(float3 Ve, float alpha, float2 xi) {
    float3 Vh = normalize(float3(alpha * Ve.x, alpha * Ve.y, Ve.z));
    float lensq = Vh.x * Vh.x + Vh.y * Vh.y;
    float3 T1 = lensq > 0.0f ? float3(-Vh.y, Vh.x, 0.0f) * rsqrt(lensq) : float3(1.0f, 0.0f, 0.0f);
    float3 T2 = cross(Vh, T1);
    float r = sqrt(xi.x), phi = 2.0f * RT_PI * xi.y;
    float t1 = r * cos(phi), t2 = r * sin(phi);
    float s = 0.5f * (1.0f + Vh.z);
    t2 = (1.0f - s) * sqrt(max(1.0f - t1 * t1, 0.0f)) + s * t2;
    float3 Nh = t1 * T1 + t2 * T2 + sqrt(max(0.0f, 1.0f - t1 * t1 - t2 * t2)) * Vh;
    return normalize(float3(alpha * Nh.x, alpha * Nh.y, max(Nh.z, 1e-6f)));
}
static float3 rtrReflectDir(float3 N, float3 V, float rough, float2 xi, float mirror) {
    float3 R = reflect(-V, N);
    if (rough < mirror) return R;
    float3 up = abs(N.z) < 0.999f ? float3(0.0f, 0.0f, 1.0f) : float3(1.0f, 0.0f, 0.0f);
    float3 T = normalize(cross(up, N)), B = cross(N, T);
    float3 Ve = float3(dot(V, T), dot(V, B), dot(V, N));
    float3 H = rtrSampleVndf(Ve, rough * rough, xi);
    float3 L = reflect(-V, T * H.x + B * H.y + N * H.z);
    return dot(L, N) > 1e-4f ? normalize(L) : R;
}
static float3 rtrOct(float2 e) {
    float3 n = float3(e, 1.0f - abs(e.x) - abs(e.y));
    float t = max(-n.z, 0.0f);
    n.x += n.x >= 0.0f ? -t : t;
    n.y += n.y >= 0.0f ? -t : t;
    return normalize(n);
}
// Same terms as the GLSL rtrLocalLights (model shader: dynLight dd/ds, dynamic GI, ambient visibility).
// Per-pixel point lights are not shadowed by rays on Metal (dynLight cannot reach the TLAS); the static
// grid keeps its baked cube shadows.
static float3 rtrLocalLights(RTR_SCENE, constant RtrU& u, RtSurface s, float3 P, float3 V, thread float& ambientVisibility) {
    ambientVisibility = 1.0f;
    float3 col = float3(0.0f);
    float3 diff = s.base * (1.0f - s.metallic);
    if (u.pad1.x > 0.5f) {
        float3 dd, ds;
        dynLight(lights, lightTex, smp, P, s.normal, V, s.roughness, dd, ds, ambientVisibility, s.occlusion);
        float3 F0 = mix(float3(0.04f), s.base, s.metallic);
        col += diff * dd + (F0 + 0.15f * (1.0f - s.roughness) * (1.0f - s.metallic)) * ds;
    }
    if (u.pad1.y > 0.5f) col += diff * dynamicGiAt(giTex, gi, P, s.normal) * s.occlusion;
    return col;
}
static float3 rtrFog(constant RtrU& u, float3 col, float t) {
    return u.fog.w > 0.0f ? mix(col, u.fog.rgb, 1.0f - exp(-t * u.fog.w)) : col;
}
static float3 rtrShadeHit(RTR_SCENE, texture2d<float> environment, constant RtrU& u, RtSurface s, float3 P, float3 V,
                          bool shadowRay) {
    float3 n = s.normal;
    float ambVis;
    float3 local = rtrLocalLights(RTR_SCENE_ARGS, u, s, P, V, ambVis);
    float3 skyC = u.skyColor.rgb * ambVis, groundC = u.groundColor.rgb * ambVis;
    float3 L = normalize(u.sunDir.xyz);
    float ndl = max(dot(n, L), 0.0f), ndv = max(dot(n, V), 1e-4f);
    float vis = 1.0f;
    if (shadowRay && ndl > 0.0f) vis = rtrTrace(RTR_SCENE_ARGS, P + n * 0.02f, L, 1.0e4f, 5u, true).hit ? 0.0f : 1.0f;
    float3 sun = u.sunColor.rgb * u.sunDir.w;
    bool envOn = u.env.x > 0.5f;
    float4 envParams = float4(u.groundColor.w, u.skyColor.w, 0.0f, 0.0f);
    float3 amb = envOn ? environmentBand(environment, smp, envParams, n, 4.0f)
                       : mix(groundC, skyC, n.y * 0.5f + 0.5f);
    amb *= u.sunColor.w;
    if (envOn) amb *= ambVis;
    float3 diff = s.base * (1.0f - s.metallic);
    float3 F0 = mix(float3(0.04f), s.base, s.metallic);
    float rough = s.roughness;
    float3 H = normalize(L + V);
    float ndh = max(dot(n, H), 0.0f);
    float a = rough * rough, a2 = a * a;
    float dd = ndh * ndh * (a2 - 1.0f) + 1.0f;
    float D = a2 / (RT_PI * dd * dd);
    float k = (rough + 1.0f) * (rough + 1.0f) * 0.125f;
    float gv = 0.25f / ((ndl * (1.0f - k) + k) * (ndv * (1.0f - k) + k));
    float3 F = F0 + (1.0f - F0) * pow(1.0f - max(dot(L, H), 0.0f), 5.0f);
    float3 spec = D * gv * F * ndl * RT_PI;
    float4 c0 = float4(-1.0f, -0.0275f, -0.572f, 0.022f), c1 = float4(1.0f, 0.0425f, 1.04f, -0.04f);
    float4 r = rough * c0 + c1;
    float a004 = min(r.x * r.x, exp2(-9.28f * ndv)) * r.x + r.y;
    float2 AB = float2(-1.04f, 1.04f) * a004 + r.zw;
    float3 R = reflect(-V, n);
    float3 env = mix(mix(groundC, skyC, clamp(R.y * 0.5f + 0.5f, 0.0f, 1.0f)), amb, rough);
    if (envOn) {
        float band = clamp(rough, 0.0f, 1.0f) * 3.0f, lo = floor(band);
        env = mix(environmentBand(environment, smp, envParams, R, lo),
                  environmentBand(environment, smp, envParams, R, min(lo + 1.0f, 3.0f)), fract(band)) * u.sunColor.w * ambVis;
        AB = environmentBrdf(environment, smp, ndv, rough, AB);
    }
    if (u.pad1.z > 0.5f) {
        float probeTotal;
        float3 probeSpec = reflectionProbeSpecular(probes, probeAtlas, P, R, rough, probeTotal);
        if (probeTotal > 0.0f) env = mix(env, probeSpec, probeTotal);
    }
    float3 col = diff * (amb * s.occlusion + sun * ndl * vis) + sun * spec * vis + env * (F0 * AB.x + AB.y) * s.occlusion;
    col += amb * s.occlusion * s.base * pow(1.0f - ndv, 3.0f) * 0.25f;
    return col + local + s.emissive;
}
)" R"(// Multi-bounce (bounces > 1), same split and path as the GLSL kernel (rtrShadeHitParts / rtrPath).
static float3 rtrShadeHitParts(RTR_SCENE, texture2d<float> environment, constant RtrU& u, RtSurface s, float3 P, float3 V,
                               bool shadowRay, thread float3& envSpec, thread float3& Ws) {
    float3 n = s.normal;
    float ambVis;
    float3 local = rtrLocalLights(RTR_SCENE_ARGS, u, s, P, V, ambVis);
    float3 skyC = u.skyColor.rgb * ambVis, groundC = u.groundColor.rgb * ambVis;
    float3 L = normalize(u.sunDir.xyz);
    float ndl = max(dot(n, L), 0.0f), ndv = max(dot(n, V), 1e-4f);
    float vis = 1.0f;
    if (shadowRay && ndl > 0.0f) vis = rtrTrace(RTR_SCENE_ARGS, P + n * 0.02f, L, 1.0e4f, 5u, true).hit ? 0.0f : 1.0f;
    float3 sun = u.sunColor.rgb * u.sunDir.w;
    bool envOn = u.env.x > 0.5f;
    float4 envParams = float4(u.groundColor.w, u.skyColor.w, 0.0f, 0.0f);
    float3 amb = envOn ? environmentBand(environment, smp, envParams, n, 4.0f)
                       : mix(groundC, skyC, n.y * 0.5f + 0.5f);
    amb *= u.sunColor.w;
    if (envOn) amb *= ambVis;
    float3 diff = s.base * (1.0f - s.metallic);
    float3 F0 = mix(float3(0.04f), s.base, s.metallic);
    float rough = s.roughness;
    float3 H = normalize(L + V);
    float ndh = max(dot(n, H), 0.0f);
    float a = rough * rough, a2 = a * a;
    float dd = ndh * ndh * (a2 - 1.0f) + 1.0f;
    float D = a2 / (RT_PI * dd * dd);
    float k = (rough + 1.0f) * (rough + 1.0f) * 0.125f;
    float gv = 0.25f / ((ndl * (1.0f - k) + k) * (ndv * (1.0f - k) + k));
    float3 F = F0 + (1.0f - F0) * pow(1.0f - max(dot(L, H), 0.0f), 5.0f);
    float3 spec = D * gv * F * ndl * RT_PI;
    float4 c0 = float4(-1.0f, -0.0275f, -0.572f, 0.022f), c1 = float4(1.0f, 0.0425f, 1.04f, -0.04f);
    float4 r = rough * c0 + c1;
    float a004 = min(r.x * r.x, exp2(-9.28f * ndv)) * r.x + r.y;
    float2 AB = float2(-1.04f, 1.04f) * a004 + r.zw;
    float3 R = reflect(-V, n);
    float3 env = mix(mix(groundC, skyC, clamp(R.y * 0.5f + 0.5f, 0.0f, 1.0f)), amb, rough);
    if (envOn) {
        float band = clamp(rough, 0.0f, 1.0f) * 3.0f, lo = floor(band);
        env = mix(environmentBand(environment, smp, envParams, R, lo),
                  environmentBand(environment, smp, envParams, R, min(lo + 1.0f, 3.0f)), fract(band)) * u.sunColor.w * ambVis;
        AB = environmentBrdf(environment, smp, ndv, rough, AB);
    }
    if (u.pad1.z > 0.5f) {
        float probeTotal;
        float3 probeSpec = reflectionProbeSpecular(probes, probeAtlas, P, R, rough, probeTotal);
        if (probeTotal > 0.0f) env = mix(env, probeSpec, probeTotal);
    }
    Ws = (F0 * AB.x + AB.y) * s.occlusion;
    envSpec = env * Ws;
    float3 col = diff * (amb * s.occlusion + sun * ndl * vis) + sun * spec * vis;
    col += amb * s.occlusion * s.base * pow(1.0f - ndv, 3.0f) * 0.25f;
    return col + local + s.emissive;
}
static float3 rtrPath(RTR_SCENE, texture2d<float> environment, constant RtrU& u, uint2 p, float sampleIndex,
                      RtSurface sf, uint flags, float3 HP, float3 rd, float dist, thread float& segments) {
    int bounces = clamp(int(u.pad0.y + 0.5f), 1, 4);
    float bmr = u.pad0.z;
    bool shadow = u.params1.w > 0.5f;
    float3 radiance = float3(0.0f), thr = float3(1.0f);
    segments = 1.0f;
    for (int b = 1; b < 4; ++b) {
        float3 envSpec, Ws;
        radiance += thr * rtrShadeHitParts(RTR_SCENE_ARGS, environment, u, sf, HP, -rd, shadow, envSpec, Ws);
        float wc = 0.0f;
        if (b < bounces && (flags & RT_MAT_UNLIT) == 0u && sf.roughness <= bmr)
            wc = 1.0f - smoothstep(bmr * 0.75f, bmr, sf.roughness);
        float3 thrNext = thr * Ws * wc;
        if (wc <= 0.0f || max(thrNext.r, max(thrNext.g, thrNext.b)) < u.pad0.w) return radiance + thr * envSpec;
        float3 Nh = dot(sf.normal, rd) > 0.0f ? -sf.normal : sf.normal;
        float2 xi = rtrNoise(p, u.params0.z, sampleIndex + 4.0f * float(b));
        float3 R2 = rtrReflectDir(Nh, -rd, sf.roughness, xi, u.params0.w);
        float3 o2 = HP + Nh * (u.env.z + u.env.w * dist);
        RtrHit h2 = rtrTrace(RTR_SCENE_ARGS, o2, R2, u.params0.y, 5u, false);
        segments += 1.0f;
        if (!h2.hit) return radiance + thr * envSpec;
        RtInstance inst2 = instances[h2.custom];
        if (inst2.materialIndex == 0xFFFFFFFFu) return radiance + thr * envSpec;
        radiance += thr * envSpec * (1.0f - wc);
        RtMaterial m2 = materials[inst2.materialIndex];
        RtVertexData vd = rtrFetch(rtrRef(instances, h2.custom), h2.prim, h2.bc);
        HP = o2 + R2 * h2.t;
        dist += h2.t;
        rd = R2;
        sf = rtEvaluateMaterial(table, smp, m2, inst2, vd.uv, vd.n, vd.t, vd.c, h2.front, 0.0f);
        flags = m2.flags;
        thr = thrNext;
    }
    float3 envSpec, Ws;
    radiance += thr * rtrShadeHitParts(RTR_SCENE_ARGS, environment, u, sf, HP, -rd, shadow, envSpec, Ws);
    return radiance + thr * envSpec;
}

kernel void cs_main(texture2d<float, access::write> outReflection [[texture(0)]],
                    texture2d<float, access::write> outAux [[texture(1)]],
                    depth2d<float> sceneDepth [[texture(2)]],
                    texture2d<float> surfaceGbuffer [[texture(3)]],
                    texture2d<float> ssrHit [[texture(4)]],
                    texture2d<float> environment [[texture(5)]],
                    const device RtMaterial* materials [[buffer(0)]],
                    const device RtInstance* instances [[buffer(1)]],
                    constant LightU& lights [[buffer(2)]],
                    constant GiDynamicU& gi [[buffer(3)]],
                    texture2d<float> lightTex [[texture(6)]],
                    texture2d<float> giTex [[texture(7)]],
                    constant U1& probes [[buffer(4)]],
                    texture2d<float> probeAtlas [[texture(8)]],
                    constant RtrU& u [[buffer(8)]],
                    constant AiverseTextureTable& table [[buffer(10)]],
                    instance_acceleration_structure tlas [[buffer(11)]],
                    uint2 p [[thread_position_in_grid]]) {
    if (p.x >= uint(u.size.x) || p.y >= uint(u.size.y)) return;
    constexpr sampler smp(coord::normalized, address::repeat, filter::linear, mip_filter::linear);
    int2 full = int2(u.size.zw);
    int2 fp = clamp(int2((float2(p) + 0.5f) * u.size.zw / u.size.xy), int2(0), full - 1);
    float4 outR = float4(0.0f), outA = float4(0.0f);
    float d = sceneDepth.read(uint2(fp));
    float4 g = surfaceGbuffer.read(uint2(fp));
    float rough = g.z;
    if (d < 0.99999f && rough > 0.02f && rough <= u.params0.x) {
        float2 sp = (float2(fp) + 0.5f) / float2(full);
        if (u.eye.w > 0.5f) sp.y = 1.0f - sp.y;
        float z = u.params1.x > 0.5f ? d : d * 2.0f - 1.0f;
        float4 h4 = u.invViewProj * float4(sp * 2.0f - 1.0f, z, 1.0f);
        float3 P = h4.xyz / h4.w;
        float3 N = rtrOct(g.xy);
        float3 toEye = u.eye.xyz - P;
        float viewDist = length(toEye);
        float3 V = toEye / max(viewDist, 1e-4f);
        if (dot(N, V) < 0.0f) N = -N;
        outA.yz = float2(rough, viewDist);
        float4 ssr = float4(0.0f);
        bool hybrid = u.params1.y < 0.5f;
        bool ssrOn = hybrid || u.pad0.x > 0.5f;   // full mode: SSR only where every ray missed
        if (ssrOn) ssr = ssrHit.read(uint2(fp));
        if (hybrid && ssr.a >= u.env.y) {
            outR = float4(ssr.rgb, 1.0f);
            outA.x = -1.0f;
        } else {
            float3 origin = P + N * (u.env.z + u.env.w * viewDist);
            int spp = clamp(int(u.params1.z + 0.5f), 1, 4);
            float3 sum = float3(0.0f);
            float hits = 0.0f, tSum = 0.0f, segTotal = 0.0f;
            bool multi = u.pad0.y > 1.5f;
            for (int i = 0; i < 4; ++i) {
                if (i >= spp) break;
                float2 xi = rtrNoise(p, u.params0.z, float(i));
                float3 R = rtrReflectDir(N, V, rough, xi, u.params0.w);
                RtrHit h = rtrTrace(RTR_SCENE_ARGS, origin, R, u.params0.y, 5u, false);
                segTotal += 1.0f;
                if (!h.hit) continue;
                RtInstance inst = instances[h.custom];
                if (inst.materialIndex == 0xFFFFFFFFu) continue;
                RtMaterial m = materials[inst.materialIndex];
                RtVertexData vd = rtrFetch(rtrRef(instances, h.custom), h.prim, h.bc);
                float3 HP = origin + R * h.t;
                RtSurface sf = rtEvaluateMaterial(table, smp, m, inst, vd.uv, vd.n, vd.t, vd.c, h.front, 0.0f);
                if (multi) {
                    float segs = 1.0f;
                    sum += rtrFog(u, rtrPath(RTR_SCENE_ARGS, environment, u, p, float(i), sf, m.flags, HP, R, viewDist + h.t, segs), h.t);
                    segTotal += segs - 1.0f;
                } else {
                    sum += rtrFog(u, rtrShadeHit(RTR_SCENE_ARGS, environment, u, sf, HP, -R, u.params1.w > 0.5f), h.t);
                }
                hits += 1.0f;
                tSum += h.t;
            }
            if (hits > 0.0f) {
                outR = float4(sum / hits, hits / float(spp));
                outA.x = tSum / hits;
            } else if (ssrOn && ssr.a > 0.0f) {
                outR = float4(ssr.rgb, ssr.a);
                outA.x = -1.0f;
            }
            outA.w = multi ? segTotal / float(spp) : 1.0f;
        }
    }
    outReflection.write(outR, p);
    outAux.write(outA, p);
}
)";
    return s;
}

} // namespace aiverse::render::rtrefl

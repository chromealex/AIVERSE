#pragma once
// Material detail on already rasterized LOD/STRATA surfaces. No extra mesh
// or point cloud; this first fused appearance path does not displace depth.
#include "MacroAppearanceShared.h"
#include <string>
#include <string_view>

namespace aiverse::render::macro {
inline constexpr const char* kAppearanceGlsl=R"GLSL(
layout(std140) uniform U6 { vec4 macro_metric; vec4 macro_detail; uvec4 macro_keys; };
bool macroFinite2(vec2 v){return !any(isnan(v))&&!any(isinf(v));}
bool macroFinite3(vec3 v){return !any(isnan(v))&&!any(isinf(v));}
uint macroMix32(uint x) {
    x ^= x >> 16u; x *= 0x7feb352du; x ^= x >> 15u;
    x *= 0x846ca68bu; x ^= x >> 16u; return x;
}
float macroHash(uint seed, ivec2 cell, uint channel) {
    uint h = macroMix32(seed ^ macroMix32(uint(cell.x)) ^
             macroMix32(uint(cell.y) ^ 0xa942d51bu) ^ macroMix32(channel));
    return float(h >> 8u) * (2.0 / 16777215.0) - 1.0;
}
float macroNoise(uint seed, ivec2 cell, vec2 f, uint ch) {
    return mix(mix(macroHash(seed,cell,ch),macroHash(seed,cell+ivec2(1,0),ch),f.x),
               mix(macroHash(seed,cell+ivec2(0,1),ch),macroHash(seed,cell+ivec2(1,1),ch),f.x),f.y);
}
vec3 macroRefineAlbedo(vec3 base, vec2 uv, vec2 du, vec2 dv,
                       vec4 metric, vec4 detail, uvec4 keys) {
    if (!macroFinite3(base) || !macroFinite2(uv) ||
        !macroFinite2(du) || !macroFinite2(dv) ||
        min(base.x,min(base.y,base.z)) < 0.0 ||
        max(base.x,max(base.y,base.z)) > 1.0 ||
        detail.x <= 0.0 || detail.w <= 0.0 || keys.y == 0u || keys.z == 0u) return base;
    vec2 p = uv * metric.xy;
    // Derivatives of the unwrapped material coordinates, not gl_FragCoord.
    // A conservative precision floor prevents fake sub-ULP detail at large
    // chart coordinates. Deep grain-local coordinates are a later point path.
    float footprint = max(length(du * metric.xy),length(dv * metric.xy));
    footprint = max(footprint,max(abs(p.x),abs(p.y)) * 0.0000002384185791015625);
    uint bands=keys.y&255u,pattern=(keys.y>>8u)&255u;
    if(pattern==1u)p.x*=0.125;
    else if(pattern==2u)p.y*=0.125;
    else if(pattern==3u)p.x*=0.03125;
    else if(pattern==4u)p.y*=0.03125;
    float scale = metric.z, amplitude = 1.0;
    vec3 sum = vec3(0.0);
    for (uint i = 0u; i < 24u; ++i) {
        if (i >= bands || scale < metric.w || amplitude <= 0.0) break;
        float ratio = footprint / scale;
        if (ratio >= 0.5) break;
        vec2 lattice = p / scale;
        if (!macroFinite2(lattice) || max(abs(lattice.x),abs(lattice.y)) >= 1048576.0) break;
        vec2 floorCell = floor(lattice);
        ivec2 cell = ivec2(floorCell);
        vec2 t = lattice - floorCell;
        t = t*t*(3.0-2.0*t);
        float weight = amplitude * (1.0-smoothstep(0.125,0.5,ratio));
        uint bandSeed = macroMix32(keys.x ^ macroMix32(i));
        float mono = macroNoise(bandSeed,cell,t,0u);
        vec3 n = vec3(mono);
        if (detail.y > 0.0)
            n = mix(n,vec3(macroNoise(bandSeed,cell,t,1u),
                           macroNoise(bandSeed,cell,t,2u),
                           macroNoise(bandSeed,cell,t,3u)),detail.y);
        sum += weight * n;
        amplitude *= detail.z; scale *= 0.5;
    }
    vec3 delta = clamp(sum * (detail.x / detail.w),vec3(-1.0),vec3(1.0));
    return base + min(base,vec3(1.0)-base)*delta;
}
)GLSL";
inline constexpr const char* kAppearanceMsl=R"MSL(
struct MacroAppearanceU { float4 metric,detail; uint4 keys; };
bool macroFinite2(float2 v){return all(isfinite(v));}
bool macroFinite3(float3 v){return all(isfinite(v));}
uint macroMix32(uint x) {
    x ^= x >> 16u; x *= 0x7feb352du; x ^= x >> 15u;
    x *= 0x846ca68bu; x ^= x >> 16u; return x;
}
float macroHash(uint seed, int2 cell, uint channel) {
    uint h = macroMix32(seed ^ macroMix32(uint(cell.x)) ^
             macroMix32(uint(cell.y) ^ 0xa942d51bu) ^ macroMix32(channel));
    return float(h >> 8u) * (2.0f / 16777215.0f) - 1.0f;
}
float macroNoise(uint seed, int2 cell, float2 f, uint ch) {
    return mix(mix(macroHash(seed,cell,ch),macroHash(seed,cell+int2(1,0),ch),f.x),
               mix(macroHash(seed,cell+int2(0,1),ch),macroHash(seed,cell+int2(1,1),ch),f.x),f.y);
}
float3 macroRefineAlbedo(float3 base, float2 uv, float2 du, float2 dv,
                       float4 metric, float4 detail, uint4 keys) {
    if (!macroFinite3(base) || !macroFinite2(uv) ||
        !macroFinite2(du) || !macroFinite2(dv) ||
        min(base.x,min(base.y,base.z)) < 0.0f ||
        max(base.x,max(base.y,base.z)) > 1.0f ||
        detail.x <= 0.0f || detail.w <= 0.0f || keys.y == 0u || keys.z == 0u) return base;
    float2 p = uv * metric.xy;
    // Derivatives of the unwrapped material coordinates, not gl_FragCoord.
    // A conservative precision floor prevents fake sub-ULP detail at large
    // chart coordinates. Deep grain-local coordinates are a later point path.
    float footprint = max(length(du * metric.xy),length(dv * metric.xy));
    footprint = max(footprint,max(abs(p.x),abs(p.y)) * 0.0000002384185791015625f);
    uint bands=keys.y&255u,pattern=(keys.y>>8u)&255u;
    if(pattern==1u)p.x*=0.125f;
    else if(pattern==2u)p.y*=0.125f;
    else if(pattern==3u)p.x*=0.03125f;
    else if(pattern==4u)p.y*=0.03125f;
    float scale = metric.z, amplitude = 1.0f;
    float3 sum = float3(0.0f);
    for (uint i = 0u; i < 24u; ++i) {
        if (i >= bands || scale < metric.w || amplitude <= 0.0f) break;
        float ratio = footprint / scale;
        if (ratio >= 0.5f) break;
        float2 lattice = p / scale;
        if (!macroFinite2(lattice) || max(abs(lattice.x),abs(lattice.y)) >= 1048576.0f) break;
        float2 floorCell = floor(lattice);
        int2 cell = int2(floorCell);
        float2 t = lattice - floorCell;
        t = t*t*(3.0f-2.0f*t);
        float weight = amplitude * (1.0f-smoothstep(0.125f,0.5f,ratio));
        uint bandSeed = macroMix32(keys.x ^ macroMix32(i));
        float mono = macroNoise(bandSeed,cell,t,0u);
        float3 n = float3(mono);
        if (detail.y > 0.0f)
            n = mix(n,float3(macroNoise(bandSeed,cell,t,1u),
                           macroNoise(bandSeed,cell,t,2u),
                           macroNoise(bandSeed,cell,t,3u)),detail.y);
        sum += weight * n;
        amplitude *= detail.z; scale *= 0.5f;
    }
    float3 delta = clamp(sum * (detail.x / detail.w),float3(-1.0f),float3(1.0f));
    return base + min(base,float3(1.0f)-base)*delta;
}
)MSL";

inline bool replaceAppearanceAnchor(std::string& text,std::string_view anchor,
                                    const std::string& replacement) {
    const auto at=text.find(anchor);
    if(at==std::string::npos||text.find(anchor,at+anchor.size())!=std::string::npos)return false;
    text.replace(at,anchor.size(),replacement);return true;
}

// All-or-nothing injection. Called only on the ordinary, opaque model
// fragment permutation without another U6 consumer. The base shader
// source remains byte-for-byte unchanged on failure or opt-out.
inline bool injectAppearanceShaders(std::string& fs,std::string& msl) {
    if(fs.find("macroRefineAlbedo")!=std::string::npos||
       msl.find("macroRefineAlbedo")!=std::string::npos)return false;
    std::string g=fs,m=msl;
    if(!replaceAppearanceAnchor(g,"void main() {",std::string(kAppearanceGlsl)+"\nvoid main() {")||
       !replaceAppearanceAnchor(g,"    // SG_COLOR\n",
           "    // SG_COLOR\n    base.rgb = macroRefineAlbedo(base.rgb,v_uv,dFdx(v_uv),dFdy(v_uv),macro_metric,macro_detail,macro_keys);\n")||
       !replaceAppearanceAnchor(m,"fragment float4 fs_main(",
           std::string(kAppearanceMsl)+"\nfragment float4 fs_main(")||
       !replaceAppearanceAnchor(m,"constant LightU& lu [[buffer(6)]],",
           "constant LightU& lu [[buffer(6)]],\n                        constant MacroAppearanceU& macroAppearance [[buffer(7)]],")||
       !replaceAppearanceAnchor(m,"    // SG_COLOR\n",
           "    // SG_COLOR\n    base.rgb = macroRefineAlbedo(base.rgb,in.uv,dfdx(in.uv),dfdy(in.uv),macroAppearance.metric,macroAppearance.detail,macroAppearance.keys);\n"))
        return false;
    fs.swap(g);msl.swap(m);return true;
}

} // namespace aiverse::render::macro

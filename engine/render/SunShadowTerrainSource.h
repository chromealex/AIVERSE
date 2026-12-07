// Exact CPU-side contract for the native terrain vertex layout and CDLOD
// position morph. No GPU shadow admission is implied by these bounds.
#pragma once
#include "SunShadowProjection.h"
#include <cstddef>
#include <limits>
#include <optional>

namespace aiverse::render {
inline constexpr uint32_t kSunVsmTerrainVertexStride=36;
inline constexpr uint32_t kSunVsmTerrainMorphOffset=28;

// Both endpoints matter, including skirts and the apron. The colour vertex
// shader interpolates only Y using a clamped, per-vertex camera distance.
template<class Vertices,class Indices>
std::optional<SunVsmWorldBounds> sunVsmTerrainMorphBounds(
        const Vertices& vertices,const Indices& indices) {
    if(vertices.empty()||indices.empty()||indices.size()%3||
       vertices.size()>std::numeric_limits<uint32_t>::max()||
       indices.size()>std::numeric_limits<uint32_t>::max())return {};
    for(auto i:indices)if(size_t(i)>=vertices.size())return {};
    SunVsmWorldBounds b{{1e30f,1e30f,1e30f},{-1e30f,-1e30f,-1e30f}};
    for(const auto& v:vertices){
        const float3 p=v.pos,q{p.x,v.morph[0],p.z};
        if(!sunVsmFinitePoint(p)||!sunVsmFinitePoint(q))return {};
        b.lo=min3(b.lo,min3(p,q));b.hi=max3(b.hi,max3(p,q));
    }
    if(!b.valid())return {};
    return b;
}

struct SunVsmTerrainMorphState {
    float3 eye{};
    float start=0,end=0;
    bool valid()const {
        return sunVsmFinitePoint(eye)&&std::isfinite(start)&&std::isfinite(end)&&
            start>=0&&end>start&&std::isfinite(end-start);
    }
    // CPU reference of the native vertex shader, not a substitute for the
    // GPU raster. Eye is the primary colour camera, never the light camera.
    float3 position(float3 p,float nextHeight)const {
        const float k=std::clamp((length(eye-p)-start)/std::max(end-start,.001f),0.f,1.f);
        p.y=p.y*(1.f-k)+nextHeight*k;
        return p;
    }
};
} // namespace aiverse::render

// Exact CPU-side contract for the native terrain vertex layout and CDLOD
// position morph (engine/fledge/sun_sources.fdg). No GPU shadow admission is implied by these bounds.
#pragma once
#include "SunShadowProjection.h"
#include <cstddef>
#include <atomic>
#include <array>
#include <limits>
#include <optional>
#include <span>
#include <type_traits>

namespace nemi::render {
inline constexpr uint32_t kSunVsmTerrainVertexStride=36;
inline constexpr uint32_t kSunVsmTerrainMorphOffset=28;

// `numbers` hold the place of vertex i at i*step and its height in the next level `other` numbers later.
bool sunVsmGroundBox(std::span<const float> numbers,int step,int other,std::span<const uint32_t> indices,SunVsmWorldBounds& out);
// Both endpoints matter, including skirts and the apron. The colour vertex
// shader interpolates only Y using a clamped, per-vertex camera distance.
template<class Vertices,class Indices>
std::optional<SunVsmWorldBounds> sunVsmTerrainMorphBounds(
        const Vertices& vertices,const Indices& indices) {
    using Vertex=std::remove_cvref_t<decltype(*std::data(vertices))>;
    static_assert(offsetof(Vertex,pos)==0&&sizeof(Vertex)%4==0);
    SunVsmWorldBounds b;
    if(!sunVsmGroundBox({reinterpret_cast<const float*>(std::data(vertices)),std::size(vertices)*(sizeof(Vertex)/4)},
                        int(sizeof(Vertex)/4),int(offsetof(Vertex,morph)/4),{std::data(indices),std::size(indices)},b))return {};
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
    float3 position(float3 p,float nextHeight)const;
};
// The fixed-base lane uses existing unmorphed vertices and a sentinel
// range far beyond the bounded finite world. No new GPU vertex format.
inline SunVsmTerrainMorphState sunVsmFixedTerrainMorph(){return {{},1e9f,2e9f};}
inline bool sunVsmFixedTerrainEye(float3 eye){
    return sunVsmFinitePoint(eye)&&std::max({std::abs(eye.x),std::abs(eye.y),std::abs(eye.z)})<=kSunVsmFiniteWorldLimit;
}
inline bool sunVsmIsFixedTerrainMorph(const std::array<float,5>& m){
    return m==std::array<float,5>{0,0,0,1e9f,2e9f};
}
// Never recycle the identity of an uploaded LOD, even when GPU handles
// are recycled or an unpublished candidate is discarded.
inline uint64_t nextSunVsmTerrainUpload()noexcept {
    static std::atomic<uint64_t> next{1};
    auto n=next.load(std::memory_order_relaxed);
    while(n!=std::numeric_limits<uint64_t>::max()){
        if(next.compare_exchange_weak(n,n+1,std::memory_order_relaxed))return n;
    }
    return 0;
}
struct SunVsmTerrainLodChoice {
    int level=0;
    SunVsmTerrainMorphState morph{};
};
// Shared colour/caster selection, based on the distance to the chunk AABB.
// Preserve the original thresholds even if a prepared frame selects a
// different resident LOD. Changing thresholds would change the surface.
SunVsmTerrainLodChoice sunVsmTerrainLodChoice(float3 eye,float3 lo,float3 hi,int levels,float range);
int sunVsmTerrainLevelThere(int desired,int levels,uint64_t resident) noexcept; // bit i: level i is in memory
template<class Resident>
int sunVsmTerrainResidentLevel(int desired,int levels,const Resident& resident){
    uint64_t there=0;
    for(int i=0;i<levels&&i<63;++i)there|=uint64_t(resident(i)?1:0)<<i;
    return sunVsmTerrainLevelThere(desired,levels,there);
}
} // namespace nemi::render

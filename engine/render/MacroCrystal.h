#pragma once
// Shared normalized crystal shape contract: no renderer, texture or scene owner.
// Coordinates: xy circumscribed radius <=1, z thickness [0,1]. The caller
// supplies metric scale, orientation, seed variation, and ray interval.
// Used by surface MACRO and the SpectraFX analytic particle reference;
// the common shader clipping contract lives in MacroCrystalShaders.h.
#include "MacroMaterialBlock.h"
#include "Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
constexpr unsigned crystalMaxPieces=19; // central hexagon + 6 x (stem + 2 branches)
struct CrystalVariation {float armLength=.87f,branchLength=.30f;};
inline CrystalVariation crystalVariation(float a,float b) noexcept {
    return {.82f+.10f*std::clamp(a,0.f,1.f),.24f+.12f*std::clamp(b,0.f,1.f)};
}
constexpr float2 crystalAxis(unsigned i) noexcept {
    constexpr float s=.8660254037844386f;
    switch(i%6){
        case 0:return {1,0};
        case 1:return {.5f,s};
        case 2:return {-.5f,s};
        case 3:return {-1,0};
        case 4:return {-.5f,-s};
        default:return {.5f,-s};
    }
}
struct CrystalInterval {float lo=0.f,hi=0.f;float3 exitNormal{0,0,0};};
inline bool clipCrystalPlane(float3 q,float3 d,float3 n,float offset,CrystalInterval& hit) noexcept {
    const float speed=dot(n,d),distance=offset-dot(n,q);
    if(!std::isfinite(speed)||!std::isfinite(distance))return false;
    if(speed==0.f)return distance>=0.f;
    const float t=distance/speed;
    if(!std::isfinite(t))return false;
    if(speed>0.f&&t<hit.hi){hit.hi=t;hit.exitNormal=n;}
    else if(speed<0.f)hit.lo=std::max(hit.lo,t);
    return hit.hi>hit.lo;
}
inline bool clipCrystalHex(float3 q,float3 d,float apothem,CrystalInterval& hit) noexcept {
    for(unsigned i=0;i<6;++i){
        const auto a=crystalAxis(i);
        if(!clipCrystalPlane(q,d,{a.x,a.y,0},apothem,hit))return false;
    }
    return true;
}
inline bool clipCrystalArm(float3 q,float3 d,float2 origin,float2 axis,
        float start,float end,float width,CrystalInterval& hit) noexcept {
    const float3 a{axis.x,axis.y,0},b{-axis.y,axis.x,0};
    q=q-float3{origin.x,origin.y,0};
    return clipCrystalPlane(q,d,a,end,hit)&&clipCrystalPlane(q,d,a*-1.f,-start,hit)&&
        clipCrystalPlane(q,d,b,width,hit)&&clipCrystalPlane(q,d,b*-1.f,width,hit);
}
// Exact extremal intersection of a bounded union of convex prisms.
// first/last selects the earliest entry/latest exit. chord length is for
// the selected component, not the merged union (conservative edge filter).
// Arbitrary local ray directions supported; surface callers use upward rays.
inline bool intersectCrystalShape(uint8_t layout,float3 q,float3 d,float minRay,float maxRay,
        CrystalVariation v,bool last,CrystalInterval& out) noexcept {
    const auto finite=[](float x){return std::isfinite(x);};
    if(!crystalLayout(layout)||!finite(q.x)||!finite(q.y)||!finite(q.z)||
       !finite(d.x)||!finite(d.y)||!finite(d.z)||!(dot(d,d)>0.f)||!finite(dot(d,d))||
       !finite(minRay)||!finite(maxRay)||!(maxRay>minRay)||
       !finite(v.armLength)||v.armLength<.82f||v.armLength>.920001f||
       !finite(v.branchLength)||v.branchLength<.24f||v.branchLength>.360001f)return false;
    CrystalInterval slab{minRay,maxRay,{0,0,0}};
    if(!clipCrystalPlane(q,d,{0,0,1},1.f,slab)||!clipCrystalPlane(q,d,{0,0,-1},0.f,slab)||
       !clipCrystalPlane(q,d,{1,0,0},1.f,slab)||!clipCrystalPlane(q,d,{-1,0,0},1.f,slab)||
       !clipCrystalPlane(q,d,{0,1,0},1.f,slab)||!clipCrystalPlane(q,d,{0,-1,0},1.f,slab))return false;
    CrystalInterval best{};bool found=false;
    const auto accept=[&](const CrystalInterval& hit){
        if(!found||(last?hit.hi>best.hi:hit.lo<best.lo)){best=hit;found=true;}
    };
    auto candidate=slab;
    if(clipCrystalHex(q,d,layout==8?.8f:.20f,candidate))accept(candidate);
    if(layout==9)for(unsigned i=0;i<6;++i){
        const auto a=crystalAxis(i);
        candidate=slab;
        if(clipCrystalArm(q,d,{0,0},a,.10f,v.armLength,.10f,candidate))accept(candidate);
        const float2 origin{a.x*.40f,a.y*.40f};
        for(unsigned b:{1u,5u}){
            candidate=slab;
            if(clipCrystalArm(q,d,origin,crystalAxis(i+b),0.f,v.branchLength,snowflakeFeatureRatio,candidate))
                accept(candidate);
        }
    }
    if(!found)return false;
    out=best;return true;
}
} // namespace aiverse::render::macro

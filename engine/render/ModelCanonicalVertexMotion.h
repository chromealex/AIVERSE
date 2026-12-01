// Checked CPU position reference for a first-party shader graph.
// No arbitrary graph interpretation or substitute geometry.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/ModelCpuPosePrimitive.h"
#include <cmath>

namespace aiverse::render {
inline bool canonicalCanopyMotion(const Material& material)noexcept{
    if(!material.shaderGraph)return false;
    try{return material.shaderGraph==terraweave::canopyWindGraph();}
    catch(...){return false;}
}
inline bool canonicalCanopyParamsValid(float4 a)noexcept{
    return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z)&&
           std::isfinite(a.w)&&std::abs(a.x)<=1.f&&std::abs(a.y)<=1.f&&
           std::abs(a.z)<=4096.f&&a.w>=0.f&&a.w<=1.f;
}
inline bool canonicalCanopyFinite(float3 p,float limit)noexcept{
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&
           std::abs(p.x)<=limit&&std::abs(p.y)<=limit&&std::abs(p.z)<=limit;
}
// Mirrors SG_VERTEX: sg_world is the pre-offset rebased position. Apply
// object-space offset before the same world transform. Raw RGBA8 alpha
// is UNORM. Native GPU sin precision still requires acceptance.
inline bool canonicalCanopyPosition(const ModelVertex& v,const mat4& xf,
        float4 anim,float3& out)noexcept{
    if(!canonicalCanopyParamsValid(anim)||!modelCpuFiniteAffine(xf)||
       !canonicalCanopyFinite(v.pos,10000.f))return false;
    const auto world=xf.transformPoint(v.pos);
    if(!canonicalCanopyFinite(world,50000.f))return false;
    float weight=float((v.color>>24)&255u)/255.f;weight*=weight;
    const float phase=anim.z+world.x*.073f+world.z*.051f+v.pos.y*.27f;
    const float wave=.62f+.38f*std::sin(phase)+anim.w*.25f*std::sin(phase*2.13f+v.pos.x*.43f);
    out=xf.transformPoint(v.pos+float3{anim.x*weight*wave,0.f,anim.y*weight*wave});
    return canonicalCanopyFinite(out,50000000.f);
}
} // namespace aiverse::render

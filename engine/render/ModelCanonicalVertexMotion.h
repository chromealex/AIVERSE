// Checked CPU position reference for a first-party shader graph.
// No arbitrary graph interpretation or substitute geometry.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/ModelCpuPosePrimitive.h"
#include "engine/render/WindRigShader.h"
#include <cmath>

namespace aiverse::render {
enum class CanonicalVertexMotionKind:uint8_t {None,Canopy,SpatialWind,ExactFieldWind,PackedWindRig,Unsupported};
// Identify the immutable engine programs, not a graph name or source text.
inline CanonicalVertexMotionKind canonicalVertexMotionKind(const Material& material)noexcept{
    if(!material.shaderGraph)return CanonicalVertexMotionKind::None;
    try{
        if(material.shaderGraph==terraweave::canopyWindGraph())return CanonicalVertexMotionKind::Canopy;
        if(material.shaderGraph==terraweave::horizonSpatialWindGraph())return CanonicalVertexMotionKind::SpatialWind;
        if(material.shaderGraph==terraweave::horizonExactFieldWindGraph())return CanonicalVertexMotionKind::ExactFieldWind;
        if(material.shaderGraph==wind::windRigGraph())return CanonicalVertexMotionKind::PackedWindRig;
    }catch(...){}
    return CanonicalVertexMotionKind::Unsupported;
}
inline bool canonicalTextureFreeMotion(const Material& material)noexcept{
    const auto kind=canonicalVertexMotionKind(material);
    return kind==CanonicalVertexMotionKind::Canopy||kind==CanonicalVertexMotionKind::SpatialWind||
           kind==CanonicalVertexMotionKind::ExactFieldWind;
}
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
// Same numerical domain as canopy, with actual uploaded RGBA8 channels.
// Spatial wind decodes direction/amplitude/phase; exact field decodes
// signed local velocity and gust. Both use the graph's pre-offset position.
inline bool canonicalVertexMotionPosition(CanonicalVertexMotionKind kind,
        const ModelVertex& v,const mat4& xf,float4 anim,float3& out)noexcept{
    if(kind==CanonicalVertexMotionKind::Canopy)return canonicalCanopyPosition(v,xf,anim,out);
    if((kind!=CanonicalVertexMotionKind::SpatialWind&&kind!=CanonicalVertexMotionKind::ExactFieldWind)||
       !canonicalCanopyParamsValid(anim)||!modelCpuFiniteAffine(xf)||
       !canonicalCanopyFinite(v.pos,10000.f))return false;
    const auto world=xf.transformPoint(v.pos);
    if(!canonicalCanopyFinite(world,50000.f))return false;
    const auto ch=[&](unsigned shift){return float((v.color>>shift)&255u)/255.f;};
    float weight=ch(24);weight*=weight;
    float x=0.f,z=0.f;
    if(kind==CanonicalVertexMotionKind::SpatialWind){
        const float angle=(ch(0)*2.f-1.f)*.5235987756f;
        const float amp=.75f+ch(8)*.5f,cs=std::cos(angle),sn=std::sin(angle);
        const float phase=anim.z+ch(16)*6.28318530718f+v.pos.y*.27f;
        const float wave=.62f+.38f*std::sin(phase)+anim.w*.25f*std::sin(phase*2.13f);
        x=(anim.x*cs-anim.y*sn)*weight*amp*wave;
        z=(anim.x*sn+anim.y*cs)*weight*amp*wave;
    }else{
        const float wx=std::clamp((ch(0)*255.f-128.f)/127.f,-1.f,1.f);
        const float wz=std::clamp((ch(8)*255.f-128.f)/127.f,-1.f,1.f);
        const float phase=anim.z+world.x*.007f+world.z*.011f+v.pos.y*.27f;
        const float wave=.62f+.38f*std::sin(phase)+ch(16)*.25f*std::sin(phase*2.13f);
        x=wx*anim.x*weight*wave;z=wz*anim.x*weight*wave;
    }
    out=xf.transformPoint(v.pos+float3{x,0.f,z});
    return canonicalCanopyFinite(out,50000000.f);
}
} // namespace aiverse::render

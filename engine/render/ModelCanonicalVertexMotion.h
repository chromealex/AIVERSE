// Checked CPU position reference for a first-party shader graph.
// No arbitrary graph interpretation or substitute geometry.
#pragma once
#include "engine/render/Model.h"
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/render/ModelCpuPosePrimitive.h"
#include "engine/render/WindRigShader.h"

namespace nemi::render {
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
// The wind of a graph: at most a metre to each side, a gust from 0 to 1.
bool canonicalCanopyParamsValid(float4 a) noexcept;
constexpr VertexMoving vertexMoving(CanonicalVertexMotionKind kind) noexcept {
    switch (kind) {
    case CanonicalVertexMotionKind::Canopy: return VertexMoving::Canopy;
    case CanonicalVertexMotionKind::SpatialWind: return VertexMoving::Spatial;
    case CanonicalVertexMotionKind::ExactFieldWind: return VertexMoving::Field;
    case CanonicalVertexMotionKind::PackedWindRig: return VertexMoving::Parts;
    default: return VertexMoving::Still;
    }
}
// One vertex as the graphs without pictures move it.
bool canonicalVertexMotionPosition(CanonicalVertexMotionKind kind, const ModelVertex& v, const mat4& xf, float4 anim, float3& out) noexcept;
inline bool canonicalCanopyPosition(const ModelVertex& v, const mat4& xf, float4 anim, float3& out) noexcept {
    return canonicalVertexMotionPosition(CanonicalVertexMotionKind::Canopy, v, xf, anim, out);
}
} // namespace nemi::render

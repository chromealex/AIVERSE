// Explicit synchronous adapter for the very same portable alias submitted
// to Renderer3D. No second STRATA traversal, LOD0 fallback, GPU readback,
// or geometry owner. GPU-selected and nonretained index routes are refused.
#pragma once
#include "engine/render/LumaRigidModelCasterSource.h"
#include "engine/render/StrataPortableRender.h"

namespace aiverse::render {
inline bool appendLumaPortableStrataCasters(const strata::PortableSource& source,
        const Model& preparedAlias,const mat4& world,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit) {
    const auto vertices=source.preparedCpuVertices(preparedAlias);
    if(vertices.empty())return false;
    return appendLumaRigidIndexedCasters(preparedAlias,world,vertices,
        [&](size_t mesh,size_t primitive,const Primitive&){
            return source.preparedCpuIndices(preparedAlias,mesh,primitive);
        },out,limit);
}
inline bool appendLumaPortableStrataCasters(const strata::PortableSource& source,
        const Model& preparedAlias,const mat4& world,
        const strata::PortableCpuIndexCapture& capture,
        std::vector<GeometryClipmapLumaSceneCaster>& out,size_t limit) {
    const auto vertices=source.capturedCpuVertices(preparedAlias,world,capture);
    if(vertices.empty())return false;
    return appendLumaRigidIndexedCasters(preparedAlias,world,vertices,
        [&](size_t mesh,size_t primitive,const Primitive&){
            return source.capturedCpuIndices(preparedAlias,world,capture,mesh,primitive);
        },out,limit);
}
} // namespace aiverse::render

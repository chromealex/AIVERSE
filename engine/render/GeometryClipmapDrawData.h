// Pass-independent clipmap vertex inputs. All passes use the same height
// atlas, per-level uniforms and spatial morph; only their VP matrix differs.
#pragma once
#include "engine/render/GeometryClipmapHeightCache.h"

namespace nemi::render {

struct GeometryClipmapRenderOriginCm {
    int64_t x=0,y=0,z=0;
};
struct alignas(16) GeometryClipmapDrawUniforms {
    std::array<float,16> viewProjection{};
    std::array<int32_t,4> level{}; // rebased X,Z in cm, spacing cm, slice
    std::array<float,4> atlas{}; // fine texel origin X,Z, side, morph width in cells
    std::array<float,4> parent{}; // fine-cell offset into parent, parent texel origin
    std::array<float,4> options{}; // vertical origin metres, base RGB
    std::array<int32_t,4> mask{}; // tile span cm (0 = full ring), X/Z phase, reserved
};
static_assert(sizeof(GeometryClipmapDrawUniforms)==144);

GeometryClipmapDrawUniforms makeGeometryClipmapDrawUniforms(
        const GeometryClipmapPlan& p,uint32_t i,const std::array<float,16>& vp,
        GeometryClipmapRenderOriginCm origin,
        float morphCells=2.f,std::array<float,3> colour={0.28f,0.36f,0.19f},
        int64_t maskedTileSpanCm=0);
// The same for all levels of the plan at once.
using GeometryClipmapLevelUniforms=std::array<GeometryClipmapDrawUniforms,kGeometryClipmapMaxLevels>;
GeometryClipmapLevelUniforms makeGeometryClipmapLevelUniforms(
        const GeometryClipmapPlan& p,const std::array<float,16>& vp,
        GeometryClipmapRenderOriginCm origin,
        float morphCells=2.f,std::array<float,3> colour={0.28f,0.36f,0.19f},
        int64_t maskedTileSpanCm=0);

// CPU reference for the same two coarse triangles used by the regular grid:
// (a,c,b), (a,d,c). Do not use bilinear interpolation; it would disagree
// with a coarse planar triangle on non-planar height cells.
float geometryClipmapCoarseHeight(float a,float b,float c,float d,float x,float z);
float geometryClipmapMorphWeight(uint32_t x,uint32_t z,uint32_t side,float width);

} // namespace nemi::render

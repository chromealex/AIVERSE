// Pass-independent clipmap vertex inputs. All passes use the same height
// atlas, per-level uniforms and spatial morph; only their VP matrix differs.
#pragma once
#include "engine/render/GeometryClipmapHeightCache.h"
#include <cmath>
#include <limits>

namespace aiverse::render {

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

inline GeometryClipmapDrawUniforms makeGeometryClipmapDrawUniforms(
        const GeometryClipmapPlan& p,uint32_t i,const std::array<float,16>& vp,
        GeometryClipmapRenderOriginCm origin,
        float morphCells=2.f,std::array<float,3> colour={0.28f,0.36f,0.19f},
        int64_t maskedTileSpanCm=0) {
    validateGeometryClipmapHeightPlan(p,kGeometryClipmapLimitCm);
    if(i>=p.count || !std::isfinite(morphCells) || morphCells<0 ||
       morphCells>float(p.quarterCells-1) || maskedTileSpanCm<0 || maskedTileSpanCm>409600 ||
       origin.x< -kGeometryClipmapLimitCm || origin.x>kGeometryClipmapLimitCm ||
       origin.z< -kGeometryClipmapLimitCm || origin.z>kGeometryClipmapLimitCm ||
       origin.y<std::numeric_limits<int32_t>::min() || origin.y>std::numeric_limits<int32_t>::max() ||
       !std::all_of(vp.begin(),vp.end(),[](float f){return std::isfinite(f);}) ||
       !std::all_of(colour.begin(),colour.end(),[](float f){return std::isfinite(f)&&f>=0&&f<=1;}))
        throw std::invalid_argument("GeometryClipmap invalid draw parameters");
    const auto& l=p.levels[i];
    if(l.originXcm%(2*l.spacingCm) || l.originZcm%(2*l.spacingCm))
        throw std::invalid_argument("GeometryClipmap unsnapped draw plan");
    if(i==0 && l.topology!=GeometryClipmapTopology::Centre)
        throw std::invalid_argument("GeometryClipmap invalid centre topology");
    if(i>0) {
        const auto& child=p.levels[i-1];
        const int64_t dx=child.originXcm-l.originXcm,dz=child.originZcm-l.originZcm;
        const int64_t q=p.quarterCells;
        if(dx%l.spacingCm || dz%l.spacingCm || dx/l.spacingCm<q || dx/l.spacingCm>q+1 ||
           dz/l.spacingCm<q || dz/l.spacingCm>q+1 ||
           l.topology!=static_cast<GeometryClipmapTopology>(1+dx/l.spacingCm-q+2*(dz/l.spacingCm-q)))
            throw std::invalid_argument("GeometryClipmap incorrect ring topology");
    }
    const uint32_t n=4*p.quarterCells+1;
    GeometryClipmapDrawUniforms u;
    u.viewProjection=vp;
    // Keep rebased X/Z in integer cm through the shader vertex addition.
    // Shared edge vertices therefore convert identical integers to floats.
    u.level={int32_t(l.originXcm-origin.x),int32_t(l.originZcm-origin.z),
             int32_t(l.spacingCm),int32_t(i)};
    u.atlas={float(geometryClipmapHeightTexel(l.originXcm,l.spacingCm,n)),
             float(geometryClipmapHeightTexel(l.originZcm,l.spacingCm,n)),
             float(n),0};
    u.options={float(origin.y)*0.01f,colour[0],colour[1],colour[2]};
    if(maskedTileSpanCm)u.mask={int32_t(maskedTileSpanCm),
        int32_t(geometryClipmapPositiveMod(l.originXcm,uint32_t(maskedTileSpanCm))),
        int32_t(geometryClipmapPositiveMod(l.originZcm,uint32_t(maskedTileSpanCm))),0};
    if(i+1<p.count) {
        const auto& parent=p.levels[i+1];
        const int64_t dx=l.originXcm-parent.originXcm,dz=l.originZcm-parent.originZcm;
        if(dx<parent.spacingCm||dz<parent.spacingCm||
           dx+l.extentCm>parent.extentCm-parent.spacingCm||
           dz+l.extentCm>parent.extentCm-parent.spacingCm||
           dx%parent.spacingCm||dz%parent.spacingCm)
            throw std::invalid_argument("GeometryClipmap invalid parent coverage");
        u.parent={float(dx/l.spacingCm),float(dz/l.spacingCm),
                  float(geometryClipmapHeightTexel(parent.originXcm,parent.spacingCm,n)),
                  float(geometryClipmapHeightTexel(parent.originZcm,parent.spacingCm,n))};
        u.atlas[3]=morphCells;
    }
    return u;
}

// CPU reference for the same two coarse triangles used by the regular grid:
// (a,c,b), (a,d,c). Do not use bilinear interpolation; it would disagree
// with a coarse planar triangle on non-planar height cells.
inline float geometryClipmapCoarseHeight(float a,float b,float c,float d,float x,float z) {
    return x>=z ? a+(b-a)*x+(c-b)*z : a+(d-a)*z+(c-d)*x;
}
inline float geometryClipmapMorphWeight(uint32_t x,uint32_t z,uint32_t side,float width) {
    if(side<2||x>=side||z>=side||!std::isfinite(width)||width<0)
        throw std::invalid_argument("GeometryClipmap invalid morph sample");
    if(width==0)return 0;
    const auto edge=std::min({x,z,side-1-x,side-1-z});
    const float t=std::clamp(float(edge)/width,0.f,1.f);
    return 1.f-t*t*(3.f-2.f*t);
}

} // namespace aiverse::render

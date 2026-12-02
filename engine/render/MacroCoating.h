#pragma once
// CPU reference of the same single-layer effective PBR blend as GLSL/MSL.
// No geometry, accumulation, mass, transparent slab or multi-layer BSDF.
#include "MacroMicrofacet.h"

namespace aiverse::render::macro {
struct CoatingField {CoatingKind kind=CoatingKind::None;float coverage=0.f,weight=0.f;};
inline float coatingExtinction(CoatingKind kind) noexcept {
    switch(kind){
        case CoatingKind::Wet:return 20000.f;
        case CoatingKind::Dust:return 3000.f;
        case CoatingKind::Rust:return 1800.f;
        case CoatingKind::Snow:return 900.f;
        default:return 0.f;
    }
}
inline CoatingField evaluateCoatingField(const AppearanceGpuParams& p,float2 metres,float footprint) noexcept {
    CoatingField out;
    const auto kind=static_cast<CoatingKind>(p.keys[2]>>24u);
    const uint32_t cov=(p.keys[3]>>8u)&255u,thickness=(p.keys[3]>>16u)&255u,scale=p.keys[3]>>24u;
    if((p.keys[2]&255u)==0u||kind==CoatingKind::None||uint8_t(kind)>uint8_t(CoatingKind::Snow)||!cov||!thickness)
        return out;
    const float mean=float(cov)/255.f,t=float(thickness)/255.f;
    const float metresPerCell=std::exp2(-16.f+16.f*float(scale)/255.f);
    float coverage=mean;
    // Bad chart/precision or unresolved detail uses the nominal coverage,
    // never drops the layer or casts invalid floats to integer cells.
    if(std::isfinite(metres.x)&&std::isfinite(metres.y)&&std::isfinite(footprint)&&footprint>=0.f&&mean<1.f){
        footprint=std::max(footprint,std::max(std::abs(metres.x),std::abs(metres.y))*0.0000002384185791015625f);
        const float x=metres.x/metresPerCell,y=metres.y/metresPerCell;
        const float fade=microfacetFade(footprint/metresPerCell);
        if(fade>0.f&&std::isfinite(x)&&std::isfinite(y)&&std::max(std::abs(x),std::abs(y))<1048576.f){
            const int32_t ix=int32_t(std::floor(x)),iy=int32_t(std::floor(y));
            float fx=x-float(ix),fy=y-float(iy);
            fx=fx*fx*(3.f-2.f*fx);fy=fy*fy*(3.f-2.f*fy);
            const uint32_t seed=appearanceMix32(p.keys[0]^0x636f6174u);
            const auto h=[&](int32_t u,int32_t v){
                return float(appearanceLatticeHash(seed,uint32_t(u),uint32_t(v),0u)>>8)*(2.f/16777215.f)-1.f;
            };
            const float n=std::lerp(std::lerp(h(ix,iy),h(ix+1,iy),fx),std::lerp(h(ix,iy+1),h(ix+1,iy+1),fx),fy);
            coverage=std::clamp(mean+std::min(mean,1.f-mean)*n*fade,0.f,1.f);
        }
    }
    out.kind=kind;out.coverage=coverage;
    out.weight=coverage*(1.f-std::exp(-coatingMaxThickness*t*t*coatingExtinction(kind)));
    return out;
}
struct CoatingSurface {float3 baseLinear{};float roughness=1.f,metallic=0.f;};
inline CoatingSurface applyCoating(CoatingSurface s,CoatingField layer) noexcept {
    if(!(layer.weight>0.f)||!std::isfinite(layer.weight))return s;
    const float w=std::clamp(layer.weight,0.f,1.f);
    if(layer.kind==CoatingKind::Wet){
        const float metal=std::clamp(s.metallic,0.f,1.f);
        s.baseLinear=s.baseLinear*(1.f-.35f*w*(1.f-metal));
        s.roughness=std::lerp(s.roughness,.12f,w);
        return s;
    }
    float3 tint;float rough;
    switch(layer.kind){
        case CoatingKind::Dust:tint={.48f,.40f,.30f};rough=.88f;break;
        case CoatingKind::Rust:tint={.32f,.11f,.045f};rough=.83f;break;
        case CoatingKind::Snow:tint={.86f,.90f,.94f};rough=.75f;break;
        default:return s;
    }
    s.baseLinear=lerp(s.baseLinear,tint,w);
    s.roughness=std::lerp(s.roughness,rough,w);
    s.metallic=std::lerp(s.metallic,0.f,w);
    return s;
}
} // namespace aiverse::render::macro

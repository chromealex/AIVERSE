#pragma once
// CPU oracle of the optical microstructure packed into the existing U6
// appearance block. No material ownership, textures, scene state or meshes.
#include "MacroAppearanceShared.h"
#include "Math3D.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
constexpr float microfacetMinRoughness=.045f;
constexpr float microfacetPi=3.14159265f;
struct MicrofacetField {float roughnessDelta=0.f,anisotropy=0.f;};
inline float microfacetFade(float ratio) noexcept {
    const float t=std::clamp((ratio-.125f)/.375f,0.f,1.f);
    return 1.f-t*t*(3.f-2.f*t);
}
inline bool microfacetAlongV(AppearancePattern p) noexcept {
    return p==AppearancePattern::FibresV||p==AppearancePattern::BrushedV;
}
// Canonical metric coordinates and conservative unscaled footprint. The
// independently salted, single-band coherent roughness field avoids
// changing authored albedo or evaluating unresolved scratch frequencies.
inline MicrofacetField evaluateMicrofacetField(const AppearanceGpuParams& p,float2 metres,
        float footprint) noexcept {
    MicrofacetField result;
    const auto finite=[](float x){return std::isfinite(x);};
    const uint32_t word=p.keys[1],strength=(word>>16u)&255u,aniso=(word>>24u)&255u;
    if((strength|aniso)==0u||(p.keys[2]&255u)==0u||!finite(metres.x)||!finite(metres.y)||
       !finite(footprint)||footprint<0.f||!finite(p.metric[2])||!(p.metric[2]>0.f))return result;
    footprint=std::max(footprint,std::max(std::abs(metres.x),std::abs(metres.y))*0.0000002384185791015625f);
    const float ratio=footprint/p.metric[2];
    if(!finite(ratio)||ratio>=.5f)return result;
    const auto pattern=static_cast<AppearancePattern>((word>>8u)&255u);
    const auto axes=appearanceAxisScale(pattern);
    const float x=metres.x*float(axes.u)/p.metric[2],y=metres.y*float(axes.v)/p.metric[2];
    if(!finite(x)||!finite(y)||std::max(std::abs(x),std::abs(y))>=1048576.f)return result;
    const float fade=microfacetFade(ratio);
    result.anisotropy=float(aniso)*(1.f/255.f)*fade;
    if(!strength)return result;
    const int32_t ix=int32_t(std::floor(x)),iy=int32_t(std::floor(y));
    float tx=x-float(ix),ty=y-float(iy);
    tx=tx*tx*(3.f-2.f*tx);ty=ty*ty*(3.f-2.f*ty);
    const uint32_t seed=appearanceMix32(p.keys[0]^0x6d666163u);
    const auto noise=[&](int32_t u,int32_t v){
        return float(appearanceLatticeHash(seed,uint32_t(u),uint32_t(v),0u)>>8)*(2.f/16777215.f)-1.f;
    };
    const float n=std::lerp(std::lerp(noise(ix,iy),noise(ix+1,iy),tx),
                          std::lerp(noise(ix,iy+1),noise(ix+1,iy+1),tx),ty);
    result.roughnessDelta=float(strength)*(1.f/255.f)*fade*n;
    return result;
}
inline float refineMicrofacetRoughness(float rough,float delta) noexcept {
    rough=std::clamp(rough,microfacetMinRoughness,1.f);
    if(!std::isfinite(delta)||delta==0.f)return rough;
    const float headroom=std::min(rough-microfacetMinRoughness,1.f-rough);
    return std::clamp(rough+headroom*std::clamp(delta,-1.f,1.f),microfacetMinRoughness,1.f);
}
struct MicrofacetAlpha {float along=0.f,across=0.f;};
inline MicrofacetAlpha microfacetAlpha(float rough,float strength) noexcept {
    const float a=rough*rough,aspect=std::sqrt(std::max(.1f,1.f-.9f*strength));
    return {std::max(microfacetMinRoughness*microfacetMinRoughness,a*aspect),std::min(1.f,a/aspect)};
}
// H,L,V in the projected chart tangent frame (x along the pattern,
// y across, z shading normal). Same normalized anisotropic GGX NDF and
// height-correlated Smith visibility as the shader. Blend legacy masking
// toward Smith by effective strength so strength->0 is exactly continuous.
// This is direct-sun only; no claim of anisotropic environment convolution.
inline float microfacetDirectLobe(float legacyD,float legacyVis,float rough,float strength,
        float3 H,float3 L,float3 V) noexcept {
    const float legacy=legacyD*legacyVis;
    const auto finite3=[](float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);};
    if(!(strength>0.f)||!std::isfinite(strength)||!std::isfinite(rough)||
       !finite3(H)||!finite3(L)||!finite3(V)||!(L.z>0.f&&V.z>0.f&&H.z>0.f))return legacy;
    strength=std::clamp(strength,0.f,1.f);rough=std::clamp(rough,microfacetMinRoughness,1.f);
    const auto alpha=microfacetAlpha(rough,strength);
    const float hx=H.x/alpha.along,hy=H.y/alpha.across;
    const float denom=hx*hx+hy*hy+H.z*H.z;
    const float D=1.f/(microfacetPi*alpha.along*alpha.across*denom*denom);
    const float3 av{V.x*alpha.along,V.y*alpha.across,V.z},al{L.x*alpha.along,L.y*alpha.across,L.z};
    const float vis=.5f/std::max(L.z*length(av)+V.z*length(al),1e-7f);
    const float lobe=D*std::lerp(legacyVis,vis,strength);
    return std::isfinite(lobe)&&lobe>=0.f?lobe:legacy;
}
} // namespace aiverse::render::macro

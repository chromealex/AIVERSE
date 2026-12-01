#pragma once
// Shared CPU reference for bounded resolved dielectric micro-optics.
// The two-medium interface/absorption utilities do not themselves render
// transparent objects or volume transport.
#include "MacroMicrofacet.h"
namespace aiverse::render::macro {
struct DielectricInterface {bool valid=false,totalInternalReflection=false;float reflectance=0.f,transmittedCosine=0.f;};
inline DielectricInterface dielectricInterface(float etaI,float etaT,float cosine) noexcept {
    if(!std::isfinite(etaI)||!std::isfinite(etaT)||!std::isfinite(cosine)||
       etaI<1.f||etaI>2.5f||etaT<1.f||etaT>2.5f)return {};
    const float ci=std::clamp(cosine,0.f,1.f);
    if(etaI==etaT)return {true,false,0.f,ci};
    const float eta=etaI/etaT,sin2=eta*eta*(1.f-ci*ci);
    if(sin2>=1.f)return {true,true,1.f,0.f};
    const float ct=std::sqrt(std::max(0.f,1.f-sin2));
    if(ci==0.f)return {true,false,1.f,ct};
    const float rs=(etaI*ci-etaT*ct)/(etaI*ci+etaT*ct);
    const float rp=(etaT*ci-etaI*ct)/(etaT*ci+etaI*ct);
    return {true,false,std::clamp(.5f*(rs*rs+rp*rp),0.f,1.f),ct};
}
inline float dielectricF0(float ior) noexcept {
    const float r=(ior-1.f)/(ior+1.f);return r*r;
}
inline float dielectricAbsorption(float coefficientPerMetre,float metres) noexcept {
    if(!std::isfinite(coefficientPerMetre)||!std::isfinite(metres)||coefficientPerMetre<0.f||metres<0.f)return 1.f;
    return std::exp(-coefficientPerMetre*metres);
}
struct MicroOpticsField {float ior=1.5f,iorWeight=0.f,diffuseWeight=0.f;};
inline MicroOpticsField evaluateMicroOpticsField(const AppearanceGpuParams& p,float2 metres,float footprint) noexcept {
    MicroOpticsField field;
    const auto word=p.keys[2],iorCode=(word>>8u)&255u,coupling=(word>>16u)&255u;
    if((iorCode|coupling)==0u||(word&255u)==0u||
       !std::isfinite(metres.x)||!std::isfinite(metres.y)||!std::isfinite(footprint)||footprint<0.f||
       !std::isfinite(p.metric[2])||!(p.metric[2]>0.f))return field;
    footprint=std::max(footprint,std::max(std::abs(metres.x),std::abs(metres.y))*0.0000002384185791015625f);
    const float ratio=footprint/p.metric[2];
    if(!std::isfinite(ratio)||ratio>=.5f)return field;
    const float fade=microfacetFade(ratio);
    if(iorCode){field.ior=1.f+float(iorCode-1u)*(1.5f/254.f);field.iorWeight=fade;}
    field.diffuseWeight=float(coupling)*(1.f/255.f)*fade;
    return field;
}
inline float microOpticsF0(MicroOpticsField f) noexcept {
    return f.iorWeight>0.f?std::lerp(.04f,dielectricF0(f.ior),f.iorWeight):.04f;
}
// Apply only the dielectric part of the exact-vs-Schlick correction;
// caller has already mixed the new F0 into the original metal workflow.
inline float microOpticsFresnel(float original,MicroOpticsField f,float cosine,float metallic) noexcept {
    const float weight=f.iorWeight*(1.f-std::clamp(metallic,0.f,1.f));
    if(!(weight>0.f))return original;
    const float c=std::clamp(cosine,0.f,1.f),f0=dielectricF0(f.ior);
    const float schlick=f0+(1.f-f0)*std::pow(1.f-c,5.f);
    const auto interface=dielectricInterface(1.f,f.ior,c);
    return interface.valid?std::clamp(original+weight*(interface.reflectance-schlick),0.f,1.f):original;
}
// This is an interface-energy attenuation of existing direct diffuse, NOT
// additional light, BSSRDF, or backscatter from an opaque substrate.
inline float microOpticsDiffuse(MicroOpticsField f,float ndl,float ndv) noexcept {
    if(!(f.diffuseWeight>0.f))return 1.f;
    const float ior=std::lerp(1.5f,f.ior,f.iorWeight);
    const auto a=dielectricInterface(1.f,ior,ndl),b=dielectricInterface(1.f,ior,ndv);
    if(!a.valid||!b.valid)return 1.f;
    return std::lerp(1.f,(1.f-a.reflectance)*(1.f-b.reflectance),f.diffuseWeight);
}
} // namespace aiverse::render::macro

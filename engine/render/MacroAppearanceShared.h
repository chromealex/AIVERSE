#pragma once
// Shared CPU/shader appearance ABI. No texture ownership or renderer dependency.
#include "MacroMaterialBlock.h"
#include <algorithm>
#include <cstdint>

namespace aiverse::render::macro {

// Portable unsigned 32-bit avalanche, identical in C++, GLSL and MSL.
// Coherent lattice keys repeat after 2^32 cells along an axis. Use stable
// chart/grain-local domains rather than a global float world coordinate.
constexpr uint32_t appearanceMix32(uint32_t x) noexcept {
    x^=x>>16; x*=0x7feb352du; x^=x>>15;
    x*=0x846ca68bu; x^=x>>16; return x;
}
constexpr uint32_t appearanceSeed(uint64_t seed,uint64_t domain) noexcept {
    return appearanceMix32(uint32_t(seed)^appearanceMix32(uint32_t(seed>>32))^
           appearanceMix32(uint32_t(domain)^0x9e3779b9u)^
           appearanceMix32(uint32_t(domain>>32)^0x85ebca6bu));
}
constexpr uint32_t appearanceLatticeHash(uint32_t seed,uint32_t u,uint32_t v,uint32_t channel) noexcept {
    return appearanceMix32(seed^appearanceMix32(u)^
           appearanceMix32(v^0xa942d51bu)^appearanceMix32(channel));
}

// Independent deterministic pigment/detail domain of an analytic grain.
// Negative lattice indices are intentionally reduced modulo 2^32.
constexpr uint32_t grainAppearanceSeed(uint32_t parentSeed,int32_t u,int32_t v) noexcept {
    return appearanceLatticeHash(parentSeed,uint32_t(u),uint32_t(v),0x6d696372u);
}

// A colour-free optical microstructure still needs the appearance U6 path.
inline uint32_t microfacetStrengthByte(float v) noexcept {
    return std::isfinite(v)?uint32_t(std::clamp(v,0.f,1.f)*255.f+.5f):0u;
}
inline bool microfacetEnabled(const MaterialProfile& p) noexcept {
    return p.mode!=MaterialMode::Off&&validMaterialProfile(p)&&
        (microfacetStrengthByte(p.appearance.roughnessVariation)!=0u||microfacetStrengthByte(p.appearance.anisotropy)!=0u);
}
// Code 0 preserves the original PBR F0. Codes 1..255 quantize 1..2.5.
inline uint32_t microOpticsIorByte(float ior) noexcept {
    return std::isfinite(ior)&&ior>=1.f&&ior<=2.5f?
        1u+uint32_t((ior-1.f)*(254.f/1.5f)+.5f):0u;
}
inline bool microOpticsEnabled(const MaterialProfile& p) noexcept {
    return p.mode!=MaterialMode::Off&&validMaterialProfile(p)&&
        (microOpticsIorByte(p.appearance.dielectricIor)!=0u||microfacetStrengthByte(p.appearance.diffuseCoupling)!=0u);
}
// Compact coating payload: kind in keys.z high byte, coverage/thickness/
// log-scale in keys.w high bytes. Layout stays in keys.w low byte.
inline uint32_t coatingThicknessByte(float metres) noexcept {
    return std::isfinite(metres)?microfacetStrengthByte(std::sqrt(std::clamp(metres/coatingMaxThickness,0.f,1.f))):0u;
}
inline uint32_t coatingScaleByte(float metres) noexcept {
    if(!std::isfinite(metres)||metres<=0.f)return 0u;
    return microfacetStrengthByte((std::log2(std::clamp(metres,coatingMinScale,coatingMaxScale))+16.f)/16.f);
}
inline bool coatingEnabled(const MaterialProfile& p) noexcept {
    return p.mode!=MaterialMode::Off&&validMaterialProfile(p)&&coatingAuthored(p.coating)&&
        microfacetStrengthByte(p.coating.coverage)!=0u&&coatingThicknessByte(p.coating.thicknessMetres)!=0u;
}
inline bool appearanceEnabled(const MaterialProfile& p) noexcept {
    return (p.mode!=MaterialMode::Off&&p.appearance.strength>0&&validMaterialProfile(p))||microfacetEnabled(p)||microOpticsEnabled(p)||coatingEnabled(p);
}

// Slot U6 (MSL buffer(7)), in a distinct opt-in PBR fragment permutation.
// Never aliases dynamic GI, VT or environment uniform bindings.
struct alignas(16) AppearanceGpuParams {
    float metric[4]{}; // metres/repeat U,V; first scale, minimum scale
    float detail[4]{}; // strength, chroma, persistence, full-band normalizer
    uint32_t keys[4]{}; // seed, bands/pattern/roughness/anisotropy, tier/IOR/diffuse coupling/coating kind, layout/coverage/thickness/log-scale
};
static_assert(sizeof(AppearanceGpuParams)==48&&alignof(AppearanceGpuParams)==16);

inline bool packAppearanceGpu(const MaterialProfile& profile,uint64_t domainKey,
                              AppearanceGpuParams& out) noexcept {
    if(!appearanceEnabled(profile))return false;
    const auto& p=profile.appearance;
    double scale=p.firstScaleMetres,amplitude=1.,normalizer=0.;
    uint32_t bands=0;
    for(;bands<p.maxOctaves&&scale>=p.minScaleMetres;++bands){
        normalizer+=amplitude;amplitude*=p.persistence;scale*=.5;
    }
    AppearanceGpuParams next;
    next.metric[0]=profile.tileMetresU;next.metric[1]=profile.tileMetresV;
    next.metric[2]=p.firstScaleMetres;next.metric[3]=p.minScaleMetres;
    next.detail[0]=p.strength;next.detail[1]=p.chroma;
    next.detail[2]=p.persistence;next.detail[3]=float(normalizer);
    next.keys[0]=appearanceSeed(profile.grain.seed,domainKey);
    next.keys[1]=bands|(uint32_t(p.pattern)<<8u)|
        (microfacetStrengthByte(p.roughnessVariation)<<16u)|(microfacetStrengthByte(p.anisotropy)<<24u);
    next.keys[2]=uint32_t(profile.maxDetail)|(microOpticsIorByte(p.dielectricIor)<<8u)|
        (microfacetStrengthByte(p.diffuseCoupling)<<16u);
    if(coatingEnabled(profile)){
        const auto& c=profile.coating;
        next.keys[2]|=uint32_t(c.kind)<<24u;
        next.keys[3]=(microfacetStrengthByte(c.coverage)<<8u)|
            (coatingThicknessByte(c.thicknessMetres)<<16u)|(coatingScaleByte(c.scaleMetres)<<24u);
    }
    out=next;return true;
}

// Only the appearance inputs used by the fused shader participate in the
// existing GPU material equivalence. Disabled materials keep legacy grouping.
inline bool equivalentAppearance(const MaterialProfile& a,const MaterialProfile& b) noexcept {
    const bool x=appearanceEnabled(a),y=appearanceEnabled(b);
    if(x!=y)return false;
    const bool ca=coatingEnabled(a),cb=coatingEnabled(b);
    if(ca!=cb||(ca&&a.coating!=b.coating))return false;
    return !x||(a.appearance==b.appearance&&a.grain.seed==b.grain.seed&&
        a.tileMetresU==b.tileMetresU&&a.tileMetresV==b.tileMetresV&&a.maxDetail==b.maxDetail);
}

} // namespace aiverse::render::macro

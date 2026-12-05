// Deterministic legacy curve subset, shared by graph admission and GPU packing.
#pragma once
#include "FxEffect.h"
#include <cmath>
#include <cstring>
#include <vector>
namespace aiverse::spectra {
inline constexpr uint32_t kLegacyCurveSamples=32,kLegacyCurveMaxKeys=64;
// Buffer 13 starts with four existing graph material source selectors.
// The optional tail is 32 rows (size + RGBA), drag count, then drag keys.
// No overlap with SDF/depth payloads: those combinations are rejected.
inline constexpr size_t kLegacyDragCountWord=4+5*kLegacyCurveSamples;
inline bool validLegacyScalarKeys(const std::vector<fx::FxSizeKey>& keys,float maxValue){
    if(keys.size()>kLegacyCurveMaxKeys)return false;
    float last=-1.f;
    for(const auto& k:keys){
        if(!std::isfinite(k.t)||k.t<0||k.t>1||k.t<=last||
           !std::isfinite(k.k)||k.k<0||k.k>maxValue)return false;
        last=k.t;
    }
    return true;
}
inline bool validLegacyColorKeys(const std::vector<fx::FxColorKey>& keys){
    if(keys.size()>kLegacyCurveMaxKeys)return false;
    float last=-1.f;
    for(const auto& k:keys){
        if(!std::isfinite(k.t)||k.t<0||k.t>1||k.t<=last)return false;
        for(float c:{k.rgba.x,k.rgba.y,k.rgba.z,k.rgba.w})
            if(!std::isfinite(c)||c<0||c>1)return false;
        last=k.t;
    }
    return true;
}
inline bool defaultLegacyColor(const std::vector<fx::FxColorKey>& keys){
    return keys.size()==2&&keys[0].t==0&&keys[1].t==1&&
        keys[0].rgba.x==1&&keys[0].rgba.y==1&&keys[0].rgba.z==1&&keys[0].rgba.w==1&&
        keys[1].rgba.x==1&&keys[1].rgba.y==1&&keys[1].rgba.z==1&&keys[1].rgba.w==0;
}
inline bool defaultLegacySize(const std::vector<fx::FxSizeKey>& keys){
    return keys.empty()||(keys.size()==2&&keys[0].t==0&&keys[1].t==1&&keys[0].k==1&&keys[1].k==1);
}
inline size_t legacyCurveTailBytes(bool enabled,size_t dragKeys)noexcept{
    return enabled?(5*kLegacyCurveSamples+1+2*dragKeys)*sizeof(uint32_t):0;
}
inline uint32_t legacyCurveWord(float f)noexcept{uint32_t bits;std::memcpy(&bits,&f,4);return bits;}
inline bool appendLegacyCurvePayload(std::vector<uint32_t>& words,
    const std::vector<fx::FxSizeKey>& size,const std::vector<fx::FxColorKey>& color,
    const std::vector<fx::FxSizeKey>& drag){
    if(words.size()!=4||!validLegacyScalarKeys(size,1000.f)||!validLegacyColorKeys(color)||
       !validLegacyScalarKeys(drag,50.f))return false;
    for(uint32_t i=0;i<kLegacyCurveSamples;++i){
        const float t=float(i)/float(kLegacyCurveSamples-1);
        const auto c=fx::sampleColor(color,t);
        words.push_back(legacyCurveWord(fx::sampleKeys(size,t,1.f)));
        for(float v:{c.x,c.y,c.z,c.w})words.push_back(legacyCurveWord(v));
    }
    words.push_back(uint32_t(drag.size()));
    for(const auto& k:drag){words.push_back(legacyCurveWord(k.t));words.push_back(legacyCurveWord(k.k));}
    return true;
}
} // namespace aiverse::spectra

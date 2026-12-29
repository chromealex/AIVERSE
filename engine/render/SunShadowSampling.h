// Exact CPU oracle (engine/fledge/sun_shadow.fdg) and frame-qualified ABI for the
// render-generated sun-shadow atlas. No resource ownership, no shader activation policy.
#pragma once
#include "SunShadowProjection.h"
#include "SunShadowDepthAtlas.h"
#include <array>
#include <cmath>
#include <cstdint>
#include <functional>
#include <utility>

namespace nemi::render {
inline constexpr int kSunVsmAtlasSlot=25,kSunVsmPageTableSlot=26;
inline constexpr int kSunVsmDynamicAtlasSlot=27,kSunVsmDynamicTableSlot=28;
inline constexpr int kSunVsmFilterSide=4,kSunVsmMaxFallbackLevels=3;
inline constexpr double kSunVsmSlopeMetresPerMetre=2.0;

struct alignas(16) SunVsmSamplingUniforms {
    float4 right{},up{},towardsSun{};
    float4 depthRange{}; // min,max,normal bias (texels),enabled
    float4 source{};     // source width,height,clip zero-to-one,split depth flag
    float4 layout{};     // physical columns,rows,capacity,renderTargetFlipY
    std::array<float4,kSunVsmLevels> windows{};
};
static_assert(sizeof(SunVsmSamplingUniforms)==(6+kSunVsmLevels)*16);

// Only the actual returned current-frame binding may be sampled. Old
// windows/space epochs and partially flushed table writes cannot be reused.
inline bool sunVsmPackSampling(const SunVsmDepthBinding& binding,
        const SunVsmProjection& p,uint64_t currentFence,int width,int height,
        bool zeroToOne,float normalBiasTexels,SunVsmSamplingUniforms& out) {
    out={};
    if(!binding.valid()||!p.valid()||binding.frameFence!=currentFence||
       binding.frame.spaceRevision!=p.spaceRevision||width<1||height<1||
       !sunVsmFinitePoint(p.right)||!sunVsmFinitePoint(p.up)||!sunVsmFinitePoint(p.towardsSun)||
       !std::isfinite(p.minLightZ)||!std::isfinite(p.maxLightZ)||
       !std::isfinite(normalBiasTexels)||normalBiasTexels<0||normalBiasTexels>4)return false;
    out.right={p.right.x,p.right.y,p.right.z,0};
    out.up={p.up.x,p.up.y,p.up.z,0};
    out.towardsSun={p.towardsSun.x,p.towardsSun.y,p.towardsSun.z,0};
    out.depthRange={p.minLightZ,p.maxLightZ,normalBiasTexels,1};
    out.source={float(width),float(height),zeroToOne?1.f:0.f,binding.split()?1.f:0.f};
    out.layout={float(binding.layout.columns),float(binding.layout.rows),
                float(binding.layout.capacity),binding.renderTargetFlipY?1.f:0.f};
    for(int l=0;l<kSunVsmLevels;++l){
        const auto w=binding.frame.windows[size_t(l)];
        out.windows[size_t(l)]={float(w.minX),float(w.minY),float(sunVsmPageSpan(l)),float(sunVsmTexel(l))};
    }
    return true;
}

inline int64_t sunVsmFloorDiv(int64_t x,int64_t d){
    const int64_t q=x/d,r=x%d;
    return r<0?q-1:q;
}
struct SunVsmTexelAddress {
    SunVsmPage page;
    int x=0,y=0; // local texel in light-space, positive Y up
    bool valid()const{return page.valid()&&x>=0&&y>=0&&x<128&&y<128;}
};
inline SunVsmTexelAddress sunVsmAddressTexel(const SunVsmFrame& f,int level,int64_t tx,int64_t ty){
    const auto px=sunVsmFloorDiv(tx,128),py=sunVsmFloorDiv(ty,128);
    SunVsmTexelAddress a{{level,px,py},int(tx-px*128),int(ty-py*128)};
    return f.contains(a.page)&&a.valid()?a:SunVsmTexelAddress{};
}
struct SunVsmPhysicalTexel{int x=-1,y=-1;bool valid()const{return x>=0&&y>=0;}};
inline SunVsmPhysicalTexel sunVsmPhysicalAddress(const SunVsmDepthBinding& b,
        const SunVsmTexelAddress& a,const std::array<uint8_t,4>& bytes){
    if(!b.valid()||!a.valid()||!b.frame.contains(a.page)||bytes[3]<128||bytes[2]!=0)return {};
    const int slot=int(bytes[0])+256*int(bytes[1]);
    const auto r=b.layout.pageRect(slot);
    if(!r.w)return {};
    return {r.x+a.x,b.renderTargetFlipY?r.y+127-a.y:b.layout.height()-128-r.y+a.y};
}
float2 sunVsmReceiverGradient(const SunVsmProjection& p,float3 normal);
// CPU reference of the split-layer union. Never multiply filtered
// visibilities: both domains must be complete at EACH positive-weight tap.
template<class StaticFetch,class DynamicFetch>
auto sunVsmUnionFetch(StaticFetch staticFetch,DynamicFetch dynamicFetch){
    return [staticFetch=std::move(staticFetch),dynamicFetch=std::move(dynamicFetch)]
        (const SunVsmTexelAddress& a,float& z)mutable{
        float x=0,y=0;
        if(!staticFetch(a,x)||!dynamicFetch(a,y)||
           !std::isfinite(x)||!std::isfinite(y)||x<0||x>1||y<0||y>1)return false;
        z=std::min(x,y);return true;
    };
}
struct SunVsmFilterResult {
    int level=-1;
    float visibility=-1; // negative = conventional cascade, NEVER treat as lit
    bool valid()const{return level>=0&&visibility>=0&&visibility<=1;}
};

// Fetch callback sees a virtual address (including the signed page) and
// returns actual normalized stored depth or false for missing/invalid data.
// A filter never averages missing taps as lit or mixes unrelated levels.
using SunVsmFetch=std::function<bool(const SunVsmTexelAddress&,float&)>;
SunVsmFilterResult sunVsmFilterLevel(const SunVsmFrame& f,int level,double x,double y,
        double depth,float2 gradient,const SunVsmFetch& fetch);
SunVsmFilterResult sunVsmSample(const SunVsmDepthBinding& b,const SunVsmProjection& p,
        float3 world,float3 normal,double eyeDistance,double footprint,float normalBiasTexels,const SunVsmFetch& fetch);
} // namespace nemi::render

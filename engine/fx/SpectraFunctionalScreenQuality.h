// Camera-local quality policy. No global mutable LOD history or device guesses.
#pragma once
#include "SpectraFunctionalGpuData.h"
namespace aiverse::spectra::functional {
struct ScreenQualityPolicy {
    bool enabled=false;
    bool continuous=false; // opt-in adjacent field blending, can cost two evaluations
    float transition=.20f; // relative half-width of each tier transition
    float tier1Pixels=32,tier2Pixels=96,tier3Pixels=240,hysteresis=.15f;
    uint32_t minSteps=16,maxSteps=128,maxShadowSteps=8,maxTier=3;
    bool valid()const{
        return volume::between(tier1Pixels,1,4096)&&volume::between(tier2Pixels,tier1Pixels+1,8192)&&
            volume::between(tier3Pixels,tier2Pixels+1,16384)&&volume::between(hysteresis,0,.4f)&&volume::between(transition,.01f,.4f)&&
            minSteps>=1&&minSteps<=maxSteps&&maxSteps<=128&&maxShadowSteps<=8&&maxTier<=3;
    }
    static ScreenQualityPolicy mobile(){
        ScreenQualityPolicy p;p.enabled=true;p.maxSteps=64;p.maxShadowSteps=2;return p;
    }
};
struct ScreenQualityState {bool initialized=false;uint32_t tier=0;};
struct ScreenQualityDecision {uint32_t tier=0,steps=0,shadowSteps=0;float pixels=0,detailLevel=0;};
// Perspective and ortho share homogeneous projection. If a box crosses
// the eye plane or projection is not finite, retain maximum quality.
// This is a size estimate, not a visibility/frustum-culling decision.
inline float projectedVolumePixels(float3 lo,float3 hi,const render::mat4& vp,
                                   uint32_t width,uint32_t height,float3 relativeOrigin={}){
    const float conservative=4.f*float(std::max(width,height));
    const float uncertain=std::max(conservative,32768.f);
    if(!width||!height||!volume::bounded(lo,1e7f)||!volume::bounded(hi,1e7f)||
       hi.x<lo.x||hi.y<lo.y||hi.z<lo.z||!volume::bounded(relativeOrigin,1e7f))return uncertain;
    float minX=1e30f,minY=1e30f,maxX=-1e30f,maxY=-1e30f;
    for(unsigned i=0;i<8;++i){
        const float3 p=float3{(i&1)?hi.x:lo.x,(i&2)?hi.y:lo.y,(i&4)?hi.z:lo.z}-relativeOrigin;
        const auto q=vp*render::float4{p.x,p.y,p.z,1};
        if(!std::isfinite(q.x)||!std::isfinite(q.y)||!std::isfinite(q.w)||q.w<=1e-5f)return uncertain;
        const float x=q.x/q.w,y=q.y/q.w;
        if(!std::isfinite(x)||!std::isfinite(y))return uncertain;
        minX=std::min(minX,x);maxX=std::max(maxX,x);minY=std::min(minY,y);maxY=std::max(maxY,y);
    }
    return std::min(conservative,std::max((maxX-minX)*.5f*width,(maxY-minY)*.5f*height));
}
inline bool chooseScreenQuality(const ScreenQualityPolicy& p,float pixels,uint32_t requestedTier,
                                uint32_t requestedSteps,uint32_t requestedShadows,
                                ScreenQualityState previous,ScreenQualityDecision& out){
    if(!p.valid()||!std::isfinite(pixels)||pixels<0||requestedTier>3||
       !requestedSteps||requestedSteps>128||requestedShadows>8)return false;
    ScreenQualityDecision q{requestedTier,requestedSteps,requestedShadows,pixels,float(requestedTier)};
    if(!p.enabled){out=q;return true;}
    const uint32_t cap=std::min(requestedTier,p.maxTier);
    const float thresholds[]={p.tier1Pixels,p.tier2Pixels,p.tier3Pixels};
    uint32_t tier=previous.initialized?std::min(previous.tier,cap):0;
    const float enter=previous.initialized?1+p.hysteresis:1;
    while(tier<cap&&pixels>=thresholds[tier]*enter)++tier;
    while(tier>0&&pixels<thresholds[tier-1]*(1-p.hysteresis))--tier;
    const unsigned ceiling=std::min(requestedSteps,p.maxSteps),floor=std::min(ceiling,p.minSteps);
    const float blend=sheetSmooth(pixels/p.tier3Pixels);
    q.tier=tier;q.steps=std::min(ceiling,floor+uint32_t(std::lround(float(ceiling-floor)*blend)));
    q.shadowSteps=std::min(requestedShadows,p.maxShadowSteps);
    if(q.shadowSteps>1)q.shadowSteps=1+uint32_t(std::lround(float(q.shadowSteps-1)*blend));
    q.detailLevel=float(q.tier);
    if(p.continuous){
        // Stateless smooth ramps: the history-based discrete tier is irrelevant.
        float level=0;
        for(uint32_t i=0;i<cap;++i){
            const float edge=thresholds[i],band=edge*p.transition;
            level+=sheetSmooth((pixels-edge+band)/(2*band));
        }
        q.detailLevel=std::min(float(cap),level);q.tier=uint32_t(std::ceil(q.detailLevel));
    }
    out=q;return true;
}
} // namespace aiverse::spectra::functional

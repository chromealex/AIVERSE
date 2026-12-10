// Fixed 16-bin CPU mirror of the GPU ray scheduler. No sort or dynamic allocation.
#pragma once
#include "SpectraFunctionalRayPlan.h"
namespace aiverse::spectra::functional {
inline constexpr unsigned kRayBins=16;
inline uint32_t rayBinMask(float a,float b,float lo,float hi){
    if(!(hi>lo&&b>a))return 0;
    const float scale=16.f/(hi-lo);
    const auto first=unsigned(std::clamp(std::floor((a-lo)*scale),0.f,15.f));
    const auto last=unsigned(std::clamp(std::floor((b-lo)*scale),0.f,15.f));
    return ((1u<<(last+1))-1u)&~((1u<<first)-1u);
}
inline bool planRayBins(const GpuProgram& p,float3 eye,float3 dir,float nearD,float farD,
                        unsigned budget,unsigned hotWeight,RayPlan& out){
    if(p.count>kMaxParts||p.detail>3||!volume::bounded(eye,1e7f)||!volume::bounded(dir,1e6f)||render::length(dir)<1e-8f||
       !volume::between(nearD,0,1e6f)||!volume::between(farD,nearD,1e6f)||!budget||budget>256||hotWeight<1||hotWeight>8)return false;
    RayPlan plan;dir=render::normalize(dir);
    float lo=nearD,hi=farD;
    if(!p.count||!rayBox(eye,dir,p.lo,p.hi,lo,hi)){out=plan;return true;}
    uint32_t occupied=0,hot=0;
    const float pad=p.detail?p.transportFlow.x*p.transportOrigin.w:0;
    for(size_t i=0;i<p.count;++i){
        const auto& q=p.parts[i];
        const bool luminous=(q.optical.z>0&&q.optical.w>0)||q.emission.x>0||q.emission.y>0||q.emission.z>0;
        if(!luminous&&q.optical.x<=0)continue;
        const float3 center{q.centerShape.x,q.centerShape.y,q.centerShape.z};
        const float3 extent{q.radiusStrength.x*q.flags.y+pad,q.radiusStrength.y,q.radiusStrength.z+pad};
        float a=lo,b=hi;if(!rayBox(eye,dir,center-extent,center+extent,a,b))continue;
        const auto mask=rayBinMask(a,b,lo,hi);occupied|=mask;if(luminous)hot|=mask;
    }
    const float cell=(hi-lo)/16.f;
    unsigned total=0;std::array<unsigned,16> weights{};
    for(unsigned i=0;i<16;){
        if(!(occupied&(1u<<i))){++i;continue;}
        const unsigned start=i,w=(hot&(1u<<i))?hotWeight:1;
        do{++i;}while(i<16&&(occupied&(1u<<i))&&((hot&(1u<<i))?hotWeight:1)==w);
        const float a=lo+cell*start,b=i==16?hi:lo+cell*i;
        if(!(b>a)){plan.count=1;plan.segments[0]={lo,hi,1,budget};plan.fallback=true;out=plan;return true;}
        weights[plan.count]=(i-start)*w;total+=weights[plan.count];
        plan.segments[plan.count++]={a,b,float(w),0};plan.occupiedLength+=b-a;
    }
    if(!plan.count){out=plan;return true;}
    if(plan.count>budget){plan.count=1;plan.segments[0]={lo,hi,1,budget};plan.fallback=true;out=plan;return true;}
    unsigned prefix=0,previous=0;
    const unsigned extra=budget-unsigned(plan.count);
    for(size_t i=0;i<plan.count;++i){
        prefix+=weights[i];const unsigned cumulative=extra*prefix/total;
        plan.segments[i].steps=1+cumulative-previous;previous=cumulative;
    }
    out=plan;return true;
}
} // namespace aiverse::spectra::functional

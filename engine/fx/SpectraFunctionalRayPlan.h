// Bounded CPU reference ray planner; no RHI ownership.
#pragma once
#include "SpectraFunctionalGpuData.h"
namespace aiverse::spectra::functional {
struct RaySegment {float lo=0,hi=0,importance=1;uint32_t steps=0;};
struct RayPlan {std::array<RaySegment,2*kMaxParts> segments{};size_t count=0;float occupiedLength=0;bool fallback=false;};
inline bool rayBox(float3 eye,float3 dir,float3 lo,float3 hi,float& a,float& b){
    const float e[]={eye.x,eye.y,eye.z},d[]={dir.x,dir.y,dir.z},l[]={lo.x,lo.y,lo.z},h[]={hi.x,hi.y,hi.z};
    for(int k=0;k<3;++k){
        if(d[k]==0){if(e[k]<l[k]||e[k]>h[k])return false;continue;}
        const float u=(l[k]-e[k])/d[k],v=(h[k]-e[k])/d[k];
        a=std::max(a,std::min(u,v));b=std::min(b,std::max(u,v));if(b<=a)return false;
    }return b>a;
}
// Use already compiled conservative GPU program bounds. No density probes
// are used to declare emptiness. Intersections do not double count length.
inline bool planRay(const GpuProgram& p,float3 eye,float3 dir,float nearD,float farD,
                    unsigned budget,float hotWeight,RayPlan& out){
    if(p.count>kMaxParts||p.detail>3||!volume::bounded(eye,1e7f)||!volume::bounded(dir,1e6f)||render::length(dir)<1e-8f||
       !volume::between(nearD,0,1e6f)||!volume::between(farD,nearD,1e6f)||!budget||budget>256||!volume::between(hotWeight,1,16))return false;
    dir=render::normalize(dir);
    struct Event {float t;int all,hot;};std::array<Event,2*kMaxParts> events{};size_t n=0;
    const float pad=p.detail?p.transportFlow.x*p.transportOrigin.w:0;
    for(size_t i=0;i<p.count;++i){
        const auto& q=p.parts[i];
        const bool hot=(q.optical.z>0&&q.optical.w>0)||q.emission.x>0||q.emission.y>0||q.emission.z>0;
        if(!hot&&q.optical.x<=0)continue;
        const float3 center{q.centerShape.x,q.centerShape.y,q.centerShape.z};
        const float3 extent{q.radiusStrength.x*q.flags.y+pad,q.radiusStrength.y,q.radiusStrength.z*q.flags.z+pad};
        float a=nearD,b=farD;
        if(rayBox(eye,dir,center-extent,center+extent,a,b)){events[n++]={a,1,hot?1:0};events[n++]={b,-1,hot?-1:0};}
    }
    RayPlan plan;if(n==0){out=plan;return true;}
    std::sort(events.begin(),events.begin()+n,[](const Event& a,const Event& b){return a.t<b.t;});
    int active=0,hot=0;float prev=events[0].t;
    for(size_t i=0;i<n;++i){const float t=events[i].t;
        if(active>0&&t>prev){const float importance=hot>0?hotWeight:1;plan.occupiedLength+=t-prev;
            if(plan.count&&plan.segments[plan.count-1].hi==prev&&plan.segments[plan.count-1].importance==importance)plan.segments[plan.count-1].hi=t;
            else plan.segments[plan.count++]={prev,t,importance,0};}
        active+=events[i].all;hot+=events[i].hot;prev=t;
    }
    if(plan.count>budget){plan.segments[0]={plan.segments[0].lo,plan.segments[plan.count-1].hi,1,budget};plan.count=1;plan.fallback=true;out=plan;return true;}
    // Reserve one sample per segment; distribute remaining samples by weighted length.
    double total=0;for(size_t i=0;i<plan.count;++i)total+=double(plan.segments[i].hi-plan.segments[i].lo)*plan.segments[i].importance;
    if(total<=0){out=plan;return true;}
    std::array<double,2*kMaxParts> rem{};unsigned used=0;
    for(size_t i=0;i<plan.count;++i){auto& s=plan.segments[i];const double share=(budget-plan.count)*double(s.hi-s.lo)*s.importance/total;
        const auto whole=unsigned(share);s.steps=1+whole;used+=s.steps;rem[i]=share-whole;}
    while(used<budget){size_t best=0;for(size_t i=1;i<plan.count;++i)if(rem[i]>rem[best])best=i;++plan.segments[best].steps;rem[best]=-1;++used;}
    out=plan;return true;
}
// Reuse Field::march and composite ordered segments. Caller must pair the
// plan with the same definition, time, detail, eye and direction.
inline bool marchPlannedContinuous(const Field& f,const RayPlan& plan,float3 eye,float3 dir,float seconds,float level,float extinction,volume::RayResult& out,const Lighting& light={},bool filtered=false){
    if(!f.ready()||!light.valid()||!volume::bounded(eye,1e7f)||!volume::bounded(dir,1e6f)||render::length(dir)<1e-8f||!volume::between(seconds,0,kMaxTime)||!volume::between(level,0,3)||!volume::between(extinction,0,100)||plan.count>plan.segments.size())return false;
    unsigned budget=0;float last=0;
    for(size_t i=0;i<plan.count;++i){const auto& s=plan.segments[i];if(!volume::between(s.lo,last,1e6f)||!volume::between(s.hi,s.lo,1e6f)||s.hi<=s.lo||!s.steps||s.steps>256||budget+s.steps>256)return false;budget+=s.steps;last=s.hi;}
    volume::RayResult result;float trans=1;
    for(size_t i=0;i<plan.count&&trans>1e-4f;++i){const auto& s=plan.segments[i];volume::RayResult r;
        if(!f.marchContinuous(eye,dir,s.lo,s.hi,seconds,level,s.steps,extinction,r,light,filtered))return false;
        result.radiance=result.radiance+r.radiance*trans;trans*=1-r.alpha;result.steps+=r.steps;}
    result.alpha=1-trans;out=result;return true;
}
inline bool marchPlanned(const Field& f,const RayPlan& plan,float3 eye,float3 dir,float seconds,unsigned detail,float extinction,volume::RayResult& out,const Lighting& light={}){
    return marchPlannedContinuous(f,plan,eye,dir,seconds,float(detail),extinction,out,light);
}
} // namespace aiverse::spectra::functional

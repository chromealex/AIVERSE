#pragma once
#include "engine/fx/SpectraFunctionalScopeQuality.h"
#include "engine/gfx/GpuTimingRouter.h"
#include <limits>
namespace aiverse::spectra::functional::tests {
// Deterministic fake backend; real routing and governor, no GPU performance claim.
struct TimingQualityFakeDevice {
    gfx::GpuScopeTimingRouter router;
    uint64_t submitted=1,completed=0,active=0;
    bool supported=true;
    unsigned begins=0,ends=0;
    std::vector<gfx::GpuTimingRouter::Sample> results;
    uint64_t gpuSubmissionFence()const{return submitted;}
    uint64_t gpuCompletedFence()const{return completed;}
    auto& gpuScopeTimingRouter(){return router;}
    bool beginGpuScope(uint64_t tag){if(!supported||active)return false;active=tag;++begins;return true;}
    void endGpuScope(){if(active){active=0;++ends;}}
    auto takeGpuScopeTimings(){auto out=results;results.clear();return out;}
};
template<class Check> void timingQualityContracts(Check check){
    TimingQualityPolicy p;p.enabled=true;p.targetMs=2;
    TimingQualityGovernor g;
    check(g.limits(64,5,3).steps==64);
    check(!g.observe(p,1,0,1,8,true));
    check(!g.observe(p,1,1,1,std::numeric_limits<double>::quiet_NaN(),true));
    check(!g.observe(p,1,1,20,8,true));
    check(!g.observe(p,1,1,2,8,false));
    check(g.stats().rung==4&&g.stats().accepted==0);
    check(g.observe(p,1,1,2,4,true)&&g.stats().rung==4);
    check(!g.observe(p,1,1,2,4,true));
    check(g.observe(p,2,2,3,4,true)&&g.stats().rung==3);
    check(g.limits(64,5,3).steps==48&&g.limits(64,5,3).shadows==4);
    for(uint64_t i=3;i<=8;++i)check(g.observe(p,i,i,i+1,4,true));
    check(g.stats().rung==0&&g.limits(64,5,3).steps==16&&g.limits(64,5,3).shadows==0&&g.limits(64,5,3).detail==0);
    check(g.limits(1,0,0).steps==1);
    for(uint64_t i=9;i<=13;++i)check(g.observe(p,i,i,i+1,1,true));
    check(g.stats().rung==0);
    check(g.observe(p,14,14,15,1,true)&&g.stats().rung==1);
    check(g.limits(64,5,3).steps==24&&g.limits(64,5,3).detail==1);
    // An invalid or expired sample cannot raise the current budget.
    check(!g.observe(p,15,15,40,1,true)&&g.stats().rung==1);
    for(uint32_t steps=1;steps<=128;++steps)for(uint32_t shadows=0;shadows<=8;++shadows)
        for(float tier:{0.f,.5f,1.f,1.5f,2.f,2.5f,3.f}){
            const auto v=g.limits(steps,shadows,tier);check(v.steps>=1&&v.steps<=steps&&v.shadows<=shadows&&v.detail<=tier);
        }
    auto invalid=p;invalid.targetMs=0;check(!invalid.valid());
    TimingQualityFakeDevice d;ScopeQualityClient client;
    check(!client.prepare(d,0,p,100,100));
    auto* a=client.prepare(d,10,p,100,100);check(a&&client.begin(d,a));
    const auto tagA=a->tag;
    check(!client.begin(d,a));check(!client.prepare(d,10,p,100,100));
    client.end(d,a,true);client.end(d,a,true);check(d.ends==1);
    auto* b=client.prepare(d,20,p,100,100);check(b&&b!=a&&client.begin(d,b));
    const auto tagB=b->tag;client.end(d,b,true);
    d.results={{tagB,1,true},{tagA,5,true},{123,9,true}};
    d.submitted=2;
    check(client.prepare(d,10,p,100,100)==a&&a->governor.stats().accepted==0);
    d.completed=1;
    check(client.prepare(d,10,p,100,100)==a&&a->governor.stats().accepted==1&&a->governor.stats().rung==4);
    check(b->governor.stats().accepted==0);
    check(client.prepare(d,20,p,100,100)==b&&b->governor.stats().accepted==1);
    auto legacy=d.router.takeLegacy();check(legacy.size()==1&&legacy[0].tag==123);
    check(client.begin(d,a));const auto tag2=a->tag;client.end(d,a,true);
    d.submitted=3;d.completed=2;d.results={{tag2,5,true},{tag2,1,true}};
    check(client.prepare(d,10,p,100,100)==a&&a->governor.stats().rung==3&&a->governor.stats().accepted==2);
    check(b->governor.stats().rung==4);
    check(client.begin(d,a));const auto failed=a->tag;client.end(d,a,false);
    check(!a->tag&&d.router.pending()==0);
    d.results={{failed,1,true}};d.submitted=4;d.completed=3;
    check(client.prepare(d,10,p,100,100)==a&&a->governor.stats().accepted==2);
    d.supported=false;check(!client.begin(d,a));check(a->governor.stats().rung==3);
    d.supported=true;d.submitted=5;check(client.begin(d,a));const auto expired=a->tag;client.end(d,a,true);
    d.submitted=30;d.completed=29;d.results={{expired,.1,true}};
    check(client.prepare(d,10,p,100,100)==a&&!a->tag&&a->governor.stats().rung==3);
    check(client.begin(d,a));const auto resized=a->tag;client.end(d,a,true);
    d.submitted=31;d.completed=30;d.results={{resized,.1,true}};
    check(client.prepare(d,10,p,200,100)==a&&!a->tag&&a->governor.stats().accepted==2&&a->governor.stats().rung==3);
    for(uint64_t key=30;key<36;++key)check(client.prepare(d,key,p,100,100)!=nullptr);
    check(client.prepare(d,99,p,100,100)==nullptr);
    client.release(d,20);check(client.prepare(d,99,p,100,100)!=nullptr&&client.stats(20)==nullptr);
    check(client.begin(d,a));client.end(d,a,true);check(d.router.pending()==1);
    client.reset(d);check(!client.stats(10)&&d.router.pending()==0&&d.begins==d.ends);
}
}

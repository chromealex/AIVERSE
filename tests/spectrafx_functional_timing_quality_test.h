#pragma once
#include "engine/fx/SpectraFunctionalQuality.h"
#include <limits>
namespace nemi::spectra::functional::tests {
// Whose times they are is tested in engine/fledge/volume_times.fdg.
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
}
}

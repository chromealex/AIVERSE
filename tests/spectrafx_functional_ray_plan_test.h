#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"
namespace nemi::spectra::functional::tests {
template<class Check> void rayPlanContracts(Check check){
    Definition d;Part part;part.radius={.25f,.25f,.25f};part.duration=5;part.strength={1,1,1,.5f};part.density=1;
    part.center={0,0,1};d.parts[d.count++]=part;
    part.center={0,0,1.25f};part.emission={1,1,1};d.parts[d.count++]=part;
    part.center={0,0,3};part.emission={};d.parts[d.count++]=part;
    GpuProgram p;Field field;check(field.compile(d)&&compileGpuProgram(d,1,3,p));
    RayPlan plan;check(planRay(p,{},{0,0,1},0,4,32,4,true,plan));
    check(plan.count==3&&!plan.fallback&&std::abs(plan.occupiedLength-1.25f)<1e-6f);
    check(plan.segments[0].lo==.75f&&plan.segments[0].hi==1.f&&plan.segments[1].lo==1.f&&plan.segments[1].hi==1.5f);
    check(plan.segments[2].lo==2.75f&&plan.segments[2].hi==3.25f);
    unsigned n=0;for(size_t i=0;i<plan.count;++i)n+=plan.segments[i].steps;
    check(n==32&&plan.segments[1].steps>plan.segments[2].steps);
    volume::RayResult r;check(field.march(plan,{},{0,0,1},1,3,1,r)&&r.steps<=32&&r.alpha>0&&r.radiance.x>0);
    check(planRay(p,{2,0,0},{0,0,1},0,4,32,4,true,plan)&&plan.count==0);
    check(field.march(plan,{2,0,0},{0,0,1},1,3,1,r)&&r.steps==0&&r.alpha==0);
    check(planRay(p,{},{0,0,1},0,4,1,4,true,plan)&&plan.count==1&&plan.fallback&&plan.segments[0].steps==1);
    check(planRay(p,{},{0,0,1},0,1.1f,32,4,true,plan)&&plan.segments[plan.count-1].hi<=1.1f);
    check(!planRay(p,{},{0,0,0},0,4,32,4,true,plan));
    check(!planRay(p,{},{0,0,1},0,4,0,4,true,plan));
    check(!planRay(p,{},{0,0,1},0,4,32,0,true,plan));
    plan.count=2;plan.segments[0]={0,2,1,16};plan.segments[1]={1,3,1,16};
    check(!field.march(plan,{},{0,0,1},1,3,1,r));
    d.transport.amplitude=.5f;check(compileGpuProgram(d,1,3,p));
    check(planRay(p,{.6f,0,0},{0,0,1},0,4,32,4,true,plan)&&plan.count>0);
    check(compileGpuProgram(d,1,0,p)&&planRay(p,{.6f,0,0},{0,0,1},0,4,32,4,true,plan)&&plan.count==0);
}
}

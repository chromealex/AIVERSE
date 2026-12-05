#pragma once
#include "engine/fx/SpectraFunctionalRayBins.h"
namespace aiverse::spectra::functional::tests {
template<class Check> void rayBinContracts(Check check){
    check(rayBinMask(0,16,0,16)==65535u);
    check(rayBinMask(1,2,0,16)==6u);
    check(rayBinMask(2,2,0,16)==0u);
    Definition d;Part part;part.radius={.25f,.25f,.25f};part.duration=5;part.strength={1,1,1,.5f};part.density=1;
    part.center={0,0,1};d.parts[d.count++]=part;
    part.center={0,0,1.25f};part.emission={1,1,1};d.parts[d.count++]=part;
    part.center={0,0,3};part.emission={};d.parts[d.count++]=part;
    GpuProgram p;Field field;check(field.compile(d)&&compileGpuProgram(d,1,3,p));
    RayPlan plan;check(planRayBins(p,{},{0,0,1},0,4,32,4,plan)&&plan.count>=2);
    check(planRayBins(p,{},{0,0,1},0,4,1,4,plan)&&plan.fallback&&plan.count==1&&plan.segments[0].steps==1);
    check(planRayBins(p,{2,0,0},{0,0,1},0,4,32,4,plan)&&plan.count==0);
    check(!planRayBins(p,{},{0,0,1},0,4,32,9,plan));
    d.transport.amplitude=.5f;check(compileGpuProgram(d,1,3,p));
    check(planRayBins(p,{.6f,0,0},{0,0,1},0,4,32,4,plan)&&plan.count>0);
    // Compare to the exact conservative box sweep, not sampled density.
    for(unsigned tier=0;tier<4;++tier){check(compileGpuProgram(d,1,tier,p));
        for(int x=-10;x<=10;++x)for(int y=-5;y<=5;++y)for(unsigned w:{1u,4u,8u}){
            const float3 eye{.08f*x,.08f*y,0},dir{.02f*y,0,1};RayPlan exact,bins;
            check(planRay(p,eye,dir,0,4,64,1,exact)&&planRayBins(p,eye,dir,0,4,64,w,bins));
            unsigned used=0;float last=0;
            for(size_t i=0;i<bins.count;++i){const auto& s=bins.segments[i];check(s.lo>=last&&s.hi>s.lo&&s.steps>0);last=s.hi;used+=s.steps;}
            check(used==(bins.count?64u:0u));
            for(size_t i=0;i<exact.count;++i){float cursor=exact.segments[i].lo;const float end=exact.segments[i].hi;
                for(size_t j=0;j<bins.count;++j){const auto& s=bins.segments[j];if(s.lo<=cursor+1e-5f&&s.hi>cursor)cursor=s.hi;}
                check(cursor>=end-1e-5f);
            }
        }
    }
}
}

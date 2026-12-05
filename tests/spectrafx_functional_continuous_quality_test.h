#pragma once
#include "engine/fx/SpectraFunctionalScreenQuality.h"
#include "engine/fx/SpectraFunctionalRayBins.h"
#include "examples/spectrafx/functional_fire.h"
namespace aiverse::spectra::functional::tests {
template<class Check> void continuousQualityContracts(Check check){
    auto policy=ScreenQualityPolicy::mobile();policy.continuous=true;
    ScreenQualityDecision q;float prev=0;
    for(unsigned i=0;i<=4096;++i){
        check(chooseScreenQuality(policy,float(i)*.1f,3,128,8,{},q));
        check(q.detailLevel>=prev&&q.detailLevel<=3&&q.tier==uint32_t(std::ceil(q.detailLevel))&&q.steps<=64&&q.shadowSteps<=2);
        prev=q.detailLevel;
    }
    check(chooseScreenQuality(policy,32,3,128,8,{},q)&&std::abs(q.detailLevel-.5f)<1e-5f);
    check(chooseScreenQuality(policy,96,3,128,8,{},q)&&std::abs(q.detailLevel-1.5f)<1e-5f);
    check(chooseScreenQuality(policy,240,3,128,8,{},q)&&std::abs(q.detailLevel-2.5f)<1e-5f);
    check(chooseScreenQuality(policy,500,1,128,8,{},q)&&q.detailLevel==1);
    Definition d;Part p;p.duration=5;p.strength={1,1,1,.5f};p.density=2;p.emission={3,2,1};p.minDetail=1;
    d.parts[d.count++]=p;Mask m;m.radius={.5f,.5f,.5f};m.feather=0;d.masks[d.maskCount++]=m;d.parts[0].maskBits=1;
    Field f;check(f.compile(d));Sample a;
    check(f.sampleContinuous({},1,.5f,a)&&a.density==1&&a.emission.x==1.5f);
    check(f.sampleContinuous({.75f,0,0},1,.5f,a)&&a.density==0&&a.emission.x==0);
    GpuProgram program;
    check(compileGpuProgramContinuous(d,1,.5f,program)&&program.detail==1&&program.detailLevel==.5f&&program.count==1);
    check(uint32_t(program.parts[0].flags.x)==65537u);
    check(compileGpuProgramContinuous(d,1,0,program)&&program.count==0);
    check(!compileGpuProgramContinuous(d,1,3.01f,program)&&program.count==0);
    check(!f.sampleContinuous({},1,-.01f,a));
    const auto fire=examples::fireNetwork();check(f.compile(fire));
    const auto close=[](float x,float y){return std::abs(x-y)<=1e-5f*(1+std::abs(y));};
    for(float t:{1.8f,2.1f,2.4f})for(unsigned tier=0;tier<3;++tier)
      for(int y=-1;y<=22;++y)for(int x=-6;x<=6;++x)for(int z=-6;z<=6;++z){
        const float3 pos{.1f*x,.1f*y,.1f*z};Sample low,high,mid,end;
        check(f.sample(pos,t,tier,low)&&f.sample(pos,t,tier+1,high)&&f.sampleContinuous(pos,t,float(tier)+.5f,mid));
        check(close(mid.density,.5f*(low.density+high.density))&&close(mid.scatteringDensity,.5f*(low.scatteringDensity+high.scatteringDensity))&&
            close(mid.emission.x,.5f*(low.emission.x+high.emission.x))&&close(mid.emission.y,.5f*(low.emission.y+high.emission.y))&&close(mid.emission.z,.5f*(low.emission.z+high.emission.z)));
        check(f.sampleContinuous(pos,t,float(tier),end)&&end.density==low.density&&end.emission.x==low.emission.x);
        check(mid.density>=0&&mid.scatteringDensity>=0&&mid.scatteringDensity<=mid.density+1e-5f);
    }
    check(compileGpuProgramContinuous(fire,2.1f,1.5f,program));
    RayPlan plan;const float3 eye{0,.4f,-1.1f},dir{0,0,1};
    check(planRayBins(program,eye,dir,0,2.2f,64,4,plan));
    volume::RayResult ray;check(marchPlannedContinuous(f,plan,eye,dir,2.1f,1.5f,3.8f,ray)&&ray.steps<=64&&ray.alpha>=0&&ray.alpha<=1);
}
}

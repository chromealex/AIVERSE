#pragma once
#include "engine/fx/SpectraFunctionalScreenQuality.h"
namespace aiverse::spectra::functional::tests {
template<class Check> void screenQualityContracts(Check check){
    ScreenQualityPolicy p;ScreenQualityDecision q;
    check(chooseScreenQuality(p,1,3,128,8,{},q)&&q.tier==3&&q.steps==128&&q.shadowSteps==8);
    p=ScreenQualityPolicy::mobile();
    check(chooseScreenQuality(p,20,3,128,8,{},q)&&q.tier==0&&q.steps>=16&&q.steps<64&&q.shadowSteps<=2);
    check(chooseScreenQuality(p,300,3,128,8,{},q)&&q.tier==3&&q.steps==64&&q.shadowSteps==2);
    check(chooseScreenQuality(p,300,1,20,0,{},q)&&q.tier==1&&q.steps==20&&q.shadowSteps==0);
    check(chooseScreenQuality(p,100,3,128,8,{true,1},q)&&q.tier==1);
    check(chooseScreenQuality(p,112,3,128,8,{true,1},q)&&q.tier==2);
    check(chooseScreenQuality(p,90,3,128,8,{true,2},q)&&q.tier==2);
    check(chooseScreenQuality(p,80,3,128,8,{true,2},q)&&q.tier==1);
    unsigned lastSteps=0,lastTier=0,lastShadow=0;
    for(int px=0;px<=4096;++px){
        check(chooseScreenQuality(p,float(px),3,128,8,{},q));
        check(q.steps>=lastSteps&&q.steps<=64&&q.tier>=lastTier&&q.tier<=3&&q.shadowSteps>=lastShadow&&q.shadowSteps<=2);
        lastSteps=q.steps;lastTier=q.tier;lastShadow=q.shadowSteps;
    }
    auto bad=p;bad.maxSteps=1;check(!chooseScreenQuality(bad,100,3,128,8,{},q));
    check(!chooseScreenQuality(p,-1,3,128,8,{},q));
    check(!chooseScreenQuality(p,100,4,128,8,{},q));
    check(!chooseScreenQuality(p,100,3,0,8,{},q));
    render::mat4 ortho;
    check(std::abs(projectedVolumePixels({-.25f,-.5f,-1},{.25f,.5f,1},ortho,800,600)-300)<1e-4f);
    check(std::abs(projectedVolumePixels({999.75f,999.5f,999},{1000.25f,1000.5f,1001},ortho,800,600,{1000,1000,1000})-300)<1e-4f);
    render::mat4 perspective;perspective.at(3,2)=-1;perspective.at(3,3)=0;
    const auto near=projectedVolumePixels({-1,-1,-5},{1,1,-4},perspective,800,600);
    const auto far=projectedVolumePixels({-1,-1,-21},{1,1,-20},perspective,800,600);
    check(std::abs(near-200)<1e-4f&&std::abs(far-40)<1e-4f);
    check(projectedVolumePixels({-1,-1,-1},{1,1,1},perspective,800,600)==32768);
    check(projectedVolumePixels({-1,-1,1},{1,1,2},perspective,800,600)==32768);
    check(chooseScreenQuality(p,projectedVolumePixels({-1,-1,-1},{1,1,1},perspective,32,32),3,128,8,{},q)&&q.tier==3&&q.steps==64);
}
}

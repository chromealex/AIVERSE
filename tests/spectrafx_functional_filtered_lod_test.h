#pragma once
#include "examples/spectrafx/functional_fire.h"
namespace nemi::spectra::functional::tests {
template<class Check> void filteredLodContracts(Check check){
    Field f;check(f.compile(examples::fireNetwork()));
    for(float t:{1.8f,2.1f,2.4f})for(int y=-2;y<=24;++y)for(int z=-8;z<=8;++z)for(int x=-8;x<=8;++x){
        const float3 p{.1f*x,.1f*y,.1f*z};Sample a,b;
        for(unsigned tier=0;tier<=3;++tier){
            check(f.sample(p,t,tier,a)&&f.sample(p,t,float(tier),b,Field::Detail::Filtered));
            check(a.density==b.density&&a.scatteringDensity==b.scatteringDensity&&a.emission.x==b.emission.x);
        }
        for(unsigned tier=0;tier<3;++tier){
            check(f.sample(p,t,tier+.5f,b,Field::Detail::Filtered)&&f.sample(p,t,tier+.5f,a));
            check(std::isfinite(b.density)&&std::isfinite(b.emission.x)&&b.density>=0&&b.scatteringDensity>=0&&b.scatteringDensity<=b.density+1e-5f);
            if(y<0)check(b.density==0&&b.emission.x==0);
            Sample c;
            check(f.sample(p,t,float(tier)+.0001f,c,Field::Detail::Filtered)&&f.sample(p,t,float(tier),a,Field::Detail::Filtered));
            check(std::abs(c.density-a.density)<.005f);
        }
    }
    Definition d;Part p;p.minDetail=1;p.duration=5;p.density=2;p.emission={3,2,1};p.strength={1,1,1,.5f};
    d.parts[d.count++]=p;check(f.compile(d));Sample s;
    check(f.sample({},1,.5f,s,Field::Detail::Filtered)&&s.density==1&&s.emission.x==1.5f);
    check(!f.sample({},1,3.01f,s,Field::Detail::Filtered));
}
}

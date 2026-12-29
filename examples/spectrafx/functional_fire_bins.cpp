// CPU reference comparison; 1024 samples in four 256-step intervals.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalVolume.h"
#include <cstdio>
using namespace nemi::spectra::functional;
int main(){
    const auto def=examples::fireNetwork();Field f;if(!f.compile(def))return 1;
    constexpr unsigned budgets[]={32,64,128,256};constexpr float weights[]={1,4};
    double errors[4][4]{},alpha[4][4]{},energy=0,opacity=0;
    unsigned missed[4][4]{},rays=0,empty=0;double occupied=0;
    const auto e=[](const nemi::spectra::volume::RayResult& r){return double(r.radiance.x)+r.radiance.y+r.radiance.z;};
    for(float t:{1.8f,2.1f,2.4f}){
      GpuProgram program;if(!compileGpuProgram(def,t,3,program))return 2;
      for(int y=0;y<40;++y)for(int x=0;x<32;++x){
        const float3 eye{(x+.5f-16)/32*1.95f,2.32f-(y+.5f)/40*2.42f,-1.1f},dir{0,0,1};
        nemi::spectra::volume::RayResult ref;float trans=1;
        for(int k=0;k<4;++k){nemi::spectra::volume::RayResult r;if(!f.march(eye,dir,k*.55f,(k+1)*.55f,t,3,256,3.8f,r))return 2;ref.radiance=ref.radiance+r.radiance*trans;trans*=1-r.alpha;}
        ref.alpha=1-trans;const double en=e(ref);energy+=en;opacity+=ref.alpha;++rays;
        for(unsigned b=0;b<4;++b)for(unsigned w=0;w<4;++w){nemi::spectra::volume::RayResult r;
            if(w==0){if(!f.march(eye,dir,0,2.2f,t,3,budgets[b],3.8f,r))return 3;}
            else if(w==1){RayPlan p;if(!planRay(program,eye,dir,0,2.2f,1,1,true,p)||(p.count&&!f.march(eye,dir,p.segments[0].lo,p.segments[p.count-1].hi,t,3,budgets[b],3.8f,r)))return 3;}
            else{RayPlan p;if(!planRay(program,eye,dir,0,2.2f,budgets[b],weights[w-2],false,p)||!f.march(p,eye,dir,t,3,3.8f,r))return 4;if(b==0&&w==2){occupied+=p.occupiedLength;empty+=p.count==0;}if(r.steps>budgets[b])return 5;}
            errors[b][w]+=std::abs(e(r)-en);alpha[b][w]+=std::abs(double(r.alpha)-ref.alpha);missed[b][w]+=en>.02&&e(r)<.001;
        }
      }
    }
    if(energy<=0||opacity<=0)return 6;
    std::printf("rays=%u empty=%u occupied_fraction=%.6f\n",rays,empty,occupied/(rays*2.2));
    for(unsigned b=0;b<4;++b)for(unsigned w=0;w<4;++w)std::printf("steps=%u mode=%s energy_L1=%.6f alpha_L1=%.6f missed=%u\n",budgets[b],w==0?"full":w==1?"clipped":w==2?"bins1":"bins4",errors[b][w]/energy,alpha[b][w]/opacity,missed[b][w]);
}

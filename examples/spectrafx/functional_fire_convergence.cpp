// CPU midpoint convergence diagnostic, not a proof of integration accuracy.
#include "functional_fire.h"
#include <array>
#include <cmath>
#include <cstdio>
using namespace aiverse::spectra::functional;
int main(){
    Field f;if(!f.compile(examples::fireNetwork()))return 1;
    constexpr std::array<unsigned,4> levels{32,64,128,192};
    std::array<double,4> error{},alphaError{};
    std::array<unsigned,4> missed{};
    double referenceEnergy=0,referenceAlpha=0;
    unsigned rays=0;
    const auto energy=[](const aiverse::spectra::volume::RayResult& r){return double(r.radiance.x)+r.radiance.y+r.radiance.z;};
    for(float t:{1.8f,2.1f,2.4f})for(int y=0;y<40;++y)for(int x=0;x<32;++x){
        const float3 eye{(x+.5f-16)/32*1.95f,2.32f-(y+.5f)/40*2.42f,-1.1f};
        aiverse::spectra::volume::RayResult ref;
        if(!f.march(eye,{0,0,1},0,2.2f,t,3,256,3.8f,ref))return 2;
        const double e=energy(ref);referenceEnergy+=e;referenceAlpha+=ref.alpha;++rays;
        for(size_t i=0;i<levels.size();++i){
            aiverse::spectra::volume::RayResult r;
            if(!f.march(eye,{0,0,1},0,2.2f,t,3,levels[i],3.8f,r))return 3;
            error[i]+=std::abs(energy(r)-e);alphaError[i]+=std::abs(double(r.alpha)-ref.alpha);
            if(e>0.02&&energy(r)<0.001)++missed[i];
        }
    }
    if(referenceEnergy<=0||referenceAlpha<=0)return 4;
    std::printf("rays=%u reference_steps=256 (emission/absorption only)\n",rays);
    for(size_t i=0;i<levels.size();++i)
        std::printf("steps=%u energy_relative_L1=%.6f alpha_relative_L1=%.6f missed=%u\n",levels[i],error[i]/referenceEnergy,alphaError[i]/referenceAlpha,missed[i]);
}

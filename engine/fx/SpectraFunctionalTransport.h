// Shared effect-local visual transport and thermal-to-smoke transition.
#pragma once
#include "SpectraFunctionalSheet.h"
#include "engine/render/Math3D.h"
namespace aiverse::spectra::functional {
struct Transport {
    float amplitude=0,frequency=2.2f,rise=1.5f,coupling=0;
    float transitionHeight=.7f,transitionWidth=.35f,sootYield=0,sootAbsorption=0;
    bool valid()const{
        const auto range=[](float v,float lo,float hi){return std::isfinite(v)&&v>=lo&&v<=hi;};
        return range(amplitude,0,2)&&range(frequency,.01f,20)&&range(rise,0,12)&&
            range(coupling,0,1)&&range(transitionHeight,-1000,1000)&&
            range(transitionWidth,.01f,1000)&&range(sootYield,0,4)&&range(sootAbsorption,0,1);
    }
};
// Protect integer lattice conversion for queries far outside the effect.
inline float transportNoise(float x,float y,float z){
    return sheetNoise(std::clamp(x,-1e8f,1e8f),std::clamp(y,-1e8f,1e8f),std::clamp(z,-1e8f,1e8f));
}
inline render::float3 transportPoint(render::float3 p,float time,const Transport& f,float detail){
    if(f.amplitude<=0||detail==0)return p;
    const float y=p.y*f.frequency-time*f.rise;
    const float x=p.x*f.frequency,z=p.z*f.frequency;
    const float fade=sheetSmooth(std::max(0.f,p.y)*f.frequency);
    const float dx=2*transportNoise(x*.35f+11,y,z*.35f+3)-1;
    const float dz=2*transportNoise(x*.35f+31,y+7,z*.35f+17)-1;
    return {p.x-detailFade(detail,0)*f.amplitude*fade*dx,p.y,p.z-detailFade(detail,0)*f.amplitude*fade*dz};
}
inline float burnFraction(render::float3 p,float time,const Transport& f,float detail){
    if(f.coupling<=0)return 1;
    float shift=0;
    if(detail>0)shift=(transportNoise(p.x*f.frequency+9,p.y*f.frequency-time*f.rise,p.z*f.frequency+27)-.5f)*f.transitionWidth*detailFade(detail,0);
    return 1-sheetSmooth((p.y-f.transitionHeight+shift)/f.transitionWidth+.5f);
}
} // namespace aiverse::spectra::functional

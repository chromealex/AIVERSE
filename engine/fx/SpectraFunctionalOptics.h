// Optional local optical contrast and internal billow erosion. CPU reference.
#pragma once
#include "SpectraFunctionalSheet.h"
namespace aiverse::spectra::functional {
// Contrast zero preserves the legacy height-only thermal profile.
inline float reactionHeat(float axialHeat,float support,float contrast){
    return axialHeat*(1-contrast*(1-sheetSmooth(support)));
}
// Compact support: warp interior coordinates only after rejecting outside
// the original ellipsoid, then erode rather than expand its silhouette.
inline float billowSupport(float x,float y,float z,float time,float seed,
                           float warp,unsigned detail){
    const float radial=x*x+y*y+z*z;
    const float base=std::max(0.f,1-radial);
    if(base<=0||warp<=0||detail==0)return base;
    const float t=time*.85f;
    const float a=sheetNoise(x*2.7f+seed,y*2.7f-t,z*2.7f);
    const float b=sheetNoise(x*2.7f+seed+17,y*2.7f-t+5,z*2.7f+13);
    const float c=sheetNoise(x*2.7f+seed+7,y*2.7f-t+19,z*2.7f+3);
    const float dx=x+warp*.25f*(2*a-1),dy=y+warp*.25f*(2*b-1),dz=z+warp*.25f*(2*c-1);
    float n=sheetNoise(dx*3.5f+seed,dy*3.5f-t,dz*3.5f);
    if(detail>=2)n=.7f*n+.3f*sheetNoise(dx*7.9f+seed,dy*7.9f-t*2,dz*7.9f);
    if(detail>=3)n=.85f*n+.15f*sheetNoise(dx*17.1f+seed,dy*17.1f-t*4,dz*17.1f);
    const float carved=sheetSmooth((base-warp*.8f*(1-n))*3);
    return base*((1-warp)+warp*carved);
}
} // namespace aiverse::spectra::functional

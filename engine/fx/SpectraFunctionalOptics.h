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
                           float warp,float detail){
    const float radial=x*x+y*y+z*z;
    const float base=std::max(0.f,1-radial);
    if(base<=0||warp<=0||detail==0)return base;
    const float t=time*.85f;
    const float a=sheetNoise(x*2.7f+seed,y*2.7f-t,z*2.7f);
    const float b=sheetNoise(x*2.7f+seed+17,y*2.7f-t+5,z*2.7f+13);
    const float c=sheetNoise(x*2.7f+seed+7,y*2.7f-t+19,z*2.7f+3);
    const float dx=x+warp*.25f*(2*a-1),dy=y+warp*.25f*(2*b-1),dz=z+warp*.25f*(2*c-1);
    float n=sheetNoise(dx*3.5f+seed,dy*3.5f-t,dz*3.5f);
    if(detail>1)n=detailMix(n,sheetNoise(dx*7.9f+seed,dy*7.9f-t*2,dz*7.9f),.3f*detailFade(detail,1));
    if(detail>2)n=detailMix(n,sheetNoise(dx*17.1f+seed,dy*17.1f-t*4,dz*17.1f),.15f*detailFade(detail,2));
    const float carved=sheetSmooth((base-warp*.8f*(1-n))*3);
    return detailMix(base,base*((1-warp)+warp*carved),detailFade(detail,0));
}
// Connected rising support: taper is expansion amount, bend bounds centreline
// displacement, warp controls advected density breakup. No history or voxel storage.
inline float plumeSupport(float x,float y,float z,float time,float seed,
                          float taper,float bend,float warp,float rise,float detail,float roll=0,float edge=0){
    if(std::abs(y)>=1)return 0;
    const float h=.5f*(y+1),adv=h*4.5f-time*rise;
    float width=1-taper*(1-h)*(1-h);
    const float dx=x-bend*h*h*(2*sheetNoise(seed,adv*.52f,1)-1);
    const float dz=z-bend*h*h*(2*sheetNoise(seed+19,adv*.52f,4)-1);
    // Advect a bounded angular silhouette. Sample on a circle instead of
    // atan2 to avoid an angular seam. The central backbone is unaffected.
    if(edge>0&&detail>0){
        const float radial=std::sqrt(dx*dx+dz*dz);
        const float ax=dx/std::max(radial,1e-5f),az=dz/std::max(radial,1e-5f);
        const float angle=roll*(.4f+.6f*h)*std::sin(adv*.65f+seed);
        const float cs=std::cos(angle),sn=std::sin(angle);
        const float u=cs*ax+sn*az,v=-sn*ax+cs*az;
        float lobe=2*sheetNoise(u*1.7f+seed,adv*1.45f,v*1.7f)-1;
        if(detail>1)lobe=detailMix(lobe,2*sheetNoise(u*4.3f+seed,adv*3.1f,v*4.3f)-1,.28f*detailFade(detail,1));
        if(detail>2)lobe=detailMix(lobe,2*sheetNoise(u*9.1f+seed,adv*6.3f,v*9.1f)-1,.14f*detailFade(detail,2));
        width*=1+detailFade(detail,0)*edge*.65f*sheetSmooth(h*4)*sheetSmooth(radial/(width*.35f))*lobe;
    }
    const float rr=(dx*dx+dz*dz)/(width*width);
    if(rr>=1)return 0;
    const float axial=sheetSmooth(h*12)*sheetSmooth((1-h)*3.2f);
    const float base=(1-rr)*axial;
    if(warp<=0||detail==0)return base;
    float nx=dx/width,nz=dz/width,flow=adv,lobes=1;
    if(roll!=0){
        // Rotate the advected noise domain inside the compact support.
        // Radial/axial phase differences produce large rolling lobes.
        const float angle=roll*(.25f+.75f*h)*(1-.65f*rr)*
            (2*sheetNoise(seed+37,adv*.72f,7)-1);
        const float cs=std::cos(angle),sn=std::sin(angle);
        const float rx=cs*nx+sn*nz,rz=-sn*nx+cs*nz;
        nx=rx;nz=rz;
        flow+=.65f*roll*rr*(2*sheetNoise(seed+9,adv*.8f,3)-1);
        const float coarse=sheetNoise(nx*1.35f+seed,flow*.8f,nz*1.35f);
        const float strength=std::min(1.f,std::abs(roll));
        lobes=1-strength*.75f*(1-sheetSmooth((coarse-.18f)*1.8f));
    }
    float n=sheetNoise(nx*2.8f+seed,flow,nz*2.8f);
    if(detail>1)n=detailMix(n,sheetNoise(nx*6.2f+seed,flow*2.1f,nz*6.2f),.35f*detailFade(detail,1));
    if(detail>2)n=detailMix(n,sheetNoise(nx*13.4f+seed,flow*4.6f,nz*13.4f),.2f*detailFade(detail,2));
    const float carve=sheetSmooth((base-warp*.72f*(1-n))*3.2f);
    // Nonzero backbone within the support, with independently advecting lobes.
    return detailMix(base,base*((1-warp*.88f)+warp*.88f*carve)*(.72f+.28f*n)*lobes,detailFade(detail,0));
}
// Finite-width band around a time-varying scalar isosurface, not a mesh
// or a signed distance field. The compact radial/axial envelope caps support.
inline float isoFrontSupport(float x,float y,float z,float time,float seed,
                             float taper,float bend,float warp,const SheetShape& s,float detail,float network=0){
    if(std::abs(y)>=1)return 0;
    const float h=.5f*(y+1),adv=h*4.6f-time*s.rise;
    const float width=1-.85f*taper*h;
    const float dx=(x-bend*h*h*(2*sheetNoise(seed+7,adv*.45f,3)-1))/width;
    const float dz=(z-bend*h*h*(2*sheetNoise(seed+23,adv*.45f,9)-1))/width;
    const float rr=dx*dx+dz*dz;
    if(rr>=1)return 0;
    float n=sheetNoise(dx*2.2f+seed,adv,dz*2.2f);
    if(detail>0)n=detailMix(n,sheetNoise(dx*4.7f+seed,adv*2.2f,dz*4.7f),.32f*detailFade(detail,0));
    if(detail>1)n=detailMix(n,sheetNoise(dx*9.3f+seed,adv*4.3f,dz*9.3f),.18f*detailFade(detail,1));
    if(detail>2)n=detailMix(n,sheetNoise(dx*19.1f+seed,adv*8.7f,dz*19.1f),.10f*detailFade(detail,2));
    float field=1-rr+warp*2.15f*(n-.5f);
    if(network>0&&detail>0){
        // Two independent advected scalar fields create intersecting folded
        // reaction zones and cavities, with no preferred sheet plane.
        const float k=sheetNoise(dx*3.1f+seed+27,adv*1.35f+11,dz*3.1f-7);
        const float ridge=1-2*std::abs(k-.5f);
        const float mix=detailFade(detail,0)*network*sheetSmooth(h*4);
        field=field+( .27f*(1-rr)+1.2f*(n-.5f)+.72f*(ridge-.5f)-field)*mix;
    }
    const float level=.48f+.12f*s.folds*std::sin(adv*.8f+seed);
    const float thickness=s.thickness*(1-.45f*h);
    const float band=sheetSmooth(1-std::abs(field-level)/thickness);
    const float cut=detailFade(detail,0)*s.breakup*sheetSmooth((h-.25f)*1.6f);
    float coverage=1-cut*sheetSmooth((.60f-n)*4.f);
    if(network>0&&detail>0){
        const float cavity=sheetNoise(dx*4.2f+seed+51,adv*2.6f,dz*4.2f+19);
        coverage*=1-detailFade(detail,0)*network*sheetSmooth(h*3)*sheetSmooth((.34f-cavity)*5);
    }
    return band*sheetSmooth((1-rr)*5)*sheetSmooth(h*12)*sheetSmooth((1-h)*5)*coverage;
}
} // namespace aiverse::spectra::functional

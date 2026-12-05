// Shared analytic corrugated volume support; no textures or field history.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
namespace aiverse::spectra::functional {
struct SheetShape {
    float yaw=0, thickness=.12f, folds=.35f, breakup=.55f, rise=2.8f;
    float twist=0; // signed radians of height-dependent twist, zero preserves legacy sheets
    bool valid()const{
        const auto range=[](float x,float a,float b){return std::isfinite(x)&&x>=a&&x<=b;};
        return range(yaw,-6.284f,6.284f)&&range(thickness,.015f,.8f)&&
            range(folds,0,.8f)&&range(breakup,0,1)&&range(rise,0,12)&&range(twist,-2.5f,2.5f);
    }
};
inline float sheetSmooth(float x){x=std::clamp(x,0.f,1.f);return x*x*(3-2*x);}
// Continuous octave activation. Integer levels retain authored tier amplitudes.
inline float detailFade(float detail,float octave){return std::clamp(detail-octave,0.f,1.f);}
inline float detailMix(float a,float b,float w){return a*(1-w)+b*w;}
inline float sheetHash(int x,int y,int z){
    uint32_t n=uint32_t(x)*73856093u ^ uint32_t(y)*19349663u ^ uint32_t(z)*83492791u;
    n^=n>>16;n*=0x7feb352du;n^=n>>15;n*=0x846ca68bu;n^=n>>16;
    return float(n&0xffffffu)*(1.f/16777215.f);
}
inline float sheetNoise(float x,float y,float z){
    const int ix=int(std::floor(x)),iy=int(std::floor(y)),iz=int(std::floor(z));
    const float a=sheetSmooth(x-ix),b=sheetSmooth(y-iy),c=sheetSmooth(z-iz);
    const auto mix=[](float l,float r,float u){return l+(r-l)*u;};
    const auto plane=[&](int k){
        return mix(mix(sheetHash(ix,iy,k),sheetHash(ix+1,iy,k),a),
                   mix(sheetHash(ix,iy+1,k),sheetHash(ix+1,iy+1,k),a),b);
    };
    return mix(plane(iz),plane(iz+1),c);
}
// x,z in normalized rotated local space; y in [-1,1]. The sheet is
// an emissive band of finite thickness, not a billboard or a surface mesh.
inline float sheetSupport(float x,float y,float z,float time,float phase,float taper,
                          const SheetShape& s,float detail,float vortex=0){
    if(std::abs(y)>=1)return 0;
    const float h=.5f*(y+1), w=1-taper*h;
    const float t=time*s.rise,adv=h*3.4f-t*.75f;
    // Rotation about the local vertical axis preserves radial extent.
    // The local angular perturbation varies with radius, height and time.
    float angle=s.yaw+s.twist*h*h*(.8f+.2f*std::sin(time*.9f+phase));
    if(vortex>0&&detail>0){
        const float radial=x*x+z*z;
        const float roll=2*sheetNoise(radial*1.7f+phase,adv*1.6f,t*.23f)-1;
        angle+=detailFade(detail,0)*vortex*1.65f*sheetSmooth(h*2.5f)*roll;
    }
    const float cs=std::cos(angle),sn=std::sin(angle);
    const float u=cs*x+sn*z,v=-sn*x+cs*z;
    const float sway=.24f*h*(2*sheetNoise(phase,adv,0)-1);
    const float q=(u-sway)/w;
    if(std::abs(q)>=1)return 0;
    float fold=s.folds*(.35f+.65f*h)*(2*sheetNoise(q*1.6f+phase,adv,.31f*t)-1);
    if(detail>0)fold+=detailFade(detail,0)*s.folds*.55f*h*(2*sheetNoise(q*3.7f+phase,adv*2.7f,.45f*t)-1);
    if(detail>1)fold+=detailFade(detail,1)*s.folds*.22f*h*(2*sheetNoise(q*8.1f+phase,adv*5.2f,.57f*t)-1);
    if(detail>2)fold+=detailFade(detail,2)*s.folds*.09f*h*(2*sheetNoise(q*17.f+phase,adv*11.f,.7f*t)-1);
    // Finite-width reaction front: erode and pinch the band rather than
    // multiplying a uniformly glowing surface. The root stays connected.
    const float tear=detailFade(detail,0)*s.breakup*sheetSmooth((h-.16f)*1.5f);
    float coverage=1,thin=1;
    if(tear>0){
        const float pattern=sheetNoise(q*3.4f+phase,adv*3.2f,1.3f+t*.3f);
        const float fine=detail>1?detailMix(.5f,sheetNoise(q*8.2f+phase,adv*6.4f,2.1f+t*.5f),detailFade(detail,1)):.5f;
        const float front=.75f*pattern+.25f*fine;
        const float cut=sheetSmooth((front-.43f)*5.f);
        coverage=std::max(0.f,1-tear*1.65f*cut);
        thin=1-.65f*tear*cut;
    }
    if(vortex>0&&detail>0){
        const float grain=sheetNoise(q*4.3f+phase,adv*4.1f,t*.37f);
        thin*=1-detailFade(detail,0)*vortex*.58f*sheetSmooth((grain-.15f)*1.5f);
    }
    const float band=std::abs(v-fold)/(s.thickness*(1-.5f*h)*thin);
    if(band>=1)return 0;
    const float edge=sheetSmooth((1-std::abs(q))*4);
    const float axial=sheetSmooth(h*12)*sheetSmooth((1-h)*5);
    return sheetSmooth(1-band)*edge*axial*coverage;
}
// A shared stem with two diverging sheets. The union is max, not additive:
// the coincident stem must not double density or emissive energy.
// Stretch remains within the authored vertical radius. Neck loss is a
// procedural visibility transition, not a physical topology solver.
inline float branchSupport(float x,float y,float z,float time,float seed,float taper,
                           const SheetShape& s,float detail,float vortex){
    if(std::abs(y)>=1)return 0;
    const float h=.5f*(y+1),adv=h*3.4f-time*s.rise*.75f;
    const float split=sheetSmooth((h-.28f)*2.1f);
    const float stretch=.83f+.17f*sheetNoise(seed+41,time*s.rise*.4f,5);
    const float yy=2*h/stretch-1;
    const float off=.48f*split*(.65f+.35f*sheetNoise(seed+13,adv,7));
    const float sn=std::sin(s.yaw),cs=std::cos(s.yaw);
    const float primary=sheetSupport(x+sn*off,yy,z-cs*off,time,seed,taper,s,detail,vortex);
    if(split<=0||detail==0)return primary;
    const float secondary=sheetSupport(x-sn*off,yy,z+cs*off,time,seed,taper,s,detail,vortex);
    const float tear=sheetSmooth((h-.48f)*3.f);
    const float neck=sheetSmooth(1-std::abs(h-.64f)*11.f);
    const float pulse=sheetSmooth((sheetNoise(seed+71,adv*1.5f,3)-.45f)*3.f);
    const float gate=1-s.breakup*pulse*std::max(neck,.55f*tear);
    return std::max(primary,secondary*split*gate*detailFade(detail,0));
}
} // namespace aiverse::spectra::functional

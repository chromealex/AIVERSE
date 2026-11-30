#include "MacroAppearance.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
namespace {

uint64_t mix(uint64_t z){
    z+=0x9e3779b97f4a7c15ULL;
    z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
    z=(z^(z>>27))*0x94d049bb133111ebULL;
    return z^(z>>31);
}
double hashValue(uint64_t seed,int64_t u,int64_t v,uint64_t channel){
    const auto h=mix(seed^mix(uint64_t(u))^mix(uint64_t(v)^0xa942d51bULL)^mix(channel));
    // Symmetric discrete values in [-1,1].
    return 2.0*double(h>>40)/16777215.0-1.0;
}
double smooth(double t){return t*t*(3-2*t);}
double blend(double a,double b,double t){return a+(b-a)*t;}
struct Cell {
    int64_t u=0,v=0;
    double fu=0,fv=0;
};
bool cell(double u,double v,double scale,Cell& out){
    const double x=u/scale,y=v/scale;
    // Keep fractional lattice coordinates meaningful in the CPU double oracle.
    // On deeper zooms rebase to a stable grain/patch domain rather than
    // pretending the same large absolute coordinate has infinite precision.
    constexpr double limit=281474976710656.0; // 2^48
    if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>=limit||std::abs(y)>=limit)return false;
    const double ix=std::floor(x),iy=std::floor(y);
    out={int64_t(ix),int64_t(iy),smooth(x-ix),smooth(y-iy)};
    return true;
}
double noise(const Cell& c,uint64_t seed,uint64_t ch){
    return blend(blend(hashValue(seed,c.u,c.v,ch),hashValue(seed,c.u+1,c.v,ch),c.fu),
                 blend(hashValue(seed,c.u,c.v+1,ch),hashValue(seed,c.u+1,c.v+1,ch),c.fu),c.fv);
}
bool unit(float x){return std::isfinite(x)&&x>=0&&x<=1;}
float channel(float base,double delta){
    // Symmetric headroom avoids asymmetric clipping changing average colour.
    // A perfectly black/white albedo remains black/white.
    return float(double(base)+std::min(double(base),1.0-double(base))*std::clamp(delta,-1.0,1.0));
}

} // namespace

bool evaluateAppearance(const MaterialProfile& profile,const AppearanceSample& s,
                        AppearanceResult& out){
    if(!validMaterialProfile(profile)||!unit(s.baseLinear.x)||!unit(s.baseLinear.y)||
       !unit(s.baseLinear.z)||!unit(s.mask)||!std::isfinite(s.uMetres)||
       !std::isfinite(s.vMetres)||!std::isfinite(s.footprintMetres)||s.footprintMetres<0||
       uint8_t(s.detail)>uint8_t(DetailLevel::Macro3))return false;
    AppearanceResult next;next.baseLinear=s.baseLinear;
    const auto& p=profile.appearance;
    if(profile.mode==MaterialMode::Off||p.strength==0||s.mask==0||s.detail==DetailLevel::Base){
        out=next;return true;
    }
    // Constant normalization over all authored bands, independent of view.
    double scale=p.firstScaleMetres,amplitude=1,normalizer=0;
    for(uint32_t i=0;i<p.maxOctaves&&scale>=p.minScaleMetres;++i){
        normalizer+=amplitude;amplitude*=p.persistence;scale*=.5;
    }
    double sums[3]{};
    const uint64_t seed=mix(profile.grain.seed)^mix(s.domainKey);
    scale=p.firstScaleMetres;amplitude=1;
    for(uint32_t i=0;i<p.maxOctaves&&scale>=p.minScaleMetres;++i){
        // Keep only frequencies the footprint can resolve. A smooth fade
        // avoids discrete popping, though temporal/BRDF parity needs GPU tests.
        const double ratio=s.footprintMetres/scale;
        if(ratio>=.5||amplitude==0)break;
        const double weight=amplitude*(1.0-smooth(std::clamp((ratio-.125)/.375,0.0,1.0)));
        Cell c;
        if(!cell(s.uMetres,s.vMetres,scale,c)){next.precisionLimited=true;break;}
        const uint64_t bandSeed=mix(seed^mix(i));
        const double mono=noise(c,bandSeed,0);
        for(unsigned ch=0;ch<3;++ch){
            const double n=p.chroma==0?mono:blend(mono,noise(c,bandSeed,ch+1),p.chroma);
            sums[ch]+=weight*n;
        }
        ++next.evaluatedBands;
        amplitude*=p.persistence;scale*=.5;
    }
    const double gain=double(p.strength)*s.mask/normalizer;
    next.baseLinear={channel(s.baseLinear.x,sums[0]*gain),
                     channel(s.baseLinear.y,sums[1]*gain),
                     channel(s.baseLinear.z,sums[2]*gain)};
    out=next;return true;
}
} // namespace aiverse::render::macro

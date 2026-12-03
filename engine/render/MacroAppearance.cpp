#include "MacroAppearance.h"
#include "MacroAnalytic.h"
#include <algorithm>
#include <cmath>

namespace aiverse::render::macro {
namespace {

double hashValue(uint32_t seed,int64_t u,int64_t v,uint32_t channel){
    const auto h=appearanceLatticeHash(seed,uint32_t(u),uint32_t(v),channel);
    return 2.0*double(h>>8)/16777215.0-1.0;
}
double smooth(double t){return t*t*(3-2*t);}
double blend(double a,double b,double t){return a+(b-a)*t;}
struct Cell {
    int64_t u=0,v=0;
    double fu=0,fv=0,x=0,y=0;
};
bool cell(double u,double v,double scale,Cell& out){
    const double x=u/scale,y=v/scale;
    // Keep fractional lattice coordinates meaningful in the CPU double oracle.
    // On deeper zooms rebase to a stable grain/patch domain rather than
    // pretending the same large absolute coordinate has infinite precision.
    constexpr double limit=281474976710656.0; // 2^48
    if(!std::isfinite(x)||!std::isfinite(y)||std::abs(x)>=limit||std::abs(y)>=limit)return false;
    const double ix=std::floor(x),iy=std::floor(y);
    out={int64_t(ix),int64_t(iy),smooth(x-ix),smooth(y-iy),x-ix,y-iy};
    return true;
}
double noise(const Cell& c,uint32_t seed,uint32_t ch){
    return blend(blend(hashValue(seed,c.u,c.v,ch),hashValue(seed,c.u+1,c.v,ch),c.fu),
                 blend(hashValue(seed,c.u,c.v+1,ch),hashValue(seed,c.u+1,c.v+1,ch),c.fu),c.fv);
}
// A compact, jittered mineral fleck. Its maximum footprint fits in its
// owner cell, so neighbouring fragments need no search or screen-space ID.
double sedimentBand(const Cell& c,uint32_t seed,uint32_t band,double ratio,double field,double pocket,bool dark){
    if(band<2)return .18*field;
    const double rx=hashValue(seed,c.u,c.v,6), ry=hashValue(seed,c.u,c.v,7);
    const double x=c.x-.5-.29*rx, y=c.y-.5-.29*ry;
    const double radius=.035+.076*(1.+hashValue(seed,c.u,c.v,8));
    const double slope=.55*hashValue(seed,c.u,c.v,9);
    const double length=std::max(std::abs(x+slope*y),std::abs(y-.38*slope*x)*1.45)
        +.28*std::min(std::abs(x+slope*y),std::abs(y-.38*slope*x)*1.45);
    const double edge=std::max(.022,ratio*.75);
    const double fleck=1.-smooth(std::clamp((length-radius+edge)/(2.*edge),0.,1.));
    const double filtered=1.-smooth(std::clamp((ratio-.08)/.25,0.,1.));
    const double occupied=hashValue(seed,c.u,c.v,10)<pocket?1.:0.;
    const double pigment=(dark?-.90:.33)*(fleck-.045)*occupied*filtered*(1.3+.7*field);
    return .23*field+pigment*2.8;
}
bool unit(float x){return std::isfinite(x)&&x>=0&&x<=1;}
float channel(float base,double delta){
    // Symmetric headroom avoids asymmetric clipping changing average colour.
    // A perfectly black/white albedo remains black/white.
    return float(double(base)+std::min(double(base),1.0-double(base))*std::clamp(delta,-1.0,1.0));
}

bool evaluateField(const MaterialProfile& profile,const AppearanceSample& s,
                   uint32_t seed,AppearanceResult& out){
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
    const auto axes=appearanceAxisScale(p.pattern);
    const bool sediment=p.pattern==AppearancePattern::SedimentLight||p.pattern==AppearancePattern::SedimentDark;
    const double ratio=s.footprintMetres/p.firstScaleMetres;
    const double meso=sediment?smooth(std::clamp((ratio-.00055)/(.0025-.00055),0.,1.)):1.;
    double fine=0.;
    if(meso<1.){
        const double lastBand=std::ldexp(double(p.firstScaleMetres),1-int(p.maxOctaves));
        const double fineScale=std::min(double(p.firstScaleMetres),std::max(lastBand,32.*p.minScaleMetres));
        const double fineRatio=s.footprintMetres/fineScale;
        Cell local;
        if(fineScale<p.firstScaleMetres*.125&&fineRatio<.5&&cell(s.uMetres,s.vMetres,fineScale,local)){
            fine=.16*p.strength*s.mask*(1.-smooth(std::clamp((fineRatio-.125)/.375,0.,1.)))*
                noise(local,seed^0x23ccb491u,0);
            next.evaluatedBands=1;
        }
        if(meso==0.){
            next.baseLinear={channel(s.baseLinear.x,fine),channel(s.baseLinear.y,fine),channel(s.baseLinear.z,fine)};
            out=next;return true;
        }
        next.evaluatedBands=0;
    }
    Cell pockets;
    const double pocket=sediment&&cell(s.uMetres,s.vMetres,p.firstScaleMetres,pockets)?
        std::clamp(.05+1.5*noise(pockets,seed^0xe828a99bu,0),-.9,.95):0.;
    scale=p.firstScaleMetres;amplitude=1;
    for(uint32_t i=0;i<p.maxOctaves&&scale>=p.minScaleMetres;++i){
        // Keep only frequencies the footprint can resolve. A smooth fade
        // avoids discrete popping, though temporal/BRDF parity needs GPU tests.
        const double ratio=s.footprintMetres/scale;
        if(ratio>=.5||amplitude==0)break;
        const double weight=amplitude*(1.0-smooth(std::clamp((ratio-.125)/.375,0.0,1.0)));
        Cell c;
        double u=s.uMetres*axes.u,v=s.vMetres*axes.v;
        if(sediment){
            const double a=(i&1u)?.28:.8,b=(i&1u)?-.96:.6;
            const double rotated=a*u+b*v;v=-b*u+a*v;u=rotated;
        }
        if(!cell(u,v,scale,c)){next.precisionLimited=true;break;}
        const uint32_t bandSeed=appearanceMix32(seed^appearanceMix32(i));
        const double field=noise(c,bandSeed,0);
        const double mono=sediment?sedimentBand(c,bandSeed,i,ratio,field,pocket,p.pattern==AppearancePattern::SedimentDark):field;
        for(unsigned ch=0;ch<3;++ch){
            const double n=p.chroma==0?mono:blend(mono,noise(c,bandSeed,ch+1),p.chroma);
            sums[ch]+=weight*n;
        }
        ++next.evaluatedBands;
        amplitude*=p.persistence;scale*=.5;
    }
    const double gain=double(p.strength)*s.mask/normalizer;
    next.baseLinear={channel(s.baseLinear.x,blend(fine,sums[0]*gain,meso)),
                     channel(s.baseLinear.y,blend(fine,sums[1]*gain,meso)),
                     channel(s.baseLinear.z,blend(fine,sums[2]*gain,meso))};
    out=next;return true;
}
} // namespace

bool evaluateAppearance(const MaterialProfile& profile,const AppearanceSample& s,
                        AppearanceResult& out){
    return evaluateField(profile,s,appearanceSeed(profile.grain.seed,s.domainKey),out);
}

bool evaluateGrainAppearance(const MaterialProfile& profile,const AppearanceSample& s,
                             const AnalyticHit& hit,AppearanceResult& out){
    AppearanceResult chart;
    const uint32_t parent=appearanceSeed(profile.grain.seed,s.domainKey);
    if(!evaluateField(profile,s,parent,chart))return false;
    const auto& p=profile.appearance;
    if(!hit.hit||!analyticSurfaceEnabled(profile)||p.strength==0.f||
       s.detail!=DetailLevel::Macro3||s.mask==0||p.grainMix==0){
        out=chart;return true;
    }
    if(!unit(hit.visibility)||!std::isfinite(hit.localMetres.x)||
       !std::isfinite(hit.localMetres.y)||!std::isfinite(hit.localFootprintMetres)||
       hit.localFootprintMetres<0)return false;
    if(hit.visibility==0){out=chart;return true;}
    const uint32_t seed=grainAppearanceSeed(parent,hit.cellU,hit.cellV);
    AppearanceResult local;
    local.baseLinear=s.baseLinear;
    if(p.grainTint<1.f){
        auto localSample=s;
        localSample.uMetres=hit.localMetres.x;localSample.vMetres=hit.localMetres.y;
        localSample.footprintMetres=hit.localFootprintMetres;
        if(!evaluateField(profile,localSample,seed,local))return false;
    }
    const double mono=hashValue(seed,0,0,0);
    const auto pigment=[&](float base,uint32_t ch){
        return channel(base,blend(mono,hashValue(seed,0,0,ch),p.chroma)*p.strength*s.mask);
    };
    const float3 tinted{pigment(s.baseLinear.x,1),pigment(s.baseLinear.y,2),pigment(s.baseLinear.z,3)};
    const auto grain=lerp(local.baseLinear,tinted,p.grainTint);
    chart.baseLinear=lerp(chart.baseLinear,grain,p.grainMix*hit.visibility);
    chart.evaluatedBands+=local.evaluatedBands;
    chart.precisionLimited|=local.precisionLimited;
    out=chart;return true;
}
} // namespace aiverse::render::macro

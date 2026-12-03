#pragma once
// Bounded CPU oracle for continuous normal-derived / authored height relief.
// No mesh, point buffer, allocation, texture readback or per-frame bake.
#include "MacroNormal.h"
#include "MacroMaterialBlock.h"
#include "MacroAppearanceShared.h"
#include "MacroReliefVisibility.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace aiverse::render::macro {

struct ReliefRay {
    double u=0,v=0; // canonical post-transform UV, unwrapped
    float3 toward{0,0,1}; // unit ray from base toward eye in metric (U,V,N)
    double footprintMetres=0;
    double maxRayMetres=1e6;
    uint32_t maxCells=64;
};
enum class ReliefRayStatus : uint8_t { Invalid, Miss, Hit, BudgetLimited };
struct ReliefRayHit {
    double rayMetres=0,u=0,v=0; // positive ray displacement; periodic hit UV
    float3 geometricNormal{0,0,1}; // derivative of the same faded height field
    float visibility=0;
    uint32_t visitedCells=0;
};

namespace relief_ray_detail {
inline double wrap(double x) {return x-std::floor(x);}
inline uint32_t periodic(int64_t i,uint32_t n) {
    const auto r=i%int64_t(n);return uint32_t(r<0?r+n:r);
}
inline int64_t firstCell(double x,double d) {
    const auto i=int64_t(std::floor(x));
    return d<0&&x==double(i)?i-1:i;
}
// Largest root within the current closed cell interval; normalized coefficients
// and the cancellation-resistant quadratic formula also handle nearly linear rays.
inline bool lastRoot(double a,double b,double c,double start,double dt,double maxRay,double& root) {
    const double scale=std::max({std::abs(a),std::abs(b),std::abs(c)});
    if(!(scale>0)||!std::isfinite(scale))return false; // coincident segment
    a/=scale;b/=scale;c/=scale;
    bool found=false;root=0;
    const auto accept=[&](double r){
        if(!std::isfinite(r)||r< -1e-10||r>1.0+1e-10)return;
        r=std::clamp(r,0.0,1.0);
        const double t=start+r*dt;
        if(!(t>0&&t<maxRay))return;
        if(!found||r>root){root=r;found=true;}
    };
    if(std::abs(a)<=1e-14){
        if(std::abs(b)>1e-14)accept(-c/b);
        return found;
    }
    const double disc=b*b-4*a*c;
    if(disc<0)return false;
    const double q=-.5*(b+std::copysign(std::sqrt(disc),b));
    if(q==0)accept(-b/(2*a));
    else {accept(q/a);accept(c/q);}
    return found;
}
} // namespace relief_ray_detail

// Traverse texel-centred periodic bilinear cells along the ray. On each cell,
// height(ray(t))-t*N is quadratic, so narrow ridges cannot be skipped by a
// fixed-step marcher. Keep the highest positive t (nearest to the eye).
// Miss retains base coverage; negative relief cannot recess the raster depth.
// Invalid/BudgetLimited preserve out and must fall back to the original surface.
// A successful result is NOT authorization to change silhouette or other passes.
inline ReliefRayStatus intersectContinuousRelief(const MaterialProfile& p,
        const NormalHeightTile& tile,const ReliefRay& ray,ReliefRayHit& out,double grainCell=0.) {
    using namespace relief_ray_detail;
    const auto finite=[](double x){return std::isfinite(x);};
    const double norm2=double(ray.toward.x)*ray.toward.x+
        double(ray.toward.y)*ray.toward.y+double(ray.toward.z)*ray.toward.z;
    if(!validMaterialProfile(p)||p.mode==MaterialMode::Off||
       (p.heightTex>=0)!=tile.explicitHeight||
       tile.width<2||tile.height<2||tile.width>maxNormalTileSide||tile.height>maxNormalTileSide||
       tile.heights.size()!=size_t(tile.width)*tile.height||
       tile.normals.size()!=tile.heights.size()||
       !finite(ray.u)||!finite(ray.v)||std::abs(ray.u)>=4294967296.0||std::abs(ray.v)>=4294967296.0||
       !finite(ray.footprintMetres)||ray.footprintMetres<0||
       !finite(ray.maxRayMetres)||ray.maxRayMetres<=0||
       !finite(norm2)||std::abs(norm2-1)>1e-3||!ray.maxCells||ray.maxCells>4096||
       !finite(grainCell)||grainCell<0.)
        return ReliefRayStatus::Invalid;
    ReliefRayHit result;
    const auto miss=[&](){out=result;return ReliefRayStatus::Miss;};
    const bool denseAuthored=p.mode==MaterialMode::Granular&&p.grain.layoutVersion==10&&p.heightTex>=0;
    if(p.maxDetail<2||ray.toward.z<=(denseAuthored?.015f:.2f))return miss();
    if(denseAuthored)grainCell=p.grain.cellMetres;
    double sx=double(tile.width)/p.tileMetresU,sy=double(tile.height)/p.tileMetresV;
    const double uvPrecision=std::max(std::abs(ray.u)*p.tileMetresU,
                                      std::abs(ray.v)*p.tileMetresV)*4.440892098500626e-16;
    const double ratio=std::max(ray.footprintMetres,uvPrecision)*std::max(sx,sy);
    const double f=std::clamp((ratio-.25)/.75,0.0,1.0);
    const double fade=boundedReliefHeightFade(1-f*f*(3-2*f),double(ray.toward.x),
        double(ray.toward.y),double(ray.toward.z),double(p.maxDisplacementMetres),sx,sy,grainCell,denseAuthored);
    if(fade<=0)return miss();
    const double bound=p.maxDisplacementMetres;
    unsigned subU=1,subV=1;
    double fineAmp=0.;
    const auto& fine=p.fineRelief;
    if(p.mode==MaterialMode::NormalHeight&&fine.amplitudeMetres>0.f){
        const double fx=sx*fine.subdivisionsU,fy=sy*fine.subdivisionsV;
        const double fineFp=std::max(ray.footprintMetres,uvPrecision)*std::max(fx,fy);
        const double travel=bound*fade/ray.toward.z*
            (std::abs(ray.toward.x)*fx+std::abs(ray.toward.y)*fy);
        const auto smooth=[](double a,double b,double v){
            const auto t=std::clamp((v-a)/(b-a),0.,1.);return t*t*(3.-2.*t);
        };
        fineAmp=fine.amplitudeMetres*(1.-smooth(.25,1.,fineFp))*(1.-smooth(44.,58.,travel));
        if(fineAmp>0.){subU=fine.subdivisionsU;subV=fine.subdivisionsV;}
    }
    const double x0=(wrap(ray.u)*tile.width-.5)*subU,y0=(wrap(ray.v)*tile.height-.5)*subV;
    sx*=subU;sy*=subV;
    const double dx=sx*ray.toward.x,dy=sy*ray.toward.y,z=ray.toward.z;
    const auto fineSeed=appearanceSeed(p.grain.seed,0);
    const auto sourceHeight=[&](int64_t x,int64_t y){
        return double(tile.heights[size_t(periodic(y,tile.height))*tile.width+periodic(x,tile.width)]);
    };
    const auto h=[&](int64_t x,int64_t y){
        if(fineAmp<=0.)return sourceHeight(x,y);
        const double px=double(x)/subU,py=double(y)/subV;
        const int64_t bx=int64_t(std::floor(px)),by=int64_t(std::floor(py));
        const double u=px-bx,v=py-by;
        const double a=sourceHeight(bx,by),b=sourceHeight(bx+1,by),
                     c=sourceHeight(bx,by+1),d=sourceHeight(bx+1,by+1);
        for(double sample:{a,b,c,d})
            if(!finite(sample)||std::abs(sample)>bound)return std::numeric_limits<double>::quiet_NaN();
        const double base=(a+(b-a)*u)*(1.-v)+(c+(d-c)*u)*v;
        const auto hash=appearanceLatticeHash(fineSeed,periodic(x,tile.width*subU),
                                               periodic(y,tile.height*subV),19u);
        return base*(1.-fineAmp/bound)+fineAmp*double(hash>>8)/16777215.;
    };
    const double limit=std::min(bound*fade/z,ray.maxRayMetres);
    int64_t ix=firstCell(x0,dx),iy=firstCell(y0,dy);
    double start=0;
    bool hit=false;
    for(uint32_t n=0;n<ray.maxCells;++n){
        ++result.visitedCells;
        const double tx=dx==0?limit:(double(ix+(dx>0?1:0))-x0)/dx;
        const double ty=dy==0?limit:(double(iy+(dy>0?1:0))-y0)/dy;
        const double end=std::min({limit,tx,ty});
        if(end<start)return ReliefRayStatus::Invalid;
        const double h00=h(ix,iy),h10=h(ix+1,iy),h01=h(ix,iy+1),h11=h(ix+1,iy+1);
        for(double value:{h00,h10,h01,h11})
            if(!finite(value)||std::abs(value)>bound)return ReliefRayStatus::Invalid;
        const double a=h10-h00,b=h01-h00,c=h11-h10-h01+h00;
        const double dt=end-start,fx=x0+dx*start-double(ix),fy=y0+dy*start-double(iy);
        const double ex=dx*dt,ey=dy*dt;
        double r=0;
        if(dt>0&&lastRoot(fade*c*ex*ey,
            fade*(a*ex+b*ey+c*(fx*ey+fy*ex))-z*dt,
            fade*(h00+a*fx+b*fy+c*fx*fy)-z*start,start,dt,ray.maxRayMetres,r)){
            const double t=start+r*dt;
            // Keep the first cell's normal on exactly shared-edge hits.
            if(t>0&&t<ray.maxRayMetres&&(!hit||t>result.rayMetres)){
                const double hx=std::clamp(fx+ex*r,0.0,1.0),hy=std::clamp(fy+ey*r,0.0,1.0);
                const double nu=-fade*(a+c*hy)*sx,nv=-fade*(b+c*hx)*sy;
                const double len=std::sqrt(1+nu*nu+nv*nv);
                result.rayMetres=t;
                result.u=wrap(wrap(ray.u)+t*ray.toward.x/p.tileMetresU);
                result.v=wrap(wrap(ray.v)+t*ray.toward.y/p.tileMetresV);
                result.geometricNormal={float(nu/len),float(nv/len),float(1/len)};
                result.visibility=float(fade);hit=true;
            }
        }
        if(end>=limit){out=result;return hit?ReliefRayStatus::Hit:ReliefRayStatus::Miss;}
        if(tx<=end)ix+=dx>0?1:-1;
        if(ty<=end)iy+=dy>0?1:-1;
        start=end;
    }
    return ReliefRayStatus::BudgetLimited;
}

} // namespace aiverse::render::macro

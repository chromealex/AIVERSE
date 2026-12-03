#include "MacroScreen.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace aiverse::render::macro {
namespace {

bool validDetail(DetailLevel d){return uint8_t(d)<=uint8_t(DetailLevel::Macro3);}
bool validDimensions(uint32_t w,uint32_t h){
    return w&&h&&w<=maxScreenDimension&&h<=maxScreenDimension;
}
bool rate(uint32_t n){return n==1||n==2||n==4;}
uint32_t ceilDiv(uint32_t x,uint32_t y){return x/y+uint32_t(x%y!=0);}
bool validGrid(const ScreenGrid& g){
    if(!validDimensions(g.width,g.height)||!validDetail(g.detail)||
       g.detail==DetailLevel::Base||!rate(g.samplesPerAxis)||
       !g.stridePixels||g.stridePixels>maxScreenDimension||
       (g.stridePixels&(g.stridePixels-1))||
       (g.stridePixels>1&&g.samplesPerAxis!=1))return false;
    return g.columns==ceilDiv(g.width,g.stridePixels)*g.samplesPerAxis&&
           g.rows==ceilDiv(g.height,g.stridePixels)*g.samplesPerAxis&&
           g.sampleCount==uint64_t(g.columns)*g.rows;
}
bool finite(float2 v){return std::isfinite(v.x)&&std::isfinite(v.y);}
bool finite(float3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);}
bool finite(float4 v){return finite(float3{v.x,v.y,v.z})&&std::isfinite(v.w);}
bool locationValid(const ScreenGrid& g,const ScreenLocation& p){
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.halfWidth)&&
           std::isfinite(p.halfHeight)&&p.x>=0&&p.x<g.width&&p.y>=0&&p.y<g.height&&
           p.halfWidth>0&&p.halfHeight>0&&p.halfWidth<=g.width*.5&&p.halfHeight<=g.height*.5;
}
bool unit(float3 v,float3& out){
    if(!finite(v))return false;
    const double n=std::sqrt(double(v.x)*v.x+double(v.y)*v.y+double(v.z)*v.z);
    if(!(n>1e-20)||!std::isfinite(n))return false;
    out={float(v.x/n),float(v.y/n),float(v.z/n)};return finite(out);
}
struct XY {double x,y;};
double edge(XY a,XY b,XY p){return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);}
bool topLeft(XY a,XY b){return b.y<a.y||(b.y==a.y&&b.x>a.x);}
float3 weighted(float3 a,float3 b,float3 c,double wb,double wc){
    return {float(double(a.x)+wb*(double(b.x)-a.x)+wc*(double(c.x)-a.x)),
            float(double(a.y)+wb*(double(b.y)-a.y)+wc*(double(c.y)-a.y)),
            float(double(a.z)+wb*(double(b.z)-a.z)+wc*(double(c.z)-a.z))};
}
float3 derivative(float3 a,float3 b,float3 c,double db,double dc){
    return {float(db*(double(b.x)-a.x)+dc*(double(c.x)-a.x)),
            float(db*(double(b.y)-a.y)+dc*(double(c.y)-a.y)),
            float(db*(double(b.z)-a.z)+dc*(double(c.z)-a.z))};
}

} // namespace

bool makeScreenGrid(const ScreenConfig& c,ScreenGrid& out){
    if(!validDimensions(c.width,c.height)||!validDetail(c.detail)||
       (c.samplesPerAxis&&!rate(c.samplesPerAxis))||c.sampleBudget>maxScreenSamples)return false;
    ScreenGrid g;g.width=c.width;g.height=c.height;g.detail=c.detail;
    g.clipDepthZeroToOne=c.clipDepthZeroToOne;
    if(c.detail==DetailLevel::Base||!c.sampleBudget){
        g.budgetLimited=c.detail!=DetailLevel::Base;
        g.detail=DetailLevel::Base;out=g;return true;
    }
    if(c.samplesPerAxis)g.samplesPerAxis=c.samplesPerAxis;
    else if(c.detail==DetailLevel::Macro1)g.stridePixels=2;
    else if(c.detail==DetailLevel::Macro3)g.samplesPerAxis=2;
    for(;;){
        g.columns=ceilDiv(g.width,g.stridePixels)*g.samplesPerAxis;
        g.rows=ceilDiv(g.height,g.stridePixels)*g.samplesPerAxis;
        g.sampleCount=uint64_t(g.columns)*g.rows;
        if(g.sampleCount<=c.sampleBudget)break;
        g.budgetLimited=true;
        if(g.samplesPerAxis>1)g.samplesPerAxis/=2;
        else g.stridePixels*=2;
    }
    out=g;return true;
}

bool screenLocation(const ScreenGrid& g,uint64_t sample,ScreenLocation& out){
    if(!validGrid(g)||sample>=g.sampleCount)return false;
    const uint32_t x=uint32_t(sample%g.columns),y=uint32_t(sample/g.columns);
    ScreenLocation p;
    if(g.stridePixels==1){
        p.x=(double(x)+.5)/g.samplesPerAxis;p.y=(double(y)+.5)/g.samplesPerAxis;
        p.halfWidth=p.halfHeight=.5/g.samplesPerAxis;
    }else{
        const uint32_t l=x*g.stridePixels,t=y*g.stridePixels;
        const uint32_t r=std::min(l+g.stridePixels,g.width),b=std::min(t+g.stridePixels,g.height);
        p.x=(double(l)+r)*.5;p.y=(double(t)+b)*.5;
        p.halfWidth=(r-l)*.5;p.halfHeight=(b-t)*.5;
    }
    out=p;return true;
}

bool sampleProjectedTriangle(const ScreenGrid& g,const ScreenLocation& p,
                             const ScreenSurfaceVertex (&v)[3],VisibleSurfaceSample& out){
    if(!validGrid(g)||!locationValid(g,p))return false;
    XY xy[3];double iw[3],z[3];
    for(unsigned i=0;i<3;++i){
        if(!finite(v[i].position)||!finite(v[i].normal)||!finite(v[i].tangent)||
           !finite(v[i].uv)||!finite(v[i].clip)||v[i].clip.w<=0||
           std::abs(v[i].tangent.w)!=1||v[i].tangent.w!=v[0].tangent.w)return false;
        iw[i]=1.0/double(v[i].clip.w);
        xy[i]={(double(v[i].clip.x)*iw[i]+1)*g.width*.5,
               (1-double(v[i].clip.y)*iw[i])*g.height*.5};
        z[i]=double(v[i].clip.z)*iw[i];
    }
    const double area=edge(xy[0],xy[1],xy[2]);
    if(area==0||!std::isfinite(area))return false;
    const double sign=area>0?1:-1;
    double lambda[3],lx[3],ly[3];
    for(unsigned i=0;i<3;++i){
        const XY a=xy[(i+1)%3],b=xy[(i+2)%3];
        const double e=edge(a,b,{p.x,p.y});
        if(e*sign<0||(e==0&&!(sign>0?topLeft(a,b):topLeft(b,a))))return false;
        lambda[i]=e/area;
        lx[i]=-(b.y-a.y)/area;ly[i]=(b.x-a.x)/area;
    }
    const double depth=lambda[0]*z[0]+lambda[1]*z[1]+lambda[2]*z[2];
    if(!std::isfinite(depth)||depth>1||depth<(g.clipDepthZeroToOne?0:-1))return false;
    double q=0,qx=0,qy=0;
    for(unsigned i=0;i<3;++i){q+=lambda[i]*iw[i];qx+=lx[i]*iw[i];qy+=ly[i]*iw[i];}
    if(!(q>0)||!std::isfinite(q))return false;
    double w[3],wx[3],wy[3];
    for(unsigned i=0;i<3;++i){
        w[i]=lambda[i]*iw[i]/q;
        wx[i]=(lx[i]*iw[i]-w[i]*qx)/q;wy[i]=(ly[i]*iw[i]-w[i]*qy)/q;
    }
    VisibleSurfaceSample s;
    s.position=weighted(v[0].position,v[1].position,v[2].position,w[1],w[2]);
    s.dPositionDx=derivative(v[0].position,v[1].position,v[2].position,wx[1],wx[2]);
    s.dPositionDy=derivative(v[0].position,v[1].position,v[2].position,wy[1],wy[2]);
    s.uv={float(double(v[0].uv.x)+w[1]*(double(v[1].uv.x)-v[0].uv.x)+w[2]*(double(v[2].uv.x)-v[0].uv.x)),
          float(double(v[0].uv.y)+w[1]*(double(v[1].uv.y)-v[0].uv.y)+w[2]*(double(v[2].uv.y)-v[0].uv.y))};
    const auto tangent=[](const ScreenSurfaceVertex& a){return float3{a.tangent.x,a.tangent.y,a.tangent.z};};
    if(!unit(weighted(v[0].normal,v[1].normal,v[2].normal,w[1],w[2]),s.normal))return false;
    const auto t=weighted(tangent(v[0]),tangent(v[1]),tangent(v[2]),w[1],w[2]);
    if(!unit(t-s.normal*dot(s.normal,t),s.tangent))return false;
    s.bitangent=cross(s.normal,s.tangent)*v[0].tangent.w;
    s.depth01=g.clipDepthZeroToOne?depth:depth*.5+.5;
    if(!finite(s.position)||!finite(s.uv)||!finite(s.dPositionDx)||!finite(s.dPositionDy))return false;
    out=s;return true;
}

bool makeScreenPoint(const ScreenGrid& g,const ScreenLocation& p,
                     const VisibleSurfaceSample& s,float3 mapNormal,float height,ScreenPoint& out){
    if(!validGrid(g)||!locationValid(g,p)||!finite(s.position)||!finite(s.uv)||
       !finite(s.dPositionDx)||!finite(s.dPositionDy)||!std::isfinite(s.depth01)||
       s.depth01<0||s.depth01>1||!std::isfinite(height)||std::abs(height)>10||
       !finite(s.normal)||!finite(s.tangent)||!finite(s.bitangent)||!finite(mapNormal)||mapNormal.z<0)return false;
    const auto isUnit=[](float3 v){return std::abs(dot(v,v)-1)<1e-3f;};
    if(!isUnit(s.normal)||!isUnit(s.tangent)||!isUnit(s.bitangent)||!isUnit(mapNormal)||
       std::abs(dot(s.normal,s.tangent))>1e-3f||std::abs(dot(s.normal,s.bitangent))>1e-3f||
       std::abs(dot(s.tangent,s.bitangent))>1e-3f)return false;
    ScreenPoint next;
    next.position=s.position+s.normal*height;
    if(!unit(s.tangent*mapNormal.x+s.bitangent*mapNormal.y+s.normal*mapNormal.z,next.normal))return false;
    next.uv=s.uv;next.detail=g.detail;
    next.halfAxisX=s.dPositionDx*float(p.halfWidth);
    next.halfAxisY=s.dPositionDy*float(p.halfHeight);
    if(!finite(next.position)||!finite(next.halfAxisX)||!finite(next.halfAxisY))return false;
    out=next;return true;
}

} // namespace aiverse::render::macro

#pragma once
// CPU diagnostic only: metric chart area inside an unjittered perspective
// frustum. No geometry generation, depth readback or claim of pixel visibility.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>

namespace aiverse::render::macro {
struct EstimatePoint { double x=0,y=0,z=0; };
inline EstimatePoint operator-(EstimatePoint a,EstimatePoint b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline double estimateDot(EstimatePoint a,EstimatePoint b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline EstimatePoint estimateCross(EstimatePoint a,EstimatePoint b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline bool estimateFinite(EstimatePoint a){return std::isfinite(a.x)&&std::isfinite(a.y)&&std::isfinite(a.z);}
struct GrainEstimateTriangle {
    std::array<EstimatePoint,3> points{};
    double chartArea=0; // transformed UV area times authored tile metres squared
    double sitesPerChartM2=0;
    bool doubleSided=false;
    std::optional<std::array<double,3>> mixedSitesPerChartM2;
};
struct GrainEstimateView {
    EstimatePoint eye{},right{1,0,0},up{0,1,0},forward{0,0,-1};
    double tanX=1,tanY=1,nearMetres=.001,farMetres=100;
    int width=1,height=1;
};
struct GrainFrustumEstimate {
    bool valid=false;
    double chartAreaM2=0,worldAreaM2=0,expectedSites=0,projectedPixels=0;
    size_t clippedTriangles=0;
    std::optional<size_t> centreTriangle;
    double centreChartMetres=0; // nearest chart on the centre ray, before other geometry
};
namespace estimate_detail {
struct Vertex {
    double x,y,z,u,v; // camera-space, +Z forward; barycentric u,v
};
inline Vertex lerp(Vertex a,Vertex b,double t){
    return {a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t,a.z+(b.z-a.z)*t,
            a.u+(b.u-a.u)*t,a.v+(b.v-a.v)*t};
}
inline double plane(const Vertex& a,const GrainEstimateView& v,int p){
    switch(p){
    case 0:return a.z-v.nearMetres;
    case 1:return v.farMetres-a.z;
    case 2:return v.tanX*a.z+a.x;
    case 3:return v.tanX*a.z-a.x;
    case 4:return v.tanY*a.z+a.y;
    default:return v.tanY*a.z-a.y;
    }
}
inline bool validView(const GrainEstimateView& v){
    if(!estimateFinite(v.eye)||!estimateFinite(v.right)||!estimateFinite(v.up)||!estimateFinite(v.forward))return false;
    for(auto x:{v.tanX,v.tanY,v.nearMetres,v.farMetres})if(!std::isfinite(x)||x<=0)return false;
    if(v.farMetres<=v.nearMetres||v.width<=0||v.height<=0)return false;
    for(auto x:{v.right,v.up,v.forward})if(std::abs(estimateDot(x,x)-1.)>1e-4)return false;
    return std::abs(estimateDot(v.right,v.up))<1e-4&&std::abs(estimateDot(v.right,v.forward))<1e-4&&
        std::abs(estimateDot(v.up,v.forward))<1e-4;
}
}
inline GrainFrustumEstimate estimateGrainsInFrustum(std::span<const GrainEstimateTriangle> triangles,const GrainEstimateView& v){
    using namespace estimate_detail;
    if(!validView(v))return {};
    GrainFrustumEstimate result;result.valid=true;
    for(const auto& t:triangles){
        if(!std::isfinite(t.chartArea)||!std::isfinite(t.sitesPerChartM2)||t.chartArea<0||t.sitesPerChartM2<0)return {};
        if(t.mixedSitesPerChartM2)
            for(double rate:*t.mixedSitesPerChartM2)if(!std::isfinite(rate)||rate<0)return {};
        for(auto p:t.points)if(!estimateFinite(p))return {};
        if(t.chartArea==0)continue;
        const auto n=estimateCross(t.points[1]-t.points[0],t.points[2]-t.points[0]);
        const double worldArea=.5*std::sqrt(estimateDot(n,n));
        if(!std::isfinite(worldArea))return {};
        if(worldArea<=0||(!t.doubleSided&&estimateDot(n,v.eye-t.points[0])<=0))continue;
        // A triangle clipped by six planes has at most nine distinct corners.
        // Extra capacity also handles vertices exactly on a clipping plane.
        std::array<Vertex,16> a{},b{};size_t count=3;
        for(size_t i=0;i<3;++i){
            const auto d=t.points[i]-v.eye;
            a[i]={estimateDot(d,v.right),estimateDot(d,v.up),estimateDot(d,v.forward),double(i==1),double(i==2)};
        }
        for(int p=0;p<6&&count>=3;++p){
            size_t next=0;auto prev=a[count-1];double dp=plane(prev,v,p);
            for(size_t i=0;i<count;++i){
                const auto cur=a[i];const double dc=plane(cur,v,p);
                if(!std::isfinite(dp)||!std::isfinite(dc))return {};
                if((dp<0)!=(dc<0)){
                    if(next==b.size())return {};
                    b[next++]=lerp(prev,cur,std::clamp(dp/(dp-dc),0.,1.));
                }
                if(dc>=0){if(next==b.size())return {};b[next++]=cur;}
                prev=cur;dp=dc;
            }
            a.swap(b);count=next;
        }
        if(count<3)continue;
        double uvSum=0,screenSum=0;
        bool positiveEdge=false,negativeEdge=false;
        for(size_t i=0;i<count;++i){
            const auto& p=a[i];const auto& q=a[(i+1)%count];
            // Barycentric reference triangle has area 1/2; the shoelace
            // sum is therefore the exact area fraction after clipping.
            uvSum+=p.u*q.v-q.u*p.v;
            if(p.z<=0||q.z<=0)return {};
            const double left=p.x*q.y,right=q.x*p.y;
            const double cross=left-right;
            const double edge=cross/(p.z*q.z*v.tanX*v.tanY);
            // Rays on a shared edge may differ by one fused rounding.
            const double epsilon=4*std::numeric_limits<double>::epsilon()*(std::abs(left)+std::abs(right));
            screenSum+=edge;
            positiveEdge|=cross>epsilon;
            negativeEdge|=cross< -epsilon;
        }
        const double fraction=std::clamp(std::abs(uvSum),0.,1.);
        if(fraction<=0)continue;
        // A convex projected polygon covers the origin when its oriented
        // edges all have the same sign. Intersect the actual triangle plane.
        if(positiveEdge!=negativeEdge){
            const double denom=estimateDot(n,v.forward);
            if(denom!=0){
                const double depth=estimateDot(n,t.points[0]-v.eye)/denom;
                if(depth>=v.nearMetres&&depth<=v.farMetres&&
                   (result.centreChartMetres==0||depth<result.centreChartMetres)){
                    result.centreChartMetres=depth;
                    result.centreTriangle=size_t(&t-triangles.data());
                }
            }
        }
        const double area=t.chartArea*fraction;
        result.chartAreaM2+=area;result.worldAreaM2+=worldArea*fraction;
        if(t.mixedSitesPerChartM2){
            const auto& rates=*t.mixedSitesPerChartM2;
            const auto rate=[&](const Vertex& p){
                return std::max(0.,rates[0]*(1.-p.u-p.v)+rates[1]*p.u+rates[2]*p.v);
            };
            // Coverage is affine in the source chart; the exact mean over a
            // clipped fan triangle is the arithmetic mean of its corner rates.
            const double first=rate(a[0]);
            for(size_t i=1;i+1<count;++i){
                const auto& b=a[i];const auto& c=a[i+1];
                const double uvAreaFraction=std::abs((b.u-a[0].u)*(c.v-a[0].v)-
                                                      (b.v-a[0].v)*(c.u-a[0].u));
                result.expectedSites+=t.chartArea*uvAreaFraction*(first+rate(b)+rate(c))/3.;
            }
        }else result.expectedSites+=area*t.sitesPerChartM2;
        // NDC square has area 4; sum projected triangle footprints. This is
        // not unique covered pixels (overlapping triangles can double count).
        result.projectedPixels+=std::abs(screenSum)*.125*double(v.width)*double(v.height);
        ++result.clippedTriangles;
    }
    if(!std::isfinite(result.expectedSites)||!std::isfinite(result.worldAreaM2)||
       !std::isfinite(result.chartAreaM2)||!std::isfinite(result.projectedPixels))return {};
    return result;
}
}

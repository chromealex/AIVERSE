#pragma once
#include "engine/fledge/Delaunay.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace nemi::spatial {

// Exact 2D Delaunay triangulation and Voronoi cells (SPATIUM stage 45) of
// integer points with |coordinate| <= kDelaunayCoordLimit. Bowyer-Watson
// insertion in Morton order with a visibility walk; orientation and incircle
// signs are exact (engine/fledge/delaunay.fdg, exact.fdg; incircle
// as orient3d of points lifted to the paraboloid). The enclosing triangle has
// vertices at 2^100, far outside every circumcircle an integer triangle can
// have, so dropping it leaves exactly the Delaunay triangulation of the
// input. Cocircular inputs get one valid triangulation (no flips on ties).
// Duplicates are skipped (the first index is kept).
//
// delaunayFanReference: the per-point formulation the GPU twin runs
// (GpuDelaunay2.h): from each point, walk its Delaunay fan from the nearest
// neighbour with exact 64-bit predicates (|coordinate| <= kGpuDelaunayCoordLimit).
// Equal to the triangulation for points in general position; a repeated
// point is represented by its first copy.
// For float sites and approximate Voronoi on a grid see JumpFlood.h; the
// nemilib `delaunay` is the floating-point variant kept for its callers.
inline constexpr int32_t kDelaunayCoordLimit=1<<20;
inline constexpr int32_t kGpuDelaunayCoordLimit=1<<13;
using DelaunayPoint=std::array<int32_t,2>;
using DelaunayTriangle=std::array<uint32_t,3>;   // CCW, smallest index first

class Delaunay2 {
    std::vector<DelaunayPoint> p_;
    std::vector<DelaunayTriangle> triangles_;
public:
    void build(std::span<const DelaunayPoint> points){
        p_.assign(points.begin(),points.end());triangles_.clear();
        std::vector<fledge::PlaneDot> dots;dots.reserve(p_.size());
        for(const auto& q:p_){
            if(q[0]<-kDelaunayCoordLimit||q[0]>kDelaunayCoordLimit||q[1]<-kDelaunayCoordLimit||q[1]>kDelaunayCoordLimit)
                throw std::invalid_argument("delaunay coordinate limit");
            dots.push_back({q[0],q[1]});
        }
        for(const auto& t:fledge::triangulatePlane(dots))triangles_.push_back({t.a,t.b,t.c});
    }
    // Triangles over input points: CCW, rotated so the smallest index is first, sorted.
    const std::vector<DelaunayTriangle>& triangles()const{return triangles_;}
    // Sorted Delaunay neighbours of every input point.
    std::vector<std::vector<uint32_t>> neighbors()const{
        std::vector<std::vector<uint32_t>> nb(p_.size());
        for(const auto& t:triangles_)for(int i=0;i<3;++i){nb[t[size_t(i)]].push_back(t[size_t((i+1)%3)]);nb[t[size_t(i)]].push_back(t[size_t((i+2)%3)]);}
        for(auto& v:nb){std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());}
        return nb;
    }
    // Voronoi cell of every input point clipped to [lo, hi] (CCW polygon, double).
    std::vector<std::vector<std::array<double,2>>> voronoiCells(std::array<double,2> lo,std::array<double,2> hi)const{
        const auto nb=neighbors();
        std::vector<std::vector<std::array<double,2>>> cells(p_.size());
        for(uint32_t i=0;i<p_.size();++i){
            std::vector<std::array<double,2>> poly{{lo[0],lo[1]},{hi[0],lo[1]},{hi[0],hi[1]},{lo[0],hi[1]}};
            for(uint32_t j:nb[i]){
                if(p_[j]==p_[i])continue;
                // keep x with (x - m).(pj - pi) <= 0, m the midpoint
                const double nx=double(p_[j][0])-p_[i][0],ny=double(p_[j][1])-p_[i][1];
                const double c=nx*(double(p_[i][0])+p_[j][0])*0.5+ny*(double(p_[i][1])+p_[j][1])*0.5;
                std::vector<std::array<double,2>> next;
                for(size_t k=0;k<poly.size();++k){
                    const auto& a=poly[k];const auto& b=poly[(k+1)%poly.size()];
                    const double da=nx*a[0]+ny*a[1]-c,db=nx*b[0]+ny*b[1]-c;
                    if(da<=0)next.push_back(a);
                    if((da<=0)!=(db<=0)){const double t=da/(da-db);next.push_back({a[0]+(b[0]-a[0])*t,a[1]+(b[1]-a[1])*t});}
                }
                poly.swap(next);
                if(poly.empty())break;
            }
            cells[i]=std::move(poly);
        }
        return cells;
    }
};

namespace delaunay_detail {
inline int64_t orient(const DelaunayPoint& a,const DelaunayPoint& b,const DelaunayPoint& c){
    return (int64_t(b[0])-a[0])*(int64_t(c[1])-a[1])-(int64_t(b[1])-a[1])*(int64_t(c[0])-a[0]);
}
inline int64_t incircle(const DelaunayPoint& a,const DelaunayPoint& b,const DelaunayPoint& c,const DelaunayPoint& d){
    const int64_t ax=int64_t(a[0])-d[0],ay=int64_t(a[1])-d[1],bx=int64_t(b[0])-d[0],by=int64_t(b[1])-d[1],cx=int64_t(c[0])-d[0],cy=int64_t(c[1])-d[1];
    const int64_t al=ax*ax+ay*ay,bl=bx*bx+by*by,cl=cx*cx+cy*cy;
    return al*(bx*cy-by*cx)-bl*(ax*cy-ay*cx)+cl*(ax*by-ay*bx);
}
} // namespace delaunay_detail
// Per-point fan walk (the GPU formulation). Returns the triangles whose
// smallest index is the walking point, CCW, sorted.
inline std::vector<DelaunayTriangle> delaunayFanReference(std::span<const DelaunayPoint> pts,uint32_t maxFan=64){
    using namespace delaunay_detail;
    std::vector<DelaunayTriangle> out;
    const uint32_t n=uint32_t(pts.size());
    for(uint32_t i=0;i<n;++i){
        uint32_t j0=~0u;int64_t best=0;bool shadowed=false;
        for(uint32_t m=0;m<n;++m){
            if(m==i)continue;
            if(pts[m]==pts[i]){shadowed|=m<i;continue;}
            const int64_t dx=int64_t(pts[m][0])-pts[i][0],dy=int64_t(pts[m][1])-pts[i][1],d=dx*dx+dy*dy;
            if(j0==~0u||d<best){best=d;j0=m;}
        }
        if(j0==~0u||shadowed)continue;   // a duplicate defers to its first copy (as Delaunay2 does)
        auto emit=[&](uint32_t a,uint32_t b,uint32_t c){if(a<b&&a<c)out.push_back({a,b,c});};
        uint32_t cur=j0;bool closed=false;
        for(uint32_t s=0;s<maxFan;++s){   // counter-clockwise
            uint32_t k=~0u;
            for(uint32_t m=0;m<n;++m){
                if(m==i||m==cur||orient(pts[i],pts[cur],pts[m])<=0)continue;
                if(k==~0u||incircle(pts[i],pts[cur],pts[k],pts[m])>0)k=m;
            }
            if(k==~0u)break;
            emit(i,cur,k);cur=k;
            if(cur==j0){closed=true;break;}
        }
        if(closed)continue;
        cur=j0;
        for(uint32_t s=0;s<maxFan;++s){   // clockwise, from the nearest neighbour to the hull
            uint32_t k=~0u;
            for(uint32_t m=0;m<n;++m){
                if(m==i||m==cur||orient(pts[i],pts[cur],pts[m])>=0)continue;
                if(k==~0u||incircle(pts[i],pts[k],pts[cur],pts[m])>0)k=m;
            }
            if(k==~0u)break;
            emit(i,k,cur);cur=k;
        }
    }
    for(auto& d:out)while(d[0]>d[1]||d[0]>d[2])d={d[1],d[2],d[0]};
    std::sort(out.begin(),out.end());
    out.erase(std::unique(out.begin(),out.end()),out.end());
    return out;
}

} // namespace nemi::spatial

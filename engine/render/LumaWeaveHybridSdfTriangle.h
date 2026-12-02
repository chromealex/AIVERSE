#pragma once
#include <cmath>
#include <algorithm>
#include <limits>
namespace aiverse::render::hybrid {
struct SdfVec3 {
 double x{},y{},z{};
 SdfVec3 operator+(SdfVec3 b)const{return {x+b.x,y+b.y,z+b.z};}
 SdfVec3 operator-(SdfVec3 b)const{return {x-b.x,y-b.y,z-b.z};}
 SdfVec3 operator*(double s)const{return {x*s,y*s,z*s};}
 bool finite()const{return std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z);}
};
inline double sdfDot(SdfVec3 a,SdfVec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline SdfVec3 sdfCross(SdfVec3 a,SdfVec3 b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
struct SdfTriangle{SdfVec3 a,b,c;};
inline double sdfSegmentDistance2(SdfVec3 p,SdfVec3 a,SdfVec3 b){
 auto d=b-a;double len=sdfDot(d,d);
 double t=len>0?std::clamp(sdfDot(p-a,d)/len,0.0,1.0):0.0;
 auto q=p-(a+d*t);return sdfDot(q,q);
}
// Inputs are region-local metric coordinates, not absolute planetary positions.
// Degenerate triangles reduce to segments; no winding or sign assumption.
inline double sdfTriangleDistance2(SdfVec3 p,const SdfTriangle& t){
 if(!p.finite()||!t.a.finite()||!t.b.finite()||!t.c.finite())return std::numeric_limits<double>::quiet_NaN();
 auto ab=t.b-t.a,ac=t.c-t.a,ap=p-t.a;
 auto n=sdfCross(ab,ac);double nn=sdfDot(n,n);
 double best=std::min({sdfSegmentDistance2(p,t.a,t.b),sdfSegmentDistance2(p,t.b,t.c),sdfSegmentDistance2(p,t.c,t.a)});
 if(nn>0&&std::isfinite(nn)){
  double plane=sdfDot(ap,n);
  auto q=ap-n*(plane/nn);
  double u=sdfDot(sdfCross(q,ac),n)/nn;
  double v=sdfDot(sdfCross(ab,q),n)/nn;
  if(u>=0&&v>=0&&u+v<=1)best=std::min(best,plane*plane/nn);
 }
 return best;
}
inline double sdfTriangleDistance(SdfVec3 p,const SdfTriangle& t){return std::sqrt(sdfTriangleDistance2(p,t));}
}

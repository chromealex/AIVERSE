#pragma once
#include "LumaWeaveSdfInvalidation.h"
namespace aiverse::render::hybrid {
struct SdfTriangle { SdfPosition a,b,c; };
inline SdfPosition sdfSub(SdfPosition a,SdfPosition b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
inline SdfPosition sdfScale(SdfPosition a,double s){return {a.x*s,a.y*s,a.z*s};}
inline double sdfDot(SdfPosition a,SdfPosition b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline double sdfLength(SdfPosition a){return std::hypot(a.x,a.y,a.z);}
inline double sdfSegmentDistance(SdfPosition p,SdfPosition a,SdfPosition b){
 auto e=sdfSub(b,a),q=sdfSub(p,a);double n=sdfDot(e,e);
 return sdfLength(sdfSub(q,sdfScale(e,n>0?std::clamp(sdfDot(q,e)/n,0.0,1.0):0.0)));
}
inline double sdfTriangleDistance(SdfPosition p,const SdfTriangle& t){
 auto u=sdfSub(t.b,t.a),v=sdfSub(t.c,t.a),q=sdfSub(p,t.a);
 double uu=sdfDot(u,u),uv=sdfDot(u,v),vv=sdfDot(v,v),qu=sdfDot(q,u),qv=sdfDot(q,v);
 double det=uu*vv-uv*uv;
 double d=std::min({sdfSegmentDistance(p,t.a,t.b),sdfSegmentDistance(p,t.b,t.c),sdfSegmentDistance(p,t.c,t.a)});
 if(det>0){
  double a=(qu*vv-qv*uv)/det,b=(qv*uu-qu*uv)/det;
  if(a>=0&&b>=0&&a+b<=1)d=std::min(d,sdfLength(sdfSub(sdfSub(q,sdfScale(u,a)),sdfScale(v,b))));
 }
 return d;
}
// Reference unsigned surface distance; no inside/outside claim for open meshes.
// Geometry must be a complete immutable snapshot within the truncation radius.
inline bool generateSdfBrick(const SdfGrid& grid,const SdfJob& job,
 const std::vector<SdfTriangle>& triangles,double truncation,SdfBrick& output){
 if(grid.world!=job.key.world||!job.geometryRevision||job.key.level>=16||
 !std::isfinite(truncation)||truncation<=0||truncation>std::numeric_limits<float>::max()||
 !std::isfinite(grid.baseVoxel)||grid.baseVoxel<=0)return false;
 double v=std::ldexp(grid.baseVoxel,int(job.key.level));
 if(!std::isfinite(v))return false;
 for(const auto& t:triangles)for(auto p:{t.a,t.b,t.c})
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return false;
 SdfBrick next;next.revision=job.geometryRevision;
 for(int z=0;z<8;++z)for(int y=0;y<8;++y)for(int x=0;x<8;++x){
  SdfPosition p{grid.origin.x+(double(job.key.x)*8+x+.5)*v,
   grid.origin.y+(double(job.key.y)*8+y+.5)*v,
   grid.origin.z+(double(job.key.z)*8+z+.5)*v};
  if(!std::isfinite(p.x)||!std::isfinite(p.y)||!std::isfinite(p.z))return false;
  double d=truncation;
  for(const auto& t:triangles){double a=sdfTriangleDistance(p,t);if(!std::isfinite(a))return false;d=std::min(d,a);}
  next.distance[x+8*(y+8*z)]=float(d);
 }
 output=next;return true;
}
}

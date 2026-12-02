#pragma once
#include "LumaWeaveHybridSurfaceMaterials.h"
#include <array>
#include <vector>
#include <cmath>
#include <optional>
#include <cstdint>
namespace aiverse::render::hybrid {
using HybridAttributionVec=std::array<double,3>;
struct HybridAttributionTriangle {
 HybridAttributionVec p[3];
 std::array<double,2> uv[3];
 uint64_t entity,generation,revision,materialGeneration,materialRevision;
 uint32_t material,primitive;
};
struct HybridAttributedSurface {
 double distance,u,v;
 uint64_t entity,generation,revision;
 uint32_t primitive;
 HybridSurfaceMaterialQuery material{};
};
inline HybridAttributionVec attributionSub(HybridAttributionVec a,HybridAttributionVec b){
 return {a[0]-b[0],a[1]-b[1],a[2]-b[2]};
}
inline HybridAttributionVec attributionCross(HybridAttributionVec a,HybridAttributionVec b){
 return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
inline double attributionDot(HybridAttributionVec a,HybridAttributionVec b){
 return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
inline std::optional<HybridAttributedSurface> attributeHybridSurface(
 const std::vector<HybridAttributionTriangle>& triangles,HybridAttributionVec origin,
 HybridAttributionVec direction,double maxDistance,double tolerance,uint64_t budget,bool complete){
 if(!complete||triangles.size()>budget||!std::isfinite(maxDistance)||maxDistance<=0||
 !std::isfinite(tolerance)||tolerance<=0)return {};
 for(double x:origin)if(!std::isfinite(x))return {};
 double len=std::sqrt(attributionDot(direction,direction));
 if(!std::isfinite(len)||len<=0)return {};
 for(double& x:direction)x/=len;
 std::optional<HybridAttributedSurface> best;
 double second=maxDistance+tolerance;
 for(const auto& t:triangles){
  for(const auto& p:t.p)for(double x:p)if(!std::isfinite(x))return {};
  auto a=attributionSub(t.p[1],t.p[0]),b=attributionSub(t.p[2],t.p[0]);
  auto h=attributionCross(direction,b);
  double det=attributionDot(a,h);
  if(!std::isfinite(det))return {};
  if(det==0)continue;
  auto s=attributionSub(origin,t.p[0]);double u=attributionDot(s,h)/det;
  auto q=attributionCross(s,a);double v=attributionDot(direction,q)/det,d=attributionDot(b,q)/det;
  if(!std::isfinite(u)||!std::isfinite(v)||!std::isfinite(d))return {};
  if(u<0||v<0||u+v>1||d<=0||d>maxDistance)continue;
  if(best&&d>=best->distance){second=std::min(second,d);continue;}
  if(best)second=best->distance;
  if(!t.entity||!t.generation||!t.revision||!t.materialGeneration||!t.materialRevision)return {};
  HybridAttributedSurface hit{};hit.distance=d;hit.entity=t.entity;hit.generation=t.generation;hit.revision=t.revision;hit.primitive=t.primitive;
  hit.u=(1-u-v)*t.uv[0][0]+u*t.uv[1][0]+v*t.uv[2][0];
  hit.v=(1-u-v)*t.uv[0][1]+u*t.uv[1][1]+v*t.uv[2][1];
  if(!std::isfinite(hit.u)||!std::isfinite(hit.v))return {};
  hit.material.address[0]=t.material;
  hit.material.identity[0]=uint32_t(t.materialGeneration);hit.material.identity[1]=uint32_t(t.materialGeneration>>32);
  hit.material.identity[2]=uint32_t(t.materialRevision);hit.material.identity[3]=uint32_t(t.materialRevision>>32);
  best=hit;
 }
 if(!best||second-best->distance<=tolerance)return {};
 // Numerical reference only: caller must independently certify nearest hit
 // before setting material.address[1] to one.
 return best;
}
}

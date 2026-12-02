#pragma once
#include "LumaWeaveDdgiDirectLighting.h"
#include "LumaWeaveLights.h"
#include "GiChunkedGeometry.h"
namespace aiverse::render::hybrid {
template<class PointTransform,class DirectionTransform>
bool adaptDdgiLumaLights(const LumaWeaveRegistry& registry,PointTransform&& point,
 DirectionTransform&& direction,uint64_t maxLights,std::vector<DdgiSpatialLight>& out){
 std::vector<DdgiSpatialLight> next;
 for(const auto& l:registry.lights()){
  if(!l.contributesToGi)continue;
  if(next.size()>=maxLights||!lumaValidLight(l))return false;
  DdgiSpatialLight s{};
  switch(l.kind){
   case LumaLightKind::Point:s.kind=DdgiLightKind::Point;break;
   case LumaLightKind::Spot:s.kind=DdgiLightKind::Spot;break;
   case LumaLightKind::Sphere:s.kind=DdgiLightKind::Sphere;break;
   case LumaLightKind::Tube:s.kind=DdgiLightKind::Tube;break;
   default:return false;
  }
  s.position=point(l.position);s.direction=direction(l.direction);
  s.color={l.color.x,l.color.y,l.color.z};s.intensity=l.intensity;s.range=l.radius;
  s.radius=l.sourceRadius;s.halfLength=l.halfLength;s.cosInner=l.cosInner;s.cosOuter=l.cosOuter;
  // Preserve hard-edged cones using a narrow transition.
  if(s.kind==DdgiLightKind::Spot&&s.cosInner==s.cosOuter){
   s.cosOuter=std::max(-1.0,s.cosInner-1e-5);s.cosInner=std::min(1.0,s.cosOuter+1e-5);
  }
  for(int k=0;k<3;++k)if(!std::isfinite(s.position[k])||!std::isfinite(s.direction[k]))return false;
  next.push_back(s);
 }
 out.swap(next);return true;
}
// Reference visibility for rigid grid/world transforms and immutable geometry.
// Treats all admitted lights as shadow casting (conservative approximation).
template<class PointTransform,class DirectionTransform>
double ddgiGeometryVisibility(const GiChunkedGeometrySnapshot& geometry,
 const std::array<double,3>& p,const std::array<double,3>& n,const std::array<double,3>& dir,
 double distance,double bias,PointTransform&& point,DirectionTransform&& direction){
 if(!std::isfinite(distance)||!std::isfinite(bias)||bias<=0||distance<=0)return -1;
 if(distance<=2*bias)return 1;
 std::array<double,3> start{};
 for(int k=0;k<3;++k)start[k]=p[k]+n[k]*bias;
 float3 origin=point(start),ray=direction(dir);
 float limit=float(distance-bias);
 for(float x:{origin.x,origin.y,origin.z,ray.x,ray.y,ray.z,limit})if(!std::isfinite(x))return -1;
 if(std::abs(dot(ray,ray)-1.0f)>0.01f)return -1;
 float hit=geometry.distance(origin,ray,limit);
 if(!std::isfinite(hit)||hit<0)return -1;
 return hit<limit?0.0:1.0;
}
}

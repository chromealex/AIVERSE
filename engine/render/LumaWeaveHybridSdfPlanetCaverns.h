#pragma once
#include "LumaWeaveHybridSdfCubeSphere.h"
#include "LumaWeaveHybridSdfTunnel.h"
namespace aiverse::render::hybrid {
struct SdfPlanetTunnelPoint {SdfCubeCoord direction;double radius;};
inline bool appendSdfPlanetTunnel(SdfVolumeSnapshot& snapshot,const SdfPlanetFrame& frame,
 SdfVec3 center,const std::vector<SdfPlanetTunnelPoint>& path,double tunnelRadius,double error,
 uint64_t firstEntity,uint64_t generation,uint64_t revision,size_t budget){
 if(!center.finite()||path.size()<2||path.size()-1>budget||
 snapshot.ordered.size()>budget-(path.size()-1))return false;
 std::vector<SdfVec3> local;local.reserve(path.size());
 for(const auto& p:path){
  if(!std::isfinite(p.radius)||p.radius<=0||std::abs(p.direction.u)>1||std::abs(p.direction.v)>1)return false;
  auto d=sdfCubeDirection(p.direction.face,p.direction.u,p.direction.v);
  if(!d)return false;
  // Subtract anchor before adding radial vector to avoid unnecessary world translation.
  auto q=(center-frame.origin)+*d*p.radius;
  auto dot=[&](SdfVec3 a){return q.x*a.x+q.y*a.y+q.z*a.z;};
  SdfVec3 v{dot(frame.right),dot(frame.up),dot(frame.forward)};
  if(!v.finite())return false;
  local.push_back(v);
 }
 return appendSdfTunnel(snapshot,local,tunnelRadius,error,firstEntity,generation,revision,budget);
}
inline bool appendSdfPlanetShaft(SdfVolumeSnapshot& snapshot,const SdfPlanetFrame& frame,
 SdfVec3 center,SdfCubeCoord direction,double topRadius,double bottomRadius,double shaftRadius,
 double error,uint64_t entity,uint64_t generation,uint64_t revision,size_t budget){
 if(!(topRadius>bottomRadius&&bottomRadius>0))return false;
 return appendSdfPlanetTunnel(snapshot,frame,center,{{direction,topRadius},{direction,bottomRadius}},
 shaftRadius,error,entity,generation,revision,budget);
}
// Host routes the same ordered world-space edits to every affected region.
// Frame must be orthonormal; error includes coordinate conversion and any
// curved-path approximation. Segments are Cartesian chords, not geodesics.
}

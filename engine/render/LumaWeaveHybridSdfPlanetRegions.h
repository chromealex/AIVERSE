#pragma once
#include "LumaWeaveHybridSdfCubeSphere.h"
namespace aiverse::render::hybrid {
struct SdfPlanetRegion {
 uint64_t planet{};
 SdfCubeFace face{};
 uint32_t level{},x{},y{};
 bool valid()const{
  return planet&&uint32_t(face)<6&&level<=28&&x<(1u<<level)&&y<(1u<<level);
 }
 // Unique within planet, including level and face.
 uint64_t regionId()const{
  if(!valid())return 0;
  return (uint64_t(level+1)<<59)|(uint64_t(face)<<56)|(uint64_t(x)<<28)|y;
 }
};
inline std::optional<SdfPlanetRegion> sdfPlanetRegionAt(uint64_t planet,uint32_t level,SdfVec3 direction){
 if(!planet||level>28)return std::nullopt;
 auto c=sdfCubeProject(direction);if(!c)return std::nullopt;
 uint32_t n=1u<<level;
 auto index=[&](double v){return uint32_t(std::clamp(std::floor((v+1)*0.5*n),0.0,double(n-1)));};
 return SdfPlanetRegion{planet,c->face,level,index(c->u),index(c->v)};
}
// Cardinal neighbor only. Diagonal corner coverage requires explicit
// conservative spatial overlap, not just remapping a tile center.
inline std::optional<SdfPlanetRegion> sdfPlanetNeighbor(SdfPlanetRegion r,int dx,int dy){
 if(!r.valid()||!((dx==0&&(dy==1||dy==-1))||(dy==0&&(dx==1||dx==-1))))return std::nullopt;
 double n=double(1u<<r.level);
 auto d=sdfCubeDirection(r.face,2*(double(r.x)+0.5+dx)/n-1,2*(double(r.y)+0.5+dy)/n-1);
 return d?sdfPlanetRegionAt(r.planet,r.level,*d):std::nullopt;
}
// Ghost sample in extended UV; canonical direction shared across faces.
// Host must sample one authoritative continuous radial height source.
inline std::optional<SdfVec3> sdfPlanetGhostDirection(SdfPlanetRegion r,double u,double v){
 if(!r.valid()||!std::isfinite(u)||!std::isfinite(v))return std::nullopt;
 double n=double(1u<<r.level);
 return sdfCubeDirection(r.face,2*(r.x+u)/n-1,2*(r.y+v)/n-1);
}
}

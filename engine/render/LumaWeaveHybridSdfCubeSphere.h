#pragma once
#include "LumaWeaveHybridSdfPlanetTerrain.h"
namespace aiverse::render::hybrid {
enum class SdfCubeFace:uint8_t {PosX,NegX,PosY,NegY,PosZ,NegZ};
struct SdfCubeCoord {SdfCubeFace face;double u,v;};
inline std::optional<SdfVec3> sdfCubeDirection(SdfCubeFace face,double u,double v){
 if(!std::isfinite(u)||!std::isfinite(v))return std::nullopt;
 SdfVec3 p;
 switch(face){
 case SdfCubeFace::PosX:p={1,v,-u};break;
 case SdfCubeFace::NegX:p={-1,v,u};break;
 case SdfCubeFace::PosY:p={u,1,-v};break;
 case SdfCubeFace::NegY:p={u,-1,v};break;
 case SdfCubeFace::PosZ:p={u,v,1};break;
 case SdfCubeFace::NegZ:p={-u,v,-1};break;
 default:return std::nullopt;
 }
 double n=std::hypot(p.x,p.y,p.z);if(!std::isfinite(n)||n<=0)return std::nullopt;
 return p*(1/n);
}
inline std::optional<SdfCubeCoord> sdfCubeProject(SdfVec3 p){
 if(!p.finite())return std::nullopt;
 double x=std::abs(p.x),y=std::abs(p.y),z=std::abs(p.z);
 if(std::max({x,y,z})==0)return std::nullopt;
 if(x>=y&&x>=z)return p.x>=0?SdfCubeCoord{SdfCubeFace::PosX,-p.z/x,p.y/x}:SdfCubeCoord{SdfCubeFace::NegX,p.z/x,p.y/x};
 if(y>=z)return p.y>=0?SdfCubeCoord{SdfCubeFace::PosY,p.x/y,-p.z/y}:SdfCubeCoord{SdfCubeFace::NegY,p.x/y,p.z/y};
 return p.z>=0?SdfCubeCoord{SdfCubeFace::PosZ,p.x/z,p.y/z}:SdfCubeCoord{SdfCubeFace::NegZ,-p.x/z,p.y/z};
}
// Extended face UV maps across seams using the same canonical tie rule.
inline std::optional<SdfCubeCoord> sdfCubeRemap(SdfCubeFace face,double u,double v){
 auto d=sdfCubeDirection(face,u,v);return d?sdfCubeProject(*d):std::nullopt;
}
struct SdfPlanetFrame {
 SdfVec3 origin,right,up,forward;
 SdfVec3 local(SdfVec3 p)const{
  auto d=p-origin;
  auto dot=[](SdfVec3 a,SdfVec3 b){return a.x*b.x+a.y*b.y+a.z*b.z;};
  return {dot(d,right),dot(d,up),dot(d,forward)};
 }
 SdfVec3 world(SdfVec3 p)const{return origin+right*p.x+up*p.y+forward*p.z;}
};
inline std::optional<SdfPlanetFrame> sdfPlanetFrame(SdfVec3 center,double radius,SdfCubeCoord c){
 if(!center.finite()||!std::isfinite(radius)||radius<=0||std::abs(c.u)>1||std::abs(c.v)>1)return std::nullopt;
 auto up=sdfCubeDirection(c.face,c.u,c.v);if(!up)return std::nullopt;
 auto cross=[](SdfVec3 a,SdfVec3 b){return SdfVec3{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};};
 auto right=cross(*up,std::abs(up->y)<0.9?SdfVec3{0,1,0}:SdfVec3{1,0,0});
 right=right*(1/std::hypot(right.x,right.y,right.z));
 auto origin=center+*up*radius;if(!origin.finite())return std::nullopt;
 return SdfPlanetFrame{origin,right,*up,cross(right,*up)};
}
}

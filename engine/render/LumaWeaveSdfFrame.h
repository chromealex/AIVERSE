#pragma once
#include "LumaWeaveSdfGeneration.h"
namespace aiverse::render::hybrid {
inline SdfPosition sdfAdd(SdfPosition a,SdfPosition b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
inline SdfPosition sdfCross(SdfPosition a,SdfPosition b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline bool sdfFinitePosition(SdfPosition p){return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z);}
struct SdfFrame {
 // Unique stable grid identity, not a camera ID. Distinct planetary patches
 // must have distinct identities in SparseSdfWorld.
 uint64_t gridId{};
 SdfPosition anchor{},x{1,0,0},y{0,1,0},z{0,0,1};
 SdfPosition toLocal(SdfPosition absolute)const{
  auto d=sdfSub(absolute,anchor);return {sdfDot(d,x),sdfDot(d,y),sdfDot(d,z)};
 }
 SdfPosition toAbsolute(SdfPosition local)const{
  return sdfAdd(anchor,sdfAdd(sdfScale(x,local.x),sdfAdd(sdfScale(y,local.y),sdfScale(z,local.z))));
 }
 SdfPosition fromFloatingOrigin(SdfPosition relative,SdfPosition origin)const{
  auto d=sdfAdd(sdfSub(origin,anchor),relative);
  return {sdfDot(d,x),sdfDot(d,y),sdfDot(d,z)};
 }
 SdfGrid grid(double voxel)const{return {gridId,{},voxel};}
};
inline std::optional<SdfFrame> makePlanetarySdfFrame(uint64_t gridId,SdfPosition center,SdfPosition anchor){
 if(!gridId||!sdfFinitePosition(center)||!sdfFinitePosition(anchor))return std::nullopt;
 auto radial=sdfSub(anchor,center);double n=sdfLength(radial);
 if(!std::isfinite(n)||n<=0)return std::nullopt;
 auto up=sdfScale(radial,1/n);
 SdfPosition ref=std::abs(up.y)<0.9?SdfPosition{0,1,0}:SdfPosition{1,0,0};
 auto east=sdfCross(ref,up);double e=sdfLength(east);
 if(!std::isfinite(e)||e<=0)return std::nullopt;
 east=sdfScale(east,1/e);
 return SdfFrame{gridId,anchor,east,up,sdfCross(east,up)};
}
inline SdfTriangle sdfLocalTriangle(const SdfFrame& frame,const SdfTriangle& t){
 return {frame.toLocal(t.a),frame.toLocal(t.b),frame.toLocal(t.c)};
}
}

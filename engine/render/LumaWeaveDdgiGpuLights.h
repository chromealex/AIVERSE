#pragma once
#include "LumaWeaveDdgiLumaAdapter.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiGpuLight {
 float positionRange[4]{},directionHalfLength[4]{},colorIntensity[4]{},shape[4]{};
 uint32_t flags[4]{}; // kind, casts shadows
};
static_assert(sizeof(DdgiGpuLight)==80);
template<class Point,class Direction>
bool packDdgiGpuLights(const LumaWeaveRegistry& registry,Point&& point,Direction&& direction,uint64_t budget,std::vector<DdgiGpuLight>& out){
 std::vector<DdgiGpuLight> next;
 for(const auto& l:registry.lights()){
  if(!l.contributesToGi)continue;
  if(!lumaValidLight(l)||next.size()>=budget/sizeof(DdgiGpuLight))return false;
  auto p=point(l.position),d=direction(l.direction);DdgiGpuLight g{};
  for(int k=0;k<3;++k){g.positionRange[k]=float(p[k]);g.directionHalfLength[k]=float(d[k]);if(!std::isfinite(g.positionRange[k])||!std::isfinite(g.directionHalfLength[k]))return false;}
  g.positionRange[3]=l.radius;g.directionHalfLength[3]=l.halfLength;
  g.colorIntensity[0]=l.color.x;g.colorIntensity[1]=l.color.y;g.colorIntensity[2]=l.color.z;g.colorIntensity[3]=l.intensity;
  g.shape[0]=l.sourceRadius;g.shape[1]=l.cosInner;g.shape[2]=l.cosOuter;
  g.flags[0]=uint32_t(l.kind);g.flags[1]=l.castsShadows?1u:0u;next.push_back(g);
 }
 out.swap(next);return true;
}
}

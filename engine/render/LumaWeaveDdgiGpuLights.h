#pragma once
#include "LumaWeaveDdgiLumaAdapter.h"
namespace aiverse::render::hybrid {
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
// One candidate per surfel/light pair. Caller tiles candidate batches.
// Shadow ray direction.w carries per-ray maximum distance, not a global range.
inline std::string ddgiGpuLightCandidateSource(bool metal){
 return std::string(metal?R"S(
#define V3 float3
#define V4 float4
#define U4 uint4
#define FN static
)S":R"S(
#define V3 vec3
#define V4 vec4
#define U4 uvec4
#define FN
)S")+R"S(
struct DdgiLight {V4 positionRange,directionHalfLength,colorIntensity,shape;U4 flags;};
struct DdgiLightCandidate {V4 origin,direction,irradiance;};
FN DdgiLightCandidate ddgiLightCandidate(V3 p,V3 n,DdgiLight l,float bias){
 DdgiLightCandidate c;c.origin=V4(0.0);c.direction=V4(0.0);c.irradiance=V4(0.0);
 V3 target=l.positionRange.xyz;
 if(l.flags.x==3u)target+=l.directionHalfLength.xyz*clamp(dot(p-target,l.directionHalfLength.xyz),-l.directionHalfLength.w,l.directionHalfLength.w);
 V3 delta=target-p;float distance=length(delta);
 if(distance<=2.0*bias||distance>=l.positionRange.w)return c;
 V3 dir=delta/distance;float cosine=max(dot(n,dir),0.0);if(cosine<=0.0)return c;
 float t=distance/l.positionRange.w,a=1.0-t*t;
 float attenuation=a*a/max(distance*distance,max(l.shape.x*l.shape.x,0.0001));
 if(l.flags.x==1u){
  float cone=clamp((-dot(dir,l.directionHalfLength.xyz)-l.shape.z)/max(l.shape.y-l.shape.z,0.00001),0.0,1.0);
  attenuation*=cone*cone*(3.0-2.0*cone);
 }
 V3 start=p+n*bias;V3 shadow=target-start;float range=length(shadow)-bias;
 if(range<=0.0||attenuation<=0.0)return c;
 c.origin=V4(start,1.0);c.direction=V4(normalize(shadow),range);
 c.irradiance=V4(l.colorIntensity.xyz*l.colorIntensity.w*attenuation*cosine,l.flags.y!=0u?1.0:0.0);
 return c;
}
#undef V3
#undef V4
#undef U4
#undef FN
)S";
}
}

#pragma once
#include "LumaWeaveHybridSdfCubeSphere.h"
namespace aiverse::render::hybrid {
struct SdfGravitySample {
 SdfVec3 accelerationWorld,accelerationLocal;
 double magnitude{};
 std::optional<SdfVec3> downLocal;
};
// Sample callback reads an immutable completed-tick physics field in
// world metres and returns acceleration in metres/second squared.
// No geometry revision is changed by sampling gravity.
template<class Sample>
std::optional<SdfGravitySample> sampleSdfRegionalGravity(
 uint64_t world,uint64_t tick,const SdfPlanetFrame& frame,SdfVec3 position,
 double zeroThreshold,Sample sample){
 if(!tick||!position.finite()||!std::isfinite(zeroThreshold)||zeroThreshold<0)return std::nullopt;
 auto a=sample(world,tick,position);
 if(!a||!a->finite())return std::nullopt;
 auto dot=[](SdfVec3 x,SdfVec3 y){return x.x*y.x+x.y*y.y+x.z*y.z;};
 SdfVec3 local{dot(*a,frame.right),dot(*a,frame.up),dot(*a,frame.forward)};
 double magnitude=std::hypot(a->x,a->y,a->z);
 if(!local.finite()||!std::isfinite(magnitude))return std::nullopt;
 SdfGravitySample result{*a,local,magnitude,std::nullopt};
 if(magnitude>zeroThreshold){
  result.downLocal=SdfVec3{local.x/magnitude,local.y/magnitude,local.z/magnitude};
 }
 return result;
}
}

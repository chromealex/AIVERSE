#pragma once
#include "LumaWeaveHybridSdfSignedInterval.h"
#include "LumaWeaveHybridSdfTriangle.h"
#include <cstdint>
namespace aiverse::render::hybrid {
enum class SdfVolumeTraceStatus {Unknown,SurfaceCandidate,Miss,BudgetExhausted};
struct SdfVolumeTraceSample {
 SdfSignedInterval distance;
 double lipschitz{1};
 double coverageExit{}; // certified distance along ray to end of current coverage
 bool signedField{};
};
struct SdfVolumeTraceResult {SdfVolumeTraceStatus status;double t;uint32_t steps;};
// Sample callback receives position and unit direction. It must certify
// complete geometry coverage, interpolation error and forward coverage exit.
// A zero-containing interval is a candidate, not proof of a surface hit.
template<class Sample>
SdfVolumeTraceResult traceSdfVolume(SdfVec3 origin,SdfVec3 direction,double maxDistance,
 double epsilon,uint32_t budget,Sample sample){
 double len=std::hypot(direction.x,direction.y,direction.z);
 if(!origin.finite()||!std::isfinite(len)||len<=0||!std::isfinite(maxDistance)||maxDistance<0||
 !std::isfinite(epsilon)||epsilon<=0)return {SdfVolumeTraceStatus::Unknown,0,0};
 direction=direction*(1/len);double t=0;
 for(uint32_t i=0;i<budget;++i){
  auto p=origin+direction*t;
  if(!p.finite())return {SdfVolumeTraceStatus::Unknown,t,i};
  auto s=sample(p,direction);
  if(!s||!s->distance.valid()||(!s->signedField&&s->distance.lo<0)||
   !std::isfinite(s->coverageExit)||s->coverageExit<=0)
   return {SdfVolumeTraceStatus::Unknown,t,i+1};
  auto step=sdfSignedSafeStep(s->distance,s->lipschitz,0);
  if(!step||!std::isfinite(*step))return {SdfVolumeTraceStatus::Unknown,t,i+1};
  if(*step<=epsilon)return {SdfVolumeTraceStatus::SurfaceCandidate,t,i+1};
  double advance=std::min(*step,s->coverageExit);
  if(advance>maxDistance-t)return {SdfVolumeTraceStatus::Miss,maxDistance,i+1};
  double next=t+advance;
  if(!(next>t)||!std::isfinite(next))return {SdfVolumeTraceStatus::Unknown,t,i+1};
  t=next;
 }
 return {SdfVolumeTraceStatus::BudgetExhausted,t,budget};
}
}

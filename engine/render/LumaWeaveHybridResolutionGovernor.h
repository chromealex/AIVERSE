#pragma once
#include <cstdint>
#include <cmath>
#include <algorithm>
namespace aiverse::render::hybrid {
enum class ResolutionTier:uint8_t {Ultra,High,Balanced,Mobile,Battery};
enum class ThermalPressure:uint8_t {Nominal,Fair,Serious,Critical};
struct ResolutionExtent {uint32_t width{},height{};};
inline ResolutionExtent resolutionExtent(uint32_t w,uint32_t h,ResolutionTier tier){
 constexpr uint32_t percent[]={100,75,50,33,25};
 auto p=percent[std::min<unsigned>(4,unsigned(tier))];
 return {uint32_t((uint64_t(w)*p+99)/100),uint32_t((uint64_t(h)*p+99)/100)};
}
class ResolutionGovernor {
 unsigned tier_=2,ceiling_=0,over_=0,under_=0;
 float ema_=0;
public:
 ResolutionTier tier()const{return ResolutionTier(tier_);}
 void setQualityCeiling(ResolutionTier t){
  ceiling_=std::min<unsigned>(4,unsigned(t));tier_=std::max(tier_,ceiling_);
  over_=under_=0;
 }
 // Feed completed GPU samples only. Memory pressure is an admission signal,
 // not an estimate of driver allocation. Thermal state is supplied by host.
 bool observe(float gpuMs,float targetMs,ThermalPressure thermal,bool memoryPressure){
  unsigned old=tier_;
  unsigned floor=std::max(ceiling_,thermal==ThermalPressure::Critical?4u:thermal==ThermalPressure::Serious?3u:thermal==ThermalPressure::Fair?2u:0u);
  tier_=std::max(tier_,floor);
  if(memoryPressure){tier_=std::min(4u,tier_+1);over_=under_=0;return old!=tier_;}
  if(old!=tier_){over_=under_=0;return true;}
  if(!std::isfinite(gpuMs)||!std::isfinite(targetMs)||gpuMs<=0||targetMs<=0)return false;
  ema_=ema_>0?ema_*0.85f+gpuMs*0.15f:gpuMs;
  if(ema_>targetMs*1.1f){under_=0;if(++over_>=20){tier_=std::min(4u,tier_+1);over_=0;}}
  else if(ema_<targetMs*0.65f){over_=0;if(++under_>=120){if(tier_>floor)--tier_;under_=0;}}
  else{over_=under_=0;}
  return old!=tier_;
 }
};
}

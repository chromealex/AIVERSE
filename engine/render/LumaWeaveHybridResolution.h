#pragma once
#include <cstdint>
#include <cmath>
namespace aiverse::render::hybrid {
struct TraceExtent{uint32_t width{},height{},divisor{};};
class TraceResolutionGovernor {
 uint32_t divisor_=2,over_=0,under_=0;
 float ema_=0;
public:
 uint32_t divisor()const{return divisor_;}
 bool observe(float gpuMs,float targetMs,bool thermalPressure){
  if(thermalPressure){over_=under_=0;if(divisor_<4){divisor_*=2;return true;}return false;}
  if(!std::isfinite(gpuMs)||!std::isfinite(targetMs)||gpuMs<=0||targetMs<=0)return false;
  ema_=ema_>0?ema_*0.9f+gpuMs*0.1f:gpuMs;
  if(ema_>targetMs){under_=0;if(++over_>=20){over_=0;if(divisor_<4){divisor_*=2;return true;}}}
  else if(ema_<targetMs*0.65f){over_=0;if(++under_>=120){under_=0;if(divisor_>1){divisor_/=2;return true;}}}
  else over_=under_=0;
  return false;
 }
 TraceExtent extent(uint32_t w,uint32_t h)const{
  return {w/divisor_+uint32_t(w%divisor_!=0),h/divisor_+uint32_t(h%divisor_!=0),divisor_};
 }
};
}

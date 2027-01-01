#pragma once
#include <cstdint>
namespace nemi::render::hybrid {
struct TraceExtent{uint32_t width{},height{},divisor{};};
class TraceResolutionGovernor {
 uint32_t divisor_=2,over_=0,under_=0;
 float ema_=0;
public:
 uint32_t divisor()const{return divisor_;}
 bool observe(float gpuMs,float targetMs,bool thermalPressure); // mixed_plan.fdg
 TraceExtent extent(uint32_t w,uint32_t h)const{
  return {w/divisor_+uint32_t(w%divisor_!=0),h/divisor_+uint32_t(h%divisor_!=0),divisor_};
 }
};
}

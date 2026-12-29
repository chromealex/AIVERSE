#pragma once
#include <cstdint>
namespace nemi::render::hybrid {
enum class ResolutionTier:uint8_t {Ultra,High,Balanced,Mobile,Battery};
enum class ThermalPressure:uint8_t {Nominal,Fair,Serious,Critical};
struct ResolutionExtent {uint32_t width{},height{};};
// engine/fledge/mixed_plan.fdg
ResolutionExtent resolutionExtent(uint32_t w,uint32_t h,ResolutionTier tier);
class ResolutionGovernor {
 unsigned tier_=2,ceiling_=0,over_=0,under_=0;
 float ema_=0;
public:
 ResolutionTier tier()const{return ResolutionTier(tier_);}
 void setQualityCeiling(ResolutionTier t);
 // Feed completed GPU samples only. Memory pressure is an admission signal,
 // not an estimate of driver allocation. Thermal state is supplied by host.
 bool observe(float gpuMs,float targetMs,ThermalPressure thermal,bool memoryPressure);
};
}

#pragma once
#include <cstdint>
#include <cmath>
#include <algorithm>
namespace aiverse::render::hybrid {
struct HybridRayBudgetConfig {
 uint32_t minimum=1,maximum=16,initial=2;
 double targetMs=1.0;
 uint64_t maxRays=1000000;
};
class HybridRayBudget {
 HybridRayBudgetConfig cfg_{};
 uint32_t samples_=1,over_=0,under_=0;
 double ema_=0;
 uint64_t lastFrame_=0;
 bool configured_=false,seen_=false;
public:
 bool configure(HybridRayBudgetConfig c){
  if(!c.minimum||c.minimum>c.initial||c.initial>c.maximum||c.maximum>1024||
     !std::isfinite(c.targetMs)||c.targetMs<=0||!c.maxRays)return false;
  cfg_=c;samples_=c.initial;over_=under_=0;ema_=0;seen_=false;configured_=true;return true;
 }
 bool observe(uint64_t frame,double gpuMs,bool valid,bool pressure){
  if(!configured_||(seen_&&frame<=lastFrame_))return false;
  if(valid&&(!std::isfinite(gpuMs)||gpuMs<0))return false;
  lastFrame_=frame;seen_=true;
  if(pressure){samples_=std::max(cfg_.minimum,samples_/2);over_=under_=0;ema_=0;return true;}
  if(!valid){over_=under_=0;return true;}
  ema_=ema_>0?ema_*0.85+gpuMs*0.15:gpuMs;
  if(ema_>cfg_.targetMs*1.1){under_=0;if(++over_>=8){samples_=std::max(cfg_.minimum,samples_-1);over_=0;}}
  else if(ema_<cfg_.targetMs*0.65){over_=0;if(++under_>=60){samples_=std::min(cfg_.maximum,samples_+1);under_=0;}}
  else over_=under_=0;
  return true;
 }
 uint32_t choose(uint64_t receivers,uint64_t remainingRays)const{
  if(!configured_||!receivers)return 0;
  uint64_t cap=std::min(cfg_.maxRays,remainingRays)/receivers;
  if(cap<cfg_.minimum)return 0;
  return uint32_t(std::min<uint64_t>(samples_,cap));
 }
 double measuredMs()const{return ema_;}
};
// One controller per world/camera/effect; host supplies completed GPU timings
// for that effect and shares remaining frame budget. Zero means skip/fallback,
// not zero visibility. No backend-specific timing assumptions.
}

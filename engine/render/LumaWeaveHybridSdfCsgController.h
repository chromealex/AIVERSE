#pragma once
#include "LumaWeaveHybridSdfCsgIndex.h"
namespace aiverse::render::hybrid {
enum class SdfCsgUpdate {Rejected,Refitted,Rebuilt,DeferredRebuild};
class SdfCsgController {
 SdfCsgIndex index_;
 double baseline_{};
 bool ready_{};
 uint64_t world_{},region_{},tick_{};
public:
 const SdfCsgIndex* index()const{return ready_?&index_:nullptr;}
 SdfCsgUpdate update(const SdfVolumeSnapshot& s,size_t budget,bool allowRebuild,double ratio=1.5){
  if(!std::isfinite(ratio)||ratio<=1||
   (ready_&&(s.world!=world_||s.region!=region_||s.tick<=tick_)))return SdfCsgUpdate::Rejected;
  auto next=index_;
  if(ready_&&next.refit(s,budget)){
   double cost=next.qualityCost();
   bool degraded=baseline_>0&&cost/baseline_>ratio;
   if(degraded&&allowRebuild){
    SdfCsgIndex rebuilt;
    if(rebuilt.build(s,budget)){
     index_=std::move(rebuilt);baseline_=index_.qualityCost();tick_=s.tick;
     return SdfCsgUpdate::Rebuilt;
    }
   }
   index_=std::move(next);tick_=s.tick;
   return degraded?SdfCsgUpdate::DeferredRebuild:SdfCsgUpdate::Refitted;
  }
  if(!allowRebuild||!next.build(s,budget))return SdfCsgUpdate::Rejected;
  index_=std::move(next);baseline_=index_.qualityCost();ready_=true;
  world_=s.world;region_=s.region;tick_=s.tick;
  return SdfCsgUpdate::Rebuilt;
 }
};
}

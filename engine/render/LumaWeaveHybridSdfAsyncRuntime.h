#pragma once
#include "LumaWeaveHybridSdfBootstrap.h"
#include "LumaWeaveHybridSdfReadback.h"
namespace aiverse::render::hybrid {
class SdfAsyncRuntime {
 SdfBootstrap bootstrap_;
 SdfPageReadback readback_;
 uint64_t serial_{};
 bool pending_{};
public:
 template<class Encode,class Submit>
 bool start(gfx::Device& dev,SdfSnapshotCoordinator& coordinator,uint64_t completed,
 uint32_t pages,uint64_t readBudget,Encode encode,Submit submit){
  if(pending_||serial_==UINT64_MAX||!readback_.reset())return false;
  ++serial_;
  bool ok=bootstrap_.start(coordinator,completed,[&](SdfGpuArena& a){
   return encode(a)&&readback_.request(dev,a.pages(),pages,serial_,readBudget);
  },submit);
  pending_=ok;return ok;
 }
 template<class Build,class Submit>
 bool poll(gfx::Device& dev,SdfSnapshotCoordinator& coordinator,uint64_t completed,
 uint64_t descriptorBudget,uint64_t transferBudget,Build build,Submit submit){
  if(!pending_)return false;
  if(readback_.failed()){
   if(bootstrap_.cancel(coordinator,completed)){pending_=false;readback_.reset();}
   return false;
  }
  if(!readback_.ready())return false;
  bool accepted=bootstrap_.poll(dev,coordinator,completed,descriptorBudget,transferBudget,
   [&](SdfGpuArena& a){return build(a,serial_,readback_);},submit);
  if(!bootstrap_.pending()){pending_=false;readback_.reset();}
  return accepted;
 }
 bool cancel(SdfSnapshotCoordinator& coordinator,uint64_t completed){
  if(!pending_||(!readback_.ready()&&!readback_.failed()))return false;
  if(!bootstrap_.cancel(coordinator,completed))return false;
  pending_=false;readback_.reset();return true;
 }
 bool pending()const{return pending_;}
};
// Encode must clear destination metadata and finish compute encoders before
// readback. Build validates all expected page identities against actual data,
// current revisions and formats; returns optional SdfClipDescriptors.
// Host submits ordered fences and promotes coordinator after completion.
// This path handles fresh generation, not retained-copy streaming.
}

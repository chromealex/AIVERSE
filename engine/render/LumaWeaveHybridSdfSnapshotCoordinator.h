#pragma once
#include "LumaWeaveHybridSdfDoubleArena.h"
#include "LumaWeaveHybridSdfClipDoubleUpload.h"
namespace aiverse::render::hybrid {
class SdfSnapshotCoordinator {
 SdfDoubleArena atlas_;
 SdfClipDoubleUpload descriptors_;
 uint64_t active_{},next_{},ready_{},fence_{},serial_{};
 bool writing_{},descriptorAttempt_{},prepared_{},reading_{},poisoned_{};
public:
 bool initialize(gfx::Device& d,uint32_t cells,uint32_t slots,uint32_t pages,uint64_t atlasBudget){
  return !poisoned_&&atlas_.initialize(d,cells,slots,pages,atlasBudget);
 }
 void markInitializationSubmitted(uint64_t f){atlas_.markInitializationSubmitted(f);}
 SdfGpuArena* beginWrite(uint64_t completed){
  if(poisoned_||writing_||ready_||serial_==UINT64_MAX)return nullptr;
  auto* a=atlas_.beginWrite(completed);if(!a)return nullptr;
  next_=++serial_;writing_=true;descriptorAttempt_=prepared_=false;return a;
 }
 bool prepareDescriptors(gfx::Device& d,const SdfClipDescriptors& p,uint64_t budget,uint64_t transfer,uint64_t completed){
  if(!writing_||descriptorAttempt_)return false;
  descriptorAttempt_=true;
  prepared_=descriptors_.beginWrite(d,p,next_,budget,transfer,completed);
  return prepared_;
 }
 bool finishWrite(uint64_t f,bool complete){
  if(!writing_)return false;
  bool accept=complete&&prepared_&&f!=0;
  bool desc=descriptorAttempt_&&descriptors_.finishWrite(f,accept);
  bool a=atlas_.finishWrite(f,accept&&desc);
  writing_=false;
  if(accept&&desc&&a){ready_=next_;fence_=f;return true;}
  if(desc||!a)poisoned_=true;
  return false;
 }
 bool promote(uint64_t completed){
  if(poisoned_||reading_||writing_||!ready_||fence_>completed)return false;
  if(!atlas_.promote(completed)||!descriptors_.promote(completed,ready_)){poisoned_=true;return false;}
  active_=ready_;ready_=fence_=0;return true;
 }
 struct Read {const SdfGpuArena* atlas;const SdfClipUpload* descriptors;uint64_t identity;};
 std::optional<Read> beginRead(uint64_t completed){
  if(poisoned_||reading_||!active_)return std::nullopt;
  auto* a=atlas_.beginRead(completed);if(!a)return std::nullopt;
  auto* d=descriptors_.beginRead(active_);
  if(!d){atlas_.finishRead(completed);poisoned_=true;return std::nullopt;}
  reading_=true;return Read{a,d,active_};
 }
 bool finishRead(uint64_t f){
  if(!reading_)return false;
  bool a=atlas_.finishRead(f),d=descriptors_.finishRead(f);reading_=false;
  if(!a||!d||!f)poisoned_=true;
  return !poisoned_;
 }
 void shutdownAfterGpuIdle(){
  atlas_.shutdownAfterGpuIdle();descriptors_.shutdownAfterGpuIdle();
  active_=next_=ready_=fence_=serial_=0;
  writing_=descriptorAttempt_=prepared_=reading_=poisoned_=false;
 }
};
// Single-threaded host, ordered submission timeline. Host generates/copies
// atlas content and certifies descriptor correspondence before finishWrite.
// Any asymmetric promotion fails closed until GPU-idle reset.
}

#pragma once
#include "LumaWeaveHybridSdfArena.h"
namespace aiverse::render::hybrid {
// Explicit submission protocol. One writer, one active reader snapshot.
// Host rebuilds or copies retained pages into the inactive arena.
class SdfDoubleArena {
 SdfGpuArena arenas_[2];
 int active_=-1,writer_=-1,ready_=-1;
 uint64_t readyFence_{};
 bool initialized_{},reading_{};
public:
 SdfDoubleArena()=default;
 SdfDoubleArena(const SdfDoubleArena&)=delete;
 SdfDoubleArena& operator=(const SdfDoubleArena&)=delete;
 bool initialize(gfx::Device& dev,uint32_t cells,uint32_t slots,uint32_t pages,uint64_t budget){
  if(initialized_||arenas_[0].bytes()||arenas_[1].bytes())return false;
  bool a=arenas_[0].initialize(dev,cells,slots,pages,budget/2);
  bool b=a&&arenas_[1].initialize(dev,cells,slots,pages,budget-budget/2);
  initialized_=a&&b;return initialized_;
 }
 // Covers initialization uploads even if initialization failed.
 void markInitializationSubmitted(uint64_t fence){
  for(auto& a:arenas_)a.markSubmitted(fence);
 }
 SdfGpuArena* beginWrite(uint64_t completed){
  if(!initialized_||writer_>=0||ready_>=0)return nullptr;
  int i=active_==0?1:0;
  if(!arenas_[i].acquire(completed))return nullptr;
  writer_=i;return &arenas_[i];
 }
 bool finishWrite(uint64_t fence,bool completeSnapshot){
  if(writer_<0)return false;
  arenas_[writer_].markSubmitted(fence);
  if(fence&&completeSnapshot){ready_=writer_;readyFence_=fence;}
  writer_=-1;return true;
 }
 bool promote(uint64_t completed){
  if(ready_<0||reading_||readyFence_>completed)return false;
  active_=ready_;ready_=-1;readyFence_=0;return true;
 }
 // Acquire is exclusive even for readers in this conservative first version.
 const SdfGpuArena* beginRead(uint64_t completed){
  if(active_<0||reading_||!arenas_[active_].acquire(completed))return nullptr;
  reading_=true;return &arenas_[active_];
 }
 bool finishRead(uint64_t fence){
  if(!reading_)return false;
  arenas_[active_].markSubmitted(fence);reading_=false;return true;
 }
 uint64_t bytes()const{return arenas_[0].bytes()+arenas_[1].bytes();}
 // Caller must prove GPU idle, including all external consumers.
 void shutdownAfterGpuIdle(){
  for(auto& a:arenas_)a.shutdownAfterGpuIdle();
  active_=writer_=ready_=-1;readyFence_=0;initialized_=reading_=false;
 }
};
}

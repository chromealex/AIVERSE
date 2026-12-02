#pragma once
#include "LumaWeaveHybridSdfSnapshotCoordinator.h"
namespace aiverse::render::hybrid {
class SdfBootstrap {
 SdfGpuArena* arena_{};
 uint64_t generationFence_{};
 bool encoded_{};
public:
 template<class Encode,class Submit>
 bool start(SdfSnapshotCoordinator& c,uint64_t completed,Encode encode,Submit submit){
  if(arena_)return false;
  arena_=c.beginWrite(completed);if(!arena_)return false;
  encoded_=encode(*arena_);generationFence_=submit();
  if(!encoded_||!generationFence_){
   c.finishWrite(generationFence_,false);arena_=nullptr;generationFence_=0;return false;
  }
  return true;
 }
 // Confirm returns optional descriptor packet from completed GPU metadata.
 // No descriptor publication while generation is still in flight.
 template<class Confirm,class Submit>
 bool poll(gfx::Device& dev,SdfSnapshotCoordinator& c,uint64_t completed,
 uint64_t descriptorBudget,uint64_t transferBudget,Confirm confirm,Submit submit){
  if(!arena_||!encoded_||generationFence_>completed)return false;
  auto packet=confirm(*arena_);if(!packet)return false;
  bool ok=c.prepareDescriptors(dev,*packet,descriptorBudget,transferBudget,completed);
  uint64_t f=submit();bool accepted=c.finishWrite(f,ok);
  arena_=nullptr;generationFence_=0;encoded_=false;return accepted;
 }
 bool cancel(SdfSnapshotCoordinator& c,uint64_t completed){
  if(!arena_||generationFence_>completed)return false;
  c.finishWrite(generationFence_,false);arena_=nullptr;generationFence_=0;encoded_=false;return true;
 }
 bool pending()const{return arena_!=nullptr;}
};
// Host provides real GPU metadata readback and ordered submission fences.
// Coordinator write lease remains held across generation and confirmation.
}

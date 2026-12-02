#pragma once
#include "LumaWeaveHybridSdfSnapshotCoordinator.h"
#include "LumaWeaveHybridSdfStreamingExecute.h"
namespace aiverse::render::hybrid {
struct SdfStreamingBudgets {uint64_t copyBytes{},descriptorBytes{},transferBytes{};uint32_t requests{};};
// Source mirror and destination grid are immutable for this transaction.
// Submit must return a fence covering all encoded operations, including
// failed attempts. Confirm must provide independently verified metadata;
// never infer residency from dispatch success alone.
template<class Revision,class Format,class Clear,class Order,class Generate,class Confirm,class Submit>
bool streamSdfSnapshot(gfx::Device& dev,SdfSnapshotCoordinator& coordinator,
 const SdfClipmap& source,const SdfClipmap& dest,const SdfGrid& grid,const double (&eye)[3],
 uint32_t slots,uint64_t completed,const SdfStreamingBudgets& budget,
 Revision revision,Format format,Clear clear,Order order,Generate generate,Confirm confirm,Submit submit){
 if(dest.pages().size()>UINT32_MAX||source.pages().size()!=dest.pages().size())return false;
 auto plan=planSdfStreaming(source,dest,grid,eye,slots,budget.copyBytes,budget.requests,revision,format);
 if(!plan)return false;
 auto read=coordinator.beginRead(completed);if(!read)return false;
 auto* write=coordinator.beginWrite(completed);
 if(!write){coordinator.finishRead(submit());return false;}
 bool ok=clear(*write)&&order();
 if(ok){
  auto result=executeSdfStreaming(dev,*read->atlas,*write,*plan,grid.brickCells,slots,
   uint32_t(dest.pages().size()),budget.copyBytes,order,
   [&](SdfGpuArena& a,const SdfBrickKey& key,uint32_t slot,uint64_t rev){
    auto f=format(key);return (f==1u||f==5u)&&generate(a,key,slot,rev,f);
   },revision);
  ok=result.complete;
 }
 if(ok){
  auto packet=confirm(*write,*plan);
  ok=packet&&coordinator.prepareDescriptors(dev,*packet,budget.descriptorBytes,budget.transferBytes,completed);
 }
 uint64_t fence=submit();
 bool w=coordinator.finishWrite(fence,ok),r=coordinator.finishRead(fence);
 return w&&r;
}
// Existing active snapshot required. Bootstrap and asynchronous publication
// confirmation are separate host responsibilities. No native renderer hook.
}

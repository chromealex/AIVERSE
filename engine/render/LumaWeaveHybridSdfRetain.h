#pragma once
#include "LumaWeaveHybridSdfDoubleArena.h"
namespace aiverse::render::hybrid {
struct SdfRetainCopy {uint32_t sourcePage,destPage,sourceSlot,destSlot;uint64_t revision,generation;};
// Source and destination page indices are resolved by world/region brick key
// by the host. GPU page metadata is copied only for identical physical slots.
inline bool copyRetainedSdf(gfx::Device& dev,const SdfGpuArena& source,SdfGpuArena& dest,
 const std::vector<SdfRetainCopy>& copies,uint32_t cells,uint32_t slots,uint32_t pages,uint64_t copyBudget){
 if(!dev.supportsStorageBufferCopy()||!dev.gpuHealthy()||cells<4||cells>32||
 !slots||!pages||source.arena().id==dest.arena().id||source.pages().id==dest.pages().id)return false;
 uint64_t n=cells+3,bytes=((n*n*n+1)/2)*4;
 if(copies.size()>copyBudget/(bytes+32))return false;
 std::vector<uint8_t> seenPage(pages),seenSlot(slots);
 for(const auto& c:copies){
  if(c.sourcePage>=pages||c.destPage>=pages||c.sourceSlot>=slots||c.destSlot>=slots||
   c.sourceSlot!=c.destSlot||!c.revision||!c.generation||seenPage[c.destPage]||seenSlot[c.destSlot])return false;
  seenPage[c.destPage]=seenSlot[c.destSlot]=1;
 }
 // Caller proves source metadata matches key/revision/generation and is
 // resident, destination mappings are cleared, and both leases are held.
 for(const auto& c:copies){
  if(!dev.copyStorageBufferChecked(dest.arena(),source.arena(),size_t(bytes),
   size_t(uint64_t(c.destSlot)*bytes),size_t(uint64_t(c.sourceSlot)*bytes)))return false;
  if(!dev.copyStorageBufferChecked(dest.pages(),source.pages(),32,
   size_t(c.destPage)*32,size_t(c.sourcePage)*32))return false;
 }
 return true;
}
}

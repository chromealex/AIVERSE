#pragma once
#include "LumaWeaveHybridSdfStreamingPlan.h"
namespace aiverse::render::hybrid {
struct SdfStreamingResult {uint32_t copied{},generated{};bool complete{};};
// Host owns both arena leases, clears destination page table before execution,
// supplies stable revisions and orders GPU writes. Failure must discard snapshot.
// Generate callback reserves and encodes a brick into the given free slot.
// True means encode accepted, not verified GPU residency.
template<class Order,class Generate,class Revision>
SdfStreamingResult executeSdfStreaming(gfx::Device& dev,const SdfGpuArena& source,
 SdfGpuArena& dest,const SdfStreamingPlan& plan,uint32_t cells,uint32_t slots,
 uint32_t pages,uint64_t copyBudget,Order order,Generate generate,Revision revision){
 SdfStreamingResult result{};
 if(plan.missing.size()>plan.freeSlots.size()||!slots||!pages)return result;
 std::vector<uint8_t> occupied(slots);
 for(const auto& c:plan.retained){
  if(c.destSlot>=slots||occupied[c.destSlot])return result;
  occupied[c.destSlot]=1;
 }
 for(size_t i=0;i<plan.missing.size();++i){
  auto slot=plan.freeSlots[i];
  if(slot>=slots||occupied[slot]||!revision(plan.missing[i].key))return result;
  occupied[slot]=1;
 }
 if(!copyRetainedSdf(dev,source,dest,plan.retained,cells,slots,pages,copyBudget)||!order())return result;
 result.copied=uint32_t(plan.retained.size());
 for(size_t i=0;i<plan.missing.size();++i){
  const auto& key=plan.missing[i].key;auto rev=revision(key);
  if(!rev||!generate(dest,key,plan.freeSlots[i],rev)||!order())return result;
  ++result.generated;
 }
 result.complete=true;return result;
}
}

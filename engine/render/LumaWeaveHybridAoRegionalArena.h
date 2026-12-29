#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoGpuBuild.h"
#include <array>
#include <optional>
#include <span>
#include <vector>

namespace nemi::render::hybrid {
struct HybridAoArenaRange {
 uint32_t first{},count{};
 bool valid()const{return count!=0;}
 uint64_t end()const{return uint64_t(first)+count;}
 bool operator==(const HybridAoArenaRange&)const=default;
};
// Bounded, coalescing first-fit allocator. The owner releases only completed
// ranges; the allocator itself knows nothing about GPU fences. The code is
// engine/fledge/ao_ranges.fdg.
class HybridAoArenaList {
 std::span<HybridAoArenaRange> free_;
 size_t size_{};
 uint32_t capacity_{};
protected:
 explicit HybridAoArenaList(std::span<HybridAoArenaRange> free):free_(free){}
public:
 HybridAoArenaList(const HybridAoArenaList&)=delete;
 HybridAoArenaList& operator=(const HybridAoArenaList&)=delete;
 void reset(uint32_t capacity){
  capacity_=capacity;size_=capacity?1:0;
  if(size_)free_[0]={0,capacity};
 }
 uint32_t capacity()const{return capacity_;}
 uint64_t available()const;
 size_t freeRanges()const{return size_;}
 std::optional<HybridAoArenaRange> allocate(uint32_t count);
 bool release(HybridAoArenaRange r);
};
template<size_t MaxFree>struct HybridAoArenaPlaces{std::array<HybridAoArenaRange,MaxFree> places{};};
template<size_t MaxFree=4097>class HybridAoArenaRanges:HybridAoArenaPlaces<MaxFree>,public HybridAoArenaList {
public:
 HybridAoArenaRanges():HybridAoArenaList(this->places){}
};

struct alignas(16) HybridAoGpuTopLink {
 uint32_t dst{},left{},right{},reserved{};
};
static_assert(sizeof(HybridAoGpuTopLink)==16);
struct HybridAoGpuTopLevel {uint32_t first{},count{};};
struct HybridAoGpuTopPlan {
 std::vector<HybridAoGpuTopLink> links;
 std::vector<HybridAoGpuTopLevel> levels;
 uint32_t root{};
};
// CPU plans only the connections between BLAS roots. The actual bounds are
// reduced on GPU. Odd levels carry the unpaired root, never duplicate it.
// All child addresses are absolute arena indices, shared with the BLAS ABI.
std::optional<HybridAoGpuTopPlan> hybridAoGpuTopPlan(
 std::span<const uint32_t> roots,HybridAoArenaRange output,uint32_t capacity);
inline constexpr uint32_t kHybridAoTopBatch=64;
struct alignas(16) HybridAoGpuTopParams {
 uint32_t counts[4]; // link count, node capacity, reserved
 HybridAoGpuTopLink links[kHybridAoTopBatch];
};
static_assert(sizeof(HybridAoGpuTopParams)==1040);
inline gfx::ComputeHandle createHybridAoGpuTop(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::joins(),"Hybrid AO regional TLAS");
}
inline bool encodeHybridAoGpuTop(gfx::Device& d,gfx::ComputeHandle pipeline,
 HybridLightingBuffer nodes,uint32_t capacity,const HybridAoGpuTopPlan& plan){
 if(!pipeline.valid()||!nodes.handle.valid()||!capacity||plan.root>=capacity||
    uint64_t(capacity)*48>nodes.bytes)return false;
 gfx::BufferInfo info{};
 if(!d.bufferInfo(nodes.handle,info)||uint64_t(capacity)*48>info.logicalBytes)return false;
 // Every level depends only on BLAS roots or earlier levels. Batches inside
 // a level are independent. Separate ordered dispatches supply barriers.
 for(auto level:plan.levels){
  if(!level.count||uint64_t(level.first)+level.count>plan.links.size())return false;
  for(uint32_t offset=0;offset<level.count;offset+=kHybridAoTopBatch){
   HybridAoGpuTopParams u{};u.counts[0]=std::min(kHybridAoTopBatch,level.count-offset);u.counts[1]=capacity;
   std::copy_n(plan.links.begin()+level.first+offset,u.counts[0],u.links);
   if(!d.beginCompute(pipeline))return false;
   struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
   d.setComputeBuffer(0,nodes.handle);d.setComputeUniforms(&u,sizeof u);
   if(!d.dispatchChecked(u.counts[0]))return false;
  }
 }
 return true;
}
}

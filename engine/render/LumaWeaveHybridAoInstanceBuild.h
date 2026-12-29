#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_tree.h"
#include "LumaWeaveHybridAoInstanceAbi.h"
#include "LumaWeaveHybridAoRegionalArena.h"

namespace nemi::render::hybrid {
inline constexpr uint32_t kHybridAoInstanceBatch=16;
struct alignas(16) HybridAoGpuInstanceParams {
 uint32_t counts[4]{}; // row count, node capacity, instance capacity, reserved
 HybridAoGpuInstanceBuildRow rows[kHybridAoInstanceBatch]{};
};
static_assert(sizeof(HybridAoGpuInstanceParams)==2064);

// Leaves, trees and records are all in the buffers and nothing is written twice (engine/fledge/ao_ranges.fdg).
bool hybridAoInstanceRowsGood(std::span<const HybridAoGpuInstanceBuildRow> rows,uint32_t nodes,uint32_t records);
inline gfx::ComputeHandle createHybridAoGpuInstanceLeaves(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::copies(),"Hybrid AO instance leaves");
}
inline bool encodeHybridAoGpuInstanceLeaves(gfx::Device& d,gfx::ComputeHandle pipeline,
 HybridLightingBuffer nodes,uint32_t nc,HybridLightingBuffer instances,uint32_t ic,
 std::span<const HybridAoGpuInstanceBuildRow> rows){
 if(!pipeline.valid()||!nodes.handle.valid()||!instances.handle.valid()||
    nodes.handle.id==instances.handle.id||rows.empty()||rows.size()>1024||
    uint64_t(nc)*48>nodes.bytes||uint64_t(ic)*64>instances.bytes)return false;
 gfx::BufferInfo nb{},ib{};
 if(!d.bufferInfo(nodes.handle,nb)||!d.bufferInfo(instances.handle,ib)||
    uint64_t(nc)*48>nb.logicalBytes||uint64_t(ic)*64>ib.logicalBytes)return false;
 // The owner supplies disjoint leaf/record destinations and pinned BLAS roots.
 // Validate all row addresses before encoding any batch.
 if(!hybridAoInstanceRowsGood(rows,nc,ic))return false;
 for(size_t offset=0;offset<rows.size();offset+=kHybridAoInstanceBatch){
  HybridAoGpuInstanceParams u{};u.counts[0]=uint32_t(std::min<size_t>(kHybridAoInstanceBatch,rows.size()-offset));
  u.counts[1]=nc;u.counts[2]=ic;
  std::copy_n(rows.begin()+offset,u.counts[0],u.rows);
  if(!d.beginCompute(pipeline))return false;
  struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
  d.setComputeBuffer(0,nodes.handle);d.setComputeBuffer(1,instances.handle);
  d.setComputeUniforms(&u,sizeof u);
  if(!d.dispatchChecked(u.counts[0]))return false;
 }
 return true;
}
}

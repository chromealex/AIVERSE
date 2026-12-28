#ifndef NEMI_ENGINE_RENDER_LUMAWEAVE_HYBRID_AO_POSE_HISTORY_BOUNDS_H_INCLUDED
#define NEMI_ENGINE_RENDER_LUMAWEAVE_HYBRID_AO_POSE_HISTORY_BOUNDS_H_INCLUDED
#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "HybridAoReactiveHistory.h"
#include "LumaWeaveHybridAoOwner.h"
#include "LumaWeaveHybridAoComputeBackend.h"
#include <algorithm>
#include <array>
#include <string>

namespace nemi::render::hybrid {
// Borrowed exact current TLAS. Never store this packet in a history slot:
// the node arena may be refit/recycled after the current view fence.
struct HybridAoPoseHistoryInput {
 HybridLightingBuffer nodes{};
 uint32_t nodeCount{};
 std::array<float,3> origin{};
 HybridAoReactiveGpuNodes packet{};
 bool matches(const HybridAoReactiveHistory& proof,uint64_t fence)const noexcept{
  if(!nodes.handle.valid()||nodeCount>nodes.bytes/48||
     !packet.matches(proof,fence,nodeCount))return false;
  for(float v:origin)if(!std::isfinite(v)||std::abs(v)>1e6f)return false;
  return true;
 }
};
struct alignas(16) HybridAoPoseHistoryParams {
 uint32_t counts[4]{}; // actual pose count, node extent, history trailer index, reserved
 float originHalo[4]{};
 uint32_t leaves[kHybridAoReactivePoseSources]{};
};
static_assert(kHybridAoReactivePoseSources==128&&sizeof(HybridAoPoseHistoryParams)==544);
// A single invocation partitions actual conservative TLAS leaf AABBs,
// not approximate skin/morph CPU bounds. Each of four 80-byte trailers
// stores a spatial union. Empty=0, valid=1, invalid=-1. Any invalid
// trailer rejects ALL temporal reuse but does not modify current evidence.
// Both shaders use the same fixed group count and history record ABI.
static_assert(kHybridAoPoseHistoryBoxes==4);
inline gfx::ComputeHandle createHybridAoPoseHistoryBounds(gfx::Device& d){
 if(!hybridAoComputeBackend(d,2))return {};
 return compute::createPipeline(d,compute::ao_screen::poseBoxes(),"Hybrid AO exact posed history bounds");
}
inline bool encodeHybridAoPoseHistoryBounds(gfx::Device& d,gfx::ComputeHandle pipeline,
 const HybridAoPoseHistoryInput& in,const HybridAoReactiveHistory& proof,
 HybridLightingBuffer target,uint32_t pixels){
 const auto fence=d.gpuSubmissionFence();
 if(!pipeline.valid()||!d.gpuHealthy()||!fence||fence<=d.gpuCompletedFence()||
    !in.matches(proof,fence)||!pixels||pixels>UINT32_MAX/80||
    !target.handle.valid()||target.handle.id==in.nodes.handle.id||
    (uint64_t(pixels)+kHybridAoPoseHistoryBoxes)>target.bytes/80)return false;
 gfx::BufferInfo nodes{},dst{};
 if(!d.bufferInfo(in.nodes.handle,nodes)||!d.bufferInfo(target.handle,dst)||
    in.nodeCount>nodes.logicalBytes/48||(uint64_t(pixels)+kHybridAoPoseHistoryBoxes)>dst.logicalBytes/80)return false;
 HybridAoPoseHistoryParams u{};
 u.counts[0]=in.packet.count;u.counts[1]=in.nodeCount;u.counts[2]=pixels;
 std::copy(in.origin.begin(),in.origin.end(),u.originHalo);u.originHalo[3]=proof.halo;
 std::copy_n(in.packet.leaves.begin(),in.packet.count,u.leaves);
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 d.setComputeBuffer(0,in.nodes.handle);d.setComputeBuffer(1,target.handle);
 d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(1);
}
}
#endif

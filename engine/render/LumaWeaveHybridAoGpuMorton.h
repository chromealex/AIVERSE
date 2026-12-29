#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"

namespace nemi::render::hybrid {
// Spatially ordered balanced BVH, using 10 Morton bits per axis. This is
// not a radix-tree/Karras LBVH: preserve the existing 48-byte node ABI and
// complete heap, but group nearby triangle centroids into adjacent leaves.
// Merge sort is parallel, deterministic and works for non-power-of-two N.
struct HybridAoGpuMortonPlan {
 uint64_t bytes{},buildWork{},refitWork{};
 uint32_t mergeRounds{};
 bool valid()const{return bytes!=0;}
};
HybridAoGpuMortonPlan hybridAoGpuMortonPlan(const HybridAoGpuTreeLayout& tree); // engine/fledge/ao_build.fdg
struct alignas(16) HybridAoGpuMortonParams {
 uint32_t counts[4]; // N, merge width, reserved, reserved
 uint32_t offsets[4]; // absolute element bases of bindings 0,1,2
};
static_assert(sizeof(HybridAoGpuMortonParams)==32);

enum class HybridAoGpuMortonPass : uint32_t { Keys,Merge,Scatter,Compact,OrdinalScatter };
inline gfx::ComputeHandle createHybridAoGpuMorton(gfx::Device& d,HybridAoGpuMortonPass pass){
 switch(pass){
 case HybridAoGpuMortonPass::Keys:return compute::createPipeline(d,compute::ao_tree::keys(),"AO Morton keys");
 case HybridAoGpuMortonPass::Merge:return compute::createPipeline(d,compute::ao_tree::merge(),"AO Morton merge");
 case HybridAoGpuMortonPass::Scatter:return compute::createPipeline(d,compute::ao_tree::placePairs(),"AO Morton scatter");
 case HybridAoGpuMortonPass::Compact:return compute::createPipeline(d,compute::ao_tree::numbers(),"AO Morton compact permutation");
 case HybridAoGpuMortonPass::OrdinalScatter:return compute::createPipeline(d,compute::ao_tree::placeNumbers(),"AO Morton ordinal scatter");
 }
 return {};
}
}

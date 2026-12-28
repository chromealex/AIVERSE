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
inline HybridAoGpuMortonPlan hybridAoGpuMortonPlan(const HybridAoGpuTreeLayout& tree){
 if(!tree.valid()||tree.triangles>4000000||
    tree.nodes!=2*tree.leaves-1||tree.bytes!=uint64_t(tree.triangles+uint64_t(tree.nodes))*48)return {};
 const uint64_t n=tree.triangles;
 uint32_t rounds=0;uint64_t mergeWork=0;
 // Each thread binary-searches the opposite run and writes one unique rank.
 // Charge upper bounds on comparisons, reads and writes per logical item;
 // units are admission estimates, not measured GPU cycles.
 for(uint32_t width=1;width<tree.triangles;width*=2){
  ++rounds;mergeWork+=n*(uint64_t(rounds)+4);
 }
 // Final geometry + raw gathered triangles + two uint2 key/id arrays.
 // Refit: gather + scatter + leaf scans + internal union. Rebuild additionally
 // generates a provisional root, keys and sorted permutation.
 const uint64_t refit=tree.work+n;
 return {tree.bytes+n*64,refit+n+tree.triangles+tree.nodes+mergeWork,refit,rounds};
}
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
inline bool encodeHybridAoGpuMorton(gfx::Device& d,gfx::ComputeHandle pipeline,
 HybridAoGpuMortonPass pass,HybridLightingBuffer a,HybridLightingBuffer b,
 HybridLightingBuffer c,uint32_t count,uint32_t width=0,
 uint32_t aBase=0,uint32_t bBase=0,uint32_t cBase=0){
 if(uint32_t(pass)>uint32_t(HybridAoGpuMortonPass::OrdinalScatter)||!count||count>4000000||!pipeline.valid()||!d.gpuHealthy()||!d.supportsCompute())return false;
 if(pass==HybridAoGpuMortonPass::Merge&&(!width||width>=count||(width&(width-1))))return false;
 const uint64_t n=count;
 uint64_t elements[3]{n,1,n},strides[3]{48,48,8};unsigned bindings=3;
 if(pass==HybridAoGpuMortonPass::Merge){elements[1]=n;strides[0]=strides[1]=8;bindings=2;}
 if(pass==HybridAoGpuMortonPass::Scatter||pass==HybridAoGpuMortonPass::OrdinalScatter){elements[1]=n;strides[1]=pass==HybridAoGpuMortonPass::Scatter?8:4;strides[2]=48;}
 if(pass==HybridAoGpuMortonPass::Compact){elements[1]=n;strides[0]=8;strides[1]=4;bindings=2;}
 const uint32_t bases[]={aBase,bBase,cBase};
 const HybridLightingBuffer buffers[]{a,b,c};
 for(unsigned i=0;i<bindings;++i){
  gfx::BufferInfo info{};
  const uint64_t end=uint64_t(bases[i])+elements[i],extent=end*strides[i];
  if(end>UINT32_MAX||!buffers[i].handle.valid()||buffers[i].bytes<extent||
     !d.bufferInfo(buffers[i].handle,info)||info.logicalBytes<extent)return false;
  for(unsigned j=0;j<i;++j)if(buffers[i].handle.id==buffers[j].handle.id)return false;
 }
 HybridAoGpuMortonParams p{{count,width,0,0},{aBase,bBase,cBase,0}};
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(unsigned i=0;i<bindings;++i)d.setComputeBuffer(i,buffers[i].handle);
 d.setComputeUniforms(&p,sizeof p);return d.dispatchChecked(count);
}
}

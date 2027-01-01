#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridAoGpuAlphaGather(gfx::Device& d){
 return compute::createPipeline(d,compute::ao_tree::gatherHoles(),"Hybrid AO cutout gather");
}
// Triangles as encodeHybridAoGpuGather does, and what is known about their holes to `metadata` (engine/fledge/ao_build.fdg).
bool encodeHybridAoGpuAlphaGather(gfx::Device& d,gfx::ComputeHandle p,const HybridAoGpuIndexedSource& src,const float (&origin)[3],
 HybridLightingBuffer triangles,uint32_t offset,uint32_t total,HybridLightingBuffer metadata,uint32_t metaBase,uint32_t metaCapacity,
 uint32_t atlasTexels);
}

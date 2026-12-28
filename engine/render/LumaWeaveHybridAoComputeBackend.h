#pragma once
#include "engine/gfx/Gfx.h"
namespace nemi::render::hybrid {
// Low-level software AO compute, not a promise of HDR/depth replay support.
inline bool hybridAoComputeBackend(const gfx::Device& d,uint32_t blocks=4,uint32_t textures=0){
 const auto backend=d.info().backend;
 return d.gpuHealthy()&&d.supportsCompute()&&
  (backend==gfx::Backend::Metal||backend==gfx::Backend::Vulkan||
   (backend==gfx::Backend::GLES3&&d.supportsGlesComputeResources(blocks,textures)));
}
inline bool hybridAoTraceBackend(const gfx::Device& d,bool instanced=false,bool alpha=false){
 return hybridAoComputeBackend(d,4u+(instanced?1u:0u)+(alpha?2u:0u),2);
}
}

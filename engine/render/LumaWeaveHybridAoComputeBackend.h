#pragma once
#include "engine/gfx/Gfx.h"
namespace aiverse::render::hybrid {
// Low-level software AO compute, not a promise of HDR/depth replay support.
inline bool hybridAoComputeBackend(const gfx::Device& d,uint32_t blocks=4,uint32_t textures=0){
 const auto backend=d.info().backend;
 return d.gpuHealthy()&&d.supportsCompute()&&
  (backend==gfx::Backend::Metal||backend==gfx::Backend::Vulkan||
   (backend==gfx::Backend::GLES3&&d.supportsGlesComputeResources(blocks,textures)));
}
inline uint32_t hybridAoTraceBufferMask(bool instanced,bool alpha){
 return 15u|(instanced?16u:0u)|(alpha?96u:0u);
}
inline bool hybridAoTraceBackend(const gfx::Device& d,bool instanced=false,bool alpha=false){
 return hybridAoComputeBackend(d,4u+(instanced?1u:0u)+(alpha?2u:0u),2);
}
inline gfx::ComputeHandle createHybridAoPortableCompute(gfx::Device& d,gfx::ComputeDesc desc,
 uint32_t storageMask,uint32_t sampledMask=0){
 desc.glesPortable=true;desc.glesBufferMask=storageMask;desc.glesSampledMask=sampledMask;
 return d.createCompute(desc);
}
}

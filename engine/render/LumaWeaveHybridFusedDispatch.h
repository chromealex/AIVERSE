#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "LumaWeaveHybridCompactAtlas.h"
#include "../gfx/Gfx.h"
namespace nemi::render::hybrid {
enum class RayMode : unsigned { Reflection=0, Indirect=1, ContactShadow=2 }; // FusedUniforms::flags[0]
struct alignas(16) FusedUniforms {
 float vp[16]{},invVP[16]{};
 uint32_t rects[15][4]{},extent[4]{};
 float eye[4]{},light[4]{},params[4]{};
 uint32_t flags[4]{},frame[4]{};
};
static_assert(sizeof(FusedUniforms)==464);
inline gfx::ComputeHandle createFusedPipeline(gfx::Device& dev,bool exportRays=false){
 if(!dev.supportsCompute()||!dev.gpuHealthy()) return {};
 if(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan) return {};
 return compute::createPipeline(dev,exportRays?compute::mixed_screen::screenRaysKept():compute::mixed_screen::screenRays(),
  "LumaWeave fused hybrid trace");
}
gfx::TextureHandle allocateFusedHits(gfx::Device& dev,uint32_t w,uint32_t h,uint64_t budget);
// Caller supplies matching depth/surface/atlas/output textures and owns lifetime.
// Output is invalid after failed dispatch. Matrices use camera-relative coordinates.
bool dispatchFused(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle atlas,gfx::TextureHandle depth,gfx::TextureHandle surface,
 gfx::TextureHandle output,const CompactAtlas& layout,FusedUniforms u,
 uint32_t w,uint32_t h,uint32_t budget,gfx::BufferHandle rays={},uint64_t rayCapacity=0);   // engine/fledge/mixed_screen.fdg
}

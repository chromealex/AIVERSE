#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "LumaWeaveHybridCompactAtlas.h"
#include "../gfx/Gfx.h"
#include <cmath>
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
inline gfx::TextureHandle allocateFusedHits(gfx::Device& dev,uint32_t w,uint32_t h,uint64_t budget){
 if(!w||!h||w>16384||h>16384||uint64_t(w)*h*8>budget||!dev.gpuHealthy()) return {};
 gfx::TextureDesc d{};d.width=w;d.height=h;d.format=gfx::PixelFormat::RGBA16F;
 d.filter=gfx::Filter::Nearest;d.storage=true;d.label="LumaWeave fused hits";
 return dev.createTexture(d);
}
// Caller supplies matching depth/surface/atlas/output textures and owns lifetime.
// Output is invalid after failed dispatch. Matrices use camera-relative coordinates.
inline bool dispatchFused(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle atlas,gfx::TextureHandle depth,gfx::TextureHandle surface,
 gfx::TextureHandle output,const CompactAtlas& layout,FusedUniforms u,
 uint32_t w,uint32_t h,uint32_t budget,gfx::BufferHandle rays={},uint64_t rayCapacity=0){
 if(rays.valid()&&rayCapacity<uint64_t(w)*h)return false;
 if(!pipeline.valid()||!atlas.valid()||!depth.valid()||!surface.valid()||!output.valid()||
 output.id==atlas.id||output.id==depth.id||output.id==surface.id||
 !layout.count||layout.count>15||!w||!h||w>16384||h>16384||!budget||budget>256||
 u.flags[0]>2||u.flags[1]>1||u.flags[2]>1||u.flags[3]>1||
 !dev.supportsCompute()||!dev.gpuHealthy()) return false;
 for(float x:u.vp) if(!std::isfinite(x)) return false;
 for(float x:u.invVP) if(!std::isfinite(x)) return false;
 for(float x:u.eye) if(!std::isfinite(x)) return false;
 for(float x:u.light) if(!std::isfinite(x)) return false;
 for(float x:u.params) if(!std::isfinite(x)||x<0) return false;
 if(u.params[0]<=0||u.params[3]>=1) return false;
 uint32_t lw=layout.levels[0].width,lh=layout.levels[0].height;
 if(!lw||!lh||w>lw||h>lh) return false;
 u.extent[0]=lw;u.extent[1]=lh;u.extent[2]=layout.count;u.extent[3]=budget;
 for(uint32_t i=0;i<layout.count;++i){
  auto r=layout.levels[i];
  if(r.width!=lw||r.height!=lh||uint64_t(r.x)+lw>layout.width||uint64_t(r.y)+lh>layout.height) return false;
  u.rects[i][0]=r.x;u.rects[i][1]=r.y;u.rects[i][2]=lw;u.rects[i][3]=lh;
  if(i+1==layout.count&&(lw!=1||lh!=1)) return false;
  lw=(lw+1)/2;lh=(lh+1)/2;
 }
 u.frame[1]=w;u.frame[2]=h;
 if(!dev.beginCompute(pipeline)) return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,output)) return false;
 int base=dev.info().backend==gfx::Backend::Metal?1:0;
 dev.setComputeTexture(base,atlas);dev.setComputeTexture(base+1,depth);dev.setComputeTexture(base+2,surface);
 if(rays.valid())dev.setComputeBuffer(0,rays);
 dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(w,h);
}
}

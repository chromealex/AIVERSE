#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiSampleDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiGBufferUniforms {
 float inverseViewProjection[4][4]{}; // rows
 float gridFromWorld[3][4]{};
 float eye[4]{};
 float depthParams[4]{}; // NDC scale, bias, clear depth, UV Y sign
 uint32_t extent[4]{}; // width, height, grid slot, reserved
 uint32_t revision[4]{};
};
static_assert(sizeof(DdgiGBufferUniforms)==176);
inline gfx::ComputeHandle createDdgiGBufferPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::pixelQueries(),"DDGI GBuffer queries");
}
inline bool dispatchDdgiGBuffer(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::TextureHandle depth,gfx::TextureHandle surface,
 gfx::BufferHandle queries,const DdgiGBufferUniforms& u,uint32_t capacity){
 uint64_t n=uint64_t(u.extent[0])*u.extent[1];
 if(!pipeline.valid()||!depth.valid()||!surface.valid()||depth.id==surface.id||!queries.valid()||!n||n>capacity||n>UINT32_MAX||!d.gpuHealthy())return false;
 for(auto& row:u.inverseViewProjection)for(float x:row)if(!std::isfinite(x))return false;
 for(auto& row:u.gridFromWorld)for(float x:row)if(!std::isfinite(x))return false;
 for(float x:u.eye)if(!std::isfinite(x))return false;
 for(float x:u.depthParams)if(!std::isfinite(x))return false;
 if(std::abs(u.depthParams[3])!=1||u.depthParams[0]<=0||u.depthParams[2]<0||u.depthParams[2]>1||(!u.revision[0]&&!u.revision[1]))return false;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 const int base=0;
 d.setComputeTexture(base,depth);d.setComputeTexture(base+1,surface);d.setComputeBuffer(0,queries);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(uint32_t(n),1);
}
}

#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/mixed_screen.h"
#include "LumaWeaveHybridCompactAtlas.h"
#include "../gfx/Gfx.h"
#include <string>
#include <cmath>
namespace nemi::render::hybrid {
struct alignas(16) TraceUniforms {
 uint32_t rects[15][4]{};
 uint32_t extent[4]{}; // base width,height,levels,budget
 float params[4]{}; // thickness,startT
};
static_assert(sizeof(TraceUniforms)==272);
inline gfx::ComputeHandle createTracePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()) return {};
 if(dev.info().backend!=gfx::Backend::Metal && dev.info().backend!=gfx::Backend::Vulkan) return {};
 return compute::createPipeline(dev,compute::mixed_screen::march(),"LumaWeave hybrid trace");
}
// Caller guarantees matching ray/output extents, valid packed atlas and GPU visibility.
// Output RGBA32F: status, projected segment t, confidence, visits.
inline bool dispatchTrace(gfx::Device& dev,gfx::ComputeHandle pipeline,
 gfx::TextureHandle atlas,gfx::TextureHandle starts,gfx::TextureHandle ends,
 gfx::TextureHandle output,const CompactAtlas& layout,uint32_t w,uint32_t h,
 uint32_t budget,float thickness,float startT){
 if(!pipeline.valid()||!atlas.valid()||!starts.valid()||!ends.valid()||!output.valid()||
 output.id==atlas.id||output.id==starts.id||output.id==ends.id||
 !w||!h||!layout.count||layout.count>15||!budget||budget>256||
 !std::isfinite(thickness)||thickness<0||!std::isfinite(startT)||startT<0||startT>=1||
 !dev.gpuHealthy()) return false;
 TraceUniforms u{};
 for(uint32_t i=0;i<layout.count;++i){
  auto r=layout.levels[i];u.rects[i][0]=r.x;u.rects[i][1]=r.y;
  u.rects[i][2]=r.width;u.rects[i][3]=r.height;
 }
 u.extent[0]=layout.levels[0].width;u.extent[1]=layout.levels[0].height;
 u.extent[2]=layout.count;u.extent[3]=budget;
 u.params[0]=thickness;u.params[1]=startT;
 if(!dev.beginCompute(pipeline)) return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 if(!dev.bindComputeStorageTexture(0,output)) return false;
 int base=dev.info().backend==gfx::Backend::Metal?1:0;
 dev.setComputeTexture(base,atlas);dev.setComputeTexture(base+1,starts);dev.setComputeTexture(base+2,ends);
 dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(w,h);
}
}

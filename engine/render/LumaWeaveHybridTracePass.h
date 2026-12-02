#pragma once
#include "LumaWeaveHybridScreenShaders.h"
#include "LumaWeaveHybridCompactAtlas.h"
#include "../gfx/Gfx.h"
#include <string>
#include <cmath>
namespace aiverse::render::hybrid {
struct alignas(16) TraceUniforms {
 uint32_t rects[15][4]{};
 uint32_t extent[4]{}; // base width,height,levels,budget
 float params[4]{}; // thickness,startT
};
static_assert(sizeof(TraceUniforms)==272);
inline std::string traceMetalSource(){
 return std::string(screenTraceMetal)+R"MSL(
struct TraceU { uint4 rects[15]; uint4 extent; float4 params; };
kernel void traceMain(texture2d<float,access::write> dst [[texture(0)]],
 texture2d<float,access::read> atlas [[texture(4)]],
 texture2d<float,access::read> starts [[texture(5)]],
 texture2d<float,access::read> ends [[texture(6)]],
 constant TraceU& u [[buffer(8)]],uint2 p [[thread_position_in_grid]]){
 if(any(p>=uint2(dst.get_width(),dst.get_height()))) return;
 float4 a=starts.read(p),b=ends.read(p);
 float4 r=float4(3,0,0,0);
 if(a.w>0 && all(isfinite(a)) && all(isfinite(b)) && a.z>=0 && a.z<=1 && b.z>=0 && b.z<=1)
 r=hybridTrace(atlas,u.rects,a.xyz,b.xyz,u.extent.xy,u.extent.z,u.extent.w,u.params.x,u.params.y);
 dst.write(r,p);
}
)MSL";
}
inline std::string traceGLSLSource(){
 return std::string(R"GLSL(#version 450
layout(local_size_x=8,local_size_y=8) in;
layout(binding=0,rgba32f) writeonly uniform image2D dst;
layout(binding=4) uniform sampler2D hybridDepthAtlas;
layout(binding=5) uniform sampler2D starts;
layout(binding=6) uniform sampler2D ends;
layout(std140,binding=16) uniform TraceU { uvec4 rects[15]; uvec4 extent; vec4 params; } u;
)GLSL")+screenTraceGLSL+R"GLSL(
void main(){
 ivec2 p=ivec2(gl_GlobalInvocationID.xy);
 if(any(greaterThanEqual(p,imageSize(dst)))) return;
 vec4 a=texelFetch(starts,p,0),b=texelFetch(ends,p,0);
 vec4 r=vec4(3,0,0,0);
 if(a.w>0 && !any(isnan(a)) && !any(isinf(a)) && !any(isnan(b)) && !any(isinf(b)) && a.z>=0 && a.z<=1 && b.z>=0 && b.z<=1)
 r=hybridTrace(u.rects,a.xyz,b.xyz,u.extent.xy,u.extent.z,u.extent.w,u.params.x,u.params.y);
 imageStore(dst,p,r);
}
)GLSL";
}
inline gfx::ComputeHandle createTracePipeline(gfx::Device& dev){
 if(!dev.supportsCompute()||!dev.gpuHealthy()) return {};
 if(dev.info().backend!=gfx::Backend::Metal && dev.info().backend!=gfx::Backend::Vulkan) return {};
 auto m=traceMetalSource(),g=traceGLSLSource();
 gfx::ComputeDesc d{};d.msl=m.c_str();d.glsl=g.c_str();d.label="LumaWeave hybrid trace";
 d.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;
 return dev.createCompute(d);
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
 int base=dev.info().backend==gfx::Backend::Metal?4:0;
 dev.setComputeTexture(base,atlas);dev.setComputeTexture(base+1,starts);dev.setComputeTexture(base+2,ends);
 dev.setComputeUniforms(&u,sizeof u);
 return dev.dispatchChecked(w,h);
}
}

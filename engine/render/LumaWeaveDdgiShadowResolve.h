#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_lamps.h"
#include "LumaWeaveDdgiShadowTrace.h"
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createDdgiShadowResolvePipeline(gfx::Device& d,bool scatter){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,scatter?compute::probe_lamps::shadows():compute::probe_lamps::beforeShadows(),"DDGI shadow resolve");
}
inline bool dispatchDdgiShadowResolve(gfx::Device& d,gfx::ComputeHandle init,gfx::ComputeHandle scatter,
 gfx::BufferHandle candidates,gfx::BufferHandle hits,gfx::BufferHandle counter,gfx::BufferHandle visibility,
 uint32_t count,uint32_t capacity,uint32_t queueCapacity,uint32_t hitCapacity,float traceLimit){
 if(!init.valid()||!scatter.valid()||!count||count>capacity||!queueCapacity||queueCapacity>hitCapacity||
 !std::isfinite(traceLimit)||traceLimit<=0||!d.gpuHealthy())return false;
 gfx::BufferHandle h[]={candidates,hits,counter,visibility};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!d.beginCompute(init))return false;
 d.setComputeBuffer(0,candidates);d.setComputeBuffer(1,visibility);
 uint32_t n[4]={count,0,0,0};d.setComputeUniforms(n,sizeof n);
 bool ok=d.dispatchChecked(count,1);d.endCompute();if(!ok)return false;
 if(!d.beginCompute(scatter))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
 struct alignas(16) U{uint32_t counts[4];float params[4];} u{{count,queueCapacity,0,0},{traceLimit,0,0,0}};
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(queueCapacity,1);
}
}

#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/probe_light.h"
#include "LumaWeaveDdgiSampleDispatch.h"
namespace nemi::render::hybrid {
struct alignas(16) DdgiComposeUniforms {
 float originSpacing[4]{},params[4]{}; // fade cells
 uint32_t dims[4]{},identity[4]{};
};
static_assert(sizeof(DdgiComposeUniforms)==64);
inline gfx::ComputeHandle createDdgiComposePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::probe_light::twoGrids(),"DDGI cascade compose");
}
// Compose from coarsest to finest, with distinct output and initialized inputs.
inline bool dispatchDdgiCompose(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::BufferHandle queries,
 gfx::BufferHandle fine,gfx::BufferHandle coarse,gfx::BufferHandle dst,const DdgiVolume& volume,
 uint32_t gridSlot,uint32_t count,uint32_t capacity,float fadeCells){
 gfx::BufferHandle h[]={queries,fine,coarse,dst};
 for(int i=0;i<4;++i){if(!h[i].valid())return false;for(int j=0;j<i;++j)if(h[i].id==h[j].id)return false;}
 if(!pipeline.valid()||!count||count>capacity||!volume.revision()||!std::isfinite(fadeCells)||fadeCells<=0||!d.gpuHealthy())return false;
 DdgiComposeUniforms u{};auto& v=volume.desc();
 for(int i=0;i<3;++i){u.dims[i]=v.dimensions[i];u.originSpacing[i]=float(v.origin[i]);if(u.dims[i]<2||!std::isfinite(u.originSpacing[i]))return false;}
 u.originSpacing[3]=float(v.spacing);if(!std::isfinite(u.originSpacing[3])||u.originSpacing[3]<=0)return false;
 u.dims[3]=count;u.params[0]=fadeCells;u.identity[0]=gridSlot;u.identity[1]=uint32_t(volume.revision());u.identity[2]=uint32_t(volume.revision()>>32);
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 for(int i=0;i<4;++i)d.setComputeBuffer(i,h[i]);
 d.setComputeUniforms(&u,sizeof u);return d.dispatchChecked(count,1);
}
}

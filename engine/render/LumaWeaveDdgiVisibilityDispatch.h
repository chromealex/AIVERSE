#pragma once
#include "LumaWeaveDdgiVisibility.h"
#include "LumaWeaveDdgiIrradianceDispatch.h"
#include <cmath>
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createDdgiVisibilityPipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=ddgiVisibilitySource(true),g=ddgiVisibilitySource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="DDGI visibility";desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;
 return d.createCompute(desc);
}
inline gfx::TextureHandle allocateDdgiVisibility(gfx::Device& d,const DdgiAtlasLayout& a,uint64_t budget){
 if(!validDdgiAtlas(a)||a.bytes>budget||!d.gpuHealthy())return {};
 gfx::TextureDesc desc{};desc.width=a.width;desc.height=a.height;desc.format=gfx::PixelFormat::RGBA16F;
 desc.filter=gfx::Filter::Nearest;desc.storage=true;desc.label="DDGI visibility atlas";
 return d.createTexture(desc);
}
// Trace distance must equal the distance used for the supplied hit batch.
// Caller owns initialization, actual capacities, and GPU resource lifetime.
inline bool dispatchDdgiVisibility(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::TextureHandle atlas,
 gfx::BufferHandle rays,gfx::BufferHandle hits,const DdgiAtlasLayout& a,DdgiUpdateBatch b,
 uint32_t rayCapacity,uint32_t hitCapacity,float traceDistance,float exponent,uint64_t maxOps){
 uint64_t n=uint64_t(b.probes)*b.raysPerProbe;
 if(!validDdgiAtlas(a)||!pipeline.valid()||!atlas.valid()||!rays.valid()||!hits.valid()||
 rays.id==hits.id||!n||n>UINT32_MAX/2u||n>rayCapacity||n>hitCapacity||
 uint64_t(b.first)+b.probes>a.probes||!std::isfinite(traceDistance)||traceDistance<=0||
 !std::isfinite(exponent)||exponent<=0||exponent>128||!d.gpuHealthy())return false;
 uint64_t threads=uint64_t(b.probes)*a.stride*a.stride;
 if(threads>UINT32_MAX||threads>maxOps/b.raysPerProbe)return false;
 DdgiVisibilityUniforms u{};
 u.tile[0]=a.resolution;u.tile[1]=a.stride;u.tile[2]=a.columns;u.tile[3]=a.probes;
 u.batch[0]=b.first;u.batch[1]=b.probes;u.batch[2]=b.raysPerProbe;
 u.params[0]=traceDistance;u.params[1]=exponent;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!d.bindComputeStorageTexture(0,atlas))return false;
 d.setComputeBuffer(0,rays);d.setComputeBuffer(1,hits);d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(uint32_t(threads),1);
}
}

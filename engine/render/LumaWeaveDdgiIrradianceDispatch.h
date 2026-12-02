#pragma once
#include "LumaWeaveDdgiIrradiance.h"
#include "LumaWeaveDdgiRays.h"
#include "../gfx/Gfx.h"
namespace aiverse::render::hybrid {
inline gfx::ComputeHandle createDdgiIrradiancePipeline(gfx::Device& d){
 if(!d.supportsCompute()||!d.gpuHealthy()||(d.info().backend!=gfx::Backend::Metal&&d.info().backend!=gfx::Backend::Vulkan))return {};
 auto m=ddgiIrradianceSource(true),g=ddgiIrradianceSource(false);
 gfx::ComputeDesc desc{};desc.msl=m.c_str();desc.glsl=g.c_str();
 desc.label="DDGI irradiance";desc.vulkanLayout=gfx::VulkanComputeLayout::TextureResources;
 return d.createCompute(desc);
}
inline bool validDdgiAtlas(const DdgiAtlasLayout& a){
 return a.probes&&a.resolution>=2&&a.resolution<=64&&a.stride==a.resolution+2&&a.columns&&a.rows&&
 uint64_t(a.columns)*a.rows>=a.probes&&uint64_t(a.columns)*a.stride==a.width&&
 uint64_t(a.rows)*a.stride==a.height&&a.width<=16384&&a.height<=16384&&
 a.bytes==uint64_t(a.width)*a.height*8;
}
inline gfx::TextureHandle allocateDdgiIrradiance(gfx::Device& d,const DdgiAtlasLayout& a,uint64_t budget){
 if(!validDdgiAtlas(a)||a.bytes>budget||!d.gpuHealthy())return {};
 gfx::TextureDesc desc{};desc.width=a.width;desc.height=a.height;desc.format=gfx::PixelFormat::RGBA16F;
 desc.filter=gfx::Filter::Nearest;desc.storage=true;desc.label="DDGI irradiance atlas";
 return d.createTexture(desc);
}
// Caller owns texture initialization, actual capacities and submission lifetime.
// Only the requested probe tiles are overwritten.
inline bool dispatchDdgiIrradiance(gfx::Device& d,gfx::ComputeHandle pipeline,gfx::TextureHandle atlas,
 gfx::BufferHandle rays,gfx::BufferHandle radiance,const DdgiAtlasLayout& a,DdgiUpdateBatch b,
 uint32_t rayCapacity,uint32_t radianceCapacity,uint64_t maxIntegrationOps){
 uint64_t n=uint64_t(b.probes)*b.raysPerProbe;
 if(!validDdgiAtlas(a)||!pipeline.valid()||!atlas.valid()||!rays.valid()||!radiance.valid()||
 rays.id==radiance.id||!n||n>UINT32_MAX/2u||n>rayCapacity||n>radianceCapacity||
 uint64_t(b.first)+b.probes>a.probes||!d.gpuHealthy())return false;
 uint64_t threads=uint64_t(b.probes)*a.stride*a.stride;
 if(threads>UINT32_MAX||threads>maxIntegrationOps/b.raysPerProbe)return false;
 DdgiIrradianceUniforms u{};
 u.layout[0]=a.resolution;u.layout[1]=a.stride;u.layout[2]=a.columns;u.layout[3]=a.probes;
 u.batch[0]=b.first;u.batch[1]=b.probes;u.batch[2]=b.raysPerProbe;
 if(!d.beginCompute(pipeline))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{d};
 if(!d.bindComputeStorageTexture(0,atlas))return false;
 d.setComputeBuffer(0,rays);d.setComputeBuffer(1,radiance);d.setComputeUniforms(&u,sizeof u);
 return d.dispatchChecked(uint32_t(threads),1);
}
}

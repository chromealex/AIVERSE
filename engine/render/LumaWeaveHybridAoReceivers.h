#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridEvidenceConvert.h"
#include "LumaWeaveHybridAoComputeBackend.h"
#include "HybridAoReceiverRegion.h"
namespace nemi::render::hybrid {
struct alignas(16) HybridAoReceiverParams{
 float inverseViewProjection[16];
 uint32_t dimensions[4]; // low width,height, full width,height
 float settings[4]; // radius,bias,epsilon, clear depth
 uint32_t flags[4]; // flip Y, zero-to-one clip depth, region enabled, vertical bound
 float receiverBounds[4]{}; // strict interior in render-space X/Z
 float receiverYBounds[4]{}; // minY,maxY,0,0
};
static_assert(sizeof(HybridAoReceiverParams)==144);
inline gfx::ComputeHandle createHybridAoReceivers(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,1,2))return {};
 return compute::createPortablePicturePipeline(dev,compute::ao_screen::ask(),"Hybrid AO G-buffer receivers");
}
inline bool dispatchHybridAoReceivers(gfx::Device& dev,gfx::ComputeHandle p,gfx::TextureHandle depth,gfx::TextureHandle surface,HybridLightingBuffer out,const HybridAoReceiverParams& u,uint64_t budget){
 uint64_t n=uint64_t(u.dimensions[0])*u.dimensions[1];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!depth.valid()||!surface.valid()||depth.id==surface.id||!out.handle.valid()||!n||n>UINT32_MAX||n>budget||n>out.bytes/48||!u.dimensions[2]||!u.dimensions[3]||u.dimensions[0]>u.dimensions[2]||u.dimensions[1]>u.dimensions[3]||u.flags[0]>1||u.flags[1]>1||!(u.settings[0]>0&&u.settings[0]<=1e6&&u.settings[1]>=0&&u.settings[1]<u.settings[0]&&u.settings[2]>0&&u.settings[2]<u.settings[0]&&u.settings[3]>=0&&u.settings[3]<=1))return false;
 if(u.flags[2]>1||u.flags[3]>u.flags[2]||
    (u.flags[2]&&!validHybridAoReceiverBounds(u.receiverBounds))||
    (u.flags[3]&&!validHybridAoReceiverYBounds(u.receiverYBounds)))return false;
 for(float v:u.inverseViewProjection)if(!std::isfinite(v))return false;
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 dev.setComputeTexture(0,depth);dev.setComputeTexture(1,surface);dev.setComputeBuffer(0,out.handle);dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
// Host certifies texture dimensions, depth convention and matching TLAS
// coordinate frame. Signed octahedral world normals; invalid sky emits zero.
}

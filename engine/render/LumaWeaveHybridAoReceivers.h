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
bool dispatchHybridAoReceivers(gfx::Device& dev,gfx::ComputeHandle p,gfx::TextureHandle depth,gfx::TextureHandle surface,HybridLightingBuffer out,const HybridAoReceiverParams& u,uint64_t budget);
// Host certifies texture dimensions, depth convention and matching TLAS
// coordinate frame. Signed octahedral world normals; invalid sky emits zero.
}

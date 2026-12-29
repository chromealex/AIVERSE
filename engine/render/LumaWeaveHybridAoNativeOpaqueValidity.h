#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "LumaWeaveHybridAoGpuBuild.h"

namespace nemi::render::hybrid {
// Global conjunction over EVERY staged triangle. No atomics, no CPU
// readback, no uninitialized flags. Each invocation reduces up to 128
// words; distinct fenced buffers ping-pong until exactly one word remains.
struct HybridAoNativeValidityLayout {
 uint32_t triangles{},aWords{},bWords{};
 uint64_t work{};
 bool valid()const{return triangles&&work;}
 uint64_t bytes()const{return 4ull*(uint64_t(aWords)+bWords+1);}
};
HybridAoNativeValidityLayout hybridAoNativeValidityLayout(uint32_t count); // engine/fledge/ao_hardware.fdg
struct HybridAoNativeValidityBuffers {HybridLightingBuffer a{},b{},global{};};
inline gfx::ComputeHandle createHybridAoNativeValidityReduce(gfx::Device& d){
 if(!hybridAoComputeBackend(d,2))return {};
 return compute::createPipeline(d,compute::ao_hardware::allRight(),"Native AO global staged triangle validity");
}
bool encodeHybridAoNativeValidityReduce(gfx::Device& d,gfx::ComputeHandle pipeline,
 HybridLightingBuffer perTriangle,const HybridAoNativeValidityBuffers& scratch,uint32_t triangles,uint64_t workBudget);
}

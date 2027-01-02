#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_hardware.h"
#include "engine/render/shaders/generated/ray_asks.h"
#include "LumaWeaveHybridAoNativeOpaqueOwner.h"
#include "LumaWeaveHybridNativeQuery.h"

namespace nemi::render::hybrid {
// Dedicated opaque hardware query, no bindless materials/reflection TLAS.
// A globally invalid staged scene emits only unknown candidates, including
// rays nowhere near the malformed primitive. Validity is GPU authored.
inline gfx::ComputeHandle createHybridAoNativeOpaqueQuery(gfx::Device& d){
#if defined(__EMSCRIPTEN__)
 (void)d;return {};
#else
 const auto backend=d.info().backend;
 if(!d.gpuHealthy()||!d.supportsCompute()||!d.info().rayTracing||!d.info().rayTracingHardware||
    (backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(d,compute::ray_asks::trianglesChecked(),"Native opaque AO guarded hardware candidates");
#endif
}
bool dispatchHybridAoNativeOpaqueQuery(gfx::Device& d,gfx::ComputeHandle pipeline,
 const HybridAoNativeOpaquePublication& scene,uint64_t world,uint64_t token,
 HybridLightingBuffer rays,HybridLightingBuffer hits,uint32_t count,uint64_t workBudget);
// Hardware candidate vs the independently conservative software traversal
// of the SAME rays. An accepted candidate copies the software evidence
// exactly (including distance). This is an image/evidence validation path,
// NOT an acceleration claim and NOT an independent native miss proof.
// Unknown reference never becomes known. Known disagreement sets conflict;
// unavailable/invalid native coverage remains unknown. The caller retains
// the independent reference for fallback; no second HDR application.
inline gfx::ComputeHandle createHybridAoNativeOpaqueCompare(gfx::Device& d){
 if(!hybridAoComputeBackend(d,5))return {};
 return compute::createPipeline(d,compute::ao_hardware::compare(),"Native AO software concordance");
}
struct HybridAoNativeOpaqueValidationBuffers {
 HybridLightingBuffer rays{},hits{},reference{},accepted{};
};
bool encodeHybridAoNativeOpaqueValidation(gfx::Device& d,
 gfx::ComputeHandle query,gfx::ComputeHandle softwareTrace,gfx::ComputeHandle compare,
 const HybridAoNativeOpaquePublication& native,const HybridAoSoftwareScene& software,uint64_t token,
 const HybridAoNativeOpaqueValidationBuffers& b,uint32_t count,float error,float tolerance,uint64_t workBudget);
}

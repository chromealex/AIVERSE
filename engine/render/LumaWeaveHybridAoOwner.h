#pragma once
#include "LumaWeaveHybridAoRuntime.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include <array>
#include <type_traits>
namespace aiverse::render::hybrid {
// One request per view. The host certifies the current material-aware
// snapshot and its coverage; availability of a TLAS alone is not proof.
struct HybridAoViewRequest {
 uint32_t width{},height{},samples{};
 uint64_t memoryBudget{},workBudget{};
 float radius{1},bias{0.01f},epsilon{0.001f},clearDepth{1};
 float distanceError{},tolerance{0.01f};
 bool certifiedMaterialRecords{},completeCoverage{};
 bool baseValid() const {
  uint64_t pixels=uint64_t(width)*height;
  if(!pixels||!samples||samples>1024||pixels>UINT32_MAX/(4ull*samples))return false;
  return certifiedMaterialRecords&&radius>0&&radius<=1e6&&bias>=0&&bias<radius&&epsilon>0&&epsilon<radius&&
   clearDepth>=0&&clearDepth<=1&&distanceError>=0&&distanceError<=1e6&&tolerance>=0&&tolerance<=1e6;
 }
 bool valid()const{
  const uint64_t n=uint64_t(width)*height;
  return baseValid()&&n<=memoryBudget/(96+256ull*samples)&&n<=workBudget/(1+12ull*samples);
 }
 bool validForSoftware(uint32_t visits,bool instanced=false,bool cutout=false,bool transmission=false)const{
  const uint64_t n=uint64_t(width)*height;
  return baseValid()&&completeCoverage&&(!transmission||cutout)&&visits&&visits<=65536&&
   n<=memoryBudget/(96+64ull*samples)&&n<=workBudget/(1+(3+(transmission?kHybridAoTransmissionVisitWork:cutout?kHybridAoAlphaVisitWork:instanced?24ull:10ull)*visits)*samples);
 }
};
struct HybridAoFrameResult {bool encoded{},consumed{},fenced{};};
// Fixed-size owner-thread pool: no CPU waits, unbounded allocations, or
// in-flight overwrite. Scratch is shareable between views after completion;
// this is NOT a temporal history registry.
class HybridAoOwner {
 std::array<HybridAoRuntime,3> slots_{};
 gfx::Device* device_{};
public:
 HybridAoOwner()=default;
 HybridAoOwner(const HybridAoOwner&)=delete;
 HybridAoOwner& operator=(const HybridAoOwner&)=delete;
 uint64_t bytes() const {uint64_t n=0;for(const auto& s:slots_)n+=s.bytes();return n;}
 template<class Consumer>
 HybridAoFrameResult run(gfx::Device& dev,const RtFrameResources& scene,
  gfx::TextureHandle depth,gfx::TextureHandle surface,const HybridAoReceiverParams& receiver,
  const HybridAoViewRequest& request,uint32_t frame,Consumer&& consume){
  HybridAoFrameResult result{};
  const auto backend=dev.info().backend;
  const uint64_t fence=dev.gpuSubmissionFence(),completed=dev.gpuCompletedFence();
  if((device_&&device_!=&dev)||!fence||completed>=fence||!dev.gpuHealthy()||
   !dev.supportsCompute()||!dev.info().rayTracing||
   (backend!=gfx::Backend::Metal&&backend!=gfx::Backend::Vulkan)||
   !request.valid()||!scene.available||!scene.textureCapacity||!depth.valid()||
   !surface.valid()||depth.id==surface.id||receiver.dimensions[0]!=request.width||
   receiver.dimensions[1]!=request.height)return result;
  const auto caps=dev.textureTableCaps();
  if(!caps.supported||scene.textureCapacity>caps.maxTextures)return result;
  const uint32_t pixels=uint32_t(uint64_t(request.width)*request.height);
  const uint64_t need=uint64_t(pixels)*(96+256ull*request.samples);
  HybridAoRuntime* chosen=nullptr;
  for(auto& s:slots_)if(s.compatible(pixels,request.samples,scene.textureCapacity)&&s.canRetire(completed)){
   chosen=&s;break;
  }
  // Release only proven completed slots, and only when needed. A reduced
  // budget does not authorize destroying in-flight or quarantined resources.
  for(auto& s:slots_)if(&s!=chosen&&s.bytes()&&s.canRetire(completed)&&
   (bytes()>request.memoryBudget||(!chosen&&need>request.memoryBudget-bytes())))
   s.shutdownAfterGpuIdle();
  if(bytes()>request.memoryBudget)return result;
  if(!chosen){
   for(auto& s:slots_)if(!s.bytes()&&s.canRetire(completed)){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(s.canRetire(completed)){
    s.shutdownAfterGpuIdle();chosen=&s;break;
   }
   if(!chosen||need>request.memoryBudget-bytes())return result;
   device_=&dev;
   // Failed allocations remain charged and quarantined until genuine idle.
   if(!chosen->initialize(dev,pixels,request.samples,scene.textureCapacity,
                          request.memoryBudget-bytes()))return result;
  }
  HybridNativePackParams pack{};
  pack.counts[1]=1;pack.counts[2]=request.completeCoverage?1u:0u;
  pack.settings[0]=request.distanceError;
  // Vulkan dispatch inserts compute-to-compute barriers; Metal ends each
  // compute encoder before starting the next one on the same command buffer.
  // Consumer is synchronous encoding only; never retain the borrowed buffer.
  try {
   result.encoded=chosen->encode(scene,depth,surface,receiver,pack,request.samples,
      frame,completed,request.tolerance,request.workBudget,[&](){return dev.gpuHealthy();});
   if(result.encoded){
    if constexpr(std::is_invocable_r_v<bool,Consumer&,gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t,uint32_t>)
     result.consumed=consume(dev,chosen->result(),chosen->receiverResult(),request.width,request.height);
    else result.consumed=consume(dev,chosen->result(),request.width,request.height);
   }
  } catch(...) {result.consumed=false;}
  if(chosen->pending())result.fenced=chosen->finish(fence);
  return result;
 }
 bool canShutdown(uint64_t completed) const {
  for(const auto& s:slots_)if(!s.canRetire(completed))return false;
  return true;
 }
 bool shutdown(uint64_t completed){
  if(!canShutdown(completed))return false;
  shutdownAfterGpuIdle();return true;
 }
 // Only after host-proven full GPU idle, including all consumers.
 void shutdownAfterGpuIdle(){
  for(auto& s:slots_)s.shutdownAfterGpuIdle();
  device_=nullptr;
 }
};
}

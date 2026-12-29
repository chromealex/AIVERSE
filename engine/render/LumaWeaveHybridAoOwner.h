#pragma once
#include "LumaWeaveHybridAoReceivers.h"
#include "LumaWeaveHybridAoAlphaAbi.h"
#include <functional>
#include <memory>
namespace nemi::render::hybrid {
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
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/mixed_rays.fdg
public:
 // The answer and the receivers, width and height; whether the picture was changed with them. It must not keep the buffers.
 using Consumer=std::function<bool(gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t,uint32_t)>;
 HybridAoOwner();
 ~HybridAoOwner();
 HybridAoOwner(const HybridAoOwner&)=delete;
 HybridAoOwner& operator=(const HybridAoOwner&)=delete;
 uint64_t bytes() const;
 HybridAoFrameResult run(gfx::Device& dev,const RtFrameResources& scene,
  gfx::TextureHandle depth,gfx::TextureHandle surface,const HybridAoReceiverParams& receiver,
  const HybridAoViewRequest& request,uint32_t frame,const Consumer& consume);
 bool canShutdown(uint64_t completed) const;
 bool shutdown(uint64_t completed);
 // Only after host-proven full GPU idle, including all consumers.
 void shutdownAfterGpuIdle();
};
}

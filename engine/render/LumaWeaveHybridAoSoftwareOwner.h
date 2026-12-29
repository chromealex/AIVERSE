#pragma once
#include "LumaWeaveHybridAoSoftwareTrace.h"
#include <functional>
#include <memory>
namespace nemi::render::hybrid {
// Optional exact GPU trace scope, excluding receiver generation, weighted
// resolve and HDR composition. Never substitute CPU/whole-frame timing.
struct HybridAoTraceMeasurement {uint64_t tag{},fence{};};
// Owns AO scratch only. Geometry uses the same immutable BVH snapshot as
// SDF generation/attribution. No TLAS, bindless textures or RT capability.
class HybridAoSoftwareOwner {
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/ao_frames.fdg
public:
 // The answer and the receivers, width and height; whether the picture was changed with them.
 using Consumer=std::function<bool(gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t,uint32_t)>;
 // Borrows exactly the existing raw rays and evidence after the picture, for diagnostics.
 using Observer=std::function<void(gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t)>;
 // Another way to trace: may write evidence only, never HDR. If it refuses, software overwrites the whole output.
 using Tracer=std::function<bool(gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t)>;
 HybridAoSoftwareOwner();
 ~HybridAoSoftwareOwner();
 HybridAoSoftwareOwner(const HybridAoSoftwareOwner&)=delete;
 HybridAoSoftwareOwner& operator=(const HybridAoSoftwareOwner&)=delete;
 uint64_t bytes()const;
 HybridAoFrameResult run(gfx::Device& d,const HybridAoSoftwareScene& scene,uint64_t token,
  gfx::TextureHandle depth,gfx::TextureHandle surface,const HybridAoReceiverParams& receiver,
  const HybridAoViewRequest& request,uint32_t frame,const Consumer& consume,const Observer& observe={},const Tracer& traceOverride={},
  HybridAoTraceMeasurement* measurement=nullptr);
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
};
}

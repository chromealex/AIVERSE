#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoTemporal.h"
#include "LumaWeaveAoMotionRaster.h"
#include <span>
namespace nemi::render::hybrid {
inline gfx::ComputeHandle createHybridAoRigidMotion(gfx::Device& dev){
 if(!dev.gpuHealthy()||!dev.supportsCompute()||(dev.info().backend!=gfx::Backend::Metal&&dev.info().backend!=gfx::Backend::Vulkan))return {};
 return compute::createPipeline(dev,compute::ao_screen::moved(),"Native AO rigid motion guide");
}
// Three fence-gated slots. CPU poses are uploaded outside render encoders;
// guide remains borrowed through the current submission and all AO consumers.
class HybridAoRigidMotionOwner {
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/ao_frames.fdg
public:
 HybridAoRigidMotionOwner();
 ~HybridAoRigidMotionOwner();
 HybridAoRigidMotionOwner(const HybridAoRigidMotionOwner&)=delete;
 HybridAoRigidMotionOwner& operator=(const HybridAoRigidMotionOwner&)=delete;
 uint64_t bytes()const;
 HybridAoMotionInput run(gfx::Device& dev,gfx::TextureHandle identity,std::span<const HybridAoRigidMotionRow> rows,
  HybridLightingBuffer receivers,const HybridAoReceiverParams& receiver,const HybridAoTemporalSettings& temporal,
  const HybridAoRigidMotionSettings& config);
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
};
}

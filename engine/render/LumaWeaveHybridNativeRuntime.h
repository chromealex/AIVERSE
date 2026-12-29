#pragma once
#include "LumaWeaveHybridNativeBatch.h"
#include <memory>
namespace nemi::render::hybrid {
// Owner thread, explicit idle shutdown. Caller fills leased rays and consumes
// result before finish; fence covers all accesses. No implicit CPU wait.
class HybridNativeRuntime {
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/mixed_rays.fdg
 friend struct HybridNativeAccess;
public:
 HybridNativeRuntime();
 ~HybridNativeRuntime();
 HybridNativeRuntime(const HybridNativeRuntime&)=delete;
 HybridNativeRuntime& operator=(const HybridNativeRuntime&)=delete;
 bool initialize(gfx::Device& dev,uint32_t capacity,uint32_t textures,uint64_t budget);
 bool acquire(uint64_t completed,HybridLightingBuffer& rays);
 bool encode(const RtFrameResources& scene,const HybridNativePackParams& params,uint64_t budget,const HybridOrder& order);
 HybridLightingBuffer result()const;
 bool finish(uint64_t fence);
 uint64_t bytes()const;
 void shutdownAfterGpuIdle();
};
}

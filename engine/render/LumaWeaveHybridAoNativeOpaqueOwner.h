#pragma once
#include "LumaWeaveHybridAoNativeOpaquePlan.h"
#include <memory>

namespace nemi::render::hybrid {
enum class HybridAoNativeOpaqueStatus:uint8_t {
 Idle,InvalidSnapshot,BudgetExceeded,Busy,AllocationFailed,StageFailed,BuildFailed,Encoded,Reused,Quarantined
};
// A native candidate, NOT a material/coverage/valid-miss certificate.
// GPU global validity is encoded, not CPU read back. Consumers must read
// the word and independently satisfy the native numerical evidence contract.
struct HybridAoNativeOpaquePublication {
 gfx::AccelerationStructureHandle tlas{};
 HybridLightingBuffer validity{},globalValidity{};
 uint64_t sourceId{},sceneToken{},submissionFence{},geometryRevision{};
 uint32_t triangles{},instances{};
 bool matches(uint64_t world,uint64_t token,uint64_t fence)const{
  return world&&token&&fence&&sourceId==world&&sceneToken==token&&submissionFence==fence&&
   geometryRevision&&triangles&&triangles<=4000000&&instances&&instances<=1024&&tlas.valid()&&
   validity.handle.valid()&&triangles<=validity.bytes/4&&globalValidity.handle.valid()&&globalValidity.bytes>=4&&
   globalValidity.handle.id!=validity.handle.id;
 }
};
struct HybridAoNativeOpaqueOwnerStats {
 HybridAoNativeOpaqueStatus status{HybridAoNativeOpaqueStatus::Idle};
 uint64_t bytes{},stagingBytes{},buildBytes{},work{};
 uint32_t blas{},instances{};
 bool reused{};
};
// Fixed three immutable whole-scene generations. Only exact static snapshots
// may share a generation; no refit/compaction or in-flight writes. Explicit
// owner-thread shutdown, like the other Hybrid AO owners.
class HybridAoNativeOpaqueOwner {
public:
 HybridAoNativeOpaqueOwner();
 ~HybridAoNativeOpaqueOwner();
 HybridAoNativeOpaqueOwner(const HybridAoNativeOpaqueOwner&)=delete;
 HybridAoNativeOpaqueOwner& operator=(const HybridAoNativeOpaqueOwner&)=delete;
 uint64_t bytes()const;
 HybridAoNativeOpaqueOwnerStats stats()const;
 // Publish only outside encoders. A caller must consume in the current
 // ordered submission; the slot is pinned even if no consumer is invoked.
 std::optional<HybridAoNativeOpaquePublication> publish(gfx::Device& d,
  const HybridAoGpuGeometrySnapshot& snapshot,uint64_t token,uint64_t memoryBudget,uint64_t workBudget);
 void trimCompleted(uint64_t keepBytes);
 bool canShutdown(uint64_t completed)const;
 // Caller must prove full GPU idle, including all borrowed consumers.
 void shutdownAfterGpuIdle();
private:
 struct Kept;
 std::unique_ptr<Kept> kept_;
};
}

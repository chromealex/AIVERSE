#pragma once
#include "LumaWeaveHybridAoGeometryRing.h"
#include "LumaWeaveHybridAoGpuMorton.h"

namespace nemi::render::hybrid {
enum class HybridAoGpuBuildOperation : uint8_t { None, Reuse, SourceOrder, MortonBuild, MortonRefit };
struct HybridAoGpuBuildStats {
 HybridAoGpuBuildOperation operation{HybridAoGpuBuildOperation::None};
 uint64_t logicalWork{},allocatedBytes{};
 uint32_t triangles{},nodes{},mergeRounds{},refits{};
};
// Device-thread owner of GPU-built triangle/node buffers. Never overwrite an
// in-flight generation, including a failed build or a canceled PBR pass.
// The code is engine/fledge/ao_meshes.fdg.
class HybridAoGpuGeometryOwner {
public:
 HybridAoGpuGeometryOwner();
 ~HybridAoGpuGeometryOwner();
 HybridAoGpuGeometryOwner(const HybridAoGpuGeometryOwner&)=delete;
 HybridAoGpuGeometryOwner& operator=(const HybridAoGpuGeometryOwner&)=delete;
 uint64_t bytes()const;
 HybridAoPublicationStatus status()const;
 HybridAoGpuBuildStats stats()const;
 void trimCompleted(uint64_t target,uint64_t completed);
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGpuGeometrySnapshot& v,
   uint64_t token,uint64_t memoryBudget,uint64_t workBudget);
 bool canShutdown(uint64_t completed)const;
 void shutdownAfterGpuIdle();
private:
 struct Kept;
 std::unique_ptr<Kept> kept_;
};
}

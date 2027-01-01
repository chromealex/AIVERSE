#pragma once
#include "LumaWeaveHybridAoRegionalArena.h"
#include "LumaWeaveHybridAoInstanceBuild.h"
#include "LumaWeaveHybridAoGeometryRing.h"
#include "LumaWeaveHybridAoMortonScratch.h"
#include "LumaWeaveHybridAoQuality.h"
#include "LumaWeaveHybridAoAlphaGather.h"
#include <memory>
#include <optional>

namespace nemi::render::hybrid {
struct HybridAoRegionalStats {
 uint32_t cachedChunks{},reusedChunks{},builtChunks{},evictedChunks{};
 uint32_t mortonRebuiltChunks{},refittedChunks{},mergeRounds{};
 uint64_t mortonBytes{},permutationBytes{},scratchBytes{};
 uint32_t scratchSlots{},peakDirtyTriangles{};
 uint32_t qualityProbed{},qualityReceived{},qualityInvalid{},qualityStale{},qualityRebuilt{},qualityDeferred{};
 uint64_t qualityBytes{},alphaBytes{},retiredAtlasBytes{};
 uint32_t alphaAtlasUploads{};
 uint32_t activeAlphaTriangles{},activeTransmissionTriangles{};
 uint32_t activeTriangles{},activeNodes{},topNodes{},activeInstances{};
 uint64_t occupiedInstances{};
 bool topReused{};
 uint64_t logicalWork{},allocatedBytes{},occupiedTriangles{},occupiedNodes{};
};

// Device-thread persistent BLAS arena. A chunk version occupies disjoint
// triangle/node ranges; its last reader pins both ranges until completion.
// TLAS allocations share the node arena and obey the same fence rule.
// No geometry readback, storage compaction or per-view geometry flattening.
// Optional quality feedback reads only a bounded status batch asynchronously.
// The code is engine/fledge/ao_regions.fdg.
class HybridAoRegionalOwner {
public:
 HybridAoRegionalOwner();
 ~HybridAoRegionalOwner();
 HybridAoRegionalOwner(const HybridAoRegionalOwner&)=delete;
 HybridAoRegionalOwner& operator=(const HybridAoRegionalOwner&)=delete;
 uint64_t bytes()const;
 HybridAoPublicationStatus status()const;
 HybridAoRegionalStats stats()const;
 bool canShutdown(uint64_t completed)const;
 // Arena capacity is fixed while any version is live. Under mode switches
 // reclaim the entire completed arena; in-flight bytes remain charged.
 void trimCompleted(uint64_t target,uint64_t completed);
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGpuGeometrySnapshot& v,
                       uint64_t token,uint64_t memoryBudget,uint64_t workBudget);
 void shutdownAfterGpuIdle();
private:
 struct Kept;
 std::unique_ptr<Kept> kept_;
};
}

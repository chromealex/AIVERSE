#pragma once
#include "LumaWeaveHybridAoGpuMorton.h"
#include "LumaWeaveHybridAoGeometryRing.h"
#include <array>

namespace nemi::render::hybrid {
// Persistent permutation is 4 bytes per reserved triangle. The raw triangles
// and 2 key arrays are build-only scratch, shared by ordered dispatches within
// one submission. Independent slots for overlapping submissions; no waits.
struct HybridAoRegionalMortonMemory {
 uint64_t persistent{},scratch{};
 bool valid{};
};
HybridAoRegionalMortonMemory hybridAoRegionalMortonMemory(uint32_t arenaTriangles,uint32_t dirtyTriangles,bool sorting);

// The code is engine/fledge/ao_scratch.fdg.
class HybridAoMortonScratch {
public:
 struct Slot {
  HybridLightingBuffer raw{},keys[2]{};
  uint64_t bytes{},fence{};
  uint32_t capacity{};
  bool sorting{},ready{};
 };
 HybridAoMortonScratch()=default;
 HybridAoMortonScratch(const HybridAoMortonScratch&)=delete;
 HybridAoMortonScratch& operator=(const HybridAoMortonScratch&)=delete;
 uint64_t bytes()const;
 uint32_t slots()const;
 HybridAoPublicationStatus status()const{return HybridAoPublicationStatus(state_[0]);}
 bool aliases(gfx::BufferHandle h)const;
 // Release only proven completed slots, not the current submission even
 // when its last build pass has already been encoded.
 void trimCompleted(uint64_t target,uint64_t completed);
 bool canShutdown(uint64_t completed)const;
 // Non-mutating admission check, used to decide whether an advisory
 // quality rebuild fits without sacrificing the mandatory refit path.
 bool canPrepare(gfx::Device& d,uint32_t n,bool sorting,uint64_t budget)const;
 // Called before BLAS mutation. A null result with Ready means no dirty
 // geometry and thus no scratch needed. Other null results refuse admission.
 Slot* prepare(gfx::Device& d,uint32_t n,bool sorting,uint64_t budget);
 void quarantine();
 void shutdownAfterGpuIdle();
private:
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 int32_t state_[2]{}; // the status, and whether nobody knows what the card does
};
}

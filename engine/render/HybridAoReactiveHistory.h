#ifndef NEMI_ENGINE_RENDER_HYBRID_AO_REACTIVE_HISTORY_H_INCLUDED
#define NEMI_ENGINE_RENDER_HYBRID_AO_REACTIVE_HISTORY_H_INCLUDED
#pragma once
#include <array>
#include <cstdint>
#include <limits>
#include <optional>

namespace nemi::render::hybrid {
// Conservative world-space support of a changed occluder. These are not
// ray-tracing proxy surfaces. They only prohibit reuse of an old AO estimate.
inline constexpr uint32_t kHybridAoReactiveBoxes=8;
inline constexpr uint32_t kHybridAoReactivePoseSources=128;
// Fixed GPU spatial groups, stored after the temporal receiver pixels.
// Four membership checks per group (current/prior position x current/prior slot).
inline constexpr uint32_t kHybridAoPoseHistoryBoxes=4;
inline constexpr uint32_t kHybridAoPoseHistoryMembershipWork=4*kHybridAoPoseHistoryBoxes;
inline constexpr uint64_t hybridAoPoseHistoryBuildWork(uint32_t sources)noexcept{
 return kHybridAoPoseHistoryBoxes+2ull*sources;
}
struct HybridAoReactiveBox {
 std::array<float,3> lo{},hi{};
 bool valid()const noexcept;
 bool operator==(const HybridAoReactiveBox&)const=default;
 bool contains(float x,float y,float z)const noexcept;
 void merge(const HybridAoReactiveBox& other)noexcept;
};
// engine/fledge/ao_ranges.fdg
std::optional<HybridAoReactiveBox> hybridAoReactiveWorldBox(
 const std::array<float,16>& world,const float (&lo)[3],const float (&hi)[3],float halo)noexcept;
struct HybridAoReactiveHistory {
 uint64_t world{},revision{},sequence{},previousSequence{};
 float halo{};
 uint32_t count{};
 std::array<HybridAoReactiveBox,kHybridAoReactiveBoxes> boxes{};
 bool gpuBounds{}; // current and previous deformed support lives in GPU history slots
 uint32_t poseSources{};
 bool enabled()const noexcept{return world!=0;}
 bool valid()const noexcept; // engine/fledge/ao_capture.fdg
 bool matches(uint64_t w,uint64_t rev,uint64_t seq)const noexcept{
  return enabled()&&valid()&&world==w&&revision==rev&&sequence==seq;
 }
 // Never drops a changed source when the fixed packet fills: the last box
 // grows into a larger invalidation zone, possibly refusing more reuse.
 void add(HybridAoReactiveBox b)noexcept;
};
// Current view's pinned TLAS leaf addresses, in the same node arena that
// the software trace reads. A zero-source enabled packet represents an
// empty current set, NOT permission to forget last frame's occupied volume.
struct HybridAoReactiveGpuNodes {
 uint64_t world{},sequence{},submissionFence{};
 uint32_t count{};
 std::array<uint32_t,kHybridAoReactivePoseSources> leaves{};
 bool matches(const HybridAoReactiveHistory& proof,uint64_t fence,uint32_t nodeCount)const noexcept{
  if(!proof.valid()||!proof.gpuBounds||world!=proof.world||sequence!=proof.sequence||
     !fence||submissionFence!=fence||count!=proof.poseSources||count>leaves.size()||!nodeCount)return false;
  for(uint32_t i=0;i<count;++i)if(leaves[i]>=nodeCount)return false;
  return true;
 }
};
}
#endif

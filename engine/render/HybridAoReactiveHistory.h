#ifndef AIVERSE_ENGINE_RENDER_HYBRID_AO_REACTIVE_HISTORY_H_INCLUDED
#define AIVERSE_ENGINE_RENDER_HYBRID_AO_REACTIVE_HISTORY_H_INCLUDED
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>

namespace aiverse::render::hybrid {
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
 bool valid()const noexcept {
  for(unsigned k=0;k<3;++k)
   if(!std::isfinite(lo[k])||!std::isfinite(hi[k])||lo[k]>hi[k]||
      lo[k]<-2000000.f||hi[k]>2000000.f)return false;
  return true;
 }
 bool operator==(const HybridAoReactiveBox&)const=default;
 bool contains(float x,float y,float z)const noexcept {
  const float p[]={x,y,z};
  for(unsigned k=0;k<3;++k)if(!(p[k]>=lo[k]&&p[k]<=hi[k]))return false;
  return true;
 }
 void merge(const HybridAoReactiveBox& other)noexcept{
  for(unsigned k=0;k<3;++k){lo[k]=std::min(lo[k],other.lo[k]);hi[k]=std::max(hi[k],other.hi[k]);}
 }
};
inline std::optional<HybridAoReactiveBox> hybridAoReactiveWorldBox(
 const std::array<float,16>& world,const float (&lo)[3],const float (&hi)[3],float halo)noexcept{
 if(!(halo>0.f&&halo<=1024.f)||world[3]!=0||world[7]!=0||world[11]!=0||world[15]!=1)return std::nullopt;
 for(float x:world)if(!std::isfinite(x))return std::nullopt;
 for(unsigned k=0;k<3;++k)
  if(!std::isfinite(lo[k])||!std::isfinite(hi[k])||lo[k]>hi[k]||
     lo[k]<-1e6f||hi[k]>1e6f)return std::nullopt;
 HybridAoReactiveBox out{};
 for(unsigned r=0;r<3;++r){
  // Exact input float coefficients promoted to double. Interval bounds
  // include rotations, negative scales and shear; round outwards.
  double lower=world[12+r],upper=lower;
  for(unsigned c=0;c<3;++c){
   const double a=double(world[c*4+r])*lo[c],b=double(world[c*4+r])*hi[c];
   lower+=std::min(a,b);upper+=std::max(a,b);
  }
  if(!std::isfinite(lower)||!std::isfinite(upper)||lower< -1e6||upper>1e6)return std::nullopt;
  out.lo[r]=std::nextafter(float(lower-halo),-std::numeric_limits<float>::infinity());
  out.hi[r]=std::nextafter(float(upper+halo), std::numeric_limits<float>::infinity());
 }
 if(!out.valid())return std::nullopt;
 return out;
}
struct HybridAoReactiveHistory {
 uint64_t world{},revision{},sequence{},previousSequence{};
 float halo{};
 uint32_t count{};
 std::array<HybridAoReactiveBox,kHybridAoReactiveBoxes> boxes{};
 bool gpuBounds{}; // current and previous deformed support lives in GPU history slots
 uint32_t poseSources{};
 bool enabled()const noexcept{return world!=0;}
 bool valid()const noexcept{
  if(!enabled())return !revision&&!sequence&&!previousSequence&&halo==0&&!count&&!gpuBounds&&!poseSources;
  if(!revision||!sequence||revision>sequence||
     !(halo>0.f&&halo<=1024.f)||count>boxes.size()||
     poseSources>kHybridAoReactivePoseSources||(!gpuBounds&&poseSources)||
     (previousSequence?(previousSequence!=sequence-1||revision>previousSequence):
                      (revision!=sequence||count!=0)))return false;
  for(uint32_t i=0;i<count;++i)if(!boxes[i].valid())return false;
  return true;
 }
 bool matches(uint64_t w,uint64_t rev,uint64_t seq)const noexcept{
  return enabled()&&valid()&&world==w&&revision==rev&&sequence==seq;
 }
 void add(HybridAoReactiveBox b)noexcept{
  // Never drop a changed source when the fixed packet fills. Merge the
  // overflow into a larger invalidation zone, possibly refusing more reuse.
  if(count<boxes.size())boxes[count++]=b;
  else boxes.back().merge(b);
 }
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

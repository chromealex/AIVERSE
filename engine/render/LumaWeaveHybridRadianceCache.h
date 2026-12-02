#pragma once
#include "LumaWeaveHybridLightingResolver.h"
#include <algorithm>
#include <vector>
namespace aiverse::render::hybrid {
struct alignas(16) HybridRadianceProbe {
 float radiance[4]{}; // mean RGB, accumulated weight
 uint32_t identity[4]{}; // revision low/high, last frame, reserved
};
static_assert(sizeof(HybridRadianceProbe)==32);
class HybridRadianceCache {
 std::vector<HybridRadianceProbe> probes_;
 uint64_t world_{},region_{};
 uint32_t side_{};
public:
 bool configure(uint64_t world,uint64_t region,uint32_t side,uint64_t budget){
  if(!side||side>128||uint64_t(side)*side*side>budget/sizeof(HybridRadianceProbe))return false;
  std::vector<HybridRadianceProbe> fresh(size_t(side)*side*side);
  probes_.swap(fresh);world_=world;region_=region;side_=side;return true;
 }
 bool accumulate(uint64_t world,uint64_t region,uint32_t index,uint64_t revision,uint32_t frame,
 const float (&rgb)[3],float weight,float maxWeight){
  if(world!=world_||region!=region_||index>=probes_.size()||!revision||!frame||
   !std::isfinite(weight)||!std::isfinite(maxWeight)||weight<=0||maxWeight<=0)return false;
  for(float v:rgb)if(!std::isfinite(v)||v<0)return false;
  auto& p=probes_[index];
  uint64_t old=uint64_t(p.identity[0])|(uint64_t(p.identity[1])<<32);
  if(old>revision||(old==revision&&p.identity[2]>frame))return false;
  if(old!=revision)p={};
  double w=std::min(weight,maxWeight),previous=std::min(double(p.radiance[3]),double(maxWeight)-w);
  double sum=previous+w;
  for(unsigned a=0;a<3;++a)p.radiance[a]=float((double(p.radiance[a])*previous+double(rgb[a])*w)/sum);
  p.radiance[3]=float(sum);p.identity[0]=uint32_t(revision);p.identity[1]=uint32_t(revision>>32);p.identity[2]=frame;
  return true;
 }
 const std::vector<HybridRadianceProbe>& probes()const{return probes_;}
 uint32_t side()const{return side_;}
};
inline constexpr char hybridRadianceSampleMath[]=R"S(
bool hybridProbeValid(vec4 r,uvec4 id,uvec2 revision,uint frame,uint maxAge){
 return id.x==revision.x&&id.y==revision.y&&id.z>0u&&frame>=id.z&&frame-id.z<=maxAge&&
 r.w>0.0&&r.w<3.402823e38&&r.x>=0.0&&r.y>=0.0&&r.z>=0.0&&
 r.x<3.402823e38&&r.y<3.402823e38&&r.z<3.402823e38;
}
)S";
}
// Isotropic radiance reference cache. Host maps regional positions to probes,
// supplies unbiased samples and invalidates on geometry/light changes.
// Not directional irradiance, visibility-aware interpolation or multi-bounce GI.

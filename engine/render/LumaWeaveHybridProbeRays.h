#pragma once
#include "LumaWeaveHybridProbeSchedule.h"
#include "LumaWeaveHybridSdfGpuVolumeTrace.h"
namespace aiverse::render::hybrid {
struct HybridProbeRayBatch {
 std::vector<SdfVolumeGpuRay> rays;
 std::vector<uint32_t> probeIndices;
};
inline uint32_t hybridProbeHash(uint32_t x){
 x^=x>>16;x*=0x7feb352du;x^=x>>15;x*=0x846ca68bu;return x^(x>>16);
}
inline std::optional<HybridProbeRayBatch> generateHybridProbeRays(
 const std::vector<HybridProbeTask>& tasks,const double (&anchor)[3],uint32_t frame,
 uint32_t perProbe,float distance,float epsilon,uint64_t byteBudget){
 if(!frame||!perProbe||perProbe>1024||!std::isfinite(distance)||!std::isfinite(epsilon)||
 epsilon<=0||distance<=epsilon||tasks.size()>UINT32_MAX/perProbe||
 tasks.size()>byteBudget/(sizeof(SdfVolumeGpuRay)+sizeof(uint32_t))/perProbe)return std::nullopt;
 HybridProbeRayBatch out;
 out.rays.reserve(tasks.size()*perProbe);out.probeIndices.reserve(tasks.size()*perProbe);
 constexpr double pi=3.14159265358979323846;
 for(const auto& task:tasks){
  if(!task.revision)return std::nullopt;
  SdfVolumeGpuRay ray{};
  for(unsigned a=0;a<3;++a){
   double p=task.position[a]-anchor[a];
   if(!std::isfinite(p)||std::abs(p)>1e6)return std::nullopt;
   ray.originMax[a]=float(p);
  }
  ray.originMax[3]=distance;ray.directionEpsilon[3]=epsilon;
  uint32_t seed=hybridProbeHash(task.index^hybridProbeHash(frame));
  double phase=double(seed)/4294967296.0;
  for(uint32_t j=0;j<perProbe;++j){
   double z=1.0-2.0*(double(j)+0.5)/perProbe;
   double phi=2*pi*(phase+double(j)*0.6180339887498948482);
   double r=std::sqrt(std::max(0.0,1-z*z));
   ray.directionEpsilon[0]=float(r*std::cos(phi));
   ray.directionEpsilon[1]=float(z);
   ray.directionEpsilon[2]=float(r*std::sin(phi));
   out.rays.push_back(ray);out.probeIndices.push_back(task.index);
  }
 }
 return out;
}
// Full-sphere stratified directions with frame-dependent azimuth rotation.
// Host rejects probes inside solids, certifies regional precision and
// associates returned radiance with matching revision and snapshot.
}

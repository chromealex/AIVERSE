#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"
#include <array>
#include <cmath>
#include <memory>

namespace nemi::render::hybrid {
// Timing affects performance policy ONLY, never native evidence validity.
// Restrict the initial comparison to identical static scene, projection,
// resolution, ray settings and numerical policy; no CPU time substitution.
struct HybridAoNativeAssistTimingKey {
 uint64_t source{},revision{};
 uint32_t width{},height{},fullWidth{},fullHeight{},samples{},maxVisits{};
 std::array<float,16> viewProjection{};
 std::array<float,8> settings{};
 bool valid()const{
  if(!source||!revision||!width||!height||!fullWidth||!fullHeight||width>fullWidth||
     height>fullHeight||!samples||!maxVisits)return false;
  for(float v:viewProjection)if(!std::isfinite(v))return false;
  for(float v:settings)if(!std::isfinite(v))return false;
  return true;
 }
 bool operator==(const HybridAoNativeAssistTimingKey&)const=default;
};
inline HybridAoNativeAssistTimingKey makeHybridAoNativeAssistTimingKey(
 const HybridAoGpuGeometrySnapshot& snapshot,const HybridAoSoftwareScene& software,
 const HybridAoViewRequest& request,const float (&vp)[16],int fullWidth,int fullHeight){
 if(!snapshot.staticSceneRevision||snapshot.staticSceneRevision!=snapshot.certificate.geometryRevision||
    snapshot.sourceId!=software.sourceId||snapshot.staticSceneRevision!=software.sourceGeometryRevision||
    software.historySource!=5||fullWidth<=0||fullHeight<=0)return {};
 HybridAoNativeAssistTimingKey k{};
 k.source=snapshot.sourceId;k.revision=snapshot.staticSceneRevision;
 k.width=request.width;k.height=request.height;k.fullWidth=uint32_t(fullWidth);k.fullHeight=uint32_t(fullHeight);
 k.samples=request.samples;k.maxVisits=software.maxVisits;
 std::copy_n(vp,16,k.viewProjection.begin());
 k.settings={request.radius,request.bias,request.epsilon,std::max(request.distanceError,software.distanceError),
             request.tolerance,software.boundsPadding,software.barycentricGuard,software.parallelGuard};
 return k;
}
struct HybridAoNativeAssistTimingReport {
 double softwareMs{},assistMs{};
 uint32_t softwareSamples{},assistSamples{};
 bool preferred{};
};
// Software warmup, sparse assisted exploration, then hysteretic selection
// with periodic software probes. Cold build/refusal is never a speed sample.
// engine/fledge/ao_ahead.fdg
class HybridAoNativeAssistAdaptive {
public:
 HybridAoNativeAssistAdaptive();
 ~HybridAoNativeAssistAdaptive();
 HybridAoNativeAssistAdaptive(const HybridAoNativeAssistAdaptive&)=delete;
 HybridAoNativeAssistAdaptive& operator=(const HybridAoNativeAssistAdaptive&)=delete;
 void reset(gfx::Device* d);
 bool prepare(gfx::Device& d,const HybridAoNativeAssistTimingKey& key,uint64_t view);
 bool matchesView(const float (&vp)[16],int w,int h)const;
 bool canMeasure()const;
 bool choose(uint64_t view);
 void record(gfx::Device& d,uint64_t tag,uint64_t fence,uint64_t view,bool assisted);
 HybridAoNativeAssistTimingReport report(uint64_t source,uint64_t revision)const;
private:
 struct Kept;
 std::unique_ptr<Kept> kept_;
};
}

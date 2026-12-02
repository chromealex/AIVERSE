#pragma once
#include "LumaWeaveHybridAoGpuBuild.h"
#include <array>
#include <cmath>

namespace aiverse::render::hybrid {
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
class HybridAoNativeAssistAdaptive {
 struct Estimate {
  double mean{};
  uint32_t samples{};
  uint64_t view{};
  bool fresh(uint64_t current)const{return samples&&current>=view&&current-view<=128;}
  void add(double ms,uint64_t submitted){
   if(submitted<=view||!std::isfinite(ms)||ms<=0)return;
   if(!fresh(submitted)){mean=0;samples=0;}
   samples=std::min(32u,samples+1);
   const double weight=1.0/double(std::min(8u,samples));
   mean+=(ms-mean)*weight;view=submitted;
  }
 };
 struct Pending {uint64_t tag{},fence{},view{};bool assist{};};
 std::array<Pending,8> pending_{};
 HybridAoNativeAssistTimingKey key_{};
 Estimate software_{},assist_{};
 uint64_t lastView_{},lastAssistTrial_{},lastSoftwareTrial_{};
 bool preferred_{};
 bool outstanding(bool assisted)const{
  for(const auto& p:pending_)if(p.tag&&p.assist==assisted)return true;
  return false;
 }
 void collect(gfx::Device& d,uint64_t view){
  bool any=false;for(const auto& p:pending_)any=any||p.tag;
  if(!any)return;
  auto& router=d.gpuScopeTimingRouter();
  router.poll(d);
  const uint64_t completed=d.gpuCompletedFence();
  for(auto& p:pending_)if(p.tag){
   if(view<p.view||view-p.view>240){router.cancel(p.tag);p={};continue;}
   if(p.fence>completed)continue;
   if(auto sample=router.take(p.tag)){
    if(sample->valid&&view-p.view<=128)
     (p.assist?assist_:software_).add(sample->milliseconds,p.view);
    p={};
   }
  }
 }
public:
 void reset(gfx::Device* d){
  if(d)for(const auto& p:pending_)if(p.tag)d->gpuScopeTimingRouter().cancel(p.tag);
  pending_={};key_={};software_=assist_={};lastView_=lastAssistTrial_=lastSoftwareTrial_=0;preferred_=false;
 }
 bool prepare(gfx::Device& d,const HybridAoNativeAssistTimingKey& key,uint64_t view){
  if(!key.valid()||!view||!d.gpuHealthy()){reset(&d);return false;}
  if(!(key_==key)||view<=lastView_){reset(&d);key_=key;}
  lastView_=view;
  try{collect(d,view);}catch(...){reset(&d);return false;}
  if(!software_.fresh(view)||software_.samples<3||!assist_.fresh(view)||assist_.samples<3)preferred_=false;
  else if(preferred_){if(assist_.mean>=software_.mean*0.95)preferred_=false;}
  else if(assist_.mean<software_.mean*0.85)preferred_=true;
  return true;
 }
 bool matchesView(const float (&vp)[16],int w,int h)const{
  return key_.valid()&&w>0&&h>0&&uint32_t(w)==key_.fullWidth&&uint32_t(h)==key_.fullHeight&&
         std::equal(key_.viewProjection.begin(),key_.viewProjection.end(),vp);
 }
 bool canMeasure()const{
  if(!key_.valid())return false;
  for(const auto& p:pending_)if(!p.tag)return true;
  return false;
 }
 // Software warmup, sparse assisted exploration, then hysteretic selection
 // with periodic software probes. Cold build/refusal is never a speed sample.
 bool choose(uint64_t view){
  if(view!=lastView_||!key_.valid())return false;
  if(!software_.fresh(view)||software_.samples<3){lastSoftwareTrial_=view;return false;}
  if(preferred_){
   if(view-lastSoftwareTrial_>=16&&!outstanding(false)){lastSoftwareTrial_=view;return false;}
   lastAssistTrial_=view;return true;
  }
  const uint64_t interval=(!assist_.fresh(view)||assist_.samples<3)?4:32;
  if(view-lastAssistTrial_>=interval&&!outstanding(true)){
   lastAssistTrial_=view;return true;
  }
  lastSoftwareTrial_=view;return false;
 }
 void record(gfx::Device& d,uint64_t tag,uint64_t fence,uint64_t view,bool assisted){
  if(!tag)return;
  if(key_.valid()&&view==lastView_&&fence&&fence==d.gpuSubmissionFence()&&d.gpuHealthy())
   for(auto& p:pending_)if(!p.tag){p={tag,fence,view,assisted};return;}
  d.gpuScopeTimingRouter().cancel(tag);
 }
 HybridAoNativeAssistTimingReport report(uint64_t source,uint64_t revision)const{
  HybridAoNativeAssistTimingReport r{};
  if(!key_.valid()||key_.source!=source||key_.revision!=revision)return r;
  if(software_.fresh(lastView_)){r.softwareMs=software_.mean;r.softwareSamples=software_.samples;}
  if(assist_.fresh(lastView_)){r.assistMs=assist_.mean;r.assistSamples=assist_.samples;}
  r.preferred=preferred_;return r;
 }
};
}

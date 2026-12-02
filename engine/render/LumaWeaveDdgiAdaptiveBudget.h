#pragma once
#include "LumaWeaveDdgiRays.h"
namespace aiverse::render::hybrid {
class DdgiBudgetGovernor {
 uint64_t minimum_,maximum_,current_;
 double ema_{};uint32_t cool_{};
public:
 DdgiBudgetGovernor(uint64_t minimum,uint64_t maximum):minimum_(std::min(minimum,maximum)),maximum_(maximum),current_(maximum){}
 uint64_t observe(double gpuMs,double targetMs,bool thermal){
  if(thermal){current_=std::max(minimum_,current_/2);cool_=0;return current_;}
  if(!std::isfinite(gpuMs)||!std::isfinite(targetMs)||gpuMs<0||targetMs<=0)return current_;
  ema_=ema_>0?ema_*.9+gpuMs*.1:gpuMs;
  if(ema_>targetMs){current_=std::max(minimum_,current_-current_/4);cool_=0;}
  else if(ema_<targetMs*.7){if(++cool_>=60){current_+=std::min(maximum_-current_,std::max<uint64_t>(1,current_/8));cool_=0;}}
  else cool_=0;
  return current_;
 }
 uint64_t budget()const{return current_;}
};
struct DdgiBudgetRequest {
 uint64_t volume{};
 uint32_t cascade{},probeCount{},raysPerProbe{},maxProbes{},newProbes{};
};
struct DdgiBudgetGrant {uint64_t volume{};uint32_t probes{},raysPerProbe{};};
inline std::vector<DdgiBudgetGrant> distributeDdgiBudget(const std::vector<DdgiBudgetRequest>& requests,uint64_t budget,uint32_t frame){
 std::vector<DdgiBudgetGrant> grants;
 if(requests.empty()||requests.size()>256)return grants;
 std::vector<size_t> order;
 for(size_t i=0;i<requests.size();++i){
  auto& r=requests[i];if(!r.volume||!r.raysPerProbe)return {};
  for(auto& g:grants)if(g.volume==r.volume)return {};
  grants.push_back({r.volume,0,r.raysPerProbe});order.push_back(i);
 }
 // Rotate the minimum service pass to avoid permanent starvation.
 std::rotate(order.begin(),order.begin()+frame%order.size(),order.end());
 for(auto i:order){auto& r=requests[i];if(r.probeCount&&r.maxProbes&&budget>=r.raysPerProbe){++grants[i].probes;budget-=r.raysPerProbe;}}
 std::stable_sort(order.begin(),order.end(),[&](size_t a,size_t b){
  auto& x=requests[a];auto& y=requests[b];
  if(bool(x.newProbes)!=bool(y.newProbes))return x.newProbes>0;
  return x.cascade<y.cascade;
 });
 for(auto i:order){
  auto& r=requests[i];auto& g=grants[i];
  uint32_t cap=std::min(r.probeCount,r.maxProbes);
  uint32_t add=uint32_t(std::min<uint64_t>(cap-g.probes,budget/r.raysPerProbe));
  g.probes+=add;budget-=uint64_t(add)*r.raysPerProbe;
 }
 return grants;
}
}

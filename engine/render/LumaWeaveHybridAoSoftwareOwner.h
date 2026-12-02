#pragma once
#include "LumaWeaveHybridAoSoftwareTrace.h"
namespace aiverse::render::hybrid {
// Optional exact GPU trace scope, excluding receiver generation, weighted
// resolve and HDR composition. Never substitute CPU/whole-frame timing.
struct HybridAoTraceMeasurement {uint64_t tag{},fence{};};
class HybridAoTraceScope {
 gfx::Device& d_;HybridAoTraceMeasurement* out_{};uint64_t tag_{};
public:
 HybridAoTraceScope(gfx::Device& d,HybridAoTraceMeasurement* out):d_(d),out_(out){
  if(out_){try{tag_=d_.gpuScopeTimingRouter().begin(d_);}catch(...){}
   if(tag_)*out_={tag_,d_.gpuSubmissionFence()};}
 }
 HybridAoTraceScope(const HybridAoTraceScope&)=delete;
 HybridAoTraceScope& operator=(const HybridAoTraceScope&)=delete;
 ~HybridAoTraceScope(){finish(false);}
 void finish(bool keep)noexcept{
  if(!tag_)return;
  try{d_.endGpuScope();}catch(...){keep=false;}
  if(!keep){d_.gpuScopeTimingRouter().cancel(tag_);if(out_)*out_={};}
  tag_=0;
 }
};
// Owns AO scratch only. Geometry uses the same immutable BVH snapshot as
// SDF generation/attribution. No TLAS, bindless textures or RT capability.
class HybridAoSoftwareOwner {
 struct Slot{
  HybridLightingBuffer receivers{},ranges{},rays{},evidence{},output{};
  uint32_t pixels{},samples{};uint64_t bytes{},fence{};bool quarantined{};
 };
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 gfx::ComputeHandle extract_{},generate_{},trace_{},instanceTrace_{},alphaTrace_{},instanceAlphaTrace_{},transmissionTrace_{},instanceTransmissionTrace_{},resolve_{};
 bool busy_{},quarantined_{};
 void release(Slot& s){
  if(device_)for(auto b:{s.receivers,s.ranges,s.rays,s.evidence,s.output})if(b.handle.valid())device_->destroyBuffer(b.handle);
  s={};
 }
 gfx::ComputeHandle& tracePipeline(bool instanced,bool cutout,bool transmission){
  if(transmission)return instanced?instanceTransmissionTrace_:transmissionTrace_;
  return cutout?(instanced?instanceAlphaTrace_:alphaTrace_):(instanced?instanceTrace_:trace_);
 }
 bool ensurePipelines(gfx::Device& d,bool instanced,bool cutout,bool transmission){
  if(!extract_.valid())extract_=createHybridAoReceivers(d);
  if(!generate_.valid())generate_=createHybridAoRays(d);
  auto& trace=tracePipeline(instanced,cutout,transmission);
  if(!trace.valid())trace=createHybridAoSoftwareTrace(d,instanced,cutout,transmission);
  if(!resolve_.valid())resolve_=createHybridAoWeighted(d);
  return extract_.valid()&&generate_.valid()&&trace.valid()&&resolve_.valid();
 }
 bool allocate(gfx::Device& d,Slot& s,uint32_t n,uint32_t samples){
  s.pixels=n;s.samples=samples;s.bytes=uint64_t(n)*(96+64ull*samples);
  const uint64_t rays=uint64_t(n)*samples;
  HybridLightingBuffer* dst[]={&s.receivers,&s.ranges,&s.rays,&s.evidence,&s.output};
  uint64_t sizes[]={uint64_t(n)*48,uint64_t(n)*16,rays*32,rays*32,uint64_t(n)*32};
  for(unsigned i=0;i<5;++i){
   if(sizes[i]>SIZE_MAX){s.quarantined=true;return false;}
   gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Dynamic;b.size=size_t(sizes[i]);b.label="Software AO scratch";
   *dst[i]={d.createBuffer(b),sizes[i]};
   if(!dst[i]->handle.valid()){s.quarantined=true;return false;}
  }
  return true;
 }
public:
 HybridAoSoftwareOwner()=default;
 HybridAoSoftwareOwner(const HybridAoSoftwareOwner&)=delete;
 HybridAoSoftwareOwner& operator=(const HybridAoSoftwareOwner&)=delete;
 uint64_t bytes()const{uint64_t n=0;for(auto& s:slots_)n+=s.bytes;return n;}
 template<class Consumer,class Observer=std::nullptr_t,class Tracer=std::nullptr_t>
 HybridAoFrameResult run(gfx::Device& d,const HybridAoSoftwareScene& scene,uint64_t token,
  gfx::TextureHandle depth,gfx::TextureHandle surface,const HybridAoReceiverParams& receiver,
  const HybridAoViewRequest& request,uint32_t frame,Consumer&& consume,Observer observe={},Tracer traceOverride={},
  HybridAoTraceMeasurement* measurement=nullptr){
  if(measurement)*measurement={};
  HybridAoFrameResult out{};
  const uint64_t fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if(busy_||quarantined_||(device_&&device_!=&d)||!fence||fence<=completed||!d.gpuHealthy()||!d.supportsCompute()||
   !hybridAoTraceBackend(d,scene.instanced(),scene.cutout())||!scene.matchesView(token,fence)||
   !request.validForSoftware(scene.maxVisits,scene.instanced(),scene.cutout(),scene.transmission())||!depth.valid()||!surface.valid()||depth.id==surface.id||
   receiver.dimensions[0]!=request.width||receiver.dimensions[1]!=request.height)return out;
  device_=&d;if(!ensurePipelines(d,scene.instanced(),scene.cutout(),scene.transmission()))return out;
  const uint32_t n=uint32_t(uint64_t(request.width)*request.height),rays=n*request.samples;
  const uint64_t need=uint64_t(n)*(96+64ull*request.samples);
  Slot* chosen=nullptr;
  for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&s.bytes&&s.pixels>=n&&s.samples>=request.samples){chosen=&s;break;}
  for(auto& s:slots_)if(&s!=chosen&&!s.quarantined&&s.fence<=completed&&s.bytes&&
   (bytes()>request.memoryBudget||(!chosen&&need>request.memoryBudget-bytes())))release(s);
  if(bytes()>request.memoryBudget)return out;
  if(!chosen){
   for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&!s.bytes){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed){release(s);chosen=&s;break;}
   if(!chosen||need>request.memoryBudget-bytes()||!allocate(d,*chosen,n,request.samples))return out;
  }
  const uint32_t counts[]={n,rays,request.samples,scene.transmission()?1u:0u};
  chosen->fence=fence;busy_=true;
  try{
   out.encoded=dispatchHybridAoReceivers(d,extract_,depth,surface,chosen->receivers,receiver,n)&&
    dispatchHybridAoRays(d,generate_,chosen->receivers,chosen->rays,chosen->ranges,n,request.samples,frame,rays);
   if(out.encoded){
    HybridAoTraceScope scope(d,measurement);
    bool traced=false;
    // Alternative tracing may write evidence only, never HDR. On any
    // healthy refusal, ordinary software overwrites the WHOLE output.
    if constexpr(std::is_invocable_r_v<bool,Tracer&,gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t>){
     try{traced=traceOverride(d,chosen->rays,chosen->evidence,rays);}catch(...){}
    }
    if(!traced&&d.gpuHealthy()&&d.gpuSubmissionFence()==fence)
     traced=dispatchHybridAoSoftwareTrace(d,tracePipeline(scene.instanced(),scene.cutout(),scene.transmission()),
       scene,chosen->rays,chosen->evidence,rays,std::max(scene.distanceError,request.distanceError),
       request.tolerance,uint64_t(rays)*scene.visitWork()*scene.maxVisits);
    scope.finish(traced&&d.gpuHealthy()&&d.gpuSubmissionFence()==fence);
    out.encoded=traced&&d.gpuHealthy()&&d.gpuSubmissionFence()==fence&&
      dispatchHybridAoWeighted(d,resolve_,chosen->evidence,chosen->rays,chosen->ranges,chosen->output,counts,rays);
   }
   if(out.encoded){
    if constexpr(std::is_invocable_r_v<bool,Consumer&,gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t,uint32_t>)
     out.consumed=consume(d,chosen->output,chosen->receivers,request.width,request.height);
    else out.consumed=consume(d,chosen->output,request.width,request.height);
    // Optional observer borrows exactly the existing raw ray/evidence pair.
    // Never rerun software traversal or let diagnostics select HDR output.
    if constexpr(std::is_invocable_v<Observer&,gfx::Device&,HybridLightingBuffer,HybridLightingBuffer,uint32_t>){
     if(out.consumed&&d.gpuHealthy()&&d.gpuSubmissionFence()==fence){
      try{observe(d,chosen->rays,chosen->evidence,rays);}catch(...){}
     }
    }
   }
  }catch(...){out.consumed=false;}
  busy_=false;out.fenced=d.gpuHealthy()&&d.gpuSubmissionFence()==fence;
  if(!out.fenced){chosen->quarantined=quarantined_=true;}
  if(measurement&&measurement->tag&&(!out.consumed||!out.fenced)){
   d.gpuScopeTimingRouter().cancel(measurement->tag);*measurement={};
  }
  return out;
 }
 bool canShutdown(uint64_t completed)const{
  if(busy_||quarantined_)return false;
  for(auto& s:slots_)if(s.quarantined||s.fence>completed)return false;
  return true;
 }
 void shutdownAfterGpuIdle(){
  for(auto& s:slots_)release(s);
  if(device_)for(auto p:{extract_,generate_,trace_,instanceTrace_,alphaTrace_,instanceAlphaTrace_,transmissionTrace_,instanceTransmissionTrace_,resolve_})if(p.valid())device_->destroyCompute(p);
  extract_=generate_=trace_=instanceTrace_=alphaTrace_=instanceAlphaTrace_=transmissionTrace_=instanceTransmissionTrace_=resolve_={};device_=nullptr;busy_=quarantined_=false;
 }
};
}

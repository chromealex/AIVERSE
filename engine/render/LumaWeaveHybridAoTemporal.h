#pragma once
#include "engine/compute/Pipeline.h"
#include "engine/compute/shaders/generated/ao_screen.h"
#include "LumaWeaveHybridAoOwner.h"
#include "LumaWeaveHybridAoComputeBackend.h"
#include "HybridAoReactiveHistory.h"
#include "LumaWeaveHybridAoPoseHistoryBounds.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
namespace nemi::render::hybrid {
// Stable view identity + explicit host revision of ALL relevant occluders,
// receiver transforms/materials, streaming and world origin. Camera cuts
// increment epoch; sequence advances once per presented view, including gaps.
// Camera-only reprojection is unsafe for independently moving geometry unless
// the host invalidates this revision. Motion mode needs a certified per-pixel
// correspondence and unchanged relevant AO transport (or reactive rejection).
struct HybridAoTemporalSettings {
 bool enabled{},staticGeometryCertified{},motionGeometryCertified{};
 uint64_t world{},camera{},epoch{},sceneRevision{},sequence{},memoryBudget{},workBudget{};
 float worldTolerance{0.15f},normalThreshold{0.9f},historyWeight{0.85f},minConfidence{0.5f};
 uint32_t maxFrames{16};
 bool reactiveGeometryCertified{}; // camera-only reprojection outside changed source support
 bool valid()const{
  return enabled&&(unsigned(staticGeometryCertified)+unsigned(motionGeometryCertified)+unsigned(reactiveGeometryCertified)==1)&&world&&camera&&epoch&&sceneRevision&&sequence&&
   memoryBudget>=3*80&&workBudget>=10&&worldTolerance>0&&worldTolerance<=1e6&&
   normalThreshold>=0&&normalThreshold<=1&&historyWeight>=0&&historyWeight<1&&
   minConfidence>0&&minConfidence<=1&&maxFrames>=1&&maxFrames<=64;
 }
};
// GPU-authored per LOW receiver pixel, matching the exact receiver center.
// identity: persistent entity ID low/high, stable surface/primitive ID,
// nonzero generation. The same identity is required across history frames.
// previousPosition.w=1 and previousNormal.w=1 certify the preceding surface
// correspondence and locally compatible AO transport; 0 rejects reuse (new,
// occluded, reactive or changed occluders). Previous normal is in world space.
// A valid current identity can still seed history when previous data is absent.
struct alignas(16) HybridAoMotionGuide {
 float previousPosition[4],previousNormal[4];
 uint32_t identity[4];
};
static_assert(sizeof(HybridAoMotionGuide)==48);
struct HybridAoMotionInput {
 HybridLightingBuffer guides{};
 uint64_t world{},camera{},epoch{},sceneRevision{},sequence{},previousSequence{};
 uint32_t width{},height{},fullWidth{},fullHeight{};
 bool certified{};
 bool matches(const HybridAoTemporalSettings& s,uint32_t w,uint32_t h,
              uint32_t fw,uint32_t fh) const {
  uint64_t n=uint64_t(w)*h;
  return certified&&s.motionGeometryCertified&&guides.handle.valid()&&n&&n<=guides.bytes/48&&
   world==s.world&&camera==s.camera&&epoch==s.epoch&&sceneRevision==s.sceneRevision&&
   sequence==s.sequence&&sequence!=0&&previousSequence==sequence-1&&
   width==w&&height==h&&fullWidth==fw&&fullHeight==fh;
 }
};
// The first two float4s are exactly the weighted AO result ABI. The next
// two are the geometry guide + age. Visibility.x/bent normal are filtered
// estimates; y/z/w remain CURRENT-frame evidence, never accumulated proof.
struct alignas(16) HybridAoHistoryPixel {
 HybridAoWeightedResult ao;
 float positionAge[4],normal[4];
 uint32_t identity[4];
};
static_assert(sizeof(HybridAoHistoryPixel)==80);
struct alignas(16) HybridAoTemporalUniforms {
 float previousViewProjection[16];
 uint32_t extent[4]; // low w,h, previous valid, flip Y
 float settings[4]; // distance, normal, blend, minimum confidence
 uint32_t control[4]; // max age, zero-to-one clip, motion mode, reactive box count
 float reactiveLo[kHybridAoReactiveBoxes][4]{};
 float reactiveHi[kHybridAoReactiveBoxes][4]{};
 uint32_t gpuControl[4]{}; // extra pose-bounds trailer present, reserved
};
static_assert(kHybridAoReactiveBoxes==8&&kHybridAoPoseHistoryBoxes==4&&sizeof(HybridAoTemporalUniforms)==384);
inline gfx::ComputeHandle createHybridAoTemporal(gfx::Device& dev){
 if(!hybridAoComputeBackend(dev,5))return {};
 return compute::createPipeline(dev,compute::ao_screen::steady(),"Hybrid AO temporal reprojection");
}
inline bool dispatchHybridAoTemporal(gfx::Device& dev,gfx::ComputeHandle p,HybridLightingBuffer raw,HybridLightingBuffer receivers,
 HybridLightingBuffer prev,HybridLightingBuffer out,const HybridAoTemporalUniforms& u,uint64_t budget,
 HybridLightingBuffer motion={}){
 const uint64_t n=uint64_t(u.extent[0])*u.extent[1];
 if(!p.valid()||!dev.gpuHealthy()||!dev.supportsCompute()||!n||n>UINT32_MAX/4||
  u.control[3]>kHybridAoReactiveBoxes||u.gpuControl[0]>1||
  u.gpuControl[1]||u.gpuControl[2]||u.gpuControl[3]||
  (u.control[2]&&(u.control[3]||u.gpuControl[0]))||n>budget/(10+2ull*u.control[3]+uint64_t(kHybridAoPoseHistoryMembershipWork)*u.gpuControl[0])||
  u.extent[0]>16384||u.extent[1]>16384||u.extent[2]>1||u.extent[3]>1||u.control[1]>1||u.control[2]>1||
  !u.control[0]||u.control[0]>64||!(u.settings[0]>0&&u.settings[0]<=1e6&&u.settings[1]>=0&&u.settings[1]<=1&&
  u.settings[2]>=0&&u.settings[2]<1&&u.settings[3]>0&&u.settings[3]<=1))return false;
 for(float x:u.previousViewProjection)if(!std::isfinite(x))return false;
 for(uint32_t i=0;i<u.control[3];++i){
  HybridAoReactiveBox box{};
  std::copy_n(u.reactiveLo[i],3,box.lo.begin());std::copy_n(u.reactiveHi[i],3,box.hi.begin());
  if(!box.valid())return false;
 }
 HybridLightingBuffer b[]={raw,receivers,prev,out};uint64_t stride[]={32,48,80,80};
 for(unsigned i=0;i<4;++i){
  const uint64_t records=n+(i>=2?kHybridAoPoseHistoryBoxes*u.gpuControl[0]:0u);
  if(!b[i].handle.valid()||records>b[i].bytes/stride[i])return false;
  if(i>=2&&u.gpuControl[0]){gfx::BufferInfo info{};if(!dev.bufferInfo(b[i].handle,info)||records>info.logicalBytes/80)return false;}
  for(unsigned j=0;j<i;++j)if(b[i].handle.id==b[j].handle.id)return false;
 }
 if(u.control[2]){
  if(!motion.handle.valid()||n>motion.bytes/48)return false;
  for(const auto& v:b)if(v.handle.id==motion.handle.id)return false;
  gfx::BufferInfo info{};
  if(!dev.bufferInfo(motion.handle,info)||n>info.logicalBytes/48)return false;
 }else motion=receivers; // statically unused binding in camera-only mode
 if(!dev.beginCompute(p))return false;
 struct End{gfx::Device& d;~End(){d.endCompute();}} end{dev};
 for(unsigned i=0;i<4;++i)dev.setComputeBuffer(i,b[i].handle);
 dev.setComputeBuffer(4,motion.handle);
 dev.setComputeUniforms(&u,sizeof u);return dev.dispatchChecked(uint32_t(n));
}
struct HybridAoTemporalResult {bool encoded{},historyUsed{},consumed{};};
// Bounded per-view GPU history. Four views, three slots per view. Reuse
// never overwrites a slot before its last read/write fence completes.
// Reading immediately preceding GPU-authored history on the same ordered
// queue is safe (RHI Metal encoder order / Vulkan compute memory barriers).
// No CPU waits, CPU readback or cross-device use.
class HybridAoTemporalOwner {
 struct Slot{HybridLightingBuffer buffer{};uint64_t fence{};};
 struct Entry{
  Slot slots[3]{};
  HybridAoTemporalSettings settings{};
  HybridAoViewRequest request{};
  uint64_t tableRevision{},lastSequence{},bytes{};
  uint32_t traceSource{};
  uint32_t fullW{},fullH{},flip{},zeroToOne{},active{};
  float viewProjection[16]{};
  bool valid{},allocated{},quarantined{},gpuBounds{};
 };
 std::array<Entry,4> entries_{};
 gfx::Device* device_{};
 gfx::ComputeHandle pipeline_{},poseBoundsPipeline_{};
 bool busy_{},quarantined_{};
 static bool sameRequest(const HybridAoViewRequest& a,const HybridAoViewRequest& b){
  return a.width==b.width&&a.height==b.height&&a.samples==b.samples&&a.radius==b.radius&&a.bias==b.bias&&
   a.epsilon==b.epsilon&&a.clearDepth==b.clearDepth&&a.distanceError==b.distanceError&&a.tolerance==b.tolerance&&
   a.completeCoverage==b.completeCoverage&&a.certifiedMaterialRecords==b.certifiedMaterialRecords;
 }
 static bool sameSettings(const HybridAoTemporalSettings& a,const HybridAoTemporalSettings& b){
  return a.world==b.world&&a.camera==b.camera&&a.epoch==b.epoch&&a.sceneRevision==b.sceneRevision&&
   a.staticGeometryCertified==b.staticGeometryCertified&&a.motionGeometryCertified==b.motionGeometryCertified&&
    a.reactiveGeometryCertified==b.reactiveGeometryCertified&&
   a.worldTolerance==b.worldTolerance&&a.normalThreshold==b.normalThreshold&&a.historyWeight==b.historyWeight&&
   a.minConfidence==b.minConfidence&&a.maxFrames==b.maxFrames;
 }
 static bool retireable(const Entry& e,uint64_t completed){
  if(e.quarantined)return false;
  for(const auto& s:e.slots)if(s.fence>completed)return false;
  return true;
 }
 void release(Entry& e){
  if(device_)for(auto& s:e.slots)if(s.buffer.handle.valid())device_->destroyBuffer(s.buffer.handle);
  e={};
 }
public:
 HybridAoTemporalOwner()=default;
 HybridAoTemporalOwner(const HybridAoTemporalOwner&)=delete;
 HybridAoTemporalOwner& operator=(const HybridAoTemporalOwner&)=delete;
 uint64_t bytes()const{uint64_t n=0;for(const auto& e:entries_)n+=e.bytes;return n;}
 void invalidate(uint64_t world,uint64_t camera){
  for(auto& e:entries_)if(e.settings.world==world&&e.settings.camera==camera)e.valid=false;
 }
 template<class Consumer>
 HybridAoTemporalResult run(gfx::Device& dev,HybridLightingBuffer raw,HybridLightingBuffer receivers,
  const HybridAoViewRequest& request,const HybridAoTemporalSettings& settings,const HybridAoReceiverParams& receiver,
  const float (&viewProjection)[16],uint64_t tableRevision,Consumer&& consume,const HybridAoMotionInput& motion={},uint32_t traceSource=0,const HybridAoReactiveHistory& reactive={},const HybridAoPoseHistoryInput& pose={}){
  HybridAoTemporalResult result{};
  const uint64_t n=uint64_t(request.width)*request.height,completed=dev.gpuCompletedFence(),fence=dev.gpuSubmissionFence();
  if(busy_||quarantined_||(device_&&device_!=&dev))return result;
  const uint64_t poseWork=reactive.gpuBounds?hybridAoPoseHistoryBuildWork(reactive.poseSources):0;
  const uint64_t pixelWork=10+2ull*reactive.count+(reactive.gpuBounds?kHybridAoPoseHistoryMembershipWork:0u);
  const uint64_t records=n+(reactive.gpuBounds?kHybridAoPoseHistoryBoxes:0u);
  if(!settings.valid()||!request.baseValid()||!request.completeCoverage||!tableRevision||traceSource>9||
   !reactive.valid()||settings.reactiveGeometryCertified!=reactive.enabled()||
   (reactive.enabled()&&(!reactive.matches(settings.world,settings.sceneRevision,settings.sequence)||
    tableRevision!=reactive.revision||reactive.halo<double(request.radius)+request.bias+request.epsilon+request.distanceError+settings.worldTolerance))||
   !fence||fence<=completed||!dev.gpuHealthy()||!n||n>UINT32_MAX/80||records>SIZE_MAX/80||records>settings.memoryBudget/(3*80)||
   (reactive.gpuBounds&&(!pose.matches(reactive,fence)||traceSource!=5))||
   (settings.motionGeometryCertified&&!motion.matches(settings,request.width,request.height,receiver.dimensions[2],receiver.dimensions[3]))||
   poseWork>settings.workBudget||n>(settings.workBudget-poseWork)/pixelWork||request.width!=receiver.dimensions[0]||request.height!=receiver.dimensions[1]||
   !raw.handle.valid()||!receivers.handle.valid()||n>raw.bytes/32||n>receivers.bytes/48){invalidate(settings.world,settings.camera);return result;}
  for(float x:viewProjection)if(!std::isfinite(x)){invalidate(settings.world,settings.camera);return result;}
  device_=&dev;
  if(!pipeline_.valid())pipeline_=createHybridAoTemporal(dev);
  if(!pipeline_.valid()){invalidate(settings.world,settings.camera);return result;}
  if(reactive.gpuBounds&&!poseBoundsPipeline_.valid())poseBoundsPipeline_=createHybridAoPoseHistoryBounds(dev);
  if(reactive.gpuBounds&&!poseBoundsPipeline_.valid()){invalidate(settings.world,settings.camera);return result;}
  const uint64_t need=records*3*80;
  Entry* e=nullptr;
  for(auto& v:entries_)if(v.allocated&&v.settings.world==settings.world&&v.settings.camera==settings.camera){e=&v;break;}
  if(e&&e->quarantined)return result;
  if(e&&(e->request.width!=request.width||e->request.height!=request.height||e->gpuBounds!=reactive.gpuBounds)){
   e->valid=false;if(!retireable(*e,completed))return result;release(*e);
  }
  for(auto& v:entries_)if(&v!=e&&v.allocated&&retireable(v,completed)&&
   (bytes()>settings.memoryBudget||((!e||!e->allocated)&&need>settings.memoryBudget-bytes())))release(v);
  if(bytes()>settings.memoryBudget){if(e)e->valid=false;return result;}
  if(!e)for(auto& v:entries_)if(!v.allocated){e=&v;break;}
  if(!e)for(auto& v:entries_)if(retireable(v,completed)&&(!e||v.lastSequence<e->lastSequence))e=&v;
  if(!e)return result;
  if(e->allocated&&(e->settings.world!=settings.world||e->settings.camera!=settings.camera))release(*e);
  if(!e->allocated){
   if(need>settings.memoryBudget-bytes())return result;
   e->allocated=true;e->bytes=need;e->settings=settings;e->request=request;e->gpuBounds=reactive.gpuBounds;
   gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Dynamic;
   d.size=size_t(records*80);d.label="Native AO temporal history";
   for(auto& s:e->slots){s.buffer={dev.createBuffer(d),records*80};if(!s.buffer.handle.valid()){e->quarantined=true;return result;}}
  }
  bool history=e->valid&&e->lastSequence!=UINT64_MAX&&settings.sequence==e->lastSequence+1&&
   sameSettings(e->settings,settings)&&sameRequest(e->request,request)&&e->tableRevision==tableRevision&&e->traceSource==traceSource&&
   (!reactive.enabled()||reactive.previousSequence==e->lastSequence)&&
   e->fullW==receiver.dimensions[2]&&e->fullH==receiver.dimensions[3]&&e->flip==receiver.flags[0]&&e->zeroToOne==receiver.flags[1]&&
   e->slots[e->active].fence<=fence;
  unsigned target=3;
  for(unsigned k=0;k<3;++k)if(k!=e->active&&e->slots[k].fence<=completed){target=k;break;}
  if(target==3&&!history&&e->slots[e->active].fence<=completed)target=e->active;
  if(target==3){e->valid=false;return result;}
  const unsigned prev=target!=e->active?e->active:(target+1)%3;
  HybridAoTemporalUniforms u{};
  if(history)std::memcpy(u.previousViewProjection,e->viewProjection,sizeof u.previousViewProjection);
  u.extent[0]=request.width;u.extent[1]=request.height;u.extent[2]=history?1u:0u;u.extent[3]=receiver.flags[0];
  u.settings[0]=settings.worldTolerance;u.settings[1]=settings.normalThreshold;u.settings[2]=settings.historyWeight;u.settings[3]=settings.minConfidence;
  u.control[0]=settings.maxFrames;u.control[1]=receiver.flags[1];u.control[2]=settings.motionGeometryCertified?1u:0u;
  u.control[3]=reactive.count;u.gpuControl[0]=reactive.gpuBounds?1u:0u;
  for(uint32_t i=0;i<reactive.count;++i){
   std::copy_n(reactive.boxes[i].lo.begin(),3,u.reactiveLo[i]);
   std::copy_n(reactive.boxes[i].hi.begin(),3,u.reactiveHi[i]);
  }
  // Even a partially encoded pass can touch bindings; retain both slots.
  busy_=true;
  e->slots[prev].fence=std::max(e->slots[prev].fence,fence);e->slots[target].fence=fence;e->valid=false;
  try{
   // Record CURRENT occupied support before any temporal read. Old support
   // remains in the previous consumed slot, even if the actor despawned or
   // the geometry arena has already retired/refit its previous TLAS leaf.
   const bool bounded=!reactive.gpuBounds||encodeHybridAoPoseHistoryBounds(
       dev,poseBoundsPipeline_,pose,reactive,e->slots[target].buffer,uint32_t(n));
   if(bounded)result.encoded=dispatchHybridAoTemporal(dev,pipeline_,raw,receivers,e->slots[prev].buffer,e->slots[target].buffer,u,settings.workBudget-poseWork,motion.guides);
   result.historyUsed=result.encoded&&history;
   if(result.encoded){
    // The trailers are not AO pixels. Expose precisely the original ABI
    // to the compositor, never the additional metadata records.
    auto pixels=e->slots[target].buffer;pixels.bytes=n*80;
    result.consumed=consume(pixels);
   }
  }catch(...){result.consumed=false;}
  busy_=false;
  if(dev.gpuSubmissionFence()!=fence||!dev.gpuHealthy()){e->quarantined=quarantined_=true;return result;}
  if(result.encoded&&result.consumed){
   e->active=target;e->valid=true;e->settings=settings;e->request=request;e->lastSequence=settings.sequence;
   e->tableRevision=tableRevision;e->traceSource=traceSource;e->fullW=receiver.dimensions[2];e->fullH=receiver.dimensions[3];e->flip=receiver.flags[0];e->zeroToOne=receiver.flags[1];
   std::memcpy(e->viewProjection,viewProjection,sizeof e->viewProjection);
  }
  return result;
 }
 bool canShutdown(uint64_t completed)const{
  if(busy_||quarantined_)return false;
  for(const auto& e:entries_)if(!retireable(e,completed))return false;
  return true;
 }
 void shutdownAfterGpuIdle(){
  for(auto& e:entries_)release(e);
  if(device_&&pipeline_.valid())device_->destroyCompute(pipeline_);
  if(device_&&poseBoundsPipeline_.valid())device_->destroyCompute(poseBoundsPipeline_);
  pipeline_={};poseBoundsPipeline_={};device_=nullptr;busy_=quarantined_=false;
 }
};
}

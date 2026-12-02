#pragma once
#include "LumaWeaveHybridAoNativeOpaquePlan.h"
#include "../gfx/RayTracing.h"
#include <limits>
#include <memory>

namespace aiverse::render::hybrid {
enum class HybridAoNativeOpaqueStatus:uint8_t {
 Idle,InvalidSnapshot,BudgetExceeded,Busy,AllocationFailed,StageFailed,BuildFailed,Encoded,Reused,Quarantined
};
// A native candidate, NOT a material/coverage/valid-miss certificate.
// GPU global validity is encoded, not CPU read back. Consumers must read
// the word and independently satisfy the native numerical evidence contract.
struct HybridAoNativeOpaquePublication {
 gfx::AccelerationStructureHandle tlas{};
 HybridLightingBuffer validity{},globalValidity{};
 uint64_t sourceId{},sceneToken{},submissionFence{},geometryRevision{};
 uint32_t triangles{},instances{};
 bool matches(uint64_t world,uint64_t token,uint64_t fence)const{
  return world&&token&&fence&&sourceId==world&&sceneToken==token&&submissionFence==fence&&
   geometryRevision&&triangles&&triangles<=4000000&&instances&&instances<=1024&&tlas.valid()&&
   validity.handle.valid()&&triangles<=validity.bytes/4&&globalValidity.handle.valid()&&globalValidity.bytes>=4&&
   globalValidity.handle.id!=validity.handle.id;
 }
};
struct HybridAoNativeOpaqueOwnerStats {
 HybridAoNativeOpaqueStatus status{HybridAoNativeOpaqueStatus::Idle};
 uint64_t bytes{},stagingBytes{},buildBytes{},work{};
 uint32_t blas{},instances{};
 bool reused{};
};
// Fixed three immutable whole-scene generations. Only exact static snapshots
// may share a generation; no refit/compaction or in-flight writes. Explicit
// owner-thread shutdown, like the other Hybrid AO owners.
class HybridAoNativeOpaqueOwner {
 struct Slot {
  HybridAoNativeOpaqueStage stage{};
  HybridAoNativeValidityBuffers reduction{};
  std::vector<gfx::AccelerationStructureHandle> blas;
  gfx::AccelerationStructureHandle tlas{};
  HybridAoNativeOpaquePlan signature{}; // descriptor identity only; never dereference old source handles
  uint64_t fence{},bytes{},buildBytes{};
  bool ready{},retiring{};
 };
 gfx::Device* dev_{};
 std::shared_ptr<gfx::GpuAllocationBudget> ledger_;
 std::array<Slot,3> slots_{};
 gfx::ComputeHandle gather_{},pack_{},reduce_{};
 HybridAoNativeOpaqueOwnerStats stats_{};
 bool busy_{},quarantined_{};
 static bool sameSource(const HybridAoGpuIndexedSource& a,const HybridAoGpuIndexedSource& b){
  return a.vertices.handle.id==b.vertices.handle.id&&a.indices.handle.id==b.indices.handle.id&&
   a.vertices.bytes==b.vertices.bytes&&a.indices.bytes==b.indices.bytes&&
   a.vertexOffsetWords==b.vertexOffsetWords&&a.vertexStrideWords==b.vertexStrideWords&&
   a.vertexCount==b.vertexCount&&a.firstIndex==b.firstIndex&&a.indexCount==b.indexCount&&
   a.firstValidVertex==b.firstValidVertex&&a.storageBindable==b.storageBindable&&
   !a.alpha.enabled&&!b.alpha.enabled&&std::equal(a.world,a.world+16,b.world);
 }
 static bool samePlan(const HybridAoNativeOpaquePlan& a,const HybridAoNativeOpaquePlan& b){
  if(!a.staticSceneRevision||a.staticSceneRevision!=b.staticSceneRevision||a.sourceId!=b.sourceId||
     a.triangles!=b.triangles||a.chunks.size()!=b.chunks.size()||a.instances.size()!=b.instances.size())return false;
  for(size_t k=0;k<a.chunks.size();++k){
   const auto& x=a.chunks[k];const auto& y=b.chunks[k];
   if(x.id!=y.id||x.revision!=y.revision||x.firstTriangle!=y.firstTriangle||x.triangleCount!=y.triangleCount||
      !sameSource(x.source,y.source))return false;
  }
  for(size_t k=0;k<a.instances.size();++k){
   const auto& x=a.instances[k];const auto& y=b.instances[k];
   if(x.chunk!=y.chunk||x.instance.userId!=y.instance.userId||x.instance.mask!=y.instance.mask||
      x.instance.flags!=y.instance.flags||!std::equal(x.instance.transform,x.instance.transform+12,y.instance.transform))return false;
  }
  return true;
 }
 bool healthy(uint64_t fence)const{return dev_&&dev_->gpuHealthy()&&dev_->gpuSubmissionFence()==fence;}
 void destroyHandles(Slot& s){
  if(s.tlas.valid())dev_->destroyAccel(s.tlas);
  for(auto b:s.blas)if(b.valid())dev_->destroyAccel(b);
  for(auto b:{s.stage.positions,s.stage.indices,s.stage.validity,s.reduction.a,s.reduction.b,s.reduction.global})
   if(b.handle.valid())dev_->destroyBuffer(b.handle);
  s.tlas={};s.blas.clear();s.stage={};s.reduction={};s.signature={};s.ready=false;
 }
 // Backend destruction may itself be deferred through the current frame.
 // Retain the ledger charge and slot until that fence is complete.
 void retire(Slot& s,uint64_t fence){
  destroyHandles(s);s.retiring=true;s.fence=fence;
 }
 void collect(uint64_t completed){
  if(ledger_)ledger_->collect(completed);
  for(auto& s:slots_)if(s.retiring&&s.fence<=completed){
   if(s.bytes)ledger_->retire(size_t(s.bytes),0);
   s={};
  }
 }
 bool createStorage(HybridLightingBuffer& b,uint64_t bytes){
  if(!bytes||bytes>SIZE_MAX)return false;
  gfx::BufferDesc d{};d.type=gfx::BufferType::Storage;d.usage=gfx::Usage::Immutable;
  d.size=size_t(bytes);d.label="Native AO immutable staged geometry";
  b={dev_->createBuffer(d),bytes};
  gfx::BufferInfo info{};
  return b.handle.valid()&&dev_->bufferInfo(b.handle,info)&&info.logicalBytes==bytes&&info.versions==1;
 }
 bool checkBuild(gfx::AccelerationStructureHandle h,bool top,uint64_t count,uint64_t fence,uint64_t& remaining,uint64_t& charged){
  gfx::AccelStructureInfo info{};
  if(!h.valid()||!dev_->accelInfo(h,info)||info.topLevel!=top||info.primitives!=count||
     info.buildFence!=fence||(info.state!=gfx::AccelState::Encoded&&info.state!=gfx::AccelState::Built)||
     !info.bytes||info.initialBuildBytes<info.bytes||info.initialBuildBytes>remaining)return false;
  remaining-=info.initialBuildBytes;charged+=info.initialBuildBytes;return true;
 }
 HybridAoNativeOpaquePublication borrow(Slot& s,const HybridAoNativeOpaquePlan& p){
  s.fence=p.submissionFence;
  return {s.tlas,s.stage.validity,s.reduction.global,p.sourceId,p.sceneToken,p.submissionFence,
          p.geometryRevision,p.triangles,uint32_t(p.instances.size())};
 }
public:
 HybridAoNativeOpaqueOwner()=default;
 HybridAoNativeOpaqueOwner(const HybridAoNativeOpaqueOwner&)=delete;
 HybridAoNativeOpaqueOwner& operator=(const HybridAoNativeOpaqueOwner&)=delete;
 uint64_t bytes()const{uint64_t n=0;for(const auto& s:slots_)n+=s.bytes;return n;}
 HybridAoNativeOpaqueOwnerStats stats()const{auto s=stats_;s.bytes=bytes();return s;}
 // Publish only outside encoders. A caller must consume in the current
 // ordered submission; the slot is pinned even if no consumer is invoked.
 std::optional<HybridAoNativeOpaquePublication> publish(gfx::Device& d,
  const HybridAoGpuGeometrySnapshot& snapshot,uint64_t token,uint64_t memoryBudget,uint64_t workBudget){
  stats_={};
  if(busy_||quarantined_||(dev_&&dev_!=&d)){stats_.status=HybridAoNativeOpaqueStatus::Quarantined;return std::nullopt;}
  const auto fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if(!memoryBudget||memoryBudget>SIZE_MAX||!fence||fence<=completed){stats_.status=HybridAoNativeOpaqueStatus::InvalidSnapshot;return std::nullopt;}
  const auto plan=makeHybridAoNativeOpaquePlan(d,snapshot,token,memoryBudget,workBudget);
  if(!plan){stats_.status=HybridAoNativeOpaqueStatus::InvalidSnapshot;return std::nullopt;}
  dev_=&d;
  if(!ledger_)ledger_=d.acquireGpuAllocationBudget();
  if(!ledger_){stats_.status=HybridAoNativeOpaqueStatus::BudgetExceeded;return std::nullopt;}
  collect(completed);
  if(bytes()<=memoryBudget)for(auto& s:slots_)if(s.ready&&!s.retiring&&samePlan(s.signature,*plan)){
   gfx::AccelStructureInfo top{};
   if(!d.accelInfo(s.tlas,top)||!top.topLevel||top.primitives!=plan->instances.size()||
      (top.state!=gfx::AccelState::Encoded&&top.state!=gfx::AccelState::Built)||!top.buildFence||top.buildFence>fence||
      s.fence>fence||!healthy(fence)){quarantined_=true;stats_.status=HybridAoNativeOpaqueStatus::Quarantined;return std::nullopt;}
   stats_.status=HybridAoNativeOpaqueStatus::Reused;stats_.reused=true;
   stats_.stagingBytes=plan->stagingBytes;stats_.buildBytes=s.buildBytes;stats_.blas=uint32_t(s.blas.size());
   stats_.instances=uint32_t(plan->instances.size());
   return borrow(s,*plan);
  }
  // Release failed/obsolete completed generations before allocation. Since
  // backend destruction is deferred, do NOT reclaim their bytes this frame.
  for(auto& s:slots_)if(s.bytes&&!s.retiring&&s.fence<=completed)retire(s,fence);
  Slot* s=nullptr;
  for(auto& v:slots_)if(!v.bytes){s=&v;break;}
  if(!s){stats_.status=HybridAoNativeOpaqueStatus::Busy;return std::nullopt;}
  // Charge actual staging and every triangle/instance once for the AS
  // submission in addition to the staging work. This is logical work,
  // not a promise of measured GPU execution time.
  const uint64_t asWork=uint64_t(plan->triangles)+plan->instances.size();
  if(bytes()>memoryBudget||plan->stagingWork>workBudget||asWork>workBudget-plan->stagingWork){
   stats_.status=HybridAoNativeOpaqueStatus::BudgetExceeded;return std::nullopt;
  }
  uint64_t available=memoryBudget-bytes();
  const auto& global=ledger_->stats();
  if(global.limit)available=std::min<uint64_t>(available,global.charged()>=global.limit?0:global.limit-global.charged());
  if(available<=plan->stagingBytes||!ledger_->reserve(size_t(available))){
   stats_.status=HybridAoNativeOpaqueStatus::BudgetExceeded;return std::nullopt;
  }
  // Reserve the entire remaining envelope before any allocations. On a
  // partial failure keep the charge until completion/retirement; no leak
  // of budget by dropping a handle after a failed build.
  s->bytes=available;s->fence=fence;busy_=true;
  auto finish=[&](HybridAoNativeOpaqueStatus status)->std::optional<HybridAoNativeOpaquePublication>{
   busy_=false;stats_.status=status;
   if(!healthy(fence)){quarantined_=true;stats_.status=HybridAoNativeOpaqueStatus::Quarantined;}
   return std::nullopt;
  };
  try{
   s->blas.reserve(plan->chunks.size());
   std::vector<gfx::AccelInstance> instances;instances.reserve(plan->instances.size());
   s->signature=*plan;
   if(!gather_.valid())gather_=createHybridAoGpuBuild(d,true);
   if(!pack_.valid())pack_=createHybridAoNativeOpaquePack(d);
   if(!reduce_.valid())reduce_=createHybridAoNativeValidityReduce(d);
   const auto layout=hybridAoNativeValidityLayout(plan->triangles);
   if(!layout.valid()||!gather_.valid()||!pack_.valid()||!reduce_.valid()||
      !createStorage(s->stage.positions,uint64_t(plan->triangles)*48)||
      !createStorage(s->stage.indices,uint64_t(plan->triangles)*12)||
      !createStorage(s->stage.validity,uint64_t(plan->triangles)*4)||
      (layout.aWords&&!createStorage(s->reduction.a,uint64_t(layout.aWords)*4))||
      (layout.bWords&&!createStorage(s->reduction.b,uint64_t(layout.bWords)*4))||
      !createStorage(s->reduction.global,4))
    return finish(HybridAoNativeOpaqueStatus::AllocationFailed);
   if(!encodeHybridAoNativeOpaqueStage(d,gather_,pack_,*plan,s->stage)||!healthy(fence)||
      !encodeHybridAoNativeValidityReduce(d,reduce_,s->stage.validity,s->reduction,plan->triangles,layout.work)||!healthy(fence))
    return finish(HybridAoNativeOpaqueStatus::StageFailed);
   uint64_t remaining=available-plan->stagingBytes,charged=0;
   for(const auto& c:plan->chunks){
    if(!remaining)return finish(HybridAoNativeOpaqueStatus::BudgetExceeded);
    gfx::AccelTriangleGeometry g{};
    g.vertexBuffer=s->stage.positions.handle;g.vertexOffset=uint64_t(c.firstTriangle)*48;
    g.vertexStride=16;g.vertexCount=c.triangleCount*3;
    g.indexBuffer=s->stage.indices.handle;g.indexOffset=uint64_t(c.firstTriangle)*12;
    g.indexCount=c.triangleCount*3;g.opaque=true;
    gfx::BottomLevelAccelDesc desc{};desc.geometries=&g;desc.geometryCount=1;
    desc.flags=gfx::kAccelPreferFastTrace;desc.label="Native AO immutable BLAS";desc.initialBuildByteLimit=remaining;
    const auto h=d.createBottomLevelAccel(desc);
    if(h.valid())s->blas.push_back(h);
    if(!healthy(fence)||!checkBuild(h,false,c.triangleCount,fence,remaining,charged))
     return finish(HybridAoNativeOpaqueStatus::BuildFailed);
   }
   for(const auto& i:plan->instances){
    if(i.chunk>=s->blas.size())return finish(HybridAoNativeOpaqueStatus::InvalidSnapshot);
    auto instance=i.instance;instance.blas=s->blas[i.chunk];instances.push_back(instance);
   }
   if(!remaining)return finish(HybridAoNativeOpaqueStatus::BudgetExceeded);
   gfx::TopLevelAccelDesc desc{};desc.maxInstances=uint32_t(instances.size());
   desc.flags=gfx::kAccelPreferFastTrace;desc.label="Native AO immutable TLAS";desc.initialBuildByteLimit=remaining;
   s->tlas=d.createTopLevelAccel(desc);
   if(!s->tlas.valid()||!healthy(fence)||!d.buildTopLevelAccel(s->tlas,instances.data(),desc.maxInstances,false)||
      !healthy(fence)||!checkBuild(s->tlas,true,instances.size(),fence,remaining,charged))
    return finish(HybridAoNativeOpaqueStatus::BuildFailed);
   // All allocated requested bytes are now known; the unused reservation
   // never became a GPU resource. Charge conservative build scratch even
   // after completion, until the whole generation retires.
   ledger_->retire(size_t(remaining),0);s->bytes=available-remaining;s->buildBytes=charged;
   s->ready=true;busy_=false;stats_.status=HybridAoNativeOpaqueStatus::Encoded;
   stats_.stagingBytes=plan->stagingBytes;stats_.buildBytes=charged;stats_.work=plan->stagingWork+asWork;
   stats_.blas=uint32_t(s->blas.size());stats_.instances=uint32_t(instances.size());
   return borrow(*s,*plan);
  }catch(...){return finish(HybridAoNativeOpaqueStatus::BuildFailed);}
 }
 void trimCompleted(uint64_t keepBytes){
  if(!dev_||busy_||quarantined_||!dev_->gpuHealthy())return;
  const auto completed=dev_->gpuCompletedFence(),fence=dev_->gpuSubmissionFence();
  collect(completed);
  if(!fence||fence<=completed)return;
  uint64_t active=bytes();
  for(auto& s:slots_)if(active>keepBytes&&s.bytes&&!s.retiring&&s.fence<=completed){
   active-=s.bytes;retire(s,fence);
  }
 }
 bool canShutdown(uint64_t completed)const{
  if(busy_||quarantined_)return false;
  for(const auto& s:slots_)if(s.bytes&&s.fence>completed)return false;
  return true;
 }
 void shutdownAfterGpuIdle(){
  // Caller must prove full GPU idle, including all borrowed consumers.
  if(dev_){
   for(auto& s:slots_){destroyHandles(s);if(ledger_&&s.bytes)ledger_->retire(size_t(s.bytes),0);s={};}
   if(gather_.valid())dev_->destroyCompute(gather_);
   if(pack_.valid())dev_->destroyCompute(pack_);
   if(reduce_.valid())dev_->destroyCompute(reduce_);
  }
  gather_=pack_=reduce_={};ledger_.reset();dev_=nullptr;busy_=quarantined_=false;stats_={};
 }
};
}

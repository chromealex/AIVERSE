#pragma once
#include "LumaWeaveHybridAoGeometryRing.h"
#include "LumaWeaveHybridAoGpuMorton.h"

namespace aiverse::render::hybrid {
enum class HybridAoGpuBuildOperation : uint8_t { None, Reuse, SourceOrder, MortonBuild, MortonRefit };
struct HybridAoGpuBuildStats {
 HybridAoGpuBuildOperation operation{HybridAoGpuBuildOperation::None};
 uint64_t logicalWork{},allocatedBytes{};
 uint32_t triangles{},nodes{},mergeRounds{},refits{};
};
// Device-thread owner of GPU-built triangle/node buffers. Never overwrite an
// in-flight generation, including a failed build or a canceled PBR pass.
class HybridAoGpuGeometryOwner {
 struct Slot {
  HybridLightingBuffer triangles{},nodes{},raw{},keys[2]{};
  uint64_t bytes{},fence{},serial{},source{},revision{},topology{};
  HybridAoGpuTreeLayout layout{};
  HybridAoGpuOrdering ordering{HybridAoGpuOrdering::SourceOrder};
  uint32_t sortedKey{},refits{};
  float origin[3]{};
  bool ready{},quarantined{};
 };
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 gfx::ComputeHandle gather_{},levels_{},mortonKeys_{},mortonMerge_{},mortonScatter_{};
 uint64_t serial_{};
 HybridAoPublicationStatus status_{HybridAoPublicationStatus::Idle};
 HybridAoGpuBuildStats stats_{};
 static bool morton(HybridAoGpuOrdering ordering){return ordering==HybridAoGpuOrdering::Morton;}
 void release(Slot& s){
  if(device_)for(auto b:{s.triangles,s.nodes,s.raw,s.keys[0],s.keys[1]})
   if(b.handle.valid())device_->destroyBuffer(b.handle);
  s={};
 }
 bool ensure(gfx::Device& d,bool spatial){
  if(!gather_.valid())gather_=createHybridAoGpuBuild(d,true);
  if(!levels_.valid())levels_=createHybridAoGpuBuild(d,false);
  if(!gather_.valid()||!levels_.valid())return false;
  if(!spatial)return true;
  if(!mortonKeys_.valid())mortonKeys_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Keys);
  if(!mortonMerge_.valid())mortonMerge_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Merge);
  if(!mortonScatter_.valid())mortonScatter_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Scatter);
  return mortonKeys_.valid()&&mortonMerge_.valid()&&mortonScatter_.valid();
 }
 bool sameAllocation(const Slot& s,const HybridAoGpuTreeLayout& tree,HybridAoGpuOrdering ordering)const{
  return s.bytes&&s.ordering==ordering&&s.layout.triangles==tree.triangles&&
   s.triangles.handle.valid()&&s.nodes.handle.valid()&&
   (!morton(ordering)||(s.raw.handle.valid()&&s.keys[0].handle.valid()&&s.keys[1].handle.valid()));
 }
 bool allocate(gfx::Device& d,Slot& s,const HybridAoGpuTreeLayout& tree,
               HybridAoGpuOrdering ordering,uint64_t need){
  s.bytes=need;s.layout=tree;s.ordering=ordering;
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Immutable;
  auto make=[&](HybridLightingBuffer& out,uint64_t bytes,const char* label){
   b.size=size_t(bytes);b.label=label;out={d.createBuffer(b),b.size};return out.handle.valid();
  };
  if(!make(s.triangles,uint64_t(tree.triangles)*48,"Hybrid AO GPU triangles")||
     !make(s.nodes,uint64_t(tree.nodes)*48,"Hybrid AO GPU BVH nodes"))return false;
  if(!morton(ordering))return true;
  return make(s.raw,uint64_t(tree.triangles)*48,"Hybrid AO Morton source triangles")&&
   make(s.keys[0],uint64_t(tree.triangles)*8,"Hybrid AO Morton keys A")&&
   make(s.keys[1],uint64_t(tree.triangles)*8,"Hybrid AO Morton keys B");
 }
 bool sameOrigin(const Slot& s,const HybridAoGpuGeometrySnapshot& v)const{
  return s.origin[0]==v.origin[0]&&s.origin[1]==v.origin[1]&&s.origin[2]==v.origin[2];
 }
 bool canRefit(const Slot& s,const HybridAoGpuGeometrySnapshot& v,
               const HybridAoGpuTreeLayout& tree,uint64_t completed)const{
  return morton(v.ordering)&&v.topologyRevision&&v.maxRefits&&
   s.ready&&!s.quarantined&&s.fence<=completed&&sameAllocation(s,tree,v.ordering)&&
   s.source==v.sourceId&&s.topology==v.topologyRevision&&
   s.revision<v.certificate.geometryRevision&&sameOrigin(s,v)&&s.refits<v.maxRefits;
 }
 bool encodeSpatial(gfx::Device& d,Slot& s,const HybridAoGpuTreeLayout& tree,bool refit){
  const uint32_t n=tree.triangles;
  if(!refit){
   // Reduce raw bounds for adaptive quantization; the final levels will be
   // rebuilt after reordering. No CPU readback or host-supplied AABB.
   if(!encodeHybridAoGpuLevels(d,levels_,s.raw,s.nodes,tree)||
      !encodeHybridAoGpuMorton(d,mortonKeys_,HybridAoGpuMortonPass::Keys,s.raw,s.nodes,s.keys[0],n))return false;
   s.sortedKey=0;
   for(uint32_t width=1;width<n;width*=2){
    const uint32_t next=s.sortedKey^1u;
    if(!encodeHybridAoGpuMorton(d,mortonMerge_,HybridAoGpuMortonPass::Merge,
      s.keys[s.sortedKey],s.keys[next],{},n,width))return false;
    s.sortedKey=next;
   }
  }
  return encodeHybridAoGpuMorton(d,mortonScatter_,HybridAoGpuMortonPass::Scatter,
    s.raw,s.keys[s.sortedKey],s.triangles,n)&&encodeHybridAoGpuLevels(d,levels_,s.triangles,s.nodes,tree);
 }
public:
 HybridAoGpuGeometryOwner()=default;
 HybridAoGpuGeometryOwner(const HybridAoGpuGeometryOwner&)=delete;
 HybridAoGpuGeometryOwner& operator=(const HybridAoGpuGeometryOwner&)=delete;
 uint64_t bytes()const{uint64_t total=0;for(auto& s:slots_)total+=s.bytes;return total;}
 HybridAoPublicationStatus status()const{return status_;}
 HybridAoGpuBuildStats stats()const{auto out=stats_;out.allocatedBytes=bytes();return out;}
 void trimCompleted(uint64_t target,uint64_t completed){
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& s:slots_)if(bytes()>target&&s.bytes&&!s.quarantined&&s.fence<=completed)release(s);
 }
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGpuGeometrySnapshot& v,
   uint64_t token,uint64_t memoryBudget,uint64_t workBudget){
  status_=HybridAoPublicationStatus::InvalidSnapshot;stats_={};
  auto cert=v.certificate;cert.uploadVersion=1;

  const uint64_t fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if((device_&&device_!=&d)||!v.sourceId||v.submissionFence!=fence||
   !fence||fence<=completed||!v.chunks.empty()||!v.instances.empty()||v.arenaInstances||v.arenaTriangles||v.arenaNodes||v.sources.empty()||v.sources.size()>4096||
   v.quality.enabled||v.alphaAtlas||cert.alphaCutoutCertified||cert.transmissionCertified||v.certificate.uploadVersion||!cert.valid()||cert.sceneToken!=token||
   !d.gpuHealthy()||!d.supportsCompute()||
   !hybridAoTraceBackend(d)||
   (v.ordering!=HybridAoGpuOrdering::SourceOrder&&!morton(v.ordering)))return std::nullopt;
  for(float x:v.origin)if(!std::isfinite(x)||std::abs(x)>1e6f)return std::nullopt;
  uint64_t count=0;
  for(const auto& src:v.sources){
   if(src.alpha.enabled||!src.valid(d,fence))return std::nullopt;
   count+=src.indexCount/3;
   // Conservative one-dimensional dispatch cap for portable Vulkan limits.
   if(count>4000000)return std::nullopt;
   // Source buffers are producer-owned; never alias any slot that may be
   // released or used as scratch/output during this publication.
   for(auto& s:slots_)for(auto b:{s.triangles,s.nodes,s.raw,s.keys[0],s.keys[1]})
    if(b.handle.valid()&&(b.handle.id==src.vertices.handle.id||b.handle.id==src.indices.handle.id))
     return std::nullopt;
  }
  const auto tree=hybridAoGpuTreeLayout(uint32_t(count));
  const bool spatial=morton(v.ordering);
  const auto plan=spatial?hybridAoGpuMortonPlan(tree):HybridAoGpuMortonPlan{};
  const uint64_t need=spatial?plan.bytes:tree.bytes;
  if(!tree.valid()||(spatial&&!plan.valid())||need>SIZE_MAX||need>memoryBudget){
   status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
  }
  device_=&d;
  Slot* chosen=nullptr;
  for(auto& s:slots_)if(s.ready&&!s.quarantined&&s.source==v.sourceId&&s.revision==cert.geometryRevision){
   if(s.layout.triangles!=tree.triangles||!sameOrigin(s,v)||
      (s.topology&&v.topologyRevision&&s.topology!=v.topologyRevision))return std::nullopt;
   if(s.ordering==v.ordering){chosen=&s;break;}
  }
  bool reused=chosen!=nullptr,refit=false;
  if(!chosen){
   // Prefer a completed generation of the same stable topology. Refit skips
   // provisional bounds and sorting, but always gathers CURRENT vertices.
   for(auto& s:slots_)if(canRefit(s,v,tree,completed)&&(!chosen||s.revision>chosen->revision))chosen=&s;
   refit=chosen!=nullptr;
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&sameAllocation(s,tree,v.ordering)){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.bytes&&!s.quarantined){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed){chosen=&s;break;}
   if(!chosen){status_=HybridAoPublicationStatus::InFlight;return std::nullopt;}
  }
  const uint64_t work=reused?0:(spatial?(refit?plan.refitWork:plan.buildWork):tree.work)+v.sources.size();
  if(work>workBudget){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
  // Evict unrelated completed generations only; never retire the chosen
  // generation before deciding whether its saved permutation can be reused.
  for(auto& s:slots_)if(&s!=chosen&&s.bytes&&!s.quarantined&&s.fence<=completed){
   const uint64_t other=bytes()-chosen->bytes;
   if(other>memoryBudget||need>memoryBudget-other)release(s);
  }
  const uint64_t other=bytes()-chosen->bytes;
  if(other>memoryBudget||need>memoryBudget-other){
   status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
  }
  if(!reused){
   if(serial_==UINT64_MAX||!ensure(d,spatial)){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
   if(chosen->bytes&&!sameAllocation(*chosen,tree,v.ordering))release(*chosen);
   chosen->fence=fence;chosen->ready=false;
   bool ok=false;
   try{
    ok=chosen->bytes||allocate(d,*chosen,tree,v.ordering,need);
    // Guard even a newly allocated output against a broken device returning
    // an already-live handle.
    if(ok)for(const auto& src:v.sources){
     for(auto b:{chosen->triangles,chosen->nodes,chosen->raw,chosen->keys[0],chosen->keys[1]})
      if(b.handle.valid()&&(b.handle.id==src.vertices.handle.id||b.handle.id==src.indices.handle.id))ok=false;
     if(!ok)break;
    }
    uint32_t offset=0;
    if(ok)for(const auto& src:v.sources){
     auto target=spatial?chosen->raw:chosen->triangles;
     if(!encodeHybridAoGpuGather(d,gather_,src,v.origin,target,offset,tree.triangles)){ok=false;break;}
     offset+=src.indexCount/3;
    }
    if(ok)ok=spatial?encodeSpatial(d,*chosen,tree,refit):
     encodeHybridAoGpuLevels(d,levels_,chosen->triangles,chosen->nodes,tree);
   }catch(...){chosen->quarantined=true;}
   if(chosen->quarantined||!d.gpuHealthy()||d.gpuSubmissionFence()!=fence){
    chosen->quarantined=true;status_=HybridAoPublicationStatus::Quarantined;return std::nullopt;
   }
   if(!ok){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
   chosen->source=v.sourceId;chosen->revision=cert.geometryRevision;chosen->serial=++serial_;
   chosen->topology=v.topologyRevision;chosen->refits=refit?chosen->refits+1:0;
   std::copy_n(v.origin,3,chosen->origin);chosen->ready=true;
  }
  if(bytes()>memoryBudget){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
  chosen->fence=std::max(chosen->fence,fence);
  HybridAoSoftwareScene s{};
  s.nodes=chosen->nodes;s.triangles=chosen->triangles;
  s.nodeCount=tree.nodes;s.triangleCount=tree.triangles;s.maxVisits=cert.maxVisits;
  s.sceneToken=token;s.revision=chosen->serial;s.submissionFence=fence;s.historySource=3;
  std::copy_n(v.origin,3,s.origin);
  s.boundsPadding=cert.boundsPadding;s.distanceError=cert.distanceError;
  s.barycentricGuard=cert.barycentricGuard;s.parallelGuard=cert.parallelGuard;
  s.snapshotCertified=cert.snapshotCertified;s.opaqueTwoSided=cert.opaqueTwoSided;
  s.completeCoverage=cert.completeCoverage;s.numericsCertified=cert.numericsCertified;
  if(!s.matchesView(token,fence))return std::nullopt;
  stats_={reused?HybridAoGpuBuildOperation::Reuse:!spatial?HybridAoGpuBuildOperation::SourceOrder:
   refit?HybridAoGpuBuildOperation::MortonRefit:HybridAoGpuBuildOperation::MortonBuild,
   work,bytes(),tree.triangles,tree.nodes,spatial&&!refit&&!reused?plan.mergeRounds:0,chosen->refits};
  status_=HybridAoPublicationStatus::Ready;return s;
 }
 bool canShutdown(uint64_t completed)const{
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& s:slots_)if(s.quarantined||s.fence>completed)return false;
  return true;
 }
 void shutdownAfterGpuIdle(){
  for(auto& s:slots_)release(s);
  if(device_)for(auto p:{gather_,levels_,mortonKeys_,mortonMerge_,mortonScatter_})if(p.valid())device_->destroyCompute(p);
  gather_=levels_=mortonKeys_=mortonMerge_=mortonScatter_={};device_=nullptr;
  status_=HybridAoPublicationStatus::Idle;stats_={};
 }
};
}

#pragma once
#include "LumaWeaveHybridAoRegionalArena.h"
#include "LumaWeaveHybridAoInstanceBuild.h"
#include "LumaWeaveHybridAoGeometryRing.h"
#include "LumaWeaveHybridAoMortonScratch.h"
#include "LumaWeaveHybridAoQuality.h"
#include "LumaWeaveHybridAoAlphaGather.h"
#include <limits>

namespace aiverse::render::hybrid {
struct HybridAoRegionalStats {
 uint32_t cachedChunks{},reusedChunks{},builtChunks{},evictedChunks{};
 uint32_t mortonRebuiltChunks{},refittedChunks{},mergeRounds{};
 uint64_t mortonBytes{},permutationBytes{},scratchBytes{};
 uint32_t scratchSlots{},peakDirtyTriangles{};
 uint32_t qualityProbed{},qualityReceived{},qualityInvalid{},qualityStale{},qualityRebuilt{},qualityDeferred{};
 uint64_t qualityBytes{},alphaBytes{},retiredAtlasBytes{};
 uint32_t alphaAtlasUploads{};
 uint32_t activeAlphaTriangles{},activeTransmissionTriangles{};
 uint32_t activeTriangles{},activeNodes{},topNodes{},activeInstances{};
 uint64_t occupiedInstances{};
 bool topReused{};
 uint64_t logicalWork{},allocatedBytes{},occupiedTriangles{},occupiedNodes{};
};

// Device-thread persistent BLAS arena. A chunk version occupies disjoint
// triangle/node ranges; its last reader pins both ranges until completion.
// TLAS allocations share the node arena and obey the same fence rule.
// No geometry readback, storage compaction or per-view geometry flattening.
// Optional quality feedback reads only a bounded status batch asynchronously.
class HybridAoRegionalOwner {
 static constexpr size_t kChunks=2048,kTopSlots=64;
 static constexpr size_t kNone=std::numeric_limits<size_t>::max();
 struct AlphaRangeSignature {
  uint32_t count{};HybridAoAlphaSource alpha{};
  bool operator==(const AlphaRangeSignature&)const=default;
 };
 struct ChunkSlot {
  HybridAoArenaRange triangles{},nodes{};
  uint64_t world{},id{},revision{},fence{},topology{};
  uint32_t refits{};
  uint64_t sortEpoch{};
  HybridAoGpuQualityState quality{};
  bool qualityPending{};
  uint32_t alphaCount{},transmissionCount{};
  std::vector<AlphaRangeSignature> alphaRanges;
  float origin[3]{};
  bool ready{};
  bool used()const{return triangles.valid();}
 };
 struct TopSlot {
  HybridAoArenaRange nodes{},instances{};
  uint64_t fence{};
  bool used()const{return nodes.valid();}
 };
 struct Signature {
  uint64_t id{},revision{},spatialKey{};
  uint32_t root{};
  bool operator==(const Signature&)const=default;
 };
 struct Entry {
  const HybridAoGpuChunk* chunk{};
  HybridAoGpuTreeLayout tree{};
  size_t slot{kNone},refitSlot{kNone};
  bool qualityRebuild{},qualityDeferred{},builtThisView{};
  uint32_t alphaCount{},transmissionCount{};
  std::vector<AlphaRangeSignature> alphaRanges;
 };
 std::array<ChunkSlot,kChunks> chunks_{};
 std::array<TopSlot,kTopSlots> tops_{};
 HybridAoArenaRanges<> triangleRanges_,nodeRanges_,instanceRanges_;
 HybridLightingBuffer triangles_{},nodes_{},instances_{},permutation_{},alphaTriangles_{},alphaTexels_{};
 std::shared_ptr<const HybridAoAlphaAtlas> atlas_;
 uint64_t atlasRevision_{},atlasFence_{};
 uint32_t atlasCount_{};
 struct RetiredAtlas {HybridLightingBuffer buffer{};uint64_t fence{};};
 std::array<RetiredAtlas,2> retiredAtlas_{};
 uint64_t retiredAtlasBytes()const{
  uint64_t n=0;for(const auto& r:retiredAtlas_)n+=r.buffer.bytes;return n;
 }
 void collectRetiredAtlas(uint64_t completed){
  if(!device_||quarantined_)return;
  completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& r:retiredAtlas_)if(r.buffer.handle.valid()&&r.fence<=completed){
   device_->destroyBuffer(r.buffer.handle);r={};
  }
 }
 bool atlasPrefix(const HybridAoGpuGeometrySnapshot& v)const{
  return atlas_&&v.alphaAtlas&&atlas_->appendOnly&&v.alphaAtlas->appendOnly&&
   v.alphaAtlas->revision>atlasRevision_&&atlas_->revision==atlasRevision_&&
   atlas_->texels.size()==atlasCount_&&v.alphaAtlas->texels.size()>atlasCount_&&
   std::equal(atlas_->texels.begin(),atlas_->texels.end(),v.alphaAtlas->texels.begin());
 }
 bool atlasAlias(gfx::BufferHandle h)const{
  if(!h.valid())return false;
  for(const auto& r:retiredAtlas_)if(r.buffer.handle==h)return true;
  return false;
 }
 // Copy-on-write for an append-only atlas. Every old page is bit-identical;
 // only the atlas binding changes, so cached BLAS metadata stays usable.
 bool appendAtlas(gfx::Device& d,const std::shared_ptr<const HybridAoAlphaAtlas>& atlas,
                  uint64_t bytes,uint64_t completed,uint64_t fence){
  auto it=std::find_if(retiredAtlas_.begin(),retiredAtlas_.end(),
   [](const auto& r){return !r.buffer.handle.valid();});
  if(it==retiredAtlas_.end())return false;
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Immutable;
  b.size=atlas->texels.size()*4;b.data=atlas->texels.data();b.label="Hybrid AO appended alpha coverage";
  const auto handle=d.createBuffer(b);
  if(!handle.valid())return false;
  for(auto existing:{triangles_,nodes_,instances_,permutation_,alphaTriangles_,alphaTexels_})
   if(existing.handle.valid()&&existing.handle==handle){quarantined_=true;return false;}
  if(atlasAlias(handle)||scratch_.aliases(handle)||qualityProbe_.aliases(handle)){quarantined_=true;return false;}
  *it={alphaTexels_,atlasFence_};
  alphaTexels_={handle,b.size};atlas_=atlas;atlasRevision_=atlas->revision;
  atlasCount_=uint32_t(atlas->texels.size());atlasFence_=fence;bytes_=bytes;
  lastFence_=std::max(lastFence_,fence);++stats_.alphaAtlasUploads;
  if(!healthy(d,fence))return false;
  collectRetiredAtlas(completed);
  return true;
 }
 HybridAoMortonScratch scratch_;
 HybridAoQualityProbe qualityProbe_;
 uint64_t sortSerial_{};
 HybridAoGpuOrdering ordering_{HybridAoGpuOrdering::SourceOrder};
 gfx::Device* device_{};
 gfx::ComputeHandle gather_{},alphaGather_{},levels_{},top_{},instanceLeaves_{},mortonKeys_{},mortonMerge_{},mortonCompact_{},mortonScatter_{};
 uint64_t bytes_{},lastFence_{},serial_{},lastWorld_{},lastRevision_{};
 uint32_t lastRoot_{};
 size_t lastTop_{kNone};
 float lastOrigin_[3]{},lastNumerics_[4]{};
 bool lastTransmission_{};float lastTransmissionTolerance_{};
 std::vector<Signature> lastSignature_;
 std::vector<HybridAoGpuInstance> lastInstances_;
 bool ready_{},quarantined_{};
 HybridAoPublicationStatus status_{HybridAoPublicationStatus::Idle};
 HybridAoRegionalStats stats_{};

 static bool sameOrigin(const float (&a)[3],const float (&b)[3]){
  return a[0]==b[0]&&a[1]==b[1]&&a[2]==b[2];
 }
 bool healthy(gfx::Device& d,uint64_t fence){
  if(!d.gpuHealthy()||d.gpuSubmissionFence()!=fence){
   quarantined_=true;scratch_.quarantine();qualityProbe_.quarantine();status_=HybridAoPublicationStatus::Quarantined;return false;
  }
  return true;
 }
 bool ensurePipelines(gfx::Device& d,bool needsTop,bool instanced,bool spatial,bool cutout){
  if(!gather_.valid())gather_=createHybridAoGpuBuild(d,true);
  if(cutout&&!alphaGather_.valid())alphaGather_=createHybridAoGpuAlphaGather(d);
  if(!levels_.valid())levels_=createHybridAoGpuBuild(d,false);
  if(needsTop&&!top_.valid())top_=createHybridAoGpuTop(d);
  if(instanced&&!instanceLeaves_.valid())instanceLeaves_=createHybridAoGpuInstanceLeaves(d);
  if(spatial){
   if(!mortonKeys_.valid())mortonKeys_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Keys);
   if(!mortonMerge_.valid())mortonMerge_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Merge);
   if(!mortonCompact_.valid())mortonCompact_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::Compact);
   if(!mortonScatter_.valid())mortonScatter_=createHybridAoGpuMorton(d,HybridAoGpuMortonPass::OrdinalScatter);
  }
  return gather_.valid()&&(!cutout||alphaGather_.valid())&&levels_.valid()&&(!needsTop||top_.valid())&&(!instanced||instanceLeaves_.valid())&&
   (!spatial||(mortonKeys_.valid()&&mortonMerge_.valid()&&mortonCompact_.valid()&&mortonScatter_.valid()));
 }
 void resetStorage(){
  if(device_){
   if(triangles_.handle.valid())device_->destroyBuffer(triangles_.handle);
   if(nodes_.handle.valid())device_->destroyBuffer(nodes_.handle);
   if(instances_.handle.valid())device_->destroyBuffer(instances_.handle);
   if(permutation_.handle.valid())device_->destroyBuffer(permutation_.handle);
   if(alphaTriangles_.handle.valid())device_->destroyBuffer(alphaTriangles_.handle);
   if(alphaTexels_.handle.valid())device_->destroyBuffer(alphaTexels_.handle);
   for(auto& r:retiredAtlas_)if(r.buffer.handle.valid())device_->destroyBuffer(r.buffer.handle);
  }
  scratch_.shutdownAfterGpuIdle();qualityProbe_.shutdownAfterGpuIdle();
  triangles_=nodes_=instances_=permutation_=alphaTriangles_=alphaTexels_={};
  retiredAtlas_={};atlas_.reset();atlasRevision_=atlasFence_=0;atlasCount_=0;ordering_=HybridAoGpuOrdering::SourceOrder;bytes_=lastFence_=0;ready_=false;
  for(auto& c:chunks_)c={};
  for(auto& t:tops_)t={};
  triangleRanges_.reset(0);nodeRanges_.reset(0);instanceRanges_.reset(0);
  lastSignature_.clear();lastInstances_.clear();lastWorld_=lastRevision_=0;lastTop_=kNone;lastRoot_=0;
 }
 bool allocateStorage(gfx::Device& d,uint32_t tc,uint32_t nc,uint32_t ic,HybridAoGpuOrdering ordering,uint64_t fence,
                      const std::shared_ptr<const HybridAoAlphaAtlas>& atlas){
  ordering_=ordering;const bool spatial=ordering==HybridAoGpuOrdering::Morton;
  atlas_=atlas;atlasRevision_=atlas?atlas->revision:0;atlasCount_=atlas?uint32_t(atlas->texels.size()):0;atlasFence_=atlas?fence:0;
  bytes_=(uint64_t(tc)+nc)*48+uint64_t(ic)*64+(spatial?uint64_t(tc)*4:0)+
   (atlas?hybridAoAlphaBytes(tc,atlasCount_):0);lastFence_=fence;
  triangleRanges_.reset(tc);nodeRanges_.reset(nc);instanceRanges_.reset(ic);
  gfx::BufferDesc b{};b.type=gfx::BufferType::Storage;b.usage=gfx::Usage::Immutable;
  b.size=size_t(uint64_t(tc)*48);b.label="Hybrid AO regional triangle arena";
  triangles_={d.createBuffer(b),b.size};
  if(!triangles_.handle.valid())return false;
  b.size=size_t(uint64_t(nc)*48);b.label="Hybrid AO regional node arena";
  nodes_={d.createBuffer(b),b.size};
  if(!nodes_.handle.valid()||nodes_.handle.id==triangles_.handle.id)return false;
  if(ic){
   b.size=size_t(uint64_t(ic)*64);b.label="Hybrid AO instance arena";
   instances_={d.createBuffer(b),b.size};
   if(!instances_.handle.valid()||instances_.handle.id==nodes_.handle.id||
      instances_.handle.id==triangles_.handle.id)return false;
  }
  if(spatial){
   b.size=size_t(uint64_t(tc)*4);b.label="Hybrid AO persistent Morton permutation";
   permutation_={d.createBuffer(b),b.size};if(!permutation_.handle.valid())return false;
  }
  if(atlas){
   b.size=size_t(uint64_t(tc)*64);b.label="Hybrid AO cutout metadata";
   alphaTriangles_={d.createBuffer(b),b.size};if(!alphaTriangles_.handle.valid())return false;
   b.size=size_t(uint64_t(atlasCount_)*4);b.data=atlas->texels.data();b.label="Hybrid AO immutable alpha coverage";
   alphaTexels_={d.createBuffer(b),b.size};if(!alphaTexels_.handle.valid())return false;
   ++stats_.alphaAtlasUploads;
  }
  HybridLightingBuffer all[]={triangles_,nodes_,instances_,permutation_,alphaTriangles_,alphaTexels_};
  for(unsigned i=0;i<6;++i)if(all[i].handle.valid())
   for(unsigned j=0;j<i;++j)if(all[i].handle.id==all[j].handle.id)return false;
  ready_=true;return true;
 }
 bool releaseChunk(size_t i,uint64_t completed){
  auto& s=chunks_[i];
  if(!s.used()||s.fence>completed)return false;
  if(!triangleRanges_.release(s.triangles)||!nodeRanges_.release(s.nodes)){
   quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;return false;
  }
  s={};++stats_.evictedChunks;return true;
 }
 bool releaseTop(size_t i,uint64_t completed){
  auto& s=tops_[i];
  if(!s.used()||s.fence>completed)return false;
  if(!nodeRanges_.release(s.nodes)||(s.instances.valid()&&!instanceRanges_.release(s.instances))){
   quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;return false;
  }
  s={};if(lastTop_==i)lastTop_=kNone;return true;
 }
 bool evictOne(uint64_t completed){
  size_t best=kNone;
  for(size_t i=0;i<chunks_.size();++i){
   const auto& s=chunks_[i];
   if(!s.used()||s.fence>completed)continue;
   if(best==kNone||(!s.ready&&chunks_[best].ready)||
     (s.ready==chunks_[best].ready&&s.fence<chunks_[best].fence))best=i;
  }
  return best!=kNone&&releaseChunk(best,completed);
 }
 // Reserve both ranges atomically from the point of view of the cache.
 // Failed/partial GPU writes leave the newly reserved version pinned.
 size_t reserveChunk(const Entry& e,uint64_t completed,uint64_t fence){
  for(size_t attempt=0;attempt<=chunks_.size();++attempt){
   size_t slot=kNone;
   for(size_t i=0;i<chunks_.size();++i)if(!chunks_[i].used()){slot=i;break;}
   if(slot!=kNone){
    auto tr=triangleRanges_.allocate(e.tree.triangles);
    if(tr){
     auto nr=nodeRanges_.allocate(e.tree.nodes);
     if(nr){
      auto& s=chunks_[slot];s.triangles=*tr;s.nodes=*nr;s.fence=fence;
      lastFence_=std::max(lastFence_,fence);return slot;
     }
     if(!triangleRanges_.release(*tr)){
      quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;return kNone;
     }
    }
   }
   if(!evictOne(completed))break;
  }
  return kNone;
 }
 size_t reserveTop(uint32_t count,uint32_t records,uint64_t completed,uint64_t fence){
  if(!count)return kNone;
  size_t slot=kNone;
  for(size_t i=0;i<tops_.size();++i)if(!tops_[i].used()){slot=i;break;}
  if(slot==kNone)return kNone;
  HybridAoArenaRange ir{};
  if(records){
   auto r=instanceRanges_.allocate(records);if(!r)return kNone;ir=*r;
  }
  for(size_t attempt=0;attempt<=chunks_.size();++attempt){
   auto r=nodeRanges_.allocate(count);
   if(r){
    tops_[slot]={*r,ir,fence};lastFence_=std::max(lastFence_,fence);return slot;
   }
   if(!evictOne(completed))break;
  }
  if(ir.valid()&&!instanceRanges_.release(ir)){
   quarantined_=true;status_=HybridAoPublicationStatus::Quarantined;
  }
  return kNone;
 }
 bool buildChunk(gfx::Device& d,const Entry& e,const HybridAoGpuGeometrySnapshot& v,
                 ChunkSlot& s,uint64_t fence,const HybridAoMortonScratch::Slot* scratch){
  const bool spatial=ordering_==HybridAoGpuOrdering::Morton;
  const bool refit=e.refitSlot!=kNone&&!e.qualityRebuild;
  // Do not publish a previous revision after an incomplete in-place refit.
  s.ready=false;s.world=v.sourceId;s.id=e.chunk->id;s.revision=e.chunk->geometryRevision;
  s.topology=e.chunk->topologyRevision;
  // Object-local BLAS is independent of regional rebasing and instance motion.
  const float localOrigin[3]{};const auto& origin=v.instances.empty()?v.origin:localOrigin;
  std::copy_n(origin,3,s.origin);
  const uint32_t base=s.triangles.first,root=s.nodes.first,n=e.tree.triangles;
  if(spatial&&(!scratch||!scratch->ready||scratch->fence!=fence||
     scratch->capacity<n||(!refit&&!scratch->sorting)))return false;
  // Scratch begins at zero for every chunk; persistent output and
  // permutation retain the BLAS's absolute triangle range.
  const uint32_t end=spatial?n:uint32_t(s.triangles.end());
  uint32_t offset=spatial?0:base,metaBase=base;
  const auto target=spatial?scratch->raw:triangles_;
  for(const auto& src:e.chunk->sources){
   if(src.alpha.enabled){
    if(!atlas_||!encodeHybridAoGpuAlphaGather(d,alphaGather_,src,origin,target,offset,end,
        alphaTriangles_,metaBase,triangleRanges_.capacity(),atlasCount_))return false;
   }else if(!encodeHybridAoGpuGather(d,gather_,src,origin,target,offset,end))return false;
   offset+=src.indexCount/3;metaBase+=src.indexCount/3;
  }
  if(offset!=end)return false;
  if(spatial){
   // Only the compact ordinal permutation survives the build. Scratch
   // is reused by later chunks in this ordered submission after scatter.
   if(!refit){
    if(!encodeHybridAoGpuLevels(d,levels_,scratch->raw,nodes_,e.tree,0,root)||
       !encodeHybridAoGpuMorton(d,mortonKeys_,HybridAoGpuMortonPass::Keys,
        scratch->raw,nodes_,scratch->keys[0],n,0,0,root,0))return false;
    uint32_t sorted=0;
    for(uint32_t width=1;width<n;width*=2){
     const uint32_t next=sorted^1u;
     if(!encodeHybridAoGpuMorton(d,mortonMerge_,HybridAoGpuMortonPass::Merge,
        scratch->keys[sorted],scratch->keys[next],{},n,width))return false;
     sorted=next;++stats_.mergeRounds;
    }
    if(!encodeHybridAoGpuMorton(d,mortonCompact_,HybridAoGpuMortonPass::Compact,
       scratch->keys[sorted],permutation_,{},n,0,0,base,0))return false;
   }
   if(!encodeHybridAoGpuMorton(d,mortonScatter_,HybridAoGpuMortonPass::OrdinalScatter,
      scratch->raw,permutation_,triangles_,n,0,0,base,base))return false;
  }
  if(!encodeHybridAoGpuLevels(d,levels_,triangles_,nodes_,e.tree,base,root))return false;
  if(!healthy(d,fence))return false;
  s.refits=refit?s.refits+1:0;
  if(spatial){
   if(refit){++stats_.refittedChunks;s.quality.latest={};s.qualityPending=e.qualityDeferred;}
   else{
    ++stats_.mortonRebuiltChunks;s.quality={};s.qualityPending=false;
    s.sortEpoch=sortSerial_==UINT64_MAX?0:++sortSerial_;
    if(e.qualityRebuild)++stats_.qualityRebuilt;
   }
  }
  s.alphaCount=e.alphaCount;s.transmissionCount=e.transmissionCount;s.alphaRanges=e.alphaRanges;
  s.ready=true;return true;
 }
 bool sameTop(const HybridAoGpuGeometrySnapshot& v,const std::vector<Signature>& sig,
              const std::vector<HybridAoGpuInstance>& inst)const{
  const auto& c=v.certificate;
  return lastWorld_==v.sourceId&&lastRevision_==c.geometryRevision&&sameOrigin(lastOrigin_,v.origin)&&
   lastNumerics_[0]==c.boundsPadding&&lastNumerics_[1]==c.distanceError&&
   lastNumerics_[2]==c.barycentricGuard&&lastNumerics_[3]==c.parallelGuard&&
   lastTransmission_==c.transmissionCertified&&(!c.transmissionCertified||lastTransmissionTolerance_==c.transmissionTolerance)&&
   lastSignature_==sig&&lastInstances_==inst&&lastRoot_<nodeRanges_.capacity()&&
   ((inst.empty()&&sig.size()==1)||(lastTop_!=kNone&&tops_[lastTop_].used()));
 }
public:
 HybridAoRegionalOwner()=default;
 HybridAoRegionalOwner(const HybridAoRegionalOwner&)=delete;
 HybridAoRegionalOwner& operator=(const HybridAoRegionalOwner&)=delete;
 uint64_t bytes()const{return bytes_+scratch_.bytes()+qualityProbe_.bytes()+retiredAtlasBytes();}
 HybridAoPublicationStatus status()const{return status_;}
 HybridAoRegionalStats stats()const{
  auto s=stats_;s.allocatedBytes=bytes();
  s.permutationBytes=ordering_==HybridAoGpuOrdering::Morton?uint64_t(triangleRanges_.capacity())*4:0;
  s.scratchBytes=scratch_.bytes();s.scratchSlots=scratch_.slots();s.mortonBytes=s.permutationBytes+s.scratchBytes;
  s.qualityBytes=qualityProbe_.bytes();s.retiredAtlasBytes=retiredAtlasBytes();
  s.alphaBytes=alphaTriangles_.bytes+alphaTexels_.bytes+s.retiredAtlasBytes;
  s.occupiedTriangles=triangleRanges_.capacity()-triangleRanges_.available();
  s.occupiedNodes=nodeRanges_.capacity()-nodeRanges_.available();
  s.occupiedInstances=instanceRanges_.capacity()-instanceRanges_.available();
  s.cachedChunks=0;for(auto& c:chunks_)if(c.ready)++s.cachedChunks;
  return s;
 }
 bool canShutdown(uint64_t completed)const{
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  return !quarantined_&&lastFence_<=completed&&scratch_.canShutdown(completed)&&qualityProbe_.canShutdown(completed);
 }
 // Arena capacity is fixed while any version is live. Under mode switches
 // reclaim the entire completed arena; in-flight bytes remain charged.
 void trimCompleted(uint64_t target,uint64_t completed){
  if(quarantined_)return;
  collectRetiredAtlas(completed);
  const uint64_t persistentAndScratch=bytes_+retiredAtlasBytes()+scratch_.bytes();
  qualityProbe_.trimCompleted(target>persistentAndScratch?target-persistentAndScratch:0,completed);
  const uint64_t base=bytes_+retiredAtlasBytes()+qualityProbe_.bytes();
  scratch_.trimCompleted(target>base?target-base:0,completed);
  if(bytes()>target&&canShutdown(completed))resetStorage();
 }
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGpuGeometrySnapshot& v,
                       uint64_t token,uint64_t memoryBudget,uint64_t workBudget){
  stats_={};status_=HybridAoPublicationStatus::InvalidSnapshot;
  if(quarantined_){status_=HybridAoPublicationStatus::Quarantined;return std::nullopt;}
  auto cert=v.certificate;cert.uploadVersion=1;
  const bool instanced=!v.instances.empty(),spatial=v.ordering==HybridAoGpuOrdering::Morton;
  const bool cutout=bool(v.alphaAtlas),transmission=cert.transmissionCertified;
  if(cutout!=cert.alphaCutoutCertified||(cutout&&!v.alphaAtlas->valid()))return std::nullopt;
  const uint32_t atlasCount=cutout?uint32_t(v.alphaAtlas->texels.size()):0;
  const float localOrigin[3]{};const auto& blasOrigin=instanced?localOrigin:v.origin;
  const uint64_t fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();

  if((device_&&device_!=&d)||!v.sourceId||v.submissionFence!=fence||!fence||fence<=completed||
     !v.sources.empty()||v.chunks.empty()||v.chunks.size()>1024||
     v.instances.size()>1024||(instanced!=(v.arenaInstances!=0))||v.arenaInstances>65536||
     v.instances.size()>v.arenaInstances||
     (v.ordering!=HybridAoGpuOrdering::SourceOrder&&!spatial)||!v.quality.valid()||
     (v.quality.enabled&&!spatial)||
     !v.arenaTriangles||!v.arenaNodes||v.arenaTriangles>4000000||v.arenaNodes>4000000||
     v.certificate.uploadVersion||!cert.valid()||cert.sceneToken!=token||
     !d.gpuHealthy()||!d.supportsCompute()||
     !hybridAoTraceBackend(d,instanced,cutout))return std::nullopt;
  for(float x:v.origin)if(!std::isfinite(x)||std::abs(x)>1e6f)return std::nullopt;
  const uint64_t need=(uint64_t(v.arenaTriangles)+v.arenaNodes)*48+uint64_t(v.arenaInstances)*64+
   (spatial?uint64_t(v.arenaTriangles)*4:0)+(cutout?hybridAoAlphaBytes(v.arenaTriangles,atlasCount):0);
  if(need>SIZE_MAX||need>memoryBudget){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
  const bool sameShape=ready_&&triangleRanges_.capacity()==v.arenaTriangles&&nodeRanges_.capacity()==v.arenaNodes&&
   instanceRanges_.capacity()==v.arenaInstances&&ordering_==v.ordering;
  const bool sameAtlas=atlas_==v.alphaAtlas&&atlasRevision_==(cutout?v.alphaAtlas->revision:0)&&atlasCount_==atlasCount;
  const bool growAtlas=sameShape&&!sameAtlas&&atlasPrefix(v);
  const bool compatible=sameShape&&(sameAtlas||growAtlas);
  if(!compatible&&bytes()&&!canShutdown(completed)){
   status_=HybridAoPublicationStatus::InFlight;return std::nullopt;
  }
  try{
   collectRetiredAtlas(completed);
   if(growAtlas&&std::none_of(retiredAtlas_.begin(),retiredAtlas_.end(),[](const auto& r){return !r.buffer.handle.valid();})){
    status_=HybridAoPublicationStatus::InFlight;return std::nullopt;
   }
   // Include the old atlas in transient peak accounting even when already
   // completed: the replacement is allocated before old ownership changes.
   const uint64_t atlasExtra=compatible?retiredAtlasBytes()+(growAtlas?alphaTexels_.bytes:0):0;
   if(atlasExtra>memoryBudget-need){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
   const uint64_t persistentPeak=need+atlasExtra;
   qualityProbe_.collect(completed,[&](const HybridAoQualityFeedback& feedback){
    const auto& t=feedback.ticket;
    if(t.slot>=chunks_.size()){++stats_.qualityStale;return;}
    auto& s=chunks_[t.slot];
    if(!s.ready||s.sortEpoch!=t.sortEpoch||s.nodes.first!=t.range.root||s.nodes.count!=t.range.nodes||
       (!t.baseline&&s.revision!=t.revision)) {++stats_.qualityStale;return;}
    if(!feedback.sample.usable()||feedback.sample.samples!=float(std::min(t.range.internal,kHybridAoQualitySamples))){
     ++stats_.qualityInvalid;return;
    }
    if(t.baseline)s.quality.baseline=feedback.sample;
    else{
     s.quality.latest=feedback.sample;
     // A newer usable result can clear a deferred quality request if the
     // bounds recovered. Without feedback keep the request until affordable.
     if(v.quality.enabled&&s.quality.baseline.usable()&&
        s.quality.baseline.samples==feedback.sample.samples)
      s.qualityPending=s.quality.wantsRebuild(v.quality,s.refits);
    }
    ++stats_.qualityReceived;
   });
   std::vector<Entry> entries;entries.reserve(v.chunks.size());
   std::vector<Signature> sig;sig.reserve(v.chunks.size());
   const uint32_t leafCount=uint32_t(instanced?v.instances.size():v.chunks.size());
   const uint32_t topNodes=instanced?2*leafCount-1:leafCount-1;
   std::vector<uint32_t> roots;roots.reserve(leafCount);
   std::vector<HybridAoGpuInstance> orderedInstances;
   std::vector<HybridAoGpuInstanceBuildRow> instanceRows;
   uint64_t activeTriangles=0,activeNodes=topNodes,sourceCount=0,work=0,activeAlpha=0,activeTransmission=0;
   bool allCached=compatible,needsSort=false;
   uint32_t peakDirty=0;
   // Validate all current region entries before pinning or encoding any work.
   for(const auto& c:v.chunks){
    if(!c.id||!c.geometryRevision||!c.triangleCount||c.triangleCount>v.arenaTriangles||
       c.sources.size()>4096)return std::nullopt;
    auto tree=hybridAoGpuTreeLayout(c.triangleCount);
    if(!tree.valid())return std::nullopt;
    activeTriangles+=tree.triangles;activeNodes+=tree.nodes;sourceCount+=c.sources.size();
    if(activeTriangles>v.arenaTriangles||activeNodes>v.arenaNodes||sourceCount>4096){
     status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
    }
    Entry e{};e.chunk=&c;e.tree=tree;
    uint64_t sourceTriangles=0,alphaCount=0,transmissionCount=0;
    for(const auto& src:c.sources){
     if(!src.valid(d,fence)||(src.alpha.enabled&&(!cutout||!src.alpha.valid(atlasCount,src.vertexStrideWords))))return std::nullopt;
     if(cutout)e.alphaRanges.push_back({src.indexCount/3,src.alpha});
     if(src.alpha.enabled)alphaCount+=src.indexCount/3;
     if(src.alpha.fractional()){if(!transmission)return std::nullopt;transmissionCount+=src.indexCount/3;}
     for(auto b:{triangles_,nodes_,instances_,permutation_,alphaTriangles_,alphaTexels_})
      if(b.handle.valid()&&(src.vertices.handle.id==b.handle.id||src.indices.handle.id==b.handle.id))
       return std::nullopt;
     if(scratch_.aliases(src.vertices.handle)||scratch_.aliases(src.indices.handle)||
        qualityProbe_.aliases(src.vertices.handle)||qualityProbe_.aliases(src.indices.handle)||
        atlasAlias(src.vertices.handle)||atlasAlias(src.indices.handle))return std::nullopt;
     sourceTriangles+=src.indexCount/3;
    }
    if(!c.sources.empty()&&sourceTriangles!=c.triangleCount)return std::nullopt;
    e.alphaCount=uint32_t(alphaCount);e.transmissionCount=uint32_t(transmissionCount);
    if(compatible)for(size_t i=0;i<chunks_.size();++i){
     const auto& s=chunks_[i];
     if(!s.ready||s.world!=v.sourceId||s.id!=c.id)continue;
     if(s.revision>c.geometryRevision)return std::nullopt;
     const bool shape=s.triangles.count==c.triangleCount&&s.nodes.count==tree.nodes;
     if(s.revision==c.geometryRevision){
      if(!shape||s.topology!=c.topologyRevision||
         (cutout&&!c.sources.empty()&&s.alphaRanges!=e.alphaRanges))return std::nullopt;
      if(sameOrigin(s.origin,blasOrigin)){
       if(s.transmissionCount&&!transmission)return std::nullopt;
       e.slot=i;if(c.sources.empty()){e.alphaCount=s.alphaCount;e.transmissionCount=s.transmissionCount;}
      }
      continue;
     }
     if(spatial&&shape&&c.topologyRevision&&s.topology==c.topologyRevision&&
        s.fence<=completed&&s.refits<v.maxRefits&&sameOrigin(s.origin,blasOrigin)&&
        (e.refitSlot==kNone||s.revision>chunks_[e.refitSlot].revision))e.refitSlot=i;
    }
    if(e.slot==kNone){
     if(c.sources.empty())return std::nullopt; // cache miss is NOT stale fallback
     allCached=false;
     const auto plan=spatial?hybridAoGpuMortonPlan(tree):HybridAoGpuMortonPlan{};
     if(spatial&&!plan.valid())return std::nullopt;
     if(spatial){peakDirty=std::max(peakDirty,c.triangleCount);needsSort|=e.refitSlot==kNone;}
     work+=(spatial?(e.refitSlot!=kNone?plan.refitWork:plan.buildWork+c.triangleCount):tree.work)+c.sources.size()+8ull*e.alphaCount;
    }else e.refitSlot=kNone;
    activeAlpha+=e.alphaCount;activeTransmission+=e.transmissionCount;entries.push_back(std::move(e));
   }
   std::sort(entries.begin(),entries.end(),[](const Entry& a,const Entry& b){return a.chunk->id<b.chunk->id;});
   for(size_t i=1;i<entries.size();++i)if(entries[i-1].chunk->id==entries[i].chunk->id)return std::nullopt;
   if(instanced){
    orderedInstances=v.instances;
    std::sort(orderedInstances.begin(),orderedInstances.end(),[](const auto& a,const auto& b){return a.id<b.id;});
    std::vector<bool> referenced(entries.size(),false);
    for(size_t i=0;i<orderedInstances.size();++i){
     const auto& inst=orderedInstances[i];
     if(!inst.id||!inst.geometryId||(i&&orderedInstances[i-1].id==inst.id))return std::nullopt;
     auto it=std::lower_bound(entries.begin(),entries.end(),inst.geometryId,
      [](const Entry& e,uint64_t id){return e.chunk->id<id;});
     if(it==entries.end()||it->chunk->id!=inst.geometryId)return std::nullopt;
     referenced[size_t(it-entries.begin())]=true;
    }
    if(std::find(referenced.begin(),referenced.end(),false)!=referenced.end())return std::nullopt;
    std::sort(orderedInstances.begin(),orderedInstances.end(),[](const auto& a,const auto& b){
     return a.spatialKey==b.spatialKey?a.id<b.id:a.spatialKey<b.spatialKey;
    });
    instanceRows.reserve(orderedInstances.size());
    for(const auto& inst:orderedInstances){
     auto row=hybridAoPrepareInstance(inst.world,v.origin);
     if(!row)return std::nullopt;
     instanceRows.push_back(*row);
    }
   }else std::sort(entries.begin(),entries.end(),[](const Entry& a,const Entry& b){
    return a.chunk->spatialKey==b.chunk->spatialKey?a.chunk->id<b.chunk->id:a.chunk->spatialKey<b.chunk->spatialKey;
   });
   if(allCached)for(const auto& e:entries)
    sig.push_back({e.chunk->id,e.chunk->geometryRevision,e.chunk->spatialKey,chunks_[e.slot].nodes.first});
   const bool reuseTop=allCached&&sameTop(v,sig,orderedInstances);
   if(!reuseTop)work+=2ull*(leafCount-1)+(instanced?32ull*leafCount:0);
   // Automatic atlas uploads charge the full uploaded texel count. Legacy
   // explicit immutable atlas behavior is unchanged.
   if(cutout&&v.alphaAtlas->appendOnly&&(!compatible||growAtlas))work+=atlasCount;
   if(work>workBudget||(!reuseTop&&serial_==UINT64_MAX)){
    status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
   }
   // Quality rebuild is advisory. Start from the already admitted mandatory
   // plan, then spend spare work/scratch capacity on degraded recent refits
   // in stable entry order. Never suppress a valid refit just for quality.
   const uint64_t pinnedQuality=compatible?qualityProbe_.pinnedBytes(completed):0;
   if(pinnedQuality>memoryBudget-persistentPeak){
    status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
   }
   const uint64_t scratchBudget=memoryBudget-persistentPeak-pinnedQuality;
   if(spatial&&v.quality.enabled){
    for(auto& e:entries)if(e.slot==kNone&&e.refitSlot!=kNone&&
       (chunks_[e.refitSlot].qualityPending||chunks_[e.refitSlot].quality.wantsRebuild(v.quality,chunks_[e.refitSlot].refits))){
     const auto plan=hybridAoGpuMortonPlan(e.tree);
     const uint64_t extra=plan.buildWork+e.tree.triangles-plan.refitWork;
     if(extra<=workBudget-work&&scratch_.canPrepare(d,peakDirty,true,scratchBudget)){
      e.qualityRebuild=true;needsSort=true;work+=extra;
     }else{e.qualityDeferred=true;++stats_.qualityDeferred;}
    }
   }
   const auto memory=hybridAoRegionalMortonMemory(v.arenaTriangles,peakDirty,needsSort);
   if(spatial&&(!memory.valid||memory.scratch>scratchBudget)){
    status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
   }
   stats_.peakDirtyTriangles=peakDirty;
   stats_.activeTriangles=uint32_t(activeTriangles);stats_.activeAlphaTriangles=uint32_t(activeAlpha);stats_.activeTransmissionTriangles=uint32_t(activeTransmission);stats_.activeNodes=uint32_t(activeNodes);
   stats_.topNodes=topNodes;stats_.activeInstances=instanced?leafCount:0;stats_.logicalWork=work;
   device_=&d;
   if(!reuseTop&&!ensurePipelines(d,leafCount>1,instanced,spatial,cutout)){
    status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;
   }
   if(!compatible){
    resetStorage();
    const bool allocated=allocateStorage(d,v.arenaTriangles,v.arenaNodes,v.arenaInstances,v.ordering,fence,v.alphaAtlas);
    if(!healthy(d,fence))return std::nullopt;
    if(!allocated){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
   }
   const HybridAoMortonScratch::Slot* scratch=nullptr;
   if(spatial){
    // Retire completed feedback buffers only when necessary to admit the
    // selected mandatory/advisory scratch. Pending transfers stay charged.
    if(qualityProbe_.bytes()>memoryBudget-persistentPeak||
       !scratch_.canPrepare(d,peakDirty,needsSort,memoryBudget-persistentPeak-qualityProbe_.bytes()))
     qualityProbe_.trimCompleted(0,completed);
    if(qualityProbe_.bytes()>memoryBudget-persistentPeak){
     status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
    }
    scratch=scratch_.prepare(d,peakDirty,needsSort,memoryBudget-persistentPeak-qualityProbe_.bytes());
    if(scratch_.status()!=HybridAoPublicationStatus::Ready){
     status_=scratch_.status();if(status_==HybridAoPublicationStatus::Quarantined)quarantined_=true;
     return std::nullopt;
    }
    if(!healthy(d,fence))return std::nullopt;
   }
   if(growAtlas){
    const bool uploaded=appendAtlas(d,v.alphaAtlas,need,completed,fence);
    if(!healthy(d,fence))return std::nullopt;
    if(!uploaded){status_=quarantined_?HybridAoPublicationStatus::Quarantined:HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
   }
   // Pin EVERY matching chunk before any eviction/allocation, including
   // partial publication and failed AO composition.
   for(const auto& e:entries){
    if(e.slot!=kNone){
     chunks_[e.slot].fence=std::max(chunks_[e.slot].fence,fence);++stats_.reusedChunks;
    }else if(e.refitSlot!=kNone){
     // Protect ALL selected refit candidates before any dirty allocation,
     // not just the first one processed in spatial order.
     chunks_[e.refitSlot].fence=fence;
    }
   }
   lastFence_=std::max(lastFence_,fence);
   if(cutout)atlasFence_=std::max(atlasFence_,fence);
   if(reuseTop){
    if(lastTop_!=kNone)tops_[lastTop_].fence=std::max(tops_[lastTop_].fence,fence);
    stats_.topReused=true;
   }else{
    for(size_t i=0;i<tops_.size();++i)if(tops_[i].used()&&tops_[i].fence<=completed)
     if(!releaseTop(i,completed))return std::nullopt;
    // Prefer retiring completed obsolete versions of the same dirty chunk.
    for(auto& e:entries)if(e.slot==kNone){
     for(size_t i=0;i<chunks_.size();++i){
      auto& s=chunks_[i];
      if(s.used()&&s.world==v.sourceId&&s.id==e.chunk->id&&s.fence<=completed)
       if(!releaseChunk(i,completed))return std::nullopt;
     }
     e.slot=e.refitSlot!=kNone?e.refitSlot:reserveChunk(e,completed,fence);
     if(e.slot==kNone){
      if(!quarantined_)status_=HybridAoPublicationStatus::InFlight;return std::nullopt;
     }
     const bool built=buildChunk(d,e,v,chunks_[e.slot],fence,scratch);
     if(!healthy(d,fence))return std::nullopt;
     if(!built){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
     ++stats_.builtChunks;e.builtThisView=true;
    }
    sig.clear();
    for(const auto& e:entries){
     const uint32_t root=chunks_[e.slot].nodes.first;
     if(!instanced)roots.push_back(root);
     sig.push_back({e.chunk->id,e.chunk->geometryRevision,e.chunk->spatialKey,root});
    }
    size_t topSlot=kNone;HybridAoArenaRange topRange{};
    if(topNodes){
     topSlot=reserveTop(topNodes,instanced?leafCount:0,completed,fence);
     if(topSlot==kNone){
      if(!quarantined_)status_=HybridAoPublicationStatus::InFlight;return std::nullopt;
     }
     topRange=tops_[topSlot].nodes;
    }
    if(instanced){
     // Leaf and record ranges are versioned together. Repeated geometry IDs
     // point to the same pinned local BLAS; only instance data is duplicated.
     for(uint32_t i=0;i<leafCount;++i){
      auto it=std::lower_bound(entries.begin(),entries.end(),orderedInstances[i].geometryId,
       [](const Entry& e,uint64_t id){return e.chunk->id<id;});
      if(it==entries.end()||it->chunk->id!=orderedInstances[i].geometryId){
       status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;
      }
      auto& row=instanceRows[i];row.addresses[0]=topRange.first+i;
      row.addresses[1]=chunks_[it->slot].nodes.first;
      row.addresses[2]=tops_[topSlot].instances.first+i;
      roots.push_back(row.addresses[0]);
     }
     const bool encoded=encodeHybridAoGpuInstanceLeaves(d,instanceLeaves_,nodes_,nodeRanges_.capacity(),
      instances_,instanceRanges_.capacity(),instanceRows);
     if(!healthy(d,fence))return std::nullopt;
     if(!encoded){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
     topRange={topRange.first+leafCount,leafCount-1};
    }
    auto plan=hybridAoGpuTopPlan(roots,topRange,nodeRanges_.capacity());
    if(!plan){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
    if(leafCount>1){
     const bool encoded=encodeHybridAoGpuTop(d,top_,nodes_,nodeRanges_.capacity(),*plan);
     if(!healthy(d,fence))return std::nullopt;
     if(!encoded){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
    }
    lastTop_=topSlot;lastRoot_=plan->root;lastWorld_=v.sourceId;lastRevision_=cert.geometryRevision;
    std::copy_n(v.origin,3,lastOrigin_);
    lastNumerics_[0]=cert.boundsPadding;lastNumerics_[1]=cert.distanceError;
    lastNumerics_[2]=cert.barycentricGuard;lastNumerics_[3]=cert.parallelGuard;
    lastTransmission_=transmission;lastTransmissionTolerance_=cert.transmissionTolerance;
    lastSignature_=std::move(sig);lastInstances_=std::move(orderedInstances);++serial_;
    if(spatial&&v.quality.enabled){
     // Probe only dirty BLAS; unchanged/TLAS-only scenes remain compute-free
     // apart from their own top-level updates. Prioritize eligible refits.
     std::array<HybridAoQualityTicket,kHybridAoQualityProbes> probes{};
     uint32_t count=0;uint64_t probeWork=0;
     for(unsigned pass=0;pass<2;++pass)for(const auto& e:entries){
      if(e.slot==kNone||e.chunk->sources.empty())continue;
      auto& slot=chunks_[e.slot];
      // A freshly built generation is marked during build, independently of
      // whether an unchanged producer supplied its source descriptors.
      if(!e.builtThisView||!slot.sortEpoch||e.tree.leaves<=1||count>=v.quality.maxProbes)continue;
      const bool baseline=slot.refits==0;
      if((pass==0&&baseline)||(pass==1&&!baseline))continue;
      const uint64_t cost=hybridAoQualityWork(e.tree.leaves-1);
      if(cost>workBudget-work-probeWork)continue;
      probes[count++]={{slot.nodes.first,e.tree.leaves-1,e.tree.nodes,0},slot.sortEpoch,slot.revision,uint32_t(e.slot),baseline};
      probeWork+=cost;
     }
     if(count){
      const uint64_t used=bytes_+retiredAtlasBytes()+scratch_.bytes();
      if(used<=memoryBudget){
       const bool accepted=qualityProbe_.submit(d,nodes_,nodeRanges_.capacity(),
        std::span<const HybridAoQualityTicket>(probes.data(),count),memoryBudget-used);
       // Even a refused asynchronous transfer may have encoded the probe.
       // Charge the attempted work; it can never exceed the view budget.
       stats_.logicalWork+=probeWork;
       if(accepted)stats_.qualityProbed=count;
       if(qualityProbe_.quarantined()){quarantined_=true;scratch_.quarantine();status_=HybridAoPublicationStatus::Quarantined;return std::nullopt;}
      }
     }
    }
   }
   if(!healthy(d,fence))return std::nullopt;
   HybridAoSoftwareScene s{};
   s.nodes=nodes_;s.triangles=triangles_;
   // Counts are arena extents, not active counts. Only allocated, pinned
   // roots are reachable from the published topology.
   s.nodeCount=nodeRanges_.capacity();s.triangleCount=triangleRanges_.capacity();s.rootIndex=lastRoot_;
   s.maxVisits=cert.maxVisits;s.sceneToken=token;s.revision=serial_;s.submissionFence=fence;s.historySource=transmission?(instanced?9u:8u):cutout?(instanced?7u:6u):(instanced?5u:4u);
   s.sourceId=v.sourceId;s.sourceGeometryRevision=cert.geometryRevision;
   s.transmissionCertified=transmission;s.transmissionTolerance=cert.transmissionTolerance;
   if(cutout){s.alphaTriangles=alphaTriangles_;s.alphaTexels=alphaTexels_;s.alphaTexelCount=atlasCount_;s.alphaCutoutCertified=true;}
   if(instanced){s.instances=instances_;s.instanceCount=instanceRanges_.capacity();}
   std::copy_n(v.origin,3,s.origin);
   s.boundsPadding=cert.boundsPadding;s.distanceError=cert.distanceError;
   s.barycentricGuard=cert.barycentricGuard;s.parallelGuard=cert.parallelGuard;
   s.snapshotCertified=cert.snapshotCertified;s.opaqueTwoSided=cert.opaqueTwoSided;
   s.completeCoverage=cert.completeCoverage;s.numericsCertified=cert.numericsCertified;
   if(!s.matchesView(token,fence))return std::nullopt;
   // Optional temporal certificate. Map the exact pose instance IDs to
   // the already built TLAS leaf range (sorted order may change). The
   // current publication has pinned these nodes through this fence.
   // Never pin/reuse old arena addresses as previous-frame pose bounds.
   const auto& proof=v.reactiveHistory;
   if(instanced&&!cutout&&proof.gpuBounds&&proof.matches(v.sourceId,proof.revision,token)&&
      lastTop_!=kNone&&lastInstances_.size()==v.instances.size()){
    HybridAoReactiveGpuNodes packet{};
    packet.world=v.sourceId;packet.sequence=token;packet.submissionFence=fence;
    packet.count=proof.poseSources;
    bool valid=packet.count<=packet.leaves.size();
    for(uint32_t j=0;valid&&j<packet.count;++j){
     const uint64_t id=v.reactivePoseInstances[j];
     const auto it=std::find_if(lastInstances_.begin(),lastInstances_.end(),
      [&](const auto& inst){return inst.id==id;});
     if(!id||it==lastInstances_.end()){valid=false;break;}
     const uint64_t address=uint64_t(tops_[lastTop_].nodes.first)+
       uint64_t(it-lastInstances_.begin());
     if(address>=s.nodeCount){valid=false;break;}
     packet.leaves[j]=uint32_t(address);
     for(uint32_t k=0;k<j;++k)if(packet.leaves[k]==packet.leaves[j])valid=false;
    }
    if(valid&&packet.matches(proof,fence,s.nodeCount))s.reactiveNodes=packet;
   }
   status_=HybridAoPublicationStatus::Ready;return s;
  }catch(...){
   // Allocation/encoding exceptions after mutation may leave an uncertain
   // arena state. Never publish or reclaim it until explicit GPU-idle drain.
   if(device_){quarantined_=true;scratch_.quarantine();qualityProbe_.quarantine();status_=HybridAoPublicationStatus::Quarantined;}
   return std::nullopt;
  }
 }
 void shutdownAfterGpuIdle(){
  resetStorage();
  if(device_)for(auto p:{gather_,alphaGather_,levels_,top_,instanceLeaves_,mortonKeys_,mortonMerge_,mortonCompact_,mortonScatter_})if(p.valid())device_->destroyCompute(p);
  gather_=alphaGather_=levels_=top_=instanceLeaves_=mortonKeys_=mortonMerge_=mortonCompact_=mortonScatter_={};device_=nullptr;quarantined_=false;
  status_=HybridAoPublicationStatus::Idle;stats_={};
 }
};
}

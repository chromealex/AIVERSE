#pragma once
#include "LumaWeaveHybridAoGpuSources.h"
#include "LumaWeaveHybridAoNativeOpaquePlan.h"
#include "LumaWeaveHybridAoAutoAlphaAtlas.h"
#include "RtScene.h"
#include <map>
#include <set>
#include <limits>
#include <bit>
#include <functional>

namespace aiverse::render::hybrid {
// Host chooses a complete AO region and certifies the numerical/material
// semantics. Automatic capture enumerates geometry, not world completeness.
// Call after beginScene/beginView and BEFORE any scene submission.
struct HybridAoAutomaticCaptureSettings {
 uint64_t sourceId{}; // unique world + renderer capture namespace
 HybridAoSoftwareCertificate certificate{};
 float origin[3]{};
 uint32_t arenaTriangles{},arenaNodes{},arenaInstances{};
 HybridAoGpuOrdering ordering{HybridAoGpuOrdering::Morton};
 uint32_t maxRefits{8},maxPrimitives{1024};
 uint64_t poseByteBudget{},poseVertexBudget{}; // per-view requested pose streams / vertices
 bool customSourcesCertified{}; // custom opaque geometry has matching RT source producers
 // A host can certify the complete current presentation list instead of
 // supplementing it with native RT's independently registered objects.
 bool includeRegisteredSources{true};
 // The host explicitly defines late, post-opaque debug/effect draws as
 // non-occluders for this opaque receiver effect.
 bool excludePostOpaqueOverlays{};
 bool excludeNonOpaque{}; // explicit AO policy: blended/water do not occlude
 HybridAoGpuQualityPolicy quality{}; // optional adaptive regional Morton rebuild
 std::shared_ptr<const HybridAoAlphaAtlas> alphaAtlas;
 std::function<std::optional<HybridAoAlphaPage>(const Model&,const Material&)> alphaPageResolver;
 HybridAoResourceAlphaPolicy resourceAlpha{}; // mutually exclusive with manual atlas/resolver
 bool trackStableSceneRevision{}; // exact immutable opaque source proof
 bool trackReactiveHistory{};
 bool trackDeformedHistory{}; // exact current GPU pose, never bind/culling bounds
 // Auto-mode preflight only. No native allocation or backend substitution.
 bool prepareNativeOpaquePlan{};
 uint64_t nativeStageBytes{},nativeStageWork{};
 float reactiveHalo{}; // includes finite ray support and correspondence/numerical slack
 HybridAoReceiverRegion receiverRegion{};
};
// Preserve the first refusal until begin/reset, without storing borrowed
// model pointers or allocating on the draw path.
enum class HybridAoCaptureRejection:uint8_t {
 None,Producer,CustomOpaque,ExternalProvider,LateDraw,ModelContract,Material,
 SourceContract,SourceBuffer,Pose,PoseBudget,Transform,Identity,GeometryBudget,
 Publication,Empty,Submission,AlphaAtlas,Invalidated,Exception
};
inline const char* hybridAoCaptureRejectionName(HybridAoCaptureRejection r) noexcept {
 switch(r){
 case HybridAoCaptureRejection::None:return "none";
 case HybridAoCaptureRejection::Producer:return "uncertified producer geometry";
 case HybridAoCaptureRejection::CustomOpaque:return "uncertified custom opaque callback";
 case HybridAoCaptureRejection::ExternalProvider:return "uncertified or already consumed external provider";
 case HybridAoCaptureRejection::LateDraw:return "uncertified late draw";
 case HybridAoCaptureRejection::ModelContract:return "unsupported model draw or geometry contract";
 case HybridAoCaptureRejection::Material:return "unsupported material coverage";
 case HybridAoCaptureRejection::SourceContract:return "invalid source descriptor or primitive limit";
 case HybridAoCaptureRejection::SourceBuffer:return "unreadable or invalid source buffer span";
 case HybridAoCaptureRejection::Pose:return "unsupported or invalid deformation";
 case HybridAoCaptureRejection::PoseBudget:return "pose budget exceeded";
 case HybridAoCaptureRejection::Transform:return "invalid affine instance transform";
 case HybridAoCaptureRejection::Identity:return "source identity unavailable or inconsistent";
 case HybridAoCaptureRejection::GeometryBudget:return "geometry arena capacity exceeded";
 case HybridAoCaptureRejection::Publication:return "invalid snapshot or source encoding";
 case HybridAoCaptureRejection::Empty:return "no certified opaque sources";
 case HybridAoCaptureRejection::Submission:return "stale or unhealthy GPU submission";
 case HybridAoCaptureRejection::AlphaAtlas:return "alpha atlas seal failed";
 case HybridAoCaptureRejection::Invalidated:return "model resources invalidated";
 case HybridAoCaptureRejection::Exception:return "capture exception";
 }
 return "unknown";
}
struct HybridAoAutomaticCaptureStats {
 uint32_t primitives{},uniqueGeometry{},deformed{},excluded{},alphaPrimitives{},transmissionPrimitives{};
 uint64_t poseBytes{},poseVertices{};
 uint32_t alphaAtlasTexels{},alphaAtlasPages{},alphaSpatialPages{};
 bool rejected{},published{};
 HybridAoCaptureRejection rejection{HybridAoCaptureRejection::None};
 uint64_t staticSceneRevision{};
 bool reusedStaticRevision{};
 uint64_t reactiveHistoryRevision{};
 uint32_t reactiveBoxes{},reactivePoseSources{};
 bool nativeOpaquePlanReady{};
 uint32_t nativeOpaqueTriangles{},nativeOpaqueInstances{};
};
struct HybridAoStaticMaterialIdentity {
 uint64_t modelRevision{},overrideOwner{},overrideRevision{};
 uint32_t materialIndex{},normalFlags{},roughnessBits{};
 bool valid()const{return modelRevision!=0;}
 bool operator==(const HybridAoStaticMaterialIdentity&)const=default;
};
inline bool hybridAoStorageBindable(gfx::Device& d,gfx::BufferHandle h){
 gfx::BufferInfo info{};
 return d.bufferInfo(h,info)&&
  (d.info().backend==gfx::Backend::Metal||info.computeStorageBindable);
}

// Single renderer-thread capture owner. No borrowed model/material pointers
// are dereferenced at publication. Static identities use full ordered keys,
// not a hash as proof of equality. IDs are never recycled even after eviction.
class HybridAoRendererCapture {
 using Key=std::array<uint64_t,31>;
 struct Identity {uint64_t id{},seen{};};
 struct Item {
  gfx::AccelTriangleGeometry geometry{};
  std::array<float,16> world{};
  uint64_t id{},revision{},topology{};
  uint32_t job{UINT32_MAX};
  bool storageBindable{};
  HybridAoAlphaSource alpha{};
  HybridAoStaticMaterialIdentity staticMaterial{};
  std::optional<HybridAoReactiveBox> reactiveBounds;
  bool reactivePose{},nativeOpaqueRigid{};
 };
 struct StaticEntry {
  uint64_t geometryId{};
  std::array<float,16> world{};
  HybridAoStaticMaterialIdentity material{};
  bool operator==(const StaticEntry&)const=default;
 };
 struct StaticScene {
  uint64_t source{},revision{},lastToken{},seen{};
  std::array<float,3> origin{};
  std::array<float,4> numerics{};
  uint32_t visits{};
  std::vector<StaticEntry> entries;
 };
 // One shared Renderer3D may submit several ECS cameras in a GPU frame.
 // Retain distinct bounded proofs by source namespace (primary + LENS).
 std::map<uint64_t,StaticScene> staticScenes_;
 struct ReactiveEntry {
  uint64_t id{};
  std::array<float,16> world{};
  HybridAoStaticMaterialIdentity material{};
  HybridAoReactiveBox bounds{};
  bool alwaysChanged{};
  bool operator==(const ReactiveEntry&)const=default;
 };
 struct ReactiveScene {
  uint64_t revision{},lastToken{},seen{};
  std::array<float,3> origin{};
  std::array<float,4> numerics{};
  uint32_t visits{};
  float halo{};
  bool gpuBounds{};
  std::vector<ReactiveEntry> entries;
 };
 std::map<uint64_t,ReactiveScene> reactiveScenes_;
 void forgetStatic() noexcept {staticScenes_.erase(config_.sourceId);}
 void forgetReactive() noexcept {reactiveScenes_.erase(config_.sourceId);}
 void forgetAllStatic() noexcept {staticScenes_.clear();reactiveScenes_.clear();}
 void recordReactiveHistory(HybridAoGpuGeometrySnapshot& next,uint64_t token){
  // This certificate concerns spatially unchanged AO transport, not a
  // stable TLAS revision. All sources need proved render-equivalent bounds.
  // Never trust approximate pose, custom, alpha or partial-scene bounds.
  if(!config_.trackReactiveHistory||config_.receiverRegion.enabled||
     config_.customSourcesCertified||config_.includeRegisteredSources||
     config_.certificate.alphaCutoutCertified||stats_.excluded||items_.empty()){
   forgetReactive();return;
  }
  ReactiveScene current{};
  current.revision=current.lastToken=token;current.seen=epoch_;current.halo=config_.reactiveHalo;
  current.gpuBounds=config_.trackDeformedHistory;
  std::copy_n(config_.origin,3,current.origin.begin());
  const auto& c=config_.certificate;
  current.numerics={c.boundsPadding,c.distanceError,c.barycentricGuard,c.parallelGuard};
  current.visits=c.maxVisits;current.entries.reserve(items_.size());
  std::array<uint64_t,kHybridAoReactivePoseSources> poseInstances{};
  uint32_t poseCount=0;
  for(size_t i=0;i<items_.size();++i){
   const auto& item=items_[i];
   if(item.reactivePose&&current.gpuBounds&&item.job!=UINT32_MAX&&!item.alpha.enabled){
    if(poseCount>=poseInstances.size()){forgetReactive();return;}
    // publish() assigns the actual instance ID i+1. The regional owner
    // will translate it to the sorted, pinned TLAS leaf address.
    poseInstances[poseCount++]=uint64_t(i)+1;
    continue;
   }
   if(!item.reactiveBounds||item.topology!=1||item.revision!=1||
      item.job!=UINT32_MAX||item.alpha.enabled){forgetReactive();return;}
   // Unknown normal/material revision: conservatively reactive on every
   // view, even when the transform and source buffer did not change.
   current.entries.push_back({item.id,item.world,item.staticMaterial,*item.reactiveBounds,
                               !item.staticMaterial.valid()});
  }
  HybridAoReactiveHistory proof{};
  proof.world=config_.sourceId;proof.sequence=token;proof.revision=token;proof.halo=current.halo;
  proof.gpuBounds=current.gpuBounds;proof.poseSources=poseCount;
  auto previous=reactiveScenes_.find(config_.sourceId);
  if(previous!=reactiveScenes_.end()){
   const auto& old=previous->second;
   if(old.revision&&old.lastToken!=UINT64_MAX&&token==old.lastToken+1&&
      old.origin==current.origin&&old.numerics==current.numerics&&
      old.visits==current.visits&&old.halo==current.halo&&old.gpuBounds==current.gpuBounds){
    current.revision=proof.revision=old.revision;proof.previousSequence=old.lastToken;
    const auto common=std::min(old.entries.size(),current.entries.size());
    // Ordered source comparison is deliberately conservative on reorder,
    // removal or insertion. Both old and new support are always covered.
    for(size_t i=0;i<common;++i){
     const auto& a=old.entries[i];const auto& b=current.entries[i];
     if(a!=b||a.alwaysChanged||b.alwaysChanged){
      auto dirty=a.bounds;dirty.merge(b.bounds);proof.add(dirty);
     }
    }
    for(size_t i=common;i<old.entries.size();++i)proof.add(old.entries[i].bounds);
    for(size_t i=common;i<current.entries.size();++i)proof.add(current.entries[i].bounds);
   }
  }else if(reactiveScenes_.size()>=8){
   auto oldest=std::min_element(reactiveScenes_.begin(),reactiveScenes_.end(),
    [](const auto& a,const auto& b){return a.second.seen<b.second.seen;});
   reactiveScenes_.erase(oldest);
  }
  if(!proof.valid()){forgetReactive();return;}
  reactiveScenes_.insert_or_assign(config_.sourceId,std::move(current));
  next.reactiveHistory=proof;next.reactivePoseInstances=poseInstances;
  stats_.reactiveHistoryRevision=proof.revision;stats_.reactiveBoxes=proof.count;
  stats_.reactivePoseSources=poseCount;
 }
 void recordStaticRevision(HybridAoGpuGeometrySnapshot& next,uint64_t token){
  // Never reuse raw/custom/alpha/deformed sources, excluded depth geometry
  // or unknown material normals. Comparison is exact, not a hash.
  if(!config_.trackStableSceneRevision||config_.receiverRegion.enabled||config_.customSourcesCertified||
     config_.includeRegisteredSources||config_.certificate.alphaCutoutCertified||
     stats_.excluded||items_.empty()){
   forgetStatic();return;
  }
  StaticScene current{};
  current.source=config_.sourceId;current.lastToken=token;current.revision=token;current.seen=epoch_;
  std::copy_n(config_.origin,3,current.origin.begin());
  const auto& c=config_.certificate;
  current.numerics={c.boundsPadding,c.distanceError,c.barycentricGuard,c.parallelGuard};
  current.visits=c.maxVisits;current.entries.reserve(items_.size());
  for(const auto& item:items_){
   if(item.topology!=1||item.revision!=1||item.job!=UINT32_MAX||item.alpha.enabled||
      !item.staticMaterial.valid()){
    forgetStatic();return;
   }
   current.entries.push_back({item.id,item.world,item.staticMaterial});
  }
  auto previous=staticScenes_.find(current.source);
  bool same=false;
  if(previous!=staticScenes_.end()){
   const auto& old=previous->second;
   same=old.revision&&token>old.lastToken&&old.origin==current.origin&&
    old.numerics==current.numerics&&old.visits==current.visits&&old.entries==current.entries;
   if(same)current.revision=old.revision;
  }else if(staticScenes_.size()>=8){
   auto oldest=std::min_element(staticScenes_.begin(),staticScenes_.end(),
    [](const auto& a,const auto& b){return a.second.seen<b.second.seen;});
   staticScenes_.erase(oldest);
  }
  const auto revision=current.revision;
  staticScenes_.insert_or_assign(current.source,std::move(current));
  next.certificate.geometryRevision=revision;next.staticSceneRevision=revision;
  stats_.staticSceneRevision=revision;stats_.reusedStaticRevision=same;
 }
 HybridAoAutomaticCaptureSettings config_{};
 HybridAoAutomaticCaptureStats stats_{};
 HybridAoAutoAlphaAtlas autoAlpha_;
 std::map<Key,Identity> identities_;
 std::vector<Item> items_;
 std::set<uint64_t> drawnIds_;
 RtDeform deform_;
 gfx::Device* device_{};
 uint64_t epoch_{},nextId_{},drawOrdinal_{},captureFence_{};
 bool active_{},failed_{},sealed_{};

 uint64_t identity(const Key& key){
  auto it=identities_.find(key);
  if(it!=identities_.end()){it->second.seen=epoch_;return it->second.id;}
  if(identities_.size()>=8192||nextId_==UINT64_MAX)return 0;
  const uint64_t id=++nextId_;identities_.emplace(key,Identity{id,epoch_});return id;
 }
 static uint64_t spatialKey(const std::array<float,16>& world,const float (&origin)[3]){
  // One-metre quantization, signed regional coordinates. Ordering only;
  // GPU bounds, not this key, determine ray coverage.
  uint32_t q[3]{};
  for(unsigned k=0;k<3;++k){
   const double x=std::clamp(std::floor(double(world[12+k])-origin[k]),-1048576.0,1048575.0);
   q[k]=uint32_t(x+1048576.0);
  }
  uint64_t key=0;
  for(unsigned b=0;b<21;++b)for(unsigned k=0;k<3;++k)
   key|=uint64_t((q[k]>>b)&1u)<<(3*b+k);
  return key;
 }
public:
 bool active()const{return active_&&!sealed_;}
 bool enabled()const{return active_;}
 bool failed()const{return failed_;}
 const HybridAoAutomaticCaptureSettings& config()const{return config_;}
 uint32_t alphaTexelCount()const{
  return config_.resourceAlpha.enabled?autoAlpha_.texelCount():
   config_.alphaAtlas?uint32_t(config_.alphaAtlas->texels.size()):0;
 }
 std::optional<HybridAoAlphaSource> resolveAlpha(gfx::Device& d,const Model& m,const Material& mat,bool fractional=false,float drawOpacity=1){
  if(!active()||failed_||(fractional&&!config_.certificate.transmissionCertified))return std::nullopt;
  std::optional<HybridAoAlphaPage> page;
  if(config_.resourceAlpha.enabled)page=autoAlpha_.resolve(d,m,mat);
  else if(config_.alphaAtlas&&config_.alphaPageResolver)page=config_.alphaPageResolver(m,mat);
  if(!page)return std::nullopt;
  return makeHybridAoModelAlphaSource(mat,*page,alphaTexelCount(),fractional,drawOpacity);
 }
 HybridAoAutomaticCaptureStats stats()const{return stats_;}
 RtDeform& deform(){return deform_;}
 uint64_t drawOrdinal()const{return drawOrdinal_;}
 uint64_t nextPoseKey()const{return uint64_t(items_.size())+1;}
 void reject(HybridAoCaptureRejection reason=HybridAoCaptureRejection::Producer) noexcept {
  if(!stats_.rejected)stats_.rejection=reason;
  failed_=true;stats_.rejected=true;forgetStatic();forgetReactive();
 }
 void excluded(){++stats_.excluded;}
 void resetScene(){
  active_=failed_=sealed_=false;items_.clear();drawnIds_.clear();drawOrdinal_=captureFence_=0;stats_={};
  config_.alphaPageResolver=nullptr;config_.alphaAtlas.reset();autoAlpha_.cancel();
 }
 void invalidateModels(){
  identities_.clear();forgetAllStatic();if(active_)reject(HybridAoCaptureRejection::Invalidated);
 }
 bool begin(gfx::Device& d,const HybridAoAutomaticCaptureSettings& cfg){
  const uint64_t fence=d.gpuSubmissionFence();
  if(active_||(device_&&device_!=&d)||epoch_==UINT64_MAX||!fence||fence<=d.gpuCompletedFence())return false;
  auto cert=cfg.certificate;cert.uploadVersion=1;
  if(!cfg.sourceId||cfg.certificate.uploadVersion||!cert.valid()||!cfg.receiverRegion.valid()||
    (cfg.receiverRegion.enabled&&(cfg.customSourcesCertified||cfg.includeRegisteredSources||cert.alphaCutoutCertified))||
    (cfg.trackReactiveHistory&&(!cfg.trackStableSceneRevision||cfg.receiverRegion.enabled||
      cfg.customSourcesCertified||cfg.includeRegisteredSources||cert.alphaCutoutCertified||
      !(cfg.reactiveHalo>0&&cfg.reactiveHalo<=1024)))||
    (!cfg.trackReactiveHistory&&cfg.reactiveHalo!=0)||
    (cfg.trackDeformedHistory&&!cfg.trackReactiveHistory)||
   !cfg.resourceAlpha.valid()||(cfg.resourceAlpha.enabled&&cfg.alphaAtlas)||
   (bool(cfg.alphaAtlas)||cfg.resourceAlpha.enabled)!=cert.alphaCutoutCertified||
   bool(cfg.alphaPageResolver)!=bool(cfg.alphaAtlas)||
   (cfg.alphaAtlas&&!cfg.alphaAtlas->valid())||
   !cfg.arenaTriangles||cfg.arenaTriangles>4000000||!cfg.arenaNodes||cfg.arenaNodes>4000000||
   !cfg.arenaInstances||cfg.arenaInstances>65536||!cfg.maxPrimitives||cfg.maxPrimitives>1024||
   (cfg.ordering!=HybridAoGpuOrdering::SourceOrder&&cfg.ordering!=HybridAoGpuOrdering::Morton)||
   !cfg.quality.valid()||(cfg.quality.enabled&&cfg.ordering!=HybridAoGpuOrdering::Morton)||
   !d.supportsCompute()||!d.gpuHealthy()||
   !hybridAoTraceBackend(d,true,bool(cfg.alphaAtlas)||cfg.resourceAlpha.enabled))return false;
  for(float x:cfg.origin)if(!std::isfinite(x)||std::abs(x)>1e6f)return false;
  auto next=cfg;resetScene();device_=&d;config_=std::move(next);captureFence_=fence;++epoch_;
  if(config_.resourceAlpha.enabled&&!autoAlpha_.begin(config_.sourceId,config_.resourceAlpha))return false;
  // Bounded identity history. Forgetting an identity allocates a NEW ID,
  // never accidentally hits a previous regional BLAS revision.
  for(auto it=identities_.begin();it!=identities_.end();)
   if(epoch_-it->second.seen>120)it=identities_.erase(it);else ++it;
  deform_.beginFrame();deform_.collect(d,deform_.frame(),2);
  active_=true;return true;
 }
 bool beginDraw(uint64_t persistentId){
  if(!active()||failed_)return false;
  if(drawOrdinal_==UINT64_MAX){reject(HybridAoCaptureRejection::Identity);return false;}
  ++drawOrdinal_;
  if(persistentId)drawnIds_.insert(persistentId);
  return true;
 }
 bool drawn(uint64_t persistentId)const{return persistentId&&drawnIds_.count(persistentId);}
 // modelPrimitive: ownerRevision is the Model::geometryRevision contract;
 // dynamic raw meshes/custom streams are never treated as immutable.
 bool append(gfx::Device& d,const RtSourceItem& s,uint64_t persistentId,bool modelPrimitive,
             const HybridAoAlphaSource& alpha={},const HybridAoStaticMaterialIdentity& staticMaterial={},
              bool rigidBoundsCertified=false,bool poseBoundsCertified=false){
  if(!active()||failed_)return false;
  const bool opacityMatches=alpha.enabled?
   (s.mask==(alpha.fractional()?gfx::kAccelMaskTransparent:gfx::kAccelMaskAlphaTested)&&!s.geometry.opaque):
   (s.mask==gfx::kAccelMaskOpaque&&s.geometry.opaque);
  if(device_!=&d||d.gpuSubmissionFence()!=captureFence_||captureFence_<=d.gpuCompletedFence()||
     (modelPrimitive&&(!s.owner||!s.ownerRevision||!s.primitive))||
     !opacityMatches||s.deformable||(alpha.fractional()&&!config_.certificate.transmissionCertified)||
     (alpha.enabled&&(!modelPrimitive||!alphaTexelCount()||
        !alpha.valid(alphaTexelCount(),s.geometry.vertexStride/4)))||
     s.geometry.indexType!=gfx::IndexType::UInt32||s.geometry.positionFormat!=gfx::VertexFormat::Float3||
     !s.geometry.indexCount||s.geometry.indexCount%3||items_.size()>=config_.maxPrimitives){
   reject(HybridAoCaptureRejection::SourceContract);return false;
  }
  const bool posed=s.deforming;
  const RtDeformJob* job=posed?deform_.job(s.poseJob):nullptr;
  if(posed&&(!modelPrimitive||!job||!job->vertexCount||!job->bufferVertices)){
   reject(HybridAoCaptureRejection::Pose);return false;
  }
  const auto& g=s.geometry;
  const auto source=posed?job->source:g.vertexBuffer;
  const uint64_t sourceOffset=posed?job->sourceOffset:g.vertexOffset;
  const uint32_t vertices=posed?job->bufferVertices:g.vertexCount;
  const bool storage=hybridAoStorageBindable(d,source)&&hybridAoStorageBindable(d,g.indexBuffer);
  gfx::BufferInfo vb{},ib{};
  if(!storage||!source.valid()||!g.indexBuffer.valid()||!vertices||g.vertexStride<12||
     g.vertexStride%4||sourceOffset%4||g.indexOffset%4||
     !d.bufferInfo(source,vb)||!d.bufferInfo(g.indexBuffer,ib)||
     sourceOffset>vb.logicalBytes||uint64_t(vertices)*g.vertexStride>vb.logicalBytes-sourceOffset||
     g.indexOffset>ib.logicalBytes||uint64_t(g.indexCount)*4>ib.logicalBytes-g.indexOffset){
   reject(HybridAoCaptureRejection::SourceBuffer);return false;
  }
  if(posed){
   const uint64_t bytes=uint64_t(job->bufferVertices)*sizeof(ModelVertex);
   if(stats_.poseBytes>config_.poseByteBudget||bytes>config_.poseByteBudget-stats_.poseBytes||
      stats_.poseVertices>config_.poseVertexBudget||job->vertexCount>config_.poseVertexBudget-stats_.poseVertices){
    reject(HybridAoCaptureRejection::PoseBudget);return false;
   }
   stats_.poseBytes+=bytes;stats_.poseVertices+=job->vertexCount;
  }
  Item it{};it.geometry=g;std::copy_n(s.world,16,it.world.begin());
  if(!hybridAoPrepareInstance(it.world,config_.origin)){reject(HybridAoCaptureRejection::Transform);return false;}
  // For posed primitives include the draw identity and ordinal to separate
  // overlapping jobs / different poses of the same model. Rigid model
  // primitives with the same exact asset/stream/range share one BLAS.
  Key key{config_.sourceId,modelPrimitive?1ull:2ull,
   uint64_t(reinterpret_cast<uintptr_t>(s.owner)),modelPrimitive?s.ownerRevision:0,
   s.primitive,source.id,g.indexBuffer.id,sourceOffset,g.indexOffset,
   (uint64_t(g.vertexStride)<<32)|vertices,g.indexCount,
   posed?persistentId:0,posed?drawOrdinal_:0,posed?uint64_t(uint32_t(s.node))+1:0};
  if(alpha.enabled){
   key[14]=1;key[15]=alpha.offset;key[16]=alpha.width;key[17]=alpha.height;
   key[18]=alpha.uvWord;key[19]=alpha.vertexAlphaWord;key[20]=alpha.flags;
   for(unsigned i=0;i<6;++i)key[21+i]=std::bit_cast<uint32_t>(alpha.uvTransform[i]);
   key[27]=std::bit_cast<uint32_t>(alpha.factor);key[28]=std::bit_cast<uint32_t>(alpha.cutoff);
   key[29]=std::bit_cast<uint32_t>(alpha.uvError);key[30]=std::bit_cast<uint32_t>(alpha.alphaError);
  }
  it.id=identity(key);
  if(!it.id){reject(HybridAoCaptureRejection::Identity);return false;}
  it.revision=(posed||!modelPrimitive)?epoch_:1;
  it.topology=modelPrimitive?1:0;
  it.job=posed?s.poseJob:UINT32_MAX;it.storageBindable=storage;it.alpha=alpha;
  it.staticMaterial=staticMaterial;
  if(config_.trackReactiveHistory&&rigidBoundsCertified&&modelPrimitive&&!posed&&!alpha.enabled&&s.hasBounds)
   it.reactiveBounds=hybridAoReactiveWorldBox(it.world,s.boundsMin,s.boundsMax,config_.reactiveHalo);
  it.reactivePose=config_.trackDeformedHistory&&poseBoundsCertified&&modelPrimitive&&posed&&!alpha.enabled;
  it.nativeOpaqueRigid=config_.prepareNativeOpaquePlan&&modelPrimitive&&rigidBoundsCertified&&
    !posed&&!alpha.enabled&&staticMaterial.valid();
  items_.push_back(it);++stats_.primitives;if(posed)++stats_.deformed;if(alpha.enabled)++stats_.alphaPrimitives;if(alpha.fractional())++stats_.transmissionPrimitives;
  return true;
 }
 bool publish(gfx::Device& d,uint64_t token,HybridAoGpuGeometrySnapshot& out){
  if(!active()||failed_)return false;
  sealed_=true;
  const uint64_t fence=d.gpuSubmissionFence();
  if(!token||token!=config_.certificate.sceneToken||device_!=&d||!d.gpuHealthy()||
     !fence||fence!=captureFence_||fence<=d.gpuCompletedFence()){reject(HybridAoCaptureRejection::Submission);return false;}
  if(items_.empty()){reject(HybridAoCaptureRejection::Empty);return false;}
  HybridAoGpuGeometrySnapshot next{};
  next.sourceId=config_.sourceId;next.submissionFence=fence;next.certificate=config_.certificate;
  next.receiverRegion=config_.receiverRegion;
  std::copy_n(config_.origin,3,next.origin);
  next.arenaTriangles=config_.arenaTriangles;next.arenaNodes=config_.arenaNodes;
  next.arenaInstances=config_.arenaInstances;next.ordering=config_.ordering;next.maxRefits=config_.maxRefits;next.quality=config_.quality;next.alphaAtlas=config_.alphaAtlas;
  std::map<uint64_t,size_t> unique;
  next.chunks.reserve(items_.size());next.instances.reserve(items_.size());
  const mat4 identityWorld{};
  // Validate aggregate admission before any deformation dispatch.
  uint64_t triangles=0,nodes=2ull*items_.size()-1;
  if(items_.size()>next.arenaInstances||nodes>next.arenaNodes){reject(HybridAoCaptureRejection::GeometryBudget);return false;}
  for(size_t i=0;i<items_.size();++i){
   const auto& item=items_[i];
   auto found=unique.find(item.id);
   if(found==unique.end()){
    const uint32_t n=item.geometry.indexCount/3;
    auto tree=hybridAoGpuTreeLayout(n);
    if(!tree.valid()||(triangles+=n)>next.arenaTriangles||(nodes+=tree.nodes)>next.arenaNodes){
     reject(HybridAoCaptureRejection::GeometryBudget);return false;
    }
    unique.emplace(item.id,next.chunks.size());
    next.chunks.push_back({item.id,item.revision,0,n,{},item.topology});
   }else if(next.chunks[found->second].geometryRevision!=item.revision||
            next.chunks[found->second].triangleCount!=item.geometry.indexCount/3){
    reject(HybridAoCaptureRejection::Identity);return false;
   }
   HybridAoGpuInstance inst{};inst.id=i+1;inst.geometryId=item.id;
   inst.world=item.world;inst.spatialKey=spatialKey(inst.world,config_.origin);
   next.instances.push_back(inst);
  }
  // Exactly one gather descriptor per unique local primitive. Pose jobs
  // have distinct output keys, so later jobs cannot overwrite an earlier
  // primitive's pending source before the regional owner gathers it.
  for(const auto& item:items_){
   auto& chunk=next.chunks[unique.at(item.id)];
   if(!chunk.sources.empty())continue;
   std::optional<HybridAoGpuIndexedSource> src;
   if(item.job!=UINT32_MAX){
    src=encodeHybridAoDeformSource(d,deform_,deform_.frame(),item.job,
      item.geometry.indexBuffer,item.geometry.indexOffset,item.geometry.indexCount,
      identityWorld,item.storageBindable,item.alpha);
   }else src=makeHybridAoGpuIndexedSource(d,item.geometry,identityWorld.m,item.storageBindable,0,item.alpha);
   if(!src){reject(HybridAoCaptureRejection::Publication);return false;}
   chunk.sources.push_back(*src);
  }
  if(!d.gpuHealthy()||d.gpuSubmissionFence()!=fence){reject(HybridAoCaptureRejection::Submission);return false;}
  if(config_.resourceAlpha.enabled){
   next.alphaAtlas=autoAlpha_.seal();
   if(!next.alphaAtlas||!next.alphaAtlas->valid()){reject(HybridAoCaptureRejection::AlphaAtlas);return false;}
   stats_.alphaAtlasPages=autoAlpha_.pageCount();stats_.alphaSpatialPages=autoAlpha_.spatialPageCount();
  }
  stats_.alphaAtlasTexels=next.alphaAtlas?uint32_t(next.alphaAtlas->texels.size()):0;
  recordStaticRevision(next,token);
  recordReactiveHistory(next,token);
  // Optional native preflight must never invalidate a usable software
  // snapshot. It uses exactly these sealed sources, not RtScene registrations.
  if(config_.prepareNativeOpaquePlan&&!config_.receiverRegion.enabled&&
     !config_.customSourcesCertified&&!config_.includeRegisteredSources&&
     !config_.certificate.alphaCutoutCertified&&!stats_.excluded&&
     std::all_of(items_.begin(),items_.end(),[](const Item& i){return i.nativeOpaqueRigid;})){
   try{
    next.nativeOpaqueCandidate=true;
    const auto plan=makeHybridAoNativeOpaquePlan(d,next,token,
       config_.nativeStageBytes,config_.nativeStageWork);
    next.nativeOpaqueCandidate=bool(plan);
    if(plan){
     stats_.nativeOpaquePlanReady=true;
     stats_.nativeOpaqueTriangles=plan->triangles;
     stats_.nativeOpaqueInstances=uint32_t(plan->instances.size());
    }
   }catch(...){next.nativeOpaqueCandidate=false;}
  }
  stats_.uniqueGeometry=uint32_t(next.chunks.size());stats_.published=true;
  out=std::move(next);return true;
 }
 void shutdown(gfx::Device& d){
  deform_.releaseAll(d);resetScene();forgetAllStatic();autoAlpha_.reset();identities_.clear();device_=nullptr;
 }
};
}

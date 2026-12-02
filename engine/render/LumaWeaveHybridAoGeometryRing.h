#pragma once
#include "LumaWeaveHybridAoSoftwarePublication.h"
#include <array>
#include <memory>

namespace aiverse::render::hybrid {
// Immutable CPU packet supplied by a renderer/world geometry producer.
// sourceId identifies the geometry domain (world and coverage); advance the
// certificate geometryRevision for any change of triangles, origin, topology,
// visibility set, material semantics or numerical certificate.
struct HybridAoGeometrySnapshot {
 std::shared_ptr<const SdfGpuBvhPacket> packet;
 uint64_t sourceId{};
 HybridAoSoftwareCertificate certificate{}; // uploadVersion assigned by ring
};
enum class HybridAoPublicationStatus {
 Idle, Ready, InvalidSnapshot, BudgetExceeded, InFlight, UploadFailed, Quarantined
};

// Three bounded generations. Immutable snapshots can be read by many views;
// mutations only target a completed slot. No wait or stale-scene fallback.
// GPU budget counts every allocated logical node/triangle byte, including
// retired/in-flight generations. CPU producer and upload mirrors are separate.
class HybridAoGeometryRing {
 struct Slot {
  SdfBvhUpload upload;
  uint64_t source{},revision{},serial{},bytes{},fence{};
  uint32_t nodes{},triangles{};
  SdfVec3 origin{};
  double coordinateError{};
  bool quarantined{},ready{};
 };
 std::array<Slot,3> slots_{};
 gfx::Device* device_{};
 uint64_t serial_{};
 HybridAoPublicationStatus status_{HybridAoPublicationStatus::Idle};
 bool release(Slot& s,uint64_t completed){
  if(s.quarantined||s.fence>completed||!s.upload.shutdown(completed))return false;
  s.source=s.revision=s.serial=s.bytes=s.fence=0;
  s.nodes=s.triangles=0;s.origin={};s.coordinateError=0;s.ready=false;
  return true;
 }
 bool matches(const Slot& s,const HybridAoGeometrySnapshot& v)const{
  const auto& p=*v.packet;
  return s.ready&&!s.quarantined&&s.source==v.sourceId&&s.revision==v.certificate.geometryRevision&&
   s.nodes==p.nodes.size()&&s.triangles==p.triangles.size()&&
   s.origin.x==p.origin.x&&s.origin.y==p.origin.y&&s.origin.z==p.origin.z&&s.coordinateError==p.coordinateError;
 }
public:
 HybridAoGeometryRing()=default;
 HybridAoGeometryRing(const HybridAoGeometryRing&)=delete;
 HybridAoGeometryRing& operator=(const HybridAoGeometryRing&)=delete;
 uint64_t bytes()const{uint64_t total=0;for(auto& s:slots_)total+=s.bytes;return total;}
 HybridAoPublicationStatus status()const{return status_;}
 void trimCompleted(uint64_t target,uint64_t completed){
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(auto& s:slots_)if(bytes()>target&&s.bytes)release(s,completed);
 }
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGeometrySnapshot& v,
                                             uint64_t token,uint64_t budget){
  status_=HybridAoPublicationStatus::InvalidSnapshot;
  auto cert=v.certificate;cert.uploadVersion=1; // validate other fields before allocating

  const uint64_t fence=d.gpuSubmissionFence(),completed=d.gpuCompletedFence();
  if((device_&&device_!=&d)||!v.packet||!v.sourceId||v.certificate.uploadVersion||
   !cert.valid()||cert.alphaCutoutCertified||cert.transmissionCertified||cert.sceneToken!=token||!d.gpuHealthy()||!d.supportsCompute()||
   !fence||fence<=completed||!hybridAoTraceBackend(d))return std::nullopt;
  const auto& p=*v.packet;
  if(!p.originKnown||!p.origin.finite()||!std::isfinite(p.coordinateError)||p.coordinateError<0||
   p.coordinateError>double(cert.distanceError)||p.coordinateError>double(cert.boundsPadding)||
   p.nodes.empty()||p.triangles.empty()||p.nodes.size()>UINT32_MAX||p.triangles.size()>UINT32_MAX)return std::nullopt;
  for(double o:{p.origin.x,p.origin.y,p.origin.z})
   if(std::abs(o)>1e6||double(float(o))!=o)return std::nullopt;
  const uint64_t need=uint64_t(p.nodes.size())*sizeof(SdfGpuNode)+uint64_t(p.triangles.size())*sizeof(SdfGpuTriangle);
  if(need>budget){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
  device_=&d;
  Slot* chosen=nullptr;
  for(auto& s:slots_)if(s.ready&&s.source==v.sourceId&&s.revision==cert.geometryRevision){
   // A reused revision cannot describe another topology or coordinate frame.
   if(!matches(s,v))return std::nullopt;
   chosen=&s;break;
  }
  // Evict only completed, unrelated generations. Keep the matching immutable
  // generation even if it is still in flight, provided the total fits.
  for(auto& s:slots_)if(&s!=chosen&&s.bytes&&bytes()>budget)release(s,completed);
  if(!chosen){
   // Prefer an existing completed slot of identical shape for differential
   // upload/refit; otherwise use empty or reclaimable storage.
   for(auto& s:slots_)if(!s.quarantined&&s.ready&&s.fence<=completed&&
    s.nodes==p.nodes.size()&&s.triangles==p.triangles.size()){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&!s.bytes){chosen=&s;break;}
   if(!chosen)for(auto& s:slots_)if(!s.quarantined&&s.fence<=completed&&release(s,completed)){chosen=&s;break;}
   if(!chosen){status_=HybridAoPublicationStatus::InFlight;return std::nullopt;}
   if(!chosen->ready&&chosen->bytes&&!release(*chosen,completed)){
    status_=HybridAoPublicationStatus::InFlight;return std::nullopt;
   }
   for(auto& s:slots_)if(&s!=chosen&&s.bytes&&
    (bytes()>budget||need>budget-(bytes()-chosen->bytes)))release(s,completed);
   if(bytes()-chosen->bytes>budget||need>budget-(bytes()-chosen->bytes)){
    status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;
   }
   if(need>SIZE_MAX){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
   if(serial_==UINT64_MAX){status_=HybridAoPublicationStatus::Quarantined;return std::nullopt;}
   chosen->bytes=need;chosen->fence=fence;chosen->ready=false;
   bool uploaded=false;
   try{uploaded=chosen->upload.upload(d,p,need,completed);}catch(...){chosen->quarantined=true;}
   // Includes partial failures. The same submission covers upload and AO.
   chosen->upload.markSubmitted(fence);
   if(chosen->quarantined||!d.gpuHealthy()||d.gpuSubmissionFence()!=fence){
    chosen->quarantined=true;status_=HybridAoPublicationStatus::Quarantined;return std::nullopt;
   }
   if(!uploaded){status_=HybridAoPublicationStatus::UploadFailed;return std::nullopt;}
   chosen->source=v.sourceId;chosen->revision=cert.geometryRevision;chosen->serial=++serial_;
   chosen->nodes=uint32_t(p.nodes.size());chosen->triangles=uint32_t(p.triangles.size());
   chosen->origin=p.origin;chosen->coordinateError=p.coordinateError;chosen->ready=true;
  }
  if(bytes()>budget){status_=HybridAoPublicationStatus::BudgetExceeded;return std::nullopt;}
  chosen->fence=std::max(chosen->fence,fence);
  cert.uploadVersion=chosen->upload.contentVersion();
  // Distinguish source switches even if two producers use the same revision.
  cert.geometryRevision=chosen->serial;
  auto scene=borrowHybridAoSoftwareScene(d,chosen->upload,cert,token);
  if(!scene)return std::nullopt;
  scene->historySource=2;
  status_=HybridAoPublicationStatus::Ready;return scene;
 }
 bool canShutdown(uint64_t completed)const{
  if(device_)completed=std::min(completed,device_->gpuCompletedFence());
  for(const auto& s:slots_)if(s.quarantined||s.fence>completed)return false;
  return true;
 }
 // Only after owner has proved real GPU idle, with no pending view/commands.
 void shutdownAfterGpuIdle(){
  for(auto& s:slots_){
   s.upload.shutdownAfterGpuIdle();s.source=s.revision=s.serial=s.bytes=s.fence=0;
   s.nodes=s.triangles=0;s.origin={};s.coordinateError=0;s.quarantined=s.ready=false;
  }
  device_=nullptr;status_=HybridAoPublicationStatus::Idle;
 }
};
}

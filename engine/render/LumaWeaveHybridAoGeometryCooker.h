#pragma once
#include "LumaWeaveHybridAoGeometryRing.h"
#include "GiChunkedGeometry.h"
#include <span>

namespace aiverse::render::hybrid {
// Optional CPU-world producer utility. Positions must be the authoritative
// world-space triangles for this view (including the evaluated deformation,
// not bind pose). Opaque coverage/semantics and numerical certification remain
// with the caller. This does not read GPU-only render buffers.
inline bool appendHybridAoIndexedTriangles(std::vector<SdfTriangle>& out,
 std::span<const SdfVec3> positions,std::span<const uint32_t> indices,uint64_t triangleBudget){
 if(indices.empty()||indices.size()%3||out.size()>triangleBudget||
    indices.size()/3>triangleBudget-out.size()||
    indices.size()/3>out.max_size()-out.size())return false;
 // Validate the entire input before changing the output.
 for(auto i:indices)if(i>=positions.size()||!positions[i].finite()||
    std::max({std::abs(positions[i].x),std::abs(positions[i].y),std::abs(positions[i].z)})>1e9)return false;
 try{out.reserve(out.size()+indices.size()/3);}catch(...){return false;}
 for(size_t i=0;i<indices.size();i+=3)
  out.push_back({positions[indices[i]],positions[indices[i+1]],positions[indices[i+2]]});
 return true;
}

// One CPU cooker per immutable geometry domain. Refit for motion and skin
// deformation when topology is stable; quality-driven rebuild uses the
// existing SdfBvhController. CPU cooking may run on a worker, but this owner
// is single-threaded. Only publish the immutable output on the device thread.
class HybridAoGeometryCooker {
 SdfBvhController controller_;
 std::shared_ptr<const SdfGpuBvhPacket> packet_;
 uint64_t source_{},topology_{},revision_{},packetRevision_{};
 SdfVec3 packetOrigin_{};
public:
 // The same version is immutable. A count/origin mismatch is a contract
 // violation; the provider must advance its geometry revision.
 std::optional<HybridAoGeometrySnapshot> cached(uint64_t source,uint64_t topology,size_t count,
  SdfVec3 origin,const HybridAoSoftwareCertificate& cert,uint64_t packetBudget)const{
  auto check=cert;check.uploadVersion=1;
  if(!packet_||source_!=source||topology_!=topology||revision_!=cert.geometryRevision||
   packetRevision_!=cert.geometryRevision||cert.uploadVersion||!check.valid()||
   count!=packet_->triangles.size()||
   packetOrigin_.x!=origin.x||packetOrigin_.y!=origin.y||packetOrigin_.z!=origin.z)return std::nullopt;
  const uint64_t bytes=uint64_t(packet_->nodes.size())*sizeof(SdfGpuNode)+uint64_t(packet_->triangles.size())*sizeof(SdfGpuTriangle);
  if(bytes>packetBudget||packet_->coordinateError>double(cert.distanceError)||
     packet_->coordinateError>double(cert.boundsPadding))return std::nullopt;
  return HybridAoGeometrySnapshot{packet_,source,cert};
 }
 // Adapter for an existing bounded, immutable world snapshot. A shadow/GI
 // snapshot is NOT automatically a complete AO source; the host certifies it.
 // Never flatten a large streamed world every frame: supply a bounded region
 // that covers all AO ray segments, and update the geometry revision on change.
 std::optional<HybridAoGeometrySnapshot> prepareWorldSnapshot(uint64_t source,uint64_t topology,
  const GiChunkedGeometrySnapshot& world,SdfVec3 origin,
  const HybridAoSoftwareCertificate& cert,uint64_t triangleBudget,uint64_t buildBudget,
  uint64_t packetBudget,bool allowRebuild=true){
  const auto count=world.triangleCount();
  if(!count||count>triangleBudget||count>SIZE_MAX/sizeof(SdfTriangle))return std::nullopt;
  if(packet_&&packetRevision_==cert.geometryRevision)
   return cached(source,topology,count,origin,cert,packetBudget);
  std::vector<SdfTriangle> triangles;
  try{
   triangles.reserve(count);
   world.forEachTriangle([&](const StaticShadowGeometry::Triangle& t,float3){
    triangles.push_back({{t.a.x,t.a.y,t.a.z},{t.b.x,t.b.y,t.b.z},{t.c.x,t.c.y,t.c.z}});
   });
  }catch(...){return std::nullopt;}
  if(triangles.size()!=count)return std::nullopt;
  return prepare(source,topology,triangles,origin,cert,buildBudget,packetBudget,allowRebuild);
 }
 std::optional<HybridAoGeometrySnapshot> prepare(uint64_t source,uint64_t topology,
  const std::vector<SdfTriangle>& worldTriangles,SdfVec3 origin,
  const HybridAoSoftwareCertificate& certificate,uint64_t buildBudget,
  uint64_t packetBudget,bool allowRebuild=true){
  auto check=certificate;check.uploadVersion=1;
  if(!source||!topology||!check.valid()||certificate.uploadVersion||
   !origin.finite()||!buildBudget||!packetBudget||worldTriangles.empty()||
   (source_&&source_!=source)||(revision_&&certificate.geometryRevision<revision_)||
   (revision_==certificate.geometryRevision&&topology_!=topology))return std::nullopt;
  for(double o:{origin.x,origin.y,origin.z})
   if(std::abs(o)>1e6||double(float(o))!=o)return std::nullopt;
  const auto revision=certificate.geometryRevision;
  if(packet_&&packetRevision_==revision)
   return cached(source,topology,worldTriangles.size(),origin,certificate,packetBudget);
  try{
   const auto state=controller_.update(worldTriangles,topology,revision,buildBudget,allowRebuild);
   if(state==SdfBvhUpdate::Rejected)return std::nullopt;
   source_=source;topology_=topology;revision_=revision;
   auto p=controller_.bvh().exportGpu(origin,packetBudget);
   if(!p||p->coordinateError>double(certificate.distanceError)||
      p->coordinateError>double(certificate.boundsPadding))return std::nullopt;
   auto next=std::make_shared<const SdfGpuBvhPacket>(std::move(*p));
   packet_=std::move(next);packetRevision_=revision;packetOrigin_=origin;
   return HybridAoGeometrySnapshot{packet_,source,certificate};
  }catch(...){return std::nullopt;}
 }
};
}

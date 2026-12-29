#pragma once
#include "LumaWeaveHybridAoGeometryRing.h"
#include "GiChunkedGeometry.h"
#include <span>

namespace nemi::render::hybrid {
// Optional CPU-world producer utility. Positions must be the authoritative
// world-space triangles for this view (including the evaluated deformation,
// not bind pose). Opaque coverage/semantics and numerical certification remain
// with the caller. This does not read GPU-only render buffers.
bool appendHybridAoIndexedTriangles(std::vector<SdfTriangle>& out,
 std::span<const SdfVec3> positions,std::span<const uint32_t> indices,uint64_t triangleBudget);

// One CPU cooker per immutable geometry domain. Refit for motion and skin
// deformation when topology is stable; quality-driven rebuild uses the
// existing SdfBvhController. CPU cooking may run on a worker, but this owner
// is single-threaded. Only publish the immutable output on the device thread.
// engine/fledge/ao_sources.fdg
class HybridAoGeometryCooker {
 SdfBvhController controller_;
 std::shared_ptr<const SdfGpuBvhPacket> packet_;
 uint64_t source_{},topology_{},revision_{},packetRevision_{};
 SdfVec3 packetOrigin_{};
public:
 // The same version is immutable. A count/origin mismatch is a contract
 // violation; the provider must advance its geometry revision.
 std::optional<HybridAoGeometrySnapshot> cached(uint64_t source,uint64_t topology,size_t count,
  SdfVec3 origin,const HybridAoSoftwareCertificate& cert,uint64_t packetBudget)const;
 // Adapter for an existing bounded, immutable world snapshot. A shadow/GI
 // snapshot is NOT automatically a complete AO source; the host certifies it.
 // Never flatten a large streamed world every frame: supply a bounded region
 // that covers all AO ray segments, and update the geometry revision on change.
 std::optional<HybridAoGeometrySnapshot> prepareWorldSnapshot(uint64_t source,uint64_t topology,
  const GiChunkedGeometrySnapshot& world,SdfVec3 origin,
  const HybridAoSoftwareCertificate& cert,uint64_t triangleBudget,uint64_t buildBudget,
  uint64_t packetBudget,bool allowRebuild=true);
 std::optional<HybridAoGeometrySnapshot> prepare(uint64_t source,uint64_t topology,
  const std::vector<SdfTriangle>& worldTriangles,SdfVec3 origin,
  const HybridAoSoftwareCertificate& certificate,uint64_t buildBudget,
  uint64_t packetBudget,bool allowRebuild=true);
};
}

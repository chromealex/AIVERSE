#pragma once
#include "LumaWeaveHybridAoSoftwarePublication.h"
#include <array>
#include <memory>

namespace nemi::render::hybrid {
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
 struct Kept;
 std::unique_ptr<Kept> kept_; // engine/fledge/ao_ring.fdg
public:
 HybridAoGeometryRing();
 ~HybridAoGeometryRing();
 HybridAoGeometryRing(const HybridAoGeometryRing&)=delete;
 HybridAoGeometryRing& operator=(const HybridAoGeometryRing&)=delete;
 uint64_t bytes()const;
 HybridAoPublicationStatus status()const;
 void trimCompleted(uint64_t target,uint64_t completed);
 std::optional<HybridAoSoftwareScene> publish(gfx::Device& d,const HybridAoGeometrySnapshot& v,uint64_t token,uint64_t budget);
 bool canShutdown(uint64_t completed)const;
 // Only after owner has proved real GPU idle, with no pending view/commands.
 void shutdownAfterGpuIdle();
};
}

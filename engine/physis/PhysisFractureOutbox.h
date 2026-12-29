// PHYSIS Stage 82 — optional deterministic fracture event outbox.
// Only publishes a persisted host-facing ECS event after NatureStress;
// PHYSIS does not spawn Box3D bodies, mutate TerraWeave vegetation or run VFX.
// A native host consumes and acknowledges the event at its own barrier.
#pragma once
#include "PhysisNatureStress.h"
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::physis {

enum class NatureFractureDelivery : std::uint8_t {
    Empty = 0, Pending = 1, Acknowledged = 2
};

// Attach on interested objects or foliage CLUSTER proxies before they fracture.
// Pending remains across future ticks and native save/load until the host
// acknowledges; Acknowledged survives rollback/save to prevent repeat delivery
// on the same authoritative timeline.
struct NatureFractureOutboxComponent {
    std::uint64_t eventKey = 0;
    std::uint64_t climateTick = 0;
    Vec3 aerodynamicForceN{};
    Real bendingMomentNm{};
    Real accumulatedDamage{};
    NatureFractureDelivery delivery = NatureFractureDelivery::Empty;
};

inline void io(Archive& a, NatureFractureOutboxComponent& v) {
    a(v.eventKey, v.climateTick, v.aerodynamicForceN,
      v.bendingMomentNm, v.accumulatedDamage, v.delivery);
}

// Stable, source-entity generation-safe identity. This is a deterministic
// internal event marker, not a cryptographic ID or a network authentication
// token; consumer deduplication should use (Entity, climateTick, eventKey).
std::uint64_t natureFractureEventKey(Entity entity, std::uint64_t climateTick);

// Read: stress output + PHYSIS authoritative climate clock.
// Write: outbox ONLY. No structural ECS changes or host side effects.
// Call after physis.nature_stress (the installer schedules this).
void advanceNatureFractureOutbox(World& world);

struct NatureFractureEvent {
    Entity entity = kNullEntity;
    std::uint64_t eventKey = 0;
    std::uint64_t climateTick = 0;
    Vec3 aerodynamicForceN{};
    Real bendingMomentNm{};
    Real accumulatedDamage{};
};

// Stable ordering regardless of ECS pool insertion order or thread lanes.
// Read-only collection: the host may map entity -> TerraWeave AnchoredPlantId
// and process pending events at its own authoritative gameplay/physics barrier.
// Do NOT include TerraWeave or Box3D in this PHYSIS core header.
std::vector<NatureFractureEvent> pendingNatureFractures(const World& world);

// Call ONLY after the host has durably staged/applied its authoritative
// reaction and deduplication state. Wrong/stale/duplicate acknowledgements
// are rejected, and failed reactions leave Pending intact for retry.
// Native Box3D pose itself is float/server-authoritative and must be
// reconciled by the host if rewound to a previous ECS snapshot.
bool acknowledgeNatureFracture(World& world, Entity entity, std::uint64_t eventKey, std::uint64_t climateTick);

// Call only after a trusted host has durably repaired/replanted the object,
// reconciled its external physical/vegetation state, and cleared the PHYSIS
// stress latch (fractured=false, newlyFractured=false, damage=0).
// This is an explicit lifecycle transition, never an automatic weather pass.
// The acknowledged event key/tick remain as a persistent tombstone to prevent
// duplicate emission if repair and a new fracture happen in the same tick.
// A new fracture in a LATER tick gets a new identity, and old acknowledgements
// can never acknowledge it.
bool rearmNatureFractureAfterRepair(World& world, Entity entity, std::uint64_t acknowledgedKey, std::uint64_t acknowledgedTick);

} // namespace nemi::physis

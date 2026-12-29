// PHYSIS Stage 79: generic structural exposure to nature.
// Reuses the canonical PHYSIS aerodynamic ForceOutput and NatureContact,
// never resimulates wind, integrates rigid bodies or modifies terrain/foliage.
// A host/Box3D/TerraWeave adapter consumes the fracture transition at its
// authoritative barrier; visual-only instances may share one cluster proxy.
#pragma once
#include "PhysisNatureSampling.h"
#include "PhysisForces.h"
#include <cstdint>

namespace nemi::physis {

// Optional authored per-entity (or per-foliage-cluster) material properties.
// Force limit is shear/uplift Newtons; bending limit is Newton-metres.
// Rate coefficients apply per committed PHYSIS climate tick, not per second.
struct NatureStressReceiverComponent {
    Real leverArmMeters = Real::fromInt(1);
    Real forceLimitN = Real::fromInt(1000);
    Real bendingLimitNm = Real::fromInt(2000);
    Real fatigueRate = Real::fromRatio(1, 64);
    Real recoveryRate = Real::fromRatio(1, 512);
    Real fireDamageRate = Real::fromRatio(1, 128);
    Real quakeDamageRate = Real::fromRatio(1, 128);
    Real catastrophicLoadRatio = Real::fromInt(4);
    bool enabled = true;
};

// Cumulative damage is authoritative ECS output with rollback/persistence.
// Consumers must act only on newlyFractured once, never directly from FX.
// A true fracture is latched until a gameplay repair/replacement explicitly
// changes this component; PHYSIS itself does not spawn falling rigid bodies.
struct NatureStressOutputComponent {
    Vec3 aerodynamicForceN{};
    Real windLoadN{};
    Real bendingMomentNm{};
    Real normalizedLoad{};
    Real accumulatedDamage{}; // 0..1
    std::uint64_t sampledClimateTick = 0;
    bool fractured = false;
    bool newlyFractured = false;
    bool valid = false;
};

inline void io(Archive& archive, NatureStressReceiverComponent& v) {
    archive(v.leverArmMeters, v.forceLimitN, v.bendingLimitNm,
            v.fatigueRate, v.recoveryRate, v.fireDamageRate,
            v.quakeDamageRate, v.catastrophicLoadRatio, v.enabled);
}
inline void io(Archive& archive, NatureStressOutputComponent& v) {
    archive(v.aerodynamicForceN, v.windLoadN, v.bendingMomentNm,
            v.normalizedLoad, v.accumulatedDamage, v.sampledClimateTick,
            v.fractured, v.newlyFractured, v.valid);
}

bool validNatureStressReceiver(const NatureStressReceiverComponent& v);

// Read: ForceReceiver/ForceOutput, NatureProbe/NatureContact and immutable
// climate State. Write: NatureStressOutput only. No movement, no geometry,
// no fluids, no Box3D stepping and no game-specific ownership.
// Per-entity update is idempotent within the same committed climate tick.
void advanceNatureStress(World& world);

} // namespace nemi::physis

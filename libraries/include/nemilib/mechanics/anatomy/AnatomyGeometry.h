#pragma once
// anatomy-damage: which zones a shot or a blast reaches (engine/fledge/anatomy_hits.fdg).
// Supports raycasts with through-penetration, radial blasts / shotgun cones, and
// cut-plane alignment against each zone's bone axis. Detached/gibbed zones are skipped.

#include "AnatomyBuilder.h"

namespace nemi::lib::mechanics {

class AnatomyHitResolver final {
public:
    // Returns |dot(normalize(direction), normalize(boneAxis))| scaled to 0..1000.
    // 0 means strictly perpendicular (ideal cross-cut); 1000 means parallel glancing hit.
    static int32_t evaluateCutAlignmentMilli(Vec3 direction, Vec3 boneAxis) noexcept { return anatomyCutAlignment(direction, boneAxis); }

    // Resolves ordered ray intersections against all alive zones with local CombatShape.
    // Supports through-penetration (e.g. sniper round passing through forearm into chest).
    // Optional `zoneBoxBases` overrides yaw-only Box orientation per zoneId with a full 3D basis.
    static std::optional<std::vector<AnatomyHitInput>> resolveRayHits(
        const AnatomyProfileDef& profile, const AnatomyBodyState& state, const CombatPose& bodyPose, Vec3 rayOrigin, Vec3 rayEnd,
        AnatomyDamageType damageType, int32_t basePower, uint32_t maxPenetrations = 2, int32_t energyLossPerZoneMilli = 350,
        int32_t impulseScaleMilli = 1000, const AnatomyBoxBases* zoneBoxBases = nullptr) {
        return anatomyRayHits(profile, state, bodyPose, rayOrigin, rayEnd, damageType, basePower, maxPenetrations, energyLossPerZoneMilli,
                              impulseScaleMilli, zoneBoxBases);
    }

    // Resolves radial blast / close-range explosive damage across all alive zones in range.
    static std::optional<std::vector<AnatomyHitInput>> resolveBlastHits(
        const AnatomyProfileDef& profile, const AnatomyBodyState& state, const CombatPose& bodyPose, Vec3 blastCenter, Real radius,
        AnatomyDamageType damageType, int32_t maxPower, int32_t maxImpulseScaleMilli = 1500, const AnatomyBoxBases* zoneBoxBases = nullptr) {
        return anatomyBlastHits(profile, state, bodyPose, blastCenter, radius, damageType, maxPower, maxImpulseScaleMilli, zoneBoxBases);
    }
};

class AnatomyWoundHelper final {
public:
    static Vec3 localShapeCenter(const AnatomyZoneDef& zoneDef) noexcept {
        if (!zoneDef.hasLocalShape) return {};
        const auto& s = zoneDef.localShape;
        return s.kind == ShapeKind::Capsule ? (s.a + s.b) * Real::fromRatio(1, 2) : s.a;
    }
};

} // namespace nemi::lib::mechanics

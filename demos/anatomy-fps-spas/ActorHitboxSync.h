#pragma once
// Single-source-of-truth per-frame cached animated hitbox sync across heterogeneous
// Schism archetypes (Humanoid VIVID, Combat Mech, 6/8-Legged Spider, Destructible Props).
// Eliminates per-pellet/per-draw AnatomyProfileDef deep copies, supports live bone-pair
// IK capsules, and supplies 6-DOF AnatomyOrientedBoxBasis for tilted/toppled/wall boxes.
// Quantizes presentation float transforms -> mm Q47.16 Fixed strictly at the sim boundary.

#include "Called.h"
#include "engine/render/Animation.h"
#include "engine/render/Renderer3D.h"
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct ZoneHitboxBinding {
    int64_t zoneId = 0;
    int anchorNode = -1;
    int endNode = -1;            // >= 0: bind Capsule endpoints directly to (anchorNode, endNode)
    float extraCapsuleRadius = 0.0f;
};

class ActorHitboxSync final {
public:
    static Vec3 toFixedMillimeters(render::float3 v) noexcept {
        return {
            toFixedMilliScalar(v.x),
            toFixedMilliScalar(v.y),
            toFixedMilliScalar(v.z)
        };
    }

    static render::float3 fromFixedVec(Vec3 v) noexcept {
        return {
            static_cast<float>(v.x.toDouble()),
            static_cast<float>(v.y.toDouble()),
            static_cast<float>(v.z.toDouble())
        };
    }

    // Configures cached bindings once at actor init (or model reload). Zero per-frame map allocs.
    void bind(const lib::mechanics::AnatomyProfileDef& baseProfile,
              const render::Model& model,
              const std::map<int64_t, int>& zoneToAnchorNode,
              const std::vector<ZoneHitboxBinding>& overrides = {}) {
        baseProfile_ = baseProfile;
        posedProfile_ = baseProfile;
        zoneBoxBases_.clear();
        bindings_.clear();
        synced_ = false;

        std::map<int64_t, ZoneHitboxBinding> byZone;
        for (const auto& [zid, anchor] : zoneToAnchorNode) {
            byZone[zid] = {zid, anchor, -1, 0.0f};
        }
        for (const auto& ov : overrides) {
            if (ov.zoneId > 0) byZone[ov.zoneId] = ov;
        }

        for (const auto& [zid, def] : baseProfile_.zones) {
            if (!def.hasLocalShape) continue;
            CachedZoneEntry entry;
            entry.zoneId = zid;
            entry.baseShape = def.localShape;
            if (const auto bIt = byZone.find(zid); bIt != byZone.end()) {
                entry.anchorNode = bIt->second.anchorNode;
                entry.endNode = bIt->second.endNode;
                entry.extraCapsuleRadius = bIt->second.extraCapsuleRadius;
            }
            if (entry.anchorNode >= 0 &&
                static_cast<std::size_t>(entry.anchorNode) < model.bindWorld.size()) {
                entry.bindWorldInv = model.bindWorld[static_cast<std::size_t>(entry.anchorNode)].inverse();
                entry.hasBindInv = true;
            }
            if (def.localShape.kind == lib::mechanics::ShapeKind::Box) {
                lib::mechanics::AnatomyOrientedBoxBasis basis{};
                basis.enabled = true;
                zoneBoxBases_[zid] = basis;
            }
            bindings_.push_back(entry);
        }
    }

    // Refreshes damageConfig / zone metadata if realism preset toggles without redoing node setup.
    void updateBaseProfile(const lib::mechanics::AnatomyProfileDef& baseProfile,
                           const render::Model& model,
                           const std::map<int64_t, int>& zoneToAnchorNode,
                           const std::vector<ZoneHitboxBinding>& overrides = {}) {
        bind(baseProfile, model, zoneToAnchorNode, overrides);
    }

    // Updates cached posed shapes & 6-DOF box bases ONCE per frame from live nodeWorld_.
    void syncFromLivePose(const render::mat4& modelToBody,
                          const std::vector<render::mat4>& liveNodeWorld) {
        if (bindings_.empty() || liveNodeWorld.empty()) {
            return;
        }
        const render::mat4 bodyToModel = modelToBody.inverse();

        for (const auto& entry : bindings_) {
            auto zIt = posedProfile_.zones.find(entry.zoneId);
            if (zIt == posedProfile_.zones.end() || !zIt->second.hasLocalShape) {
                continue;
            }
            lib::mechanics::CombatShape& dst = zIt->second.localShape;
            dst = entry.baseShape;

            if (syncBonePairCapsule(entry, modelToBody, liveNodeWorld, dst)) {
                continue;
            }
            syncRigidZoneShape(entry, modelToBody, bodyToModel, liveNodeWorld, dst);
        }
        synced_ = true;
    }

    // Raycast against cached posed hitboxes with full 6-DOF OBB basis support.
    std::optional<std::vector<lib::mechanics::AnatomyHitInput>> resolveRayHits(
        const lib::mechanics::AnatomyBodyState& state,
        const render::mat4& inverseBodyFrame,
        render::float3 worldOrigin,
        render::float3 worldEnd,
        lib::mechanics::AnatomyDamageType damageType,
        int32_t basePower,
        uint32_t maxPenetrations = 1u,
        int32_t energyLossPerZoneMilli = 300,
        int32_t impulseScaleMilli = 1000) const {
        using namespace lib::mechanics;
        const CombatPose identityPose{{Fixed{}, Fixed{}, Fixed{}}, Fixed{}};
        return AnatomyHitResolver::resolveRayHits(
            posedProfile_, state, identityPose,
            toFixedMillimeters(inverseBodyFrame.transformPoint(worldOrigin)),
            toFixedMillimeters(inverseBodyFrame.transformPoint(worldEnd)),
            damageType, basePower, maxPenetrations, energyLossPerZoneMilli, impulseScaleMilli,
            zoneBoxBases_.empty() ? nullptr : &zoneBoxBases_);
    }

    // Radial blast against cached posed hitboxes with full 6-DOF OBB basis support.
    std::optional<std::vector<lib::mechanics::AnatomyHitInput>> resolveBlastHits(
        const lib::mechanics::AnatomyBodyState& state,
        const render::mat4& inverseBodyFrame,
        render::float3 blastWorldCenter,
        Fixed radius,
        lib::mechanics::AnatomyDamageType damageType,
        int32_t maxPower,
        int32_t maxImpulseScaleMilli = 1500) const {
        using namespace lib::mechanics;
        const CombatPose identityPose{{Fixed{}, Fixed{}, Fixed{}}, Fixed{}};
        return AnatomyHitResolver::resolveBlastHits(
            posedProfile_, state, identityPose,
            toFixedMillimeters(inverseBodyFrame.transformPoint(blastWorldCenter)),
            radius, damageType, maxPower, maxImpulseScaleMilli,
            zoneBoxBases_.empty() ? nullptr : &zoneBoxBases_);
    }

    render::float3 zoneCenterWorld(int64_t zoneId,
                                   const render::mat4& bodyWorld,
                                   render::float3 fallbackLocal = {0.0f, 1.2f, 0.0f}) const noexcept {
        const auto it = posedProfile_.zones.find(zoneId);
        if (it == posedProfile_.zones.end() || !it->second.hasLocalShape) {
            return bodyWorld.transformPoint(fallbackLocal);
        }
        const auto& s = it->second.localShape;
        render::float3 localCenter = fromFixedVec(s.a);
        if (s.kind == lib::mechanics::ShapeKind::Capsule) {
            localCenter = (localCenter + fromFixedVec(s.b)) * 0.5f;
        }
        return bodyWorld.transformPoint(localCenter);
    }

    // Draws true 6-DOF oriented boxes, properly aligned capsules, and spheres from cached shapes.
    void drawDebugHitboxes(render::Renderer3D& renderer,
                           const lib::mechanics::AnatomyBodyState& state,
                           const render::mat4& bodyWorld) const {
        for (const auto& [zoneId, def] : posedProfile_.zones) {
            if (!def.hasLocalShape) continue;
            const auto stIt = state.zones.find(zoneId);
            if (stIt == state.zones.end() || !stIt->second.isAlive()) continue;
            drawZoneShape(renderer, bodyWorld, zoneId, def.localShape, zoneDebugColor(stIt->second));
        }
    }

    const lib::mechanics::AnatomyProfileDef& posedProfile() const noexcept { return posedProfile_; }
    const std::map<int64_t, lib::mechanics::AnatomyOrientedBoxBasis>& boxBases() const noexcept { return zoneBoxBases_; }
    bool synced() const noexcept { return synced_; }

private:
    static constexpr double kMilliScale = 1000.0;
    static constexpr int64_t kMilliDenom = 1000;
    static constexpr float kTwoPi = 6.28318530718f;

    struct CachedZoneEntry {
        int64_t zoneId = 0;
        int anchorNode = -1;
        int endNode = -1;
        float extraCapsuleRadius = 0.0f;
        bool hasBindInv = false;
        render::mat4 bindWorldInv = render::mat4::identity();
        lib::mechanics::CombatShape baseShape{};
    };

    static Fixed toFixedMilliScalar(float v) noexcept {
        return Fixed::fromRatio(static_cast<int64_t>(std::llround(static_cast<double>(v) * kMilliScale)), kMilliDenom);
    }

    static bool syncBonePairCapsule(const CachedZoneEntry& entry,
                                    const render::mat4& modelToBody,
                                    const std::vector<render::mat4>& liveNodeWorld,
                                    lib::mechanics::CombatShape& dst) noexcept {
        if (dst.kind != lib::mechanics::ShapeKind::Capsule ||
            entry.anchorNode < 0 || entry.endNode < 0 ||
            static_cast<std::size_t>(entry.anchorNode) >= liveNodeWorld.size() ||
            static_cast<std::size_t>(entry.endNode) >= liveNodeWorld.size()) {
            return false;
        }
        const render::mat4 mA = modelToBody * liveNodeWorld[static_cast<std::size_t>(entry.anchorNode)];
        const render::mat4 mB = modelToBody * liveNodeWorld[static_cast<std::size_t>(entry.endNode)];
        dst.a = toFixedMillimeters({mA.m[12], mA.m[13], mA.m[14]});
        dst.b = toFixedMillimeters({mB.m[12], mB.m[13], mB.m[14]});
        if (entry.extraCapsuleRadius > 0.0f) {
            const float baseR = static_cast<float>(entry.baseShape.radius.toDouble());
            dst.radius = toFixedMilliScalar(baseR + entry.extraCapsuleRadius);
        }
        return true;
    }

    void syncRigidZoneShape(const CachedZoneEntry& entry,
                            const render::mat4& modelToBody,
                            const render::mat4& bodyToModel,
                            const std::vector<render::mat4>& liveNodeWorld,
                            lib::mechanics::CombatShape& dst) {
        if (!entry.hasBindInv || entry.anchorNode < 0 ||
            static_cast<std::size_t>(entry.anchorNode) >= liveNodeWorld.size()) {
            return;
        }
        const render::mat4 deltaBody =
            modelToBody * liveNodeWorld[static_cast<std::size_t>(entry.anchorNode)] *
            entry.bindWorldInv * bodyToModel;

        dst.a = toFixedMillimeters(deltaBody.transformPoint(fromFixedVec(entry.baseShape.a)));
        if (dst.kind == lib::mechanics::ShapeKind::Capsule) {
            dst.b = toFixedMillimeters(deltaBody.transformPoint(fromFixedVec(entry.baseShape.b)));
        } else if (dst.kind == lib::mechanics::ShapeKind::Box) {
            updateOrientedBoxBasis(entry, deltaBody, dst);
        }
    }

    void updateOrientedBoxBasis(const CachedZoneEntry& entry,
                                const render::mat4& deltaBody,
                                lib::mechanics::CombatShape& dst) {
        using namespace render;
        const float yawRad = static_cast<float>(entry.baseShape.yaw.toDouble()) * kTwoPi;
        const float cy = std::cos(yawRad);
        const float sy = std::sin(yawRad);

        float3 sides[] = {deltaBody.transformDir({cy, 0.0f, -sy}), deltaBody.transformDir({0.0f, 1.0f, 0.0f}),
                          deltaBody.transformDir({sy, 0.0f, cy})};
        const fl_arr_f32 made = nemi_anatomy_square(called::row(sides, 3));
        if (made.len == 0) return;

        lib::mechanics::AnatomyOrientedBoxBasis basis;
        basis.right   = toFixedMillimeters(called::vec(made.ptr));
        basis.up      = toFixedMillimeters(called::vec(made.ptr + 3));
        basis.forward = toFixedMillimeters(called::vec(made.ptr + 6));
        basis.enabled = true;
        zoneBoxBases_[entry.zoneId] = basis;
        if (made.ptr[9] <= 1.0f) dst.yaw = lib::mechanics::wrapTurns(toFixedMilliScalar(made.ptr[9]));
    }

    static uint32_t zoneDebugColor(const lib::mechanics::AnatomyZoneState& zs) noexcept {
        if (zs.fractured) return render::rgba(255, 80, 50, 235);
        if (zs.exposedLayerIndex > 0) return render::rgba(255, 200, 50, 230);
        return render::rgba(70, 235, 110, 220);
    }

    void drawZoneShape(render::Renderer3D& renderer,
                       const render::mat4& bodyWorld,
                       int64_t zoneId,
                       const lib::mechanics::CombatShape& s,
                       uint32_t col) const {
        using namespace render;
        const float3 a = fromFixedVec(s.a);
        const float r = static_cast<float>(s.radius.toDouble());
        if (s.kind == lib::mechanics::ShapeKind::Sphere) {
            called::drawLines(renderer, bodyWorld, nemi_anatomy_ball(a.x, a.y, a.z, r), col);
        } else if (s.kind == lib::mechanics::ShapeKind::Capsule) {
            const float3 b = fromFixedVec(s.b);
            called::drawLines(renderer, bodyWorld, nemi_anatomy_rod(a.x, a.y, a.z, b.x, b.y, b.z, r), col);
        } else {
            float3 x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1};
            if (const auto it = zoneBoxBases_.find(zoneId); it != zoneBoxBases_.end() && it->second.enabled) {
                x = normalize(fromFixedVec(it->second.right));
                y = normalize(fromFixedVec(it->second.up));
                z = normalize(fromFixedVec(it->second.forward));
            }
            const float3 half = fromFixedVec(s.half);
            called::drawBox(renderer, bodyWorld, a, x * half.x, y * half.y, z * half.z, col);
        }
    }

    lib::mechanics::AnatomyProfileDef baseProfile_;
    lib::mechanics::AnatomyProfileDef posedProfile_;
    std::map<int64_t, lib::mechanics::AnatomyOrientedBoxBasis> zoneBoxBases_;
    std::vector<CachedZoneEntry> bindings_;
    bool synced_ = false;
};

} // namespace nemi::demo::anatomy_fps

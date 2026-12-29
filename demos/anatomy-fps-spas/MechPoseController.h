#pragma once
// Combat Mech hydraulic stance, asymmetric limp, heavy armor recoil, detached armored part
// Box3D spawning, and groaning hydraulic Box3D topple handover for combat_mech.json.
// Reuses native solveTwoBoneIK (when articulated knee/foot nodes exist) and ArticulatedRagdoll.

#include "ArticulatedRagdoll.h"
#include "JointMoves.h"
#include "engine/render/Animation.h"
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace nemi::demo::anatomy_fps {

enum class MechFallState : uint8_t {
    Operational     = 0,
    TopplingPhysics = 1,
    Wrecked         = 2
};

struct MechDetachedPartBody {
    int64_t zoneId = 0;
    uint32_t shardId = 0;
};

class MechPoseController final {
public:
    void init(const render::Model& model, const lib::mechanics::AnatomyProfileDef& profile) {
        rig_.bind(model, "machine");
        ragdollSpecs_ = RagdollArchetypeSpecs::buildCombatMech(model, profile);
        reset();
    }

    void reset() {
        ragdoll_.deactivate();
        fallState_ = MechFallState::Operational;
        dead_ = lostLeftStrut_ = lostRightStrut_ = lostCannonL_ = lostPodR_ = false;
        strideTime_ = animTime_ = limpFactor_ = recoilTimer_ = 0.0f;
        balanceShiftX_ = 1.0f;
        impactZoneId_ = 0;
        impactLocalDir_ = {0.0f, 0.0f, -1.0f};
        locomotionMilli_ = 1000;
    }

    // Consumes AnatomyStepResult to update hydraulic limp/recoil, spawn heavy Box3D detached
    // armored limbs, and initiate heavy Box3D topple upon leg sever or reactor destruction.
    void applyAnatomyOutcome(const lib::mechanics::AnatomyProfileDef& profile,
                             const lib::mechanics::AnatomyBodyState& anatomy,
                             const lib::mechanics::AnatomyStepResult& result,
                             SchismPhysicsWorld* physWorld,
                             const render::Model& model,
                             const render::mat4& bodyWorld,
                             const render::mat4& modelWorld,
                             const std::vector<render::mat4>& liveNodeWorld,
                             std::vector<MechDetachedPartBody>* outDetachedBodies = nullptr) {
        updateSupportAndImpactState(anatomy, result);

        const render::float3 worldImpactDir = render::normalize(bodyWorld.transformDir(impactLocalDir_));
        const float impulseMag = std::clamp(
            static_cast<float>(result.capabilities.support.lastImpactImpulseMilli) * kImpactImpulseScale,
            kMinImpactImpulse, kMaxImpactImpulse);
        const render::float3 worldImpulse = worldImpactDir * impulseMag + render::float3{0.0f, kImpulseLift, 0.0f};

        if (physWorld != nullptr) {
            spawnDetachedMechShards(profile, result, *physWorld, bodyWorld, modelWorld,
                                    liveNodeWorld, worldImpactDir, outDetachedBodies);
        }
        for (int64_t hiddenId : result.hiddenZoneIds) {
            (void)ragdoll_.detachZone(hiddenId);
        }
        triggerToppleIfNeeded(anatomy, result, physWorld, model, bodyWorld,
                              modelWorld, liveNodeWorld, worldImpulse);
    }

    // Evaluates hydraulic stance/limp/recoil or Box3D topple readback into `pose`.
    void evaluatePose(float dt,
                      const render::Model& model,
                      const render::mat4& modelWorld,
                      float moveSpeedRatio,
                      render::Pose& pose) {
        animTime_ += dt;
        recoilTimer_ = std::max(0.0f, recoilTimer_ - dt);

        if (fallState_ == MechFallState::TopplingPhysics && ragdoll_.active()) {
            ragdoll_.updateHydraulicDecay(dt);
            ragdoll_.syncToPose(dt, model, modelWorld, pose);
            return;
        }

        const float move = std::clamp(moveSpeedRatio, 0.0f, 1.0f);
        strideTime_ += nemi_anatomy_stride(dt, limpFactor_, move);
        const int lost = int(lostLeftStrut_) | int(lostRightStrut_) << 1 | int(lostCannonL_) << 2 | int(lostPodR_) << 3;
        JointMoves::apply(model, rig_, nemi_anatomy_machine(strideTime_, move, limpFactor_, balanceShiftX_, animTime_, recoilTimer_,
            int(impactZoneId_), impactLocalDir_.x, impactLocalDir_.z, lost), pose);
    }

    float speedMultiplier() const noexcept {
        if (fallState_ != MechFallState::Operational || dead_) {
            return 0.0f;
        }
        return nemi_anatomy_ease(1, static_cast<float>(locomotionMilli_) * 0.001f, limpFactor_);
    }

    MechFallState fallState() const noexcept { return fallState_; }
    bool isToppling() const noexcept { return fallState_ != MechFallState::Operational; }
    bool isRagdollActive() const noexcept { return ragdoll_.active(); }
    ArticulatedRagdoll& ragdoll() noexcept { return ragdoll_; }
    const ArticulatedRagdoll& ragdoll() const noexcept { return ragdoll_; }

private:
    static constexpr int64_t kZoneCannonL    = 3;
    static constexpr int64_t kZoneMissileR   = 4;
    static constexpr int64_t kZoneStrutLegL  = 5;
    static constexpr int64_t kZoneStrutLegR  = 6;
    static constexpr float kStaggerRecoilSec = 0.22f;
    static constexpr float kLightRecoilSec   = 0.14f;
    static constexpr float kImpactImpulseScale = 0.22f;
    static constexpr float kMinImpactImpulse   = 45.0f;
    static constexpr float kMaxImpactImpulse   = 380.0f;
    static constexpr float kImpulseLift        = 22.0f;
    static constexpr float kTopplePitchTorque  = 320.0f;
    static constexpr float kToppleRollTorque   = 680.0f;
    static constexpr float kToppleImpulseMult  = 2.4f;

    void updateSupportAndImpactState(const lib::mechanics::AnatomyBodyState& anatomy,
                                     const lib::mechanics::AnatomyStepResult& result) noexcept {
        if (result.capabilities.slotsMilli.contains(1)) {
            locomotionMilli_ = result.capabilities.slotsMilli.at(1);
        }
        const auto& sup = result.capabilities.support;
        limpFactor_ = std::clamp(static_cast<float>(sup.limpFactorMilli) * 0.001f, 0.0f, 1.0f);
        if (std::abs(sup.balanceShiftMilli.x.toDouble()) > 10.0) {
            balanceShiftX_ = (sup.balanceShiftMilli.x.toDouble() >= 0.0) ? 1.0f : -1.0f;
        }
        if (sup.lastImpactZoneId > 0) {
            impactZoneId_ = sup.lastImpactZoneId;
            const render::float3 rawDir{static_cast<float>(sup.lastImpactDirection.x.toDouble()),
                                        static_cast<float>(sup.lastImpactDirection.y.toDouble()),
                                        static_cast<float>(sup.lastImpactDirection.z.toDouble())};
            impactLocalDir_ = (render::length(rawDir) > 1e-4f) ? render::normalize(rawDir)
                                                               : render::float3{0.0f, 0.0f, -1.0f};
        }
        if (!result.surfaceCues.empty() || !result.fractures.empty() || !result.severedFragments.empty()) {
            recoilTimer_ = std::max(recoilTimer_, result.capabilities.staggered ? kStaggerRecoilSec : kLightRecoilSec);
        }

        auto zoneDead = [&](int64_t zid) noexcept -> bool {
            const auto it = anatomy.zones.find(zid);
            return it != anatomy.zones.end() && !it->second.isAlive();
        };
        lostCannonL_    = zoneDead(kZoneCannonL);
        lostPodR_       = zoneDead(kZoneMissileR);
        lostLeftStrut_  = zoneDead(kZoneStrutLegL);
        lostRightStrut_ = zoneDead(kZoneStrutLegR);

        if (result.fatal || anatomy.dead) {
            dead_ = true;
            ragdoll_.setAliveMuscleTone(false);
        }
    }

    void spawnDetachedMechShards(const lib::mechanics::AnatomyProfileDef& profile,
                                 const lib::mechanics::AnatomyStepResult& result,
                                 SchismPhysicsWorld& physWorld,
                                 const render::mat4& bodyWorld,
                                 const render::mat4& modelWorld,
                                 const std::vector<render::mat4>& liveNodeWorld,
                                 render::float3 worldImpactDir,
                                 std::vector<MechDetachedPartBody>* outDetachedBodies) const {
        using namespace render;
        for (const auto& frag : result.severedFragments) {
            const float massKg = std::clamp(static_cast<float>(frag.totalMassMilli) * 0.001f, 12.0f, 600.0f);
            float3 velW = bodyWorld.transformDir({
                static_cast<float>(frag.linearImpulse.x.toDouble()),
                static_cast<float>(frag.linearImpulse.y.toDouble()),
                static_cast<float>(frag.linearImpulse.z.toDouble())
            });
            const float spd = length(velW);
            if (spd > 6.5f) velW = velW * (6.5f / spd);
            else if (spd < 1.2f) velW = worldImpactDir * 2.2f;
            velW.y = std::clamp(velW.y + 1.1f, 0.4f, 3.5f);

            DynamicShardDesc sd;
            sd.material = SchismPhysicsMaterial::Metal;
            sd.massOverrideKg = massKg;
            sd.linearVelocity = velW;
            sd.angularVelocity = {1.8f * balanceShiftX_, 2.4f, -1.6f};
            sd.halfExtents = halfExtentsForZone(profile, frag.rootZoneId);
            sd.userTag = static_cast<uint32_t>(frag.rootZoneId);

            const int nodeIdx = frag.rootZoneId >= 1 && frag.rootZoneId <= 6 ? rig_[frag.rootZoneId] : -1; // the joints 1 to 6 are the zones
            if (nodeIdx >= 0 && static_cast<std::size_t>(nodeIdx) < liveNodeWorld.size()) {
                const mat4 nw = modelWorld * liveNodeWorld[static_cast<std::size_t>(nodeIdx)];
                sd.position = {nw.m[12], nw.m[13], nw.m[14]};
                sd.rotation = qnormalize(rotationOf(nw));
            } else {
                sd.position = bodyWorld.transformPoint({
                    static_cast<float>(frag.localOrigin.x.toDouble()),
                    static_cast<float>(frag.localOrigin.y.toDouble()),
                    static_cast<float>(frag.localOrigin.z.toDouble())
                });
            }

            const uint32_t shardId = physWorld.spawnDynamicShard(sd);
            if (shardId != 0u && outDetachedBodies != nullptr) {
                outDetachedBodies->push_back({frag.rootZoneId, shardId});
            }
        }
    }

    void triggerToppleIfNeeded(const lib::mechanics::AnatomyBodyState& anatomy,
                               const lib::mechanics::AnatomyStepResult& result,
                               SchismPhysicsWorld* physWorld,
                               const render::Model& model,
                               const render::mat4& bodyWorld,
                               const render::mat4& modelWorld,
                               const std::vector<render::mat4>& liveNodeWorld,
                               render::float3 worldImpulse) {
        if (ragdoll_.active()) {
            ragdoll_.applyImpactImpulse(impactZoneId_, worldImpulse);
            return;
        }
        const bool needsTopple =
            dead_ || lostLeftStrut_ || lostRightStrut_ ||
            result.capabilities.support.collapseReason != lib::mechanics::AnatomyCollapseReason::None;
        if (!needsTopple || fallState_ != MechFallState::Operational) {
            return;
        }

        if (physWorld != nullptr && !ragdollSpecs_.empty()) {
            const float side = lostLeftStrut_ ? 1.0f : (lostRightStrut_ ? -1.0f : balanceShiftX_);
            const render::float3 toppleTorqueWorld = bodyWorld.transformDir(
                {impactLocalDir_.z * kTopplePitchTorque, 0.0f, -side * kToppleRollTorque});
            const render::float3 initVel = bodyWorld.transformDir(
                {side * 0.45f, -0.35f, impactLocalDir_.z * 0.45f});
            if (ragdoll_.activate(*physWorld, model, ragdollSpecs_, anatomy, modelWorld,
                                  liveNodeWorld, !dead_, initVel, impactZoneId_,
                                  worldImpulse * kToppleImpulseMult, toppleTorqueWorld)) {
                fallState_ = MechFallState::TopplingPhysics;
                return;
            }
        }
        fallState_ = MechFallState::Wrecked;
    }

    static render::float3 halfExtentsForZone(const lib::mechanics::AnatomyProfileDef& profile,
                                             int64_t zoneId) noexcept {
        const auto it = profile.zones.find(zoneId);
        if (it == profile.zones.end() || !it->second.hasLocalShape) {
            return {0.25f, 0.25f, 0.25f};
        }
        const auto& s = it->second.localShape;
        if (s.kind == lib::mechanics::ShapeKind::Box) {
            return {static_cast<float>(s.half.x.toDouble()),
                    static_cast<float>(s.half.y.toDouble()),
                    static_cast<float>(s.half.z.toDouble())};
        }
        const float r = std::max(0.08f, static_cast<float>(s.radius.toDouble()));
        if (s.kind == lib::mechanics::ShapeKind::Capsule) {
            const float dx = static_cast<float>((s.b.x - s.a.x).toDouble());
            const float dy = static_cast<float>((s.b.y - s.a.y).toDouble());
            const float dz = static_cast<float>((s.b.z - s.a.z).toDouble());
            return {r, std::max(r, 0.5f * std::sqrt(dx * dx + dy * dy + dz * dz)), r};
        }
        return {r, r, r};
    }

    JointRig rig_;
    std::vector<RagdollPartSpec> ragdollSpecs_;
    ArticulatedRagdoll ragdoll_;
    MechFallState fallState_ = MechFallState::Operational;
    bool dead_ = false;
    bool lostLeftStrut_ = false;
    bool lostRightStrut_ = false;
    bool lostCannonL_ = false;
    bool lostPodR_ = false;
    float strideTime_ = 0.0f;
    float animTime_ = 0.0f;
    float limpFactor_ = 0.0f;
    float balanceShiftX_ = 1.0f;
    float recoilTimer_ = 0.0f;
    int64_t impactZoneId_ = 0;
    render::float3 impactLocalDir_{0.0f, 0.0f, -1.0f};
    int32_t locomotionMilli_ = 1000;
};

} // namespace nemi::demo::anatomy_fps

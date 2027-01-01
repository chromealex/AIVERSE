#pragma once
// Decomposed SRP anatomy-step outcome processor for VIVID Humanoids:
// handles capability/limp state, armor-vest breach guards, wound cutouts + rear exit splatters,
// IK/Box3D ragdoll handover triggers, stump caps, detached limbs/gibs, and surface hit cues.

#include "VividEnemyAiLocomotion.h"
#include "VividWoundDeformer.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct VividEnemyOutcomeSummary {
    bool anyFracture = false;
    bool anyCleanSever = false;
    bool anyGib = false;
    bool hitArmorOnly = false;
    bool armorShattered = false;
    bool becameFatal = false;
    render::float3 mainImpactWorld{};
};

struct VividEnemyOutcomeContext {
    const lib::mechanics::AnatomyProfileDef& profile;
    const lib::mechanics::AnatomyBodyState& anatomy;
    const std::shared_ptr<VividModelBundle>& bundle;
    const std::vector<RagdollPartSpec>& ragdollSpecs;
    const std::map<int64_t, std::vector<int>>& zoneToNodes;
    const std::map<int64_t, std::string>& zoneToName;
    const std::map<int64_t, int>& zoneToAnchorNode;
    const render::Pose& pose;
    const std::vector<render::mat4>& nodeWorld;
    const std::vector<render::mat4>& facePose;
    const std::vector<int>& nodeMaterials;
    const render::mat4& bodyWorld;
    const render::mat4& modelWorld;
    const render::mat4& bodyToModel;
    const DemoGoreSettings& goreSettings;
    SchismPhysicsWorld* physWorld;
    const SofArenaLevel& level;
    render::BvhWalkStanceLock& stanceLock;
    ArticulatedRagdoll& ragdoll;
    VividWoundDeformer& woundDeformer;
    VividEnemyKinematicsState& kin;
    std::vector<ActiveStump>& stumps;
    ProjectedSplatterBuffer& splatters;
    std::vector<SeveredLimbPiece>& pieces;
    std::vector<BloodParticle>& particles;
    std::vector<BloodPool>& bloodPools;
    Random& visualRng;
    std::size_t maxPiecesBudget = 280;
};

struct VividEnemyOutcomeHandler final {
    static render::float3 toWorldPt(const render::mat4& bodyWorld, Vec3 v) noexcept {
        return bodyWorld.transformPoint(called::floats(v));
    }

    static render::float3 toWorldDir(const render::mat4& bodyWorld, Vec3 v) noexcept {
        return bodyWorld.transformDir(called::floats(v));
    }

    static render::float3 updateCapabilitiesAndImpact(const lib::mechanics::AnatomyStepResult& result,
                                                      VividEnemyOutcomeContext& ctx,
                                                      bool armorStillIntact,
                                                      VividEnemyOutcomeSummary& summary) {
        const bool armorBroke = (ctx.kin.hadChestArmor && !armorStillIntact);
        if (armorBroke) ctx.kin.hadChestArmor = false;
        if (VividGoreSpawner::shouldEmitArmorShards(ctx.goreSettings.chestArmorVest, armorBroke)) {
            summary.armorShattered = true;
            VividGoreSpawner::spawnArmorShards(ctx.bodyWorld, ctx.pieces, ctx.visualRng, ctx.maxPiecesBudget);
        }

        const auto& slots = result.capabilities.slotsMilli;
        if (slots.contains(1)) ctx.kin.lastLocomotionMilli = slots.at(1);
        if (slots.contains(2)) ctx.kin.lastGripLMilli = slots.at(2);
        if (slots.contains(3)) ctx.kin.lastGripRMilli = slots.at(3);
        if (result.capabilities.crawling) ctx.kin.crawling = true;
        if (!result.capabilities.disarmedSlots.empty()) ctx.kin.disarmed = true;

        const auto& sup = result.capabilities.support;
        const AnatomyHurt hurt = called::hurt(0, sup);
        ctx.kin.limpFactor = hurt.limp;
        if (hurt.side != 0.0f) ctx.kin.balanceShiftX = ctx.kin.limpSideSign = hurt.side;
        if (sup.lastImpactZoneId > 0) {
            ctx.kin.impactZoneId = sup.lastImpactZoneId;
            ctx.kin.impactLocalDir = {hurt.x, hurt.y, hurt.z};
        }
        if (result.capabilities.staggered || result.capabilities.knockedDown || !result.surfaceCues.empty()) {
            ctx.kin.staggerTimer = std::max(ctx.kin.staggerTimer, result.capabilities.staggered ? 0.34f : 0.22f);
        }
        if (!result.surfaceCues.empty() || !result.fractures.empty() || !result.severedFragments.empty()) {
            ctx.kin.painTimer = 0.95f;
        }

        const render::float3 worldImpactDir = render::normalize(ctx.bodyWorld.transformDir(ctx.kin.impactLocalDir));
        return worldImpactDir * hurt.force + render::float3{0.0f, hurt.lift, 0.0f};
    }

    static void applyWoundsAndExitSplatters(const lib::mechanics::AnatomyStepResult& result,
                                            VividEnemyOutcomeContext& ctx) {
        for (int64_t hiddenId : result.hiddenZoneIds) {
            ctx.woundDeformer.removePatchesForZone(hiddenId);
            (void)ctx.ragdoll.detachZone(hiddenId);
        }
        for (const auto& w : result.wounds) {
            const auto stIt = ctx.anatomy.zones.find(w.zoneId);
            if (stIt == ctx.anatomy.zones.end() || !stIt->second.isAlive()) continue;
            const auto aIt = ctx.zoneToAnchorNode.find(w.zoneId);
            const int anchorNode = (aIt != ctx.zoneToAnchorNode.end()) ? aIt->second : -1;
            ctx.woundDeformer.applyWound(
                *ctx.bundle, w, anchorNode, ctx.bodyToModel, ctx.nodeWorld,
                ctx.goreSettings.meshCutoutHoles, ctx.goreSettings.exitWounds);

            if (ctx.goreSettings.exitWounds && w.hasExit &&
                w.kind != lib::mechanics::AnatomyWoundKind::ArmorBreach) {
                const render::float3 entryW = toWorldPt(ctx.bodyWorld, w.localPoint);
                const render::float3 exitW = toWorldPt(ctx.bodyWorld, w.exitLocalPoint);
                const render::float3 delta = exitW - entryW;
                const render::float3 exitDir = (render::length(delta) > 1e-4f)
                    ? render::normalize(delta)
                    : render::normalize(toWorldDir(ctx.bodyWorld, w.localNormal) * -1.0f);
                ctx.splatters.projectExitSplatter(
                    ctx.level, exitW, exitDir, TargetVisualStyle::OrganicBlood, ctx.visualRng, 2, 0u);
            }
        }
    }

    static void triggerCollapseOrRagdoll(const lib::mechanics::AnatomyStepResult& result,
                                         VividEnemyOutcomeContext& ctx,
                                         const render::float3& worldImpulse,
                                         VividEnemyOutcomeSummary& summary) {
        const bool lostL = VividEnemyAiLocomotion::isLegLost(ctx.anatomy, 11, 12);
        const bool lostR = VividEnemyAiLocomotion::isLegLost(ctx.anatomy, 13, 14);
        const bool needsCollapse = result.fatal || ctx.anatomy.dead ||
            result.capabilities.support.collapseReason != lib::mechanics::AnatomyCollapseReason::None ||
            lostL || lostR;

        if (result.fatal || ctx.anatomy.dead) {
            if (!ctx.kin.dead) {
                summary.becameFatal = true;
                const render::float3 hipSpot = ctx.bodyWorld.transformPoint({0.0f, 0.8f, 0.0f});
                VividGoreSpawner::spawnBloodPool(ctx.bloodPools, {hipSpot.x, 0.018f, hipSpot.z}, 0.42f, ctx.visualRng);
            }
            ctx.kin.dead = true;
            ctx.ragdoll.setAliveMuscleTone(false);
        }

        if (ctx.ragdoll.active()) {
            ctx.ragdoll.applyImpactImpulse(ctx.kin.impactZoneId, worldImpulse);
            return;
        }
        if (!needsCollapse || ctx.kin.fallState != EnemyFallState::Standing) return;

        ctx.stanceLock.reset();
        if (lostL || lostR) ctx.kin.crawling = true;
        const bool immediateRagdoll =
            (ctx.goreSettings.reactionMode == EnemyReactionMode::FullBox3DRagdoll) ||
            (ctx.goreSettings.reactionMode == EnemyReactionMode::HybridIkRagdoll && ctx.kin.dead);
        const render::float3 worldDir = render::normalize(ctx.bodyWorld.transformDir(ctx.kin.impactLocalDir));
        if (immediateRagdoll && ctx.physWorld && ctx.bundle && ctx.bundle->asset.head &&
            ctx.ragdoll.activate(*ctx.physWorld, *ctx.bundle->asset.head, ctx.ragdollSpecs, ctx.anatomy,
                                 ctx.modelWorld, ctx.facePose, !ctx.kin.dead,
                                 worldDir * 1.15f, ctx.kin.impactZoneId, worldImpulse)) {
            ctx.kin.fallState = EnemyFallState::RagdollActive;
            ctx.kin.ragdollHandoverPending = false;
        } else {
            ctx.kin.fallState = EnemyFallState::CollapsingIK;
            ctx.kin.collapseProgress = 0.0f;
            ctx.kin.ragdollHandoverPending = (ctx.goreSettings.reactionMode == EnemyReactionMode::HybridIkRagdoll);
            ctx.kin.pendingImpactWorldImpulse = worldImpulse;
        }
    }

    static void spawnStumpsAndFragments(const lib::mechanics::AnatomyStepResult& result,
                                        VividEnemyOutcomeContext& ctx,
                                        VividEnemyOutcomeSummary& summary) {
        for (const auto& stump : result.stumpCaps) {
            const auto zIt = ctx.zoneToAnchorNode.find(stump.detachedZoneId);
            const int anchorNode = (zIt != ctx.zoneToAnchorNode.end()) ? zIt->second : -1;
            const auto nIt = ctx.zoneToName.find(stump.detachedZoneId);
            const float radius = nemi_anatomy_stump(called::given(nIt != ctx.zoneToName.end() ? std::string_view(nIt->second) : std::string_view()));
            ctx.stumps.push_back({stump.parentZoneId, stump.detachedZoneId, anchorNode, called::floats(stump.localPoint),
                                  called::floats(stump.axis), radius});
        }

        std::set<int64_t> gibbedHandled;
        for (const auto& frag : result.severedFragments) {
            const render::float3 hitW = toWorldPt(ctx.bodyWorld, frag.localOrigin);
            summary.mainImpactWorld = hitW;
            render::float3 vel = toWorldDir(ctx.bodyWorld, frag.linearImpulse);
            vel = called::vec(nemi_anatomy_off(frag.isGib, vel.x, vel.y, vel.z, 0.0f, 0.0f, 0.0f).ptr);
            const AnatomyMess mess = nemi_anatomy_mess(frag.isGib, ctx.goreSettings.goreChunkIntensity);

            if (frag.isGib) {
                summary.anyGib = true;
                if (!gibbedHandled.insert(frag.rootZoneId).second) continue;
                VividGoreSpawner::spawnTexturedGibSubChunks(
                    ctx.bundle, frag, ctx.zoneToAnchorNode, ctx.facePose, ctx.pose, ctx.modelWorld,
                    hitW, vel, mess.skins, ctx.pieces, ctx.visualRng, ctx.maxPiecesBudget);
            } else {
                summary.anyCleanSever = true;
                VividGoreSpawner::spawnDetachedLimbPiece(
                    ctx.bundle, frag, ctx.zoneToNodes, ctx.zoneToName, ctx.zoneToAnchorNode,
                    ctx.facePose, ctx.nodeMaterials, ctx.pose, ctx.modelWorld, hitW, vel,
                    ctx.pieces, ctx.visualRng, ctx.maxPiecesBudget);
            }
            VividGoreSpawner::spawnExtraMeatChunks(hitW, vel, mess.lumps, ctx.pieces, ctx.visualRng, ctx.maxPiecesBudget);
            VividGoreSpawner::spawnBloodBurst(hitW, render::normalize(vel), mess.drops, ctx.particles, ctx.visualRng);
            VividGoreSpawner::spawnBloodPool(ctx.bloodPools, {hitW.x, 0.018f, hitW.z}, mess.pool, ctx.visualRng);
        }
    }

    static void collectSurfaceCues(const lib::mechanics::AnatomyStepResult& result,
                                   VividEnemyOutcomeContext& ctx,
                                   VividEnemyOutcomeSummary& summary) {
        bool sawAny = false;
        bool allArmor = true;
        int sprayBudget = 0;
        for (const auto& cue : result.surfaceCues) {
            sawAny = true;
            const render::float3 hitW = toWorldPt(ctx.bodyWorld, cue.localPoint);
            const render::float3 hitN = toWorldDir(ctx.bodyWorld, cue.normal);
            summary.mainImpactWorld = hitW;
            if (cue.exposedKind != lib::mechanics::AnatomyLayerKind::Armor || !ctx.goreSettings.chestArmorVest) {
                allArmor = false;
                if (sprayBudget < 16) {
                    VividGoreSpawner::spawnBloodBurst(hitW, hitN, 5, ctx.particles, ctx.visualRng);
                    sprayBudget += 5;
                }
            }
        }
        summary.hitArmorOnly = ctx.goreSettings.chestArmorVest && sawAny && allArmor &&
                               !summary.anyFracture && !summary.anyCleanSever &&
                               !summary.anyGib && !summary.armorShattered;
    }

    static VividEnemyOutcomeSummary apply(const lib::mechanics::AnatomyStepResult& result,
                                          VividEnemyOutcomeContext& ctx,
                                          bool armorStillIntact) {
        VividEnemyOutcomeSummary summary;
        summary.mainImpactWorld = ctx.bodyWorld.transformPoint({0.0f, 1.35f, 0.0f});
        const render::float3 worldImpulse = updateCapabilitiesAndImpact(result, ctx, armorStillIntact, summary);
        applyWoundsAndExitSplatters(result, ctx);
        triggerCollapseOrRagdoll(result, ctx, worldImpulse, summary);
        if (!result.fractures.empty()) summary.anyFracture = true;
        spawnStumpsAndFragments(result, ctx, summary);
        collectSurfaceCues(result, ctx, summary);
        return summary;
    }
};

} // namespace nemi::demo::anatomy_fps

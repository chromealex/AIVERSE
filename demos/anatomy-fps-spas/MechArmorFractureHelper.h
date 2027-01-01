#pragma once
// Combat Mech Voronoi armor-plate shattering, detached armored limb Box3D physics sync,
// charred armor hole decals, and glowing sheared-conduit stump overlays.

#include "ArchetypeRigBuilders.h"
#include "FractureMeshAdapter.h"
#include "MechPoseController.h"
#include "OrganicGoreMeshes.h"
#include "SchismPhysicsWorld.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct MechStumpAnchor {
    int64_t parentZoneId = 0;
    int anchorNode = -1;
    render::float3 localPos{};
    float radius = 0.14f;
};

struct MechArmorHoleDecal {
    int64_t zoneId = 0;
    int anchorNode = -1;
    render::float3 nodeLocalPos{};
    render::float3 nodeLocalNormal{0.0f, 0.0f, 1.0f};
};

struct MechDetachedVisual {
    int64_t zoneId = 0;
    uint32_t shardId = 0;
    render::mat4 invAnchorBind = render::mat4::identity();
    render::mat4 worldXf = render::mat4::identity();
    std::vector<render::mat4> frozenNodeWorld;
    std::vector<uint8_t> nodeMask;
    bool validTransform = false;
};

struct MechArmorShardBody {
    std::size_t modelIndex = 0;
    std::size_t nodeIndex = 0;
    uint32_t shardId = 0;
    render::mat4 meshAlignXf = render::mat4::identity();
    render::mat4 worldXf = render::mat4::identity();
};

class MechArmorFractureHelper final {
public:
    static constexpr std::size_t kMaxArmorShardModels = 6u;
    static constexpr std::size_t kMaxArmorHoles = 28u;
    static constexpr float kArmorSteelDensity = 7800.0f;

    std::size_t detachedPartCount() const noexcept { return detachedParts_.size(); }
    std::size_t armorPlateShardCount() const noexcept { return armorShardBodies_.size(); }
    std::size_t armorHoleCount() const noexcept { return armorHoles_.size(); }

    void clearOverlays() {
        stumps_.clear();
        armorHoles_.clear();
    }

    void clearDetached(SchismPhysicsWorld* physWorld,
                       SchismGpuRetirementManager* retireMgr,
                       gfx::Device* device = nullptr,
                       render::Renderer3D* renderer = nullptr) {
        if (physWorld) {
            for (const auto& dp : detachedParts_) (void)physWorld->destroyDynamicShard(dp.shardId);
            for (const auto& sb : armorShardBodies_) (void)physWorld->destroyDynamicShard(sb.shardId);
        }
        detachedParts_.clear();
        armorShardBodies_.clear();
        if (retireMgr && device) {
            for (auto& pm : armorShardModels_) {
                retireMgr->untrackLiveFracture(pm.gpuBytes);
                retireMgr->retireModel(*device, renderer, std::move(pm.model), pm.gpuBytes);
            }
        }
        armorShardModels_.clear();
    }

    void shutdownGpu(gfx::Device& device) {
        for (auto& pm : armorShardModels_) {
            if (pm.model) {
                render::releaseModel(device, *pm.model);
                pm.model.reset();
            }
        }
        armorShardModels_.clear();
    }

    void registerDetachedPart(const MechRigBundle& rig,
                              const std::vector<render::mat4>& liveNodeWorld,
                              const MechDetachedPartBody& nb) {
        if (!rig.model) return;
        MechDetachedVisual dv;
        dv.zoneId = nb.zoneId;
        dv.shardId = nb.shardId;
        if (const auto rIt = rig.zoneRenderNodes.find(nb.zoneId); rIt != rig.zoneRenderNodes.end()) {
            dv.nodeMask.assign(rig.model->nodes.size(), 0u);
            for (int ni : rIt->second) {
                if (ni >= 0 && static_cast<std::size_t>(ni) < dv.nodeMask.size()) {
                    dv.nodeMask[static_cast<std::size_t>(ni)] = 1u;
                }
            }
        }
        if (const auto aIt = rig.zoneAnchorNode.find(nb.zoneId);
            aIt != rig.zoneAnchorNode.end() && aIt->second >= 0 &&
            static_cast<std::size_t>(aIt->second) < liveNodeWorld.size()) {
            dv.invAnchorBind = liveNodeWorld[static_cast<std::size_t>(aIt->second)].inverse();
        }
        dv.frozenNodeWorld = liveNodeWorld;
        detachedParts_.push_back(std::move(dv));
    }

    void addStump(int64_t parentZoneId, int anchorNode, render::float3 localPos, float radius) {
        stumps_.push_back({parentZoneId, anchorNode, localPos, radius});
    }

    void addArmorHole(int64_t zoneId, int anchorNode,
                      const std::vector<render::mat4>& liveNodeWorld,
                      render::float3 hitLocal, render::float3 nrmLocal) {
        if (anchorNode < 0 || static_cast<std::size_t>(anchorNode) >= liveNodeWorld.size() ||
            armorHoles_.size() >= kMaxArmorHoles) return;
        const render::mat4 invNode = liveNodeWorld[static_cast<std::size_t>(anchorNode)].inverse();
        armorHoles_.push_back({
            zoneId, anchorNode, invNode.transformPoint(hitLocal),
            render::normalize(invNode.transformDir(nrmLocal))
        });
    }

    void spawnArmorPlateShatter(int64_t zoneId,
                                render::float3 originWorld,
                                float yawRad,
                                gfx::Device& device,
                                const SchismMaterialBank& bank,
                                SchismPhysicsWorld* physWorld,
                                SchismGpuRetirementManager* retireMgr,
                                Random& rng) {
        if (!physWorld || armorShardModels_.size() >= kMaxArmorShardModels) return;

        fledge::Blow blow; // no blow: the pieces are spread evenly
        blow.seed = 4001u + static_cast<uint64_t>(zoneId) * 97u + rng.below(10000);
        blow.count = 5;
        blow.share = 0.0f;
        const std::vector<fledge::BreakPiece> pieces =
            fledge::breakMesh(drawn::breakable("plate"), blow);
        if (pieces.empty()) return;

        PackedFractureModel pm = FractureMeshAdapter::uploadPackedShards(
            device, bank, pieces, SchismMaterialId::MechArmor, SchismMaterialId::MechShearedCap,
            "mech/armor_plate_shards", static_cast<uint64_t>(zoneId), true);
        if (!pm.model) return;
        if (retireMgr) retireMgr->trackLiveFracture(pm.gpuBytes);

        const render::mat4 plateW = render::mat4::translate(originWorld) * render::mat4::rotateY(yawRad);
        const std::size_t mIdx = armorShardModels_.size();
        for (std::size_t i = 0; i < pieces.size(); ++i) {
            called::Dice dice(rng);
            const fl_arr_f32 made = nemi_anatomy_scrap(dice);
            const render::float3 blastVel = called::vec(made.ptr), angVel = called::vec(made.ptr + 3);
            const uint32_t sid = physWorld->spawnFracturedShard(
                pieces[i], std::abs(pieces[i].volume) * kArmorSteelDensity, plateW, blastVel, angVel, SchismPhysicsMaterial::Metal, static_cast<uint32_t>(zoneId));
            if (sid == 0u) continue;
            render::float3 initP{};
            render::quat initQ{};
            render::mat4 alignXf = render::mat4::rotateY(yawRad);
            if (physWorld->getShardTransform(sid, initP, initQ)) {
                alignXf = render::mat4::rotate(SchismPhysicsWorld::qconjugate(initQ)) * render::mat4::rotateY(yawRad);
            }
            armorShardBodies_.push_back({mIdx, i, sid, alignXf, plateW});
        }
        armorShardModels_.push_back(std::move(pm));
    }

    void syncPhysics(SchismPhysicsWorld* physWorld) {
        if (!physWorld) return;
        for (auto& dp : detachedParts_) {
            render::float3 p{};
            render::quat q{};
            if (physWorld->getShardTransform(dp.shardId, p, q)) {
                dp.worldXf = render::mat4::translate(p) * render::mat4::rotate(q) * dp.invAnchorBind;
                dp.validTransform = true;
            }
        }
        for (auto& sb : armorShardBodies_) {
            render::float3 p{};
            render::quat q{};
            if (physWorld->getShardTransform(sb.shardId, p, q)) {
                sb.worldXf = render::mat4::translate(p) * render::mat4::rotate(q) * sb.meshAlignXf;
            }
        }
    }

    void drawOverlaysAndDebris(render::Renderer3D& renderer,
                               const render::Model& mechModel,
                               const lib::mechanics::AnatomyBodyState& anatomy,
                               const render::mat4& bodyW,
                               const std::vector<render::mat4>& liveNodeWorld,
                               const OrganicGoreMeshSet& overlays) const {
        using namespace render;
        if (overlays.mechStumpCapModel) {
            for (const auto& st : stumps_) {
                const auto pIt = anatomy.zones.find(st.parentZoneId);
                if (pIt == anatomy.zones.end() || !pIt->second.isAlive()) continue;
                mat4 w = bodyW * mat4::translate(st.localPos);
                if (st.anchorNode >= 0 && static_cast<std::size_t>(st.anchorNode) < liveNodeWorld.size()) {
                    const mat4& nm = liveNodeWorld[static_cast<std::size_t>(st.anchorNode)];
                    w = bodyW * mat4::translate({nm.m[12], nm.m[13], nm.m[14]});
                }
                ModelDraw cd;
                cd.model = overlays.mechStumpCapModel.get();
                cd.world = w * mat4::scale({st.radius, st.radius, st.radius});
                renderer.drawModel(cd);
            }
        }
        if (overlays.mechArmorHoleModel) {
            for (const auto& h : armorHoles_) {
                const auto zIt = anatomy.zones.find(h.zoneId);
                if (zIt == anatomy.zones.end() || !zIt->second.isAlive()) continue;
                if (h.anchorNode < 0 || static_cast<std::size_t>(h.anchorNode) >= liveNodeWorld.size()) continue;
                const mat4 nodeW = bodyW * liveNodeWorld[static_cast<std::size_t>(h.anchorNode)];
                const float3 pos = nodeW.transformPoint(h.nodeLocalPos);
                const float3 nrm = nodeW.transformDir(h.nodeLocalNormal);
                ModelDraw hd;
                hd.model = overlays.mechArmorHoleModel.get();
                std::copy_n(nemi_anatomy_laid(pos.x, pos.y, pos.z, nrm.x, nrm.y, nrm.z, 0.008f, 0.075f, 0.055f).ptr, 16, hd.world.m);
                renderer.drawModel(hd);
            }
        }
        for (const auto& dp : detachedParts_) {
            if (!dp.validTransform) continue;
            ModelDraw dd;
            dd.model = &mechModel;
            dd.world = dp.worldXf;
            dd.nodeWorld = &dp.frozenNodeWorld;
            dd.nodeMask = &dp.nodeMask;
            renderer.drawModel(dd);
        }
        if (shardDrawScratch_.size() < armorShardModels_.size()) shardDrawScratch_.resize(armorShardModels_.size());
        for (std::size_t mi = 0; mi < armorShardModels_.size(); ++mi) {
            const auto& pm = armorShardModels_[mi];
            if (!pm.model) continue;
            auto& xfBuf = shardDrawScratch_[mi];
            xfBuf.assign(pm.model->nodes.size(), mat4::identity());
            for (const auto& sb : armorShardBodies_) {
                if (sb.modelIndex == mi && sb.nodeIndex < xfBuf.size()) xfBuf[sb.nodeIndex] = sb.worldXf;
            }
            FractureMeshAdapter::drawPackedModel(renderer, pm, xfBuf);
        }
    }

private:
    std::vector<MechStumpAnchor> stumps_;
    std::vector<MechArmorHoleDecal> armorHoles_;
    std::vector<MechDetachedVisual> detachedParts_;
    std::vector<PackedFractureModel> armorShardModels_;
    std::vector<MechArmorShardBody> armorShardBodies_;
    mutable std::vector<std::vector<render::mat4>> shardDrawScratch_;
};

} // namespace nemi::demo::anatomy_fps

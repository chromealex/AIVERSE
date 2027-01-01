#pragma once
// Thin demo presentation & raycast adapter bridging DestructiblePropActor onto SHATTER
// (engine/destruction/Destruction.h + engine/physics/DestructionDebris.h, contract
// docs/agents/destruction.md). SHATTER owns every Destructible, Chunk, damage inbox,
// debris body, budget, and expiry; this helper only handles packed render::Model upload
// (FractureMeshAdapter), pose readback from the bridge and shots at the meshes (fledge/things.fdg).

#include "Called.h"
#include "FractureMeshAdapter.h"
#include "IRangeTarget.h"
#include "SchismPhysicsWorld.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

struct PropRayHit {
    bool hit = false;
    std::size_t pieceIndex = 0;
    float distance = 0.0f;
    render::float3 pointWorld{};
    render::float3 normalWorld{0.0f, 0.0f, 1.0f};
};

struct PropImpactResult {
    bool hit = false;
    bool fractured = false;
    int newDynamicShards = 0;
    render::float3 impactWorld{};
    std::string summary;
};

struct PropPiece {
    fledge::BreakPiece shard;
    float massKg = 1.0f;
    bool anchored = true;
    Entity shatterChunk = kNullEntity;
    Entity shatterDebrisBody = kNullEntity;
    render::mat4 meshAlignXf = render::mat4::identity();
    uint8_t depth = 0;
};

class DestructiblePropColliderSync final {
public:
    void configure(uint64_t propId,
                   RangeTargetKind kind,
                   const SchismMaterialBank* bank,
                   SchismPhysicsWorld* physWorld,
                   SchismGpuRetirementManager* retireMgr,
                   SchismMaterialId extMat,
                   SchismMaterialId capMat,
                   SchismPhysicsMaterial physMat) noexcept {
        id_ = propId;
        kind_ = kind;
        bank_ = bank;
        physWorld_ = physWorld;
        retireMgr_ = retireMgr;
        extMat_ = extMat;
        capMat_ = capMat;
        physMat_ = physMat;
    }

    std::vector<PropPiece>& pieces() noexcept { return pieces_; }
    const std::vector<PropPiece>& pieces() const noexcept { return pieces_; }
    const render::Model* warmupModel() const noexcept { return packed_.model.get(); }
    Entity shatterOwner() const noexcept { return shatterOwner_; }

    void resetShatterDestructible() {
        if (!physWorld_) return;
        if (shatterOwner_.valid()) {
            physWorld_->shatter().destroyDestructible(shatterOwner_);
            shatterOwner_ = kNullEntity;
        }
        shatterOwner_ = physWorld_->shatter().createDestructible(
            id_, static_cast<std::uint32_t>(physMat_));
    }

    void clearShatterDestructible() {
        if (physWorld_ && shatterOwner_.valid()) {
            physWorld_->shatter().destroyDestructible(shatterOwner_);
            shatterOwner_ = kNullEntity;
        }
    }

    bool damageChunkViaShatter(std::size_t idx, std::int64_t damageAmount) {
        if (!physWorld_ || idx >= pieces_.size() || !pieces_[idx].shatterChunk.valid()) return false;
        return physWorld_->shatter().damageChunkAndCheckBroken(pieces_[idx].shatterChunk, damageAmount);
    }

    std::vector<std::size_t> applyAreaDamageViaShatter(const render::float3& centerWorld,
                                                       float radiusMeters,
                                                       std::int64_t damageAmount) {
        std::vector<std::size_t> brokenIndices;
        if (!physWorld_) return brokenIndices;
        (void)physWorld_->shatter().applyAreaDamageAndCollectBroken(centerWorld, radiusMeters, damageAmount);
        for (std::size_t i = 0; i < pieces_.size(); ++i) {
            if (pieces_[i].anchored && physWorld_->shatter().isChunkBroken(pieces_[i].shatterChunk)) {
                brokenIndices.push_back(i);
            }
        }
        return brokenIndices;
    }

    void addAnchoredPiece(PropPiece piece, const render::mat4& bodyW, std::int64_t chunkHealth = 100) {
        piece.anchored = true;
        if (physWorld_ && shatterOwner_.valid()) {
            render::float3 centerW{}, halfW{};
            std::uint32_t mass = 1u;
            computeWorldChunkBox(piece, bodyW, centerW, halfW, mass);
            piece.shatterChunk = physWorld_->shatter().addAnchoredChunk(
                shatterOwner_, centerW, halfW, chunkHealth, mass);
        }
        pieces_.push_back(std::move(piece));
    }

    void promotePieceToDynamic(PropPiece piece,
                               const render::mat4& bodyW,
                               float yawRad,
                               render::float3 vel,
                               Random& rng) {
        piece.anchored = false;
        piece.meshAlignXf = render::mat4::rotateY(yawRad);
        if (physWorld_ && shatterOwner_.valid()) {
            render::float3 centerW{}, halfW{};
            std::uint32_t mass = 1u;
            computeWorldChunkBox(piece, bodyW, centerW, halfW, mass);
            const render::float3 angVel = called::vec(nemi_anatomy_spin(called::Dice(rng)).ptr);
            piece.shatterDebrisBody = physWorld_->shatter().spawnDebrisChunk(
                shatterOwner_, centerW, halfW, mass, vel, angVel);
        }
        pieces_.push_back(std::move(piece));
    }

    PropRayHit raycastAnchored(const render::mat4& bodyW,
                               const render::mat4& invBody,
                               render::float3 originWorld,
                               render::float3 dirWorld,
                               float maxDist) const noexcept {
        using namespace render;
        PropRayHit best;
        best.distance = maxDist;
        const float3 ro = invBody.transformPoint(originWorld);
        const float3 rd = normalize(invBody.transformDir(dirWorld));

        for (std::size_t pi = 0; pi < pieces_.size(); ++pi) {
            const auto& p = pieces_[pi];
            if (!p.anchored || p.shard.mesh.triangles.empty()) continue;
            const AnatomyMeet met = nemi_anatomy_meet(
                called::same<fl_arr_AnatomyBreakCorner>(p.shard.mesh.corners),
                called::same<fl_arr_AnatomyBreakTriangle>(p.shard.mesh.triangles), ro.x, ro.y, ro.z, rd.x, rd.y, rd.z, best.distance);
            if (met.way < 0.0f) continue;
            best.hit = true;
            best.pieceIndex = pi;
            best.distance = met.way;
            best.pointWorld = bodyW.transformPoint(ro + rd * met.way);
            best.normalWorld = normalize(bodyW.transformDir({met.nx, met.ny, met.nz}));
        }
        return best;
    }

    void syncDrawTransforms(const render::mat4& invBody) {
        drawNodeWorld_.resize(pieces_.size(), render::mat4::identity());
        for (std::size_t i = 0; i < pieces_.size(); ++i) {
            const auto& p = pieces_[i];
            if (p.anchored) {
                const render::float3 c = (i < packed_.shardBindCentroids.size())
                    ? packed_.shardBindCentroids[i] : render::float3{};
                drawNodeWorld_[i] = render::mat4::translate(c);
            } else if (physWorld_ && p.shatterDebrisBody.valid()) {
                render::float3 pos{};
                render::quat rot{};
                if (physWorld_->shatter().getDebrisPose(p.shatterDebrisBody, pos, rot)) {
                    drawNodeWorld_[i] = invBody * (render::mat4::translate(pos) * render::mat4::rotate(rot) * p.meshAlignXf);
                    if (i < packed_.shardAliveMask.size()) packed_.shardAliveMask[i] = 1u;
                } else if (i < packed_.shardAliveMask.size()) {
                    packed_.shardAliveMask[i] = 0u;
                }
            } else if (i < packed_.shardAliveMask.size()) {
                packed_.shardAliveMask[i] = 0u;
            }
        }
    }

    void rebuildPackedModel(gfx::Device& device, render::Renderer3D* renderer, const render::mat4& invBody) {
        if (!bank_) return;
        if (packed_.model) {
            if (retireMgr_) {
                retireMgr_->untrackLiveFracture(packed_.gpuBytes);
                retireMgr_->retireModel(device, renderer, std::move(packed_.model), packed_.gpuBytes);
            } else {
                if (renderer) renderer->invalidateModelCachesFor(packed_.model.get());
                render::releaseModel(device, *packed_.model);
                packed_.model.reset();
            }
        }
        std::vector<fledge::BreakPiece> shards;
        shards.reserve(pieces_.size());
        for (const auto& p : pieces_) shards.push_back(p.shard);
        packed_ = FractureMeshAdapter::uploadPackedShards(
            device, *bank_, shards, extMat_, capMat_,
            (kind_ == RangeTargetKind::GlassPaneProp) ? "prop/glass_pane_shards" : "prop/concrete_wall_shards",
            ++generation_, true);
        if (packed_.model && retireMgr_) retireMgr_->trackLiveFracture(packed_.gpuBytes);
        syncDrawTransforms(invBody);
    }

    void drawPacked(render::Renderer3D& renderer, const render::mat4& bodyW) const {
        if (packed_.model && drawNodeWorld_.size() == packed_.model->nodes.size()) {
            FractureMeshAdapter::drawPackedModel(renderer, packed_, drawNodeWorld_, bodyW);
        }
    }

    void drawHitboxes(render::Renderer3D& renderer, const render::mat4& bodyW) const {
        using namespace render;
        const uint32_t col = (kind_ == RangeTargetKind::GlassPaneProp)
            ? rgba(90, 235, 255, 220) : rgba(255, 196, 82, 220);
        for (const auto& p : pieces_) {
            if (!p.anchored) continue;
            const float3 low = called::vec(p.shard.low), high = called::vec(p.shard.high);
            const float3 half = (high - low) * 0.5f;
            called::drawBox(renderer, bodyW, (low + high) * 0.5f, {half.x, 0, 0}, {0, half.y, 0}, {0, 0, half.z}, col);
        }
    }

    void shutdownGpu(gfx::Device& device) {
        clearShatterDestructible();
        if (packed_.model) {
            if (retireMgr_) retireMgr_->untrackLiveFracture(packed_.gpuBytes);
            render::releaseModel(device, *packed_.model);
            packed_.model.reset();
        }
    }

private:
    static void computeWorldChunkBox(const PropPiece& piece,
                                     const render::mat4& bodyW,
                                     render::float3& outCenterW,
                                     render::float3& outHalfW,
                                     std::uint32_t& outMass) noexcept {
        const auto& c = piece.shard.middle;
        outCenterW = bodyW.transformPoint({c[0], c[1], c[2]});
        const auto& mn = piece.shard.low;
        const auto& mx = piece.shard.high;
        render::float3 wMin{1e9f, 1e9f, 1e9f};
        render::float3 wMax{-1e9f, -1e9f, -1e9f};
        for (int k = 0; k < 8; ++k) {
            const render::float3 pt = bodyW.transformPoint({
                (k & 1) ? mx[0] : mn[0], (k & 2) ? mx[1] : mn[1], (k & 4) ? mx[2] : mn[2]});
            wMin = {std::min(wMin.x, pt.x), std::min(wMin.y, pt.y), std::min(wMin.z, pt.z)};
            wMax = {std::max(wMax.x, pt.x), std::max(wMax.y, pt.y), std::max(wMax.z, pt.z)};
        }
        outHalfW = {
            std::max(ShatterPropBridge::kMinChunkHalfExtent, (wMax.x - wMin.x) * 0.5f),
            std::max(ShatterPropBridge::kMinChunkHalfExtent, (wMax.y - wMin.y) * 0.5f),
            std::max(ShatterPropBridge::kMinChunkHalfExtent, (wMax.z - wMin.z) * 0.5f)
        };
        const float massF = (std::isfinite(piece.massKg) && piece.massKg > 0.5f) ? piece.massKg : 1.0f;
        outMass = static_cast<std::uint32_t>(std::clamp(std::lround(massF), 1l, 10000l));
    }

    uint64_t id_ = 0;
    RangeTargetKind kind_ = RangeTargetKind::GlassPaneProp;
    const SchismMaterialBank* bank_ = nullptr;
    SchismPhysicsWorld* physWorld_ = nullptr;
    SchismGpuRetirementManager* retireMgr_ = nullptr;
    SchismMaterialId extMat_ = SchismMaterialId::GlassExterior;
    SchismMaterialId capMat_ = SchismMaterialId::GlassFrostedCap;
    SchismPhysicsMaterial physMat_ = SchismPhysicsMaterial::Glass;
    Entity shatterOwner_ = kNullEntity;
    uint64_t generation_ = 0;
    std::vector<PropPiece> pieces_;
    PackedFractureModel packed_;
    std::vector<render::mat4> drawNodeWorld_;
};

} // namespace nemi::demo::anatomy_fps

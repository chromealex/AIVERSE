#pragma once
// Thin demo IRangeTarget adapter for Bay B destructible props (Tempered Glass Pane & Concrete Wall):
// routes damage (applyDamage / applyAreaDamage), chunk breakage, and debris lifecycle through
// SHATTER (engine/destruction/Destruction.h + engine/physics/DestructionDebris.h, contract
// docs/agents/destruction.md), using lib_mesh_fracture as the visual mesh/cap presentation layer.

#include "ArchetypeRigBuilders.h"
#include "DestructiblePropColliderSync.h"
#include <algorithm>
#include <limits>
#include <memory>
#include <string>
#include <vector>

namespace nemi::demo::anatomy_fps {

class DestructiblePropActor final : public IRangeTarget {
public:
    static constexpr uint8_t kMaxVoronoiDepth = 3u;
    static constexpr uint8_t kMaxSliceDepth = 4u;
    static constexpr float kGlassDensity = 2500.0f;
    static constexpr float kConcreteDensity = 2300.0f;

    bool init(gfx::Device& device,
              const SchismMaterialBank& bank,
              SchismPhysicsWorld* physWorld,
              SchismGpuRetirementManager* retireMgr,
              RangeTargetKind kind,
              render::float3 originWorld,
              float yawRad,
              uint64_t seed,
              uint64_t id) {
        id_ = id;
        kind_ = kind;
        originWorld_ = originWorld;
        yawRad_ = yawRad;
        seed_ = seed;
        bank_ = &bank;

        const bool isGlass = (kind_ == RangeTargetKind::GlassPaneProp);
        density_ = isGlass ? kGlassDensity : kConcreteDensity;
        sync_.configure(
            id_, kind_, bank_, physWorld, retireMgr,
            isGlass ? SchismMaterialId::GlassExterior : SchismMaterialId::ConcreteExterior,
            isGlass ? SchismMaterialId::GlassFrostedCap : SchismMaterialId::ConcreteRubbleCap,
            isGlass ? SchismPhysicsMaterial::Glass : SchismPhysicsMaterial::Concrete);
        if (isGlass) frameModel_ = ArchetypeRigBuilders::buildGlassPaneFrameModel(device, bank);

        resetTarget(seed, &device);
        return sync_.warmupModel() != nullptr;
    }

    RangeTargetKind targetKind() const noexcept override { return kind_; }
    uint64_t targetId() const noexcept override { return id_; }
    render::float3 worldPos() const noexcept override { return originWorld_; }
    render::mat4 bodyFrameMatrix() const noexcept override {
        return render::mat4::translate(originWorld_) * render::mat4::rotateY(yawRad_);
    }
    render::mat4 inverseBodyFrameMatrix() const noexcept override {
        return render::mat4::rotateY(-yawRad_) *
               render::mat4::translate({-originWorld_.x, -originWorld_.y, -originWorld_.z});
    }

    const lib::mechanics::AnatomyProfileDef* anatomyProfile() const noexcept override { return nullptr; }
    const lib::mechanics::AnatomyProfileDef* cachedPosedProfile() const noexcept override { return nullptr; }
    lib::mechanics::AnatomyBodyState* anatomyState() noexcept override { return nullptr; }
    const lib::mechanics::AnatomyBodyState* anatomyState() const noexcept override { return nullptr; }

    bool isObliterated() const noexcept override { return anchoredCount() == 0u; }
    bool isDead() const noexcept override { return isObliterated(); }
    bool isRagdollActive() const noexcept override { return dynamicCount() > 0u; }

    std::size_t totalPieceCount() const noexcept { return sync_.pieces().size(); }
    std::size_t anchoredCount() const noexcept {
        std::size_t n = 0u;
        for (const auto& p : sync_.pieces()) if (p.anchored) ++n;
        return n;
    }
    std::size_t dynamicCount() const noexcept {
        std::size_t n = 0u;
        for (const auto& p : sync_.pieces()) if (!p.anchored) ++n;
        return n;
    }
    int fractureEvents() const noexcept { return fractureEvents_; }
    bool hasCapTriangles() const noexcept {
        for (const auto& p : sync_.pieces()) {
            for (const auto& t : p.shard.mesh.triangles) if (t.inside != 0) return true;
        }
        return false;
    }
    const render::Model* warmupModel() const noexcept { return sync_.warmupModel(); }
    const render::Model* warmupFrameModel() const noexcept { return frameModel_.get(); }

    RangeTargetHudStatus hudStatus() const override {
        RangeTargetHudStatus st;
        st.kind = kind_;
        st.displayName = (kind_ == RangeTargetKind::GlassPaneProp) ? "Tempered Glass Pane" : "Destructible Concrete Wall";
        st.stateTag = (fractureEvents_ == 0) ? "INTACT" : (anchoredCount() == 0u ? "SHATTERED" : "FRACTURED");
        st.woundOrShardCount = sync_.pieces().size();
        st.isProp = true;
        st.isRagdoll = dynamicCount() > 0u;
        st.isDead = isObliterated();
        return st;
    }

    render::float3 animatedZoneCenterWorld(int64_t) const override {
        for (const auto& p : sync_.pieces()) {
            if (p.anchored) {
                const auto& c = p.shard.middle;
                return bodyFrameMatrix().transformPoint({c[0], c[1], c[2]});
            }
        }
        return originWorld_;
    }

    void resetTarget(uint64_t seed, gfx::Device* device) override {
        seed_ = seed;
        fractureEvents_ = 0;
        sync_.pieces().clear();
        sync_.resetShatterDestructible();

        PropPiece piece = makePiece(fledge::wholePiece((kind_ == RangeTargetKind::GlassPaneProp)
            ? ArchetypeRigBuilders::buildTemperedGlassPaneMesh()
            : ArchetypeRigBuilders::buildDestructibleWallMesh()), 0u);
        sync_.addAnchoredPiece(std::move(piece), bodyFrameMatrix());
        if (device && bank_) sync_.rebuildPackedModel(*device, nullptr, inverseBodyFrameMatrix());
    }

    PropRayHit raycastAnchored(render::float3 originWorld, render::float3 dirWorld, float maxDist) const noexcept {
        return sync_.raycastAnchored(bodyFrameMatrix(), inverseBodyFrameMatrix(), originWorld, dirWorld, maxDist);
    }

    PropImpactResult applyBallisticImpact(const PropRayHit& hit, render::float3 shotDirWorld,
                                          float impulseSpeed, gfx::Device& device,
                                          render::Renderer3D* renderer, Random& rng) {
        PropImpactResult out;
        auto& pieces = sync_.pieces();
        if (!hit.hit || hit.pieceIndex >= pieces.size() || !bank_) return out;
        out.hit = true;
        out.impactWorld = hit.pointWorld;
        if (pieces[hit.pieceIndex].depth >= kMaxVoronoiDepth) return out;
        if (!sync_.damageChunkViaShatter(hit.pieceIndex, 250)) return out;

        PropPiece target = std::move(pieces[hit.pieceIndex]);
        pieces.erase(pieces.begin() + static_cast<std::ptrdiff_t>(hit.pieceIndex));

        const render::float3 hitLocal = bodyLocalPointFromWorld(hit.pointWorld);
        const render::float3 dirN = render::normalize(shotDirWorld);
        const fledge::Blow blow = makeBlow(hitLocal, target.depth, rng);
        std::vector<fledge::BreakPiece> broken = fledge::breakMesh(target.shard.mesh, blow);
        const render::mat4 bodyW = bodyFrameMatrix();

        if (broken.empty()) {
            sync_.promotePieceToDynamic(std::move(target), bodyW, yawRad_, dirN * impulseSpeed, rng);
            out.fractured = true;
            out.newDynamicShards = 1;
        } else {
            out.fractured = true;
            out.newDynamicShards = distributePieces(std::move(broken), hitLocal, dirN, impulseSpeed, target.depth, bodyW, rng);
        }

        sync_.rebuildPackedModel(device, renderer, inverseBodyFrameMatrix());
        out.summary = std::string(kind_ == RangeTargetKind::GlassPaneProp ? "Glass Radial Shatter" : "Concrete Voronoi Fracture") +
                      " | dynamicShards=" + std::to_string(out.newDynamicShards) +
                      " | totalPieces=" + std::to_string(pieces.size());
        return out;
    }

    RangePlaneSliceResult applyPlaneSlice(const SlicerPlaneQuery& query, gfx::Device& device, Random& rng) override {
        return applyPlaneSliceWithRenderer(query, device, nullptr, rng);
    }

    RangePlaneSliceResult applyPlaneSliceWithRenderer(const SlicerPlaneQuery& query, gfx::Device& device,
                                                      render::Renderer3D* renderer, Random& rng) {
        RangePlaneSliceResult out;
        auto& pieces = sync_.pieces();
        if (!bank_) return out;
        const PropRayHit hit = raycastAnchored(query.origin, query.aimDir, query.maxRangeMeters);
        if (!hit.hit || hit.pieceIndex >= pieces.size()) return out;
        out.hit = true;
        out.impactWorld = hit.pointWorld;
        if (pieces[hit.pieceIndex].depth >= kMaxSliceDepth) return out;
        if (!sync_.damageChunkViaShatter(hit.pieceIndex, 500)) return out;

        PropPiece target = std::move(pieces[hit.pieceIndex]);
        pieces.erase(pieces.begin() + static_cast<std::ptrdiff_t>(hit.pieceIndex));

        const render::mat4 bodyW = bodyFrameMatrix(), invBody = inverseBodyFrameMatrix();
        const render::float3 ptL = invBody.transformPoint(hit.pointWorld);
        const render::float3 nrmL = render::normalize(invBody.transformDir(query.planeNormal));
        std::vector<fledge::BreakPiece> halves = fledge::cutMesh(
            target.shard.mesh, {ptL.x, ptL.y, ptL.z}, {nrmL.x, nrmL.y, nrmL.z}, 1.6f);
        if (halves.empty()) {
            sync_.addAnchoredPiece(std::move(target), bodyW);
            return out;
        }
        ++fractureEvents_;
        const int dynCreated = promoteSliceHalves(halves, target.depth, query, bodyW, rng);
        sync_.rebuildPackedModel(device, renderer, invBody);
        out.sliced = true;
        out.shardsCreated = static_cast<int>(halves.size());
        out.summary = std::string("Schism Slicer Plane-Cut (") +
                      (kind_ == RangeTargetKind::GlassPaneProp ? "Glass" : "Concrete Wall") +
                      ") | pieces=" + std::to_string(halves.size()) + " | dynamic=" + std::to_string(dynCreated);
        return out;
    }

    int applyBlastImpact(render::float3 blastCenterWorld, float blastRadius,
                         gfx::Device& device, render::Renderer3D* renderer, Random& rng) {
        if (render::length(originWorld_ - blastCenterWorld) > blastRadius + 1.5f) return 0;
        // Route area blast through SHATTER's Load.h applyAreaDamage inbox first.
        const std::vector<std::size_t> broken =
            sync_.applyAreaDamageViaShatter(blastCenterWorld, blastRadius, 500);
        if (broken.empty()) return 0;

        const std::size_t idx = broken.front();
        auto& pieces = sync_.pieces();
        if (idx >= pieces.size() || !bank_ || pieces[idx].depth >= kMaxVoronoiDepth) return 0;

        const auto& c = pieces[idx].shard.middle;
        const render::float3 pW = bodyFrameMatrix().transformPoint({c[0], c[1], c[2]});
        const render::float3 d = pW - blastCenterWorld;
        const float dist = render::length(d);
        const render::float3 dirN = (dist > 1e-4f) ? (d * (1.0f / dist)) : render::float3{0, 1, 0};

        PropPiece target = std::move(pieces[idx]);
        pieces.erase(pieces.begin() + static_cast<std::ptrdiff_t>(idx));

        const render::float3 hitLocal = bodyLocalPointFromWorld(pW);
        const fledge::Blow blow = makeBlow(hitLocal, target.depth, rng);
        std::vector<fledge::BreakPiece> shards = fledge::breakMesh(target.shard.mesh, blow);
        const render::mat4 bodyW = bodyFrameMatrix();
        int dynAdded = 0;
        if (shards.empty()) {
            sync_.promotePieceToDynamic(std::move(target), bodyW, yawRad_, dirN * 5.2f, rng);
            dynAdded = 1;
        } else {
            dynAdded = distributePieces(std::move(shards), hitLocal, dirN, 5.2f, target.depth, bodyW, rng);
        }
        sync_.rebuildPackedModel(device, renderer, inverseBodyFrameMatrix());
        return dynAdded;
    }

    void update() { sync_.syncDrawTransforms(inverseBodyFrameMatrix()); }

    void draw(render::Renderer3D& renderer) const {
        const render::mat4 bodyW = bodyFrameMatrix();
        if (frameModel_) {
            render::ModelDraw fd;
            fd.model = frameModel_.get();
            fd.world = bodyW;
            renderer.drawModel(fd);
        }
        sync_.drawPacked(renderer, bodyW);
    }

    void drawHitboxes(render::Renderer3D& renderer) const override { sync_.drawHitboxes(renderer, bodyFrameMatrix()); }

    void shutdownGpu(gfx::Device& device) override {
        sync_.shutdownGpu(device);
        if (frameModel_) { render::releaseModel(device, *frameModel_); frameModel_.reset(); }
    }

private:
    PropPiece makePiece(fledge::BreakPiece shard, uint8_t depth) const {
        PropPiece piece;
        piece.massKg = std::abs(shard.volume) * density_;
        piece.shard = std::move(shard);
        piece.depth = depth;
        return piece;
    }

    fledge::Blow makeBlow(const render::float3& hitLocal, uint8_t depth, Random& rng) {
        fledge::Blow blow;
        blow.seed = seed_ + static_cast<uint64_t>(++fractureEvents_) * 131u + rng.below(10000);
        blow.at[0] = hitLocal.x; blow.at[1] = hitLocal.y; blow.at[2] = hitLocal.z;
        blow.uv = 1.4f;
        if (kind_ == RangeTargetKind::GlassPaneProp) {
            blow.count = 0; blow.rings = 3; blow.spokes = 8; blow.jitter = 0.22f; blow.rim = 0.06f;
        } else {
            blow.count = (depth == 0u) ? 12 : 6;
            blow.share = 0.72f; blow.reach = 0.48f; blow.rim = 0.12f;
        }
        return blow;
    }

    int distributePieces(std::vector<fledge::BreakPiece> shards,
                                const render::float3& hitLocal, const render::float3& dirN,
                                float impulseSpeed, uint8_t parentDepth,
                                const render::mat4& bodyW, Random& rng) {
        const float blowR = (kind_ == RangeTargetKind::GlassPaneProp) ? 0.85f : 0.72f;
        int dynAdded = 0;
        for (auto& sh : shards) {
            const render::float3 c{sh.middle[0], sh.middle[1], sh.middle[2]};
            const float d = render::length(c - hitLocal);
            const bool keepStatic = sh.border && (d > blowR * 0.52f) &&
                (kind_ == RangeTargetKind::ConcreteWallProp ? (sh.low[1] < -0.65f || d > blowR) : (d > blowR * 0.65f));
            PropPiece np = makePiece(std::move(sh), static_cast<uint8_t>(parentDepth + 1u));
            if (keepStatic) {
                sync_.addAnchoredPiece(std::move(np), bodyW);
            } else {
                const float falloff = std::clamp(1.25f - d / (blowR * 1.6f), 0.35f, 1.35f);
                const render::float3 vel = dirN * (impulseSpeed * falloff) + render::float3{
                    (static_cast<float>(rng.below(2001)) - 1000.0f) * 0.0018f,
                    0.45f + static_cast<float>(rng.below(900)) * 0.0012f,
                    (static_cast<float>(rng.below(2001)) - 1000.0f) * 0.0018f
                };
                sync_.promotePieceToDynamic(std::move(np), bodyW, yawRad_, vel, rng);
                ++dynAdded;
            }
        }
        return dynAdded;
    }

    int promoteSliceHalves(std::vector<fledge::BreakPiece>& halves, uint8_t parentDepth,
                           const SlicerPlaneQuery& query, const render::mat4& bodyW, Random& rng) {
        float minBottomY = std::numeric_limits<float>::max();
        std::size_t lowestIdx = 0u;
        for (std::size_t i = 0; i < halves.size(); ++i) {
            if (halves[i].low[1] < minBottomY) { minBottomY = halves[i].low[1]; lowestIdx = i; }
        }
        int dynCreated = 0;
        for (std::size_t i = 0; i < halves.size(); ++i) {
            PropPiece np = makePiece(std::move(halves[i]), static_cast<uint8_t>(parentDepth + 1u));
            const bool keepAnchored = (i == lowestIdx && halves.size() > 1u && kind_ == RangeTargetKind::ConcreteWallProp);
            if (keepAnchored) {
                sync_.addAnchoredPiece(std::move(np), bodyW);
            } else {
                const float sign = np.shard.site == 0 ? 1.0f : -1.0f;
                const render::float3 kick = query.planeNormal * (sign * query.impulseScale * 0.55f) +
                                            query.aimDir * (query.impulseScale * 0.75f) + render::float3{0.0f, 0.45f, 0.0f};
                sync_.promotePieceToDynamic(std::move(np), bodyW, yawRad_, kick, rng);
                ++dynCreated;
            }
        }
        return dynCreated;
    }

    uint64_t id_ = 0;
    RangeTargetKind kind_ = RangeTargetKind::GlassPaneProp;
    const SchismMaterialBank* bank_ = nullptr;
    float density_ = kGlassDensity;
    render::float3 originWorld_{};
    float yawRad_ = 0.0f;
    uint64_t seed_ = 1u;
    int fractureEvents_ = 0;
    std::unique_ptr<render::Model> frameModel_;
    DestructiblePropColliderSync sync_;
};

} // namespace nemi::demo::anatomy_fps

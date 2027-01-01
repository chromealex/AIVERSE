#pragma once
// Per-actor localized mesh wound deformer & bone-anchored PBR wound patch manager.
// Uses Nemi's ModelDraw::vertexOverride (immutable Storage vertex buffer) + AlphaMode::Mask
// vertex alpha cutout with canonical GPU-fenced retirement and upright bone-anchored patch rendering
// (VividWoundOverlayRenderer). Where the wounds are and what they do to the skin is in fledge/wounds.fdg.

#include "Called.h"
#include "VividEnemyTypes.h"
#include "VividMeshSlicer.h"
#include "VividWoundOverlayRenderer.h"
#include "engine/render/AsyncResourceRetirementQueue.h"
#include "engine/render/GpuResourceRetirement.h"
#include "engine/render/ModelVertexStreamOverride.h"
#include "engine/render/Renderer3D.h"
#include <nemilib/mechanics/anatomy/Anatomy.h>
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace nemi::demo::anatomy_fps {

class VividWoundDeformer final {
public:
    static constexpr std::size_t kMaxWoundPatches = 40;

    void reset(gfx::Device* device, const std::shared_ptr<VividModelBundle>& bundle) {
        retireActiveBuffer(device);
        clearCpuState();
        if (bundle && bundle->isSkinnedActor && !bundle->baseVertices.empty()) {
            deformedVertices_ = bundle->baseVertices;
            std::vector<int32_t> zones;
            if (bundle->asset.head && !bundle->asset.head->skins.empty()) {
                zones = bodyZones(*bundle->asset.head, bundle->asset.head->skins[0].joints, 1);
            }
            const fl_arr_int made = nemi_anatomy_skin(
                called::corners(bundle->baseVertices), called::bytes(bundle->woundableVertexMask), called::whole(zones));
            skin_.assign(made.ptr, made.ptr + made.len);
        }
        if (device) {
            flushRetired(*device, true);
        }
    }

    void shutdown(gfx::Device& device) {
        retireActiveBuffer(&device);
        flushRetired(device, true);
        clearCpuState();
    }

    void tickRetirement(gfx::Device& device) {
        flushRetired(device, false);
    }

    void removePatchesForZone(int64_t zoneId) {
        std::erase_if(patches_, [zoneId](const ActiveWoundPatch& p) {
            return p.zoneId == zoneId;
        });
    }

    // Applies a structured library wound record (entry hole/cavity + optional exit wound)
    // onto the actor's bind-space mesh vertices and registers bone-anchored PBR wound patches.
    // Multiple hits in the same tick coalesce into one GPU upload inside attachToModelDraw().
    void applyWound(const VividModelBundle& bundle,
                    const lib::mechanics::AnatomyWoundRecord& wound,
                    int anchorNodeIdx,
                    const render::mat4& bodyToModel,
                    const std::vector<render::mat4>& nodeWorld,
                    bool enableMeshCutouts,
                    bool enableExitWounds) {
        if (!bundle.asset.head) return;
        const render::Model& model = *bundle.asset.head;
        render::mat4 toBind = bodyToModel;
        if (const auto i = static_cast<std::size_t>(anchorNodeIdx);
            anchorNodeIdx >= 0 && i < nodeWorld.size() && i < model.bindWorld.size()) {
            toBind = model.bindWorld[i] * nodeWorld[i].inverse() * bodyToModel;
        }
        const auto numbers = [](const auto& v) {
            return render::float3{float(v.x.toDouble()), float(v.y.toDouble()), float(v.z.toDouble())};
        };
        const render::float3 in = toBind.transformPoint(numbers(wound.localPoint));
        const render::float3 normal = toBind.transformDir(numbers(wound.localNormal));
        const render::float3 out = toBind.transformPoint(numbers(wound.exitLocalPoint));

        const bool whole = bundle.isSkinnedActor && !deformedVertices_.empty() &&
            deformedVertices_.size() == bundle.woundableVertexMask.size();
        const fl_arr_f32 made = nemi_anatomy_wound(
            whole ? called::corners(bundle.baseVertices) : fl_arr_AnatomyCorner{}, whole ? called::numbers(deformedVertices_) : fl_arr_f32{},
            whole ? called::colours(deformedVertices_) : fl_arr_int{}, called::whole(skin_), int(wound.zoneId), int(wound.kind),
            wound.radiusMilli, wound.depthMilli, enableMeshCutouts, enableExitWounds && wound.hasExit,
            bundle.modelScale > 1e-4f ? 1.0f / bundle.modelScale : 1.0f, in.x, in.y, in.z, normal.x, normal.y, normal.z,
            out.x, out.y, out.z);
        const int bits = int(made.ptr[0]);
        if (bits & 1) dirty_ = hasDeformation_ = true;
        if (bits & 2) hasCutoutHoles_ = true;
        for (const float* row = made.ptr + 1; row < made.ptr + made.len; row += 9) {
            ActiveWoundPatch patch;
            patch.woundId = wound.woundId;
            patch.zoneId = wound.zoneId;
            patch.anchorNodeIdx = anchorNodeIdx;
            patch.bindLocalPos = called::vec(row);
            patch.bindLocalNormal = called::vec(row + 3);
            patch.radiusMeters = row[6];
            patch.isExit = row[7] != 0.0f;
            patch.isCavity = row[8] != 0.0f;
            patch.isFracture = !patch.isExit && wound.kind == lib::mechanics::AnatomyWoundKind::FractureOpening;
            patches_.push_back(patch);
            if (patches_.size() > kMaxWoundPatches) patches_.erase(patches_.begin());
        }
    }

    // Uploads the modified per-actor vertex stream once per frame when dirty and attaches it
    // to ModelDraw if the backend supports compute-readable vertex overrides (Vulkan / Metal).
    void attachToModelDraw(gfx::Device& device,
                           const render::Model& model,
                           render::ModelDraw& draw) {
        if (!hasDeformation_ || deformedVertices_.empty()) return;
        if (dirty_) {
            retireActiveBuffer(&device);
            gfx::BufferDesc desc{};
            desc.type = gfx::BufferType::Storage;
            desc.usage = gfx::Usage::Immutable;
            desc.size = deformedVertices_.size() * sizeof(render::ModelVertex);
            desc.data = deformedVertices_.data();
            desc.label = "anatomy_wound_vertex_override";
            activeVb_ = device.createBuffer(desc);
            activeVbBytes_ = desc.size;
            dirty_ = false;
        }
        const auto vertCount = static_cast<uint32_t>(deformedVertices_.size());
        if (activeVb_.valid() &&
            render::modelVertexOverrideGpuReady(device, model, activeVb_, vertCount)) {
            draw.vertexOverride = activeVb_;
            draw.vertexOverrideCount = vertCount;
        }
    }

    void drawWoundPatches(render::Renderer3D& renderer,
                          const VividModelBundle& bundle,
                          const lib::mechanics::AnatomyBodyState& anatomy,
                          const std::vector<render::mat4>& facePose,
                          const render::mat4& modelWorld,
                          const EnemyOverlayMeshes& overlays) const {
        VividWoundOverlayRenderer::drawAllPatches(
            renderer, patches_, bundle, anatomy, facePose, modelWorld, overlays);
    }

    std::size_t patchCount() const noexcept { return patches_.size(); }
    bool hasCutoutHoles() const noexcept { return hasCutoutHoles_; }

private:
    void clearCpuState() {
        patches_.clear();
        deformedVertices_.clear();
        skin_.clear();
        dirty_ = false;
        hasDeformation_ = false;
        hasCutoutHoles_ = false;
    }

    void retireActiveBuffer(gfx::Device* device) {
        if (!activeVb_.valid()) return;
        if (device && device->gpuSubmissionFence() != 0u) {
            fencedRetirement_.retire(*device, activeVb_, activeVbBytes_);
        } else {
            gfx::BufferHandle moved = activeVb_;
            activeVb_ = {};
            fallbackRetirement_.enqueueFrom(moved);
        }
        activeVbBytes_ = 0u;
    }

    void flushRetired(gfx::Device& device, bool forceIdle) {
        if (!device.gpuHealthy()) {
            fencedRetirement_.abandonDevice(device);
            return;
        }
        auto destroyFn = [&](gfx::BufferHandle& h) {
            if (h.valid()) { device.destroyBuffer(h); h = {}; }
        };
        if (forceIdle) {
            const bool idleOk = device.waitForResourceIdle();
            if (idleOk) (void)fencedRetirement_.drainAfterGpuIdle(device);
            else fencedRetirement_.abandonDevice(device);
            (void)fallbackRetirement_.drain(
                [&]() -> bool { return idleOk; },
                [&](uint64_t tok) { device.abandonRetirementTokenAfterIdle(tok); },
                destroyFn);
            return;
        }
        (void)fencedRetirement_.collect(device);
        (void)fallbackRetirement_.collect(
            [&]() -> uint64_t { return device.beginResourceRetirement(); },
            [&](uint64_t tok) -> bool { return device.resourceRetirementComplete(tok); },
            [&](uint64_t tok) { device.endResourceRetirement(tok); },
            [&]() -> bool { return device.waitForResourceIdle(); },
            destroyFn,
            [&](uint64_t tok) -> bool {
                return device.resourceRetirementStatus(tok) == gfx::ResourceRetirementStatus::Failed;
            });
    }

    std::vector<render::ModelVertex> deformedVertices_;
    std::vector<int32_t> skin_; // the corners that can be wounded, by zone: a result of nemi_anatomy_skin
    std::vector<ActiveWoundPatch> patches_;
    gfx::BufferHandle activeVb_{};
    uint64_t activeVbBytes_ = 0u;
    render::GpuResourceRetirement fencedRetirement_;
    render::AsyncResourceRetirementQueue<gfx::BufferHandle> fallbackRetirement_;
    bool dirty_ = false;
    bool hasDeformation_ = false;
    bool hasCutoutHoles_ = false;
};

} // namespace nemi::demo::anatomy_fps

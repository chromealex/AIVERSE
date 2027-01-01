// Nemi LENS: CPU-only camera scheduling, stable ECS entity identities and
// render-target dependency ordering. No RHI resources, GPU state or game-specific logic.
// The order is found in engine/fledge/camera_order.fdg. One scheduler instance is owned by one presentation World; call reset() when
// replacing a World at the same address, after load, or after rollback.
#pragma once
#include "EcsCameraRender.h"
#include <cmath>
#include <cstdint>
#include <vector>

namespace nemi::render {

enum class CameraPlanIssue : uint8_t {
    InvalidOutput, DuplicateOutput, InvalidDependency, MissingProducer,
    DependencyCycle, ScreenSuppressed
};
struct CameraPlanDiagnostic {
    Entity entity{};
    CameraPlanIssue reason = CameraPlanIssue::InvalidOutput;
    uint64_t targetAssetKey = 0;
};
struct CameraRenderPlan {
    std::vector<EcsCameraView> jobs; // ready to submit in dependency order
    std::vector<CameraPlanDiagnostic> diagnostics;
};

// What a camera wants of a frame, and what was last drawn for it: CameraWish and CameraClock in engine/fledge/camera_order.fdg.
struct CameraWishRow {
    uint64_t entity = 0, target = 0;
    int32_t priority = 0, width = 0, height = 0, every = 1, rate = 30, reads = 0;
    CameraOutputKind kind = CameraOutputKind::Screen;
    CameraUpdateMode mode = CameraUpdateMode::EveryFrame;
    bool hdr = false, depth = true, layered = false;
};
struct CameraClockRow {
    uint64_t entity = 0, target = 0, frame = 0;
    double seconds = 0;
    int32_t width = 0, height = 0;
    uint8_t kind = 0;
    bool hdr = false, depth = true, drawn = false, changed = true, asked = false;
};
CameraWishRow cameraWish(Entity entity, const CameraOutputComponent& output);
// The issue's camera is a place in the list; `reads` has eight keys for each camera.
struct CameraPlanRows {
    struct Issue { int32_t camera; CameraPlanIssue reason; uint64_t key; };
    std::vector<int32_t> jobs;
    std::vector<Issue> issues;
};
CameraPlanRows cameraPlan(const std::vector<CameraWishRow>& cameras, const std::vector<uint64_t>& reads, const std::vector<CameraClockRow>& clocks,
                          uint64_t frameIndex, double seconds);

class CameraRenderScheduler {
    const World* world_ = nullptr;
    std::vector<CameraClockRow> clocks_;
    CameraClockRow& clock(Entity entity);
public:
    void reset() { world_ = nullptr; clocks_.clear(); }
    void requestCapture(Entity entity) {
        if (entity.valid()) clock(entity).asked = true;
    }
    void markDirty(Entity entity) {
        if (entity.valid()) clock(entity).changed = true;
    }
    void forget(Entity entity) { std::erase_if(clocks_, [&](const auto& c) { return c.entity == entity.packed(); }); }
    // A successful render is acknowledged by the host *after* endPass(). Failed
    // output allocations must not consume a manual request or clear dirty.
    void acknowledge(Entity entity, const CameraOutputComponent& output,
                     uint64_t frameIndex, double seconds, bool succeeded);

    CameraRenderPlan buildPlan(const World& world, uint64_t frameIndex,
                               double seconds, Vec3 renderOrigin = {}) {
        CameraRenderPlan plan;
        if (!std::isfinite(seconds)) return plan;
        if (world_ && world_ != &world) clocks_.clear();
        world_ = &world;
        // A recycled ECS index never inherits the previous entity's clock.
        std::erase_if(clocks_, [&](const auto& c) { return !world.alive(Entity::fromPacked(c.entity)); });
        std::vector<EcsCameraView> cameras;
        visitEcsCameras(world, [&](const EcsCameraView& camera) {
            cameras.push_back(camera);
        }, renderOrigin);
        if (cameras.empty()) return plan;
        std::vector<CameraWishRow> wishes;
        std::vector<uint64_t> reads;
        for (const auto& c : cameras) {
            auto wish = cameraWish(c.entity, c.output);
            wish.priority = c.priority;
            wish.every = c.update.everyNFrames;
            wish.rate = c.update.rateHz;
            wish.mode = c.update.mode;
            wish.reads = c.dependencies.count;
            wish.layered = c.viewport.enabled || c.stack.overlay;
            wishes.push_back(wish);
            reads.insert(reads.end(), c.dependencies.reads.begin(), c.dependencies.reads.end());
        }
        const auto rows = cameraPlan(wishes, reads, clocks_, frameIndex, seconds);
        for (const int32_t i : rows.jobs) plan.jobs.push_back(cameras[size_t(i)]);
        for (const auto& x : rows.issues) plan.diagnostics.push_back({cameras[size_t(x.camera)].entity, x.reason, x.key});
        return plan;
    }
};

} // namespace nemi::render

// Persistent GPU scene staging of the forward renderer (Renderer3DPersistentScene.h).
#include "Renderer3D.h"
#include <algorithm>
#include <cstdlib>
#include <vector>

namespace aiverse::render {

// Cache entries and persistent GPU handles outlive a view. Only their
// existing revision, invalidation and retirement rules may release them.
void PersistentSceneStaging::record(const ModelDraw& d) {
    if (!persistentSceneEnabled_ || !d.persistentId || !d.model) return;
    GpuSceneRecord record{};
    std::memcpy(record.world, d.world.m, sizeof(record.world));
    const auto& lo = d.model->boundsMin;
    const auto& hi = d.model->boundsMax;
    const float offset=std::isfinite(d.maxVertexOffsetMetres) ?
        std::clamp(d.maxVertexOffsetMetres,0.0f,10.0f) : 0.0f;
    record.boundsMin[0] = lo.x-offset; record.boundsMin[1] = lo.y-offset; record.boundsMin[2] = lo.z-offset;
    record.boundsMax[0] = hi.x+offset; record.boundsMax[1] = hi.y+offset; record.boundsMax[2] = hi.z+offset;
    record.geometry = d.model->vb.id;
    record.material = d.model->ib.id;
    record.flags = d.flags;
    auto it = persistentIds_.find(d.persistentId);
    if (it == persistentIds_.end()) {
        const auto handle = persistentScene_.insert(record);
        if (handle.valid())
            persistentIds_.emplace(d.persistentId, PersistentEntry{handle, persistentSceneEpoch_});
    } else {
        it->second.seen = persistentSceneEpoch_;
        persistentScene_.update(it->second.handle, record);
    }
}

void PersistentSceneStaging::sync(Renderer3D& r) {
    if (!persistentSceneEnabled_ || !r.dev_) return;
    // Tolerate an entity being absent from an occasional Scene/Game viewport.
    // Stale handles are retired before its GPU slot is synchronized.
    for (auto it = persistentIds_.begin(); it != persistentIds_.end();) {
        if (persistentSceneEpoch_ > it->second.seen + 3) {
            persistentScene_.erase(it->second.handle);
            it = persistentIds_.erase(it);
        } else ++it;
    }
    persistentStats_.live = persistentScene_.liveCount();
    persistentStats_.ranges = persistentStats_.records = 0;
    persistentStats_.bytes = 0;
    persistentStats_.gpuFrustumDispatched = false;
    const uint64_t frame = r.dev_->frameSerial();
    if (!frame) return;
    if (!persistentUpload_)
        persistentUpload_ = std::make_unique<PersistentGpuSceneUpload>(*r.dev_);
    const auto changed = persistentUpload_->sync(persistentScene_, frame);
    persistentStats_.ranges = changed.ranges;
    persistentStats_.records = changed.records;
    persistentStats_.bytes = changed.bytes;
    static const bool gpuCull = [] {
        const char* setting = std::getenv("AIVERSE_GPU_SCENE_CULL");
        return setting && std::strcmp(setting, "1") == 0;
    }();
    if (gpuCull && persistentScene_.capacity() <= UINT32_MAX)
        persistentStats_.gpuFrustumDispatched = persistentCull_.dispatch(
            *r.dev_, persistentUpload_->buffer(frame),
            uint32_t(persistentScene_.capacity()), frame, r.viewProj_);
}

void PersistentSceneStaging::shutdown(gfx::Device& dev) {
    persistentCull_.release(dev);
    if (persistentUpload_) {
        persistentUpload_->release();
        persistentUpload_.reset();
    }
    persistentIds_.clear();
    persistentScene_ = {};
}

void PersistentSceneStaging::beginScene() {
    static const bool enablePersistentScene = [] {
        const char* value = std::getenv("AIVERSE_PERSISTENT_GPU_SCENE");
        return value && std::strcmp(value, "1") == 0;
    }();
    persistentSceneEnabled_ = enablePersistentScene;
    if (persistentSceneEnabled_) ++persistentSceneEpoch_;
}

} // namespace aiverse::render

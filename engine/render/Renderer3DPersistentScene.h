// Persistent GPU scene staging of the forward renderer: stable handles, dirty uploads and compute culling.
#pragma once
#include "GpuSceneCulling.h"
#include "ModelDraw.h"
#include "PersistentGpuSceneUpload.h"
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace aiverse::render {
class Renderer3D;

class PersistentSceneStaging {
public:
    // Diagnostic, opt-in persistent scene upload stats. This staging path is
    // not yet bound to model shaders or used for GPU culling.
    struct PersistentSceneStats {
        uint32_t live = 0, ranges = 0, records = 0;
        size_t bytes = 0;
        bool gpuFrustumDispatched = false;
    };
    struct PersistentEntry { GpuSceneHandle handle; uint64_t seen = 0; };
    void record(const ModelDraw& d);
    void sync(Renderer3D& r);
    void beginScene();   // reads the opt-in flag
    void shutdown(gfx::Device& dev);

private:
    friend class Renderer3D;   // the frame schedule and the public API
    PersistentGpuScene persistentScene_;
    std::unique_ptr<PersistentGpuSceneUpload> persistentUpload_;
    GpuSceneCulling persistentCull_;
    std::unordered_map<uint64_t, PersistentEntry> persistentIds_;
    uint64_t persistentSceneEpoch_ = 0;
    PersistentSceneStats persistentStats_{};
    bool persistentSceneEnabled_ = false;
};

} // namespace aiverse::render

#pragma once
// Nemi Stage 37: game-independent fence-backed retirement of GPU resource
// handles and complete owner bundles. This is a PRESENTATION/RENDER lifetime
// facility only; it never updates ECS or treats a CPU frame number as a fence.
//
// A device queue submission token comes ONLY from gfx::Device::gpuSubmissionFence().
// A zero submission token is quarantined until a genuine GPU idle drain.
// Release callbacks execute on the graphics owner thread, NEVER on a Metal
// completion thread and never before the last referencing submission completes.
#include "engine/gfx/Gfx.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace nemi::render {
class GpuResourceRetirement {
public:
    // Never allow a pending owner-bundle callback to be destroyed while the
    // device may already be gone: the capture might own C++ objects whose
    // destructors call Device::destroy*. Explicit collect/drain is preferred.
    ~GpuResourceRetirement() { abandonAll(); }
    GpuResourceRetirement() = default;
    GpuResourceRetirement(const GpuResourceRetirement&) = delete;
    GpuResourceRetirement& operator=(const GpuResourceRetirement&) = delete;
    enum class Kind : uint8_t {
        Pipeline, Compute, Buffer, Texture, Shader, Bundle
    };
    struct Stats {
        size_t pipelines = 0, computes = 0, buffers = 0;
        size_t textures = 0, shaders = 0, bundles = 0;
        size_t fenced = 0, unfenced = 0;
        uint64_t knownPendingBytes = 0;  // optional, lower bound
        size_t bundlesWithoutByteEstimate = 0; // ShaderGraph/Portrait owner archives
        size_t texturesWithoutByteEstimate = 0;
        size_t buffersWithoutByteEstimate = 0;
        uint64_t completedFence = 0;
        size_t abandonedHandles = 0, abandonedBundles = 0;
    };

    template<class Handle> void retire(gfx::Device& device, Handle& h, uint64_t knownBytes = 0) {
        if (!h.valid()) return;
        enqueue(device, kindOf(h), h.id, knownBytes, {});
        h = {};
    }

    // Use for a complete owner containing resources and interdependencies
    // (e.g. ShaderGraphPreview -> Portrait/ParticleSystem/Prisma). Callback
    // MUST own its captured state and release the bundle only when invoked.
    // It must not access an already-destroyed window/Editor or other owner.
    void retireOwned(gfx::Device& device, std::function<void()> cleanup,
                     uint64_t knownBytes = 0) {
        if (cleanup) enqueue(device, Kind::Bundle, 0, knownBytes, std::move(cleanup));
    }

    size_t collect(gfx::Device& device);

    // Call only when the caller has proven all previously-submitted work
    // using these resources is GPU-complete. Must not execute inside a pass.
    size_t drainAfterGpuIdle(gfx::Device& device);

    // Device lost / shutdown without a verifiable GPU completion. Discard
    // raw driver handles WITHOUT issuing a GPU destroy. Bundle callbacks
    // cannot be simply destroyed: their captured C++ objects may call the
    // dead Device in their destructors. Quarantine the captures in a
    // process-lifetime no-dtor sink instead. This intentionally leaks
    // orphaned CPU data until process exit, but avoids a use-after-free.
    // Call before the graphics Device is destroyed if idle could not be
    // verified. NEVER use this as ordinary memory-pressure collection.
    size_t abandonDevice(gfx::Device& device);

    Stats stats(const gfx::Device& device) const;

private:
    static Kind kindOf(gfx::PipelineHandle) { return Kind::Pipeline; }
    static Kind kindOf(gfx::ComputeHandle) { return Kind::Compute; }
    static Kind kindOf(gfx::BufferHandle) { return Kind::Buffer; }
    static Kind kindOf(gfx::TextureHandle) { return Kind::Texture; }
    static Kind kindOf(gfx::ShaderHandle) { return Kind::Shader; }
    void abandonAll();
    void enqueue(gfx::Device& device, Kind kind, uint32_t handle, uint64_t bytes, std::function<void()> cleanup);
    size_t releaseReady(gfx::Device& device, uint64_t completed, bool idle);

    size_t abandonedHandles_ = 0, abandonedBundles_ = 0;
    // A row of engine/fledge/gpu_owned.fdg for each: device, fence, kind, id, known bytes; and what ends a bundle.
    std::vector<int64_t> rows_;
    std::vector<std::function<void()>> cleanups_;
};
} // namespace nemi::render

#pragma once
// Which things of a kept scene the camera sees, as a word for each that a kernel writes (`see` of engine/fledge/draw_commands.fdg).
// The results are NOT used to decide what is drawn until shaders or indirect commands can read that buffer.
#include "engine/gfx/Gfx.h"
#include "GpuOwnedMemory.h"
#include "Math3D.h"
#include <array>
#include <cstdint>

namespace nemi::render {
class GpuSceneCulling {
public:
    GpuSceneCulling() = default;
    GpuSceneCulling(const GpuSceneCulling&) = delete;
    GpuSceneCulling& operator=(const GpuSceneCulling&) = delete;

    bool dispatch(gfx::Device& device, gfx::BufferHandle scene, uint32_t objectSlots, uint64_t frameIndex, const mat4& viewProj);
    gfx::BufferHandle visibility(uint64_t frameIndex) const;
    // One buffer for each frame in flight, never sampled or read back.
    GpuOwnedMemoryStats ownedGpuMemoryStats(const gfx::Device& dev) const;
    void release(gfx::Device& device);

private:
    std::array<int64_t, 7> row_{};
};
} // namespace nemi::render

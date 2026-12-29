#pragma once
// Metal and Vulkan GPU-authored indexed draw arguments.
// A compute pass writes a 20-byte indexed command per eligible opaque model.
// Render pass consumes the generated arguments with no CPU readback.
// This is NOT multi-draw: each eligible model still has one API draw submission.
#include "engine/gfx/Gfx.h"
#include "GpuOwnedMemory.h"
#include "GpuLodRuns.h"
#include "Math3D.h"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <span>

namespace nemi::render {

// A shared sequence of coarser levels. The base range stays in command.
// Binding 3 starts with the compact draw count, followed by this std430 array.
struct GpuLodLevel {
    uint32_t firstIndex, indexCount;
    float maxPixels;
};
static_assert(sizeof(GpuLodLevel)==12);

struct GpuPrimitiveDrawRecord {
    float world[16] = {};
    float boundsMin[4] = {};
    float boundsMax[4] = {};
    gfx::DrawIndexedIndirectCommand command{};
    uint32_t enabled = 0;
    uint32_t lodFirst = 0, lodCount = 0;
    // Optional compatible two-level LOD: command stores near detail and
    // alternate stores far detail, selected entirely by the GPU when enabled.
    gfx::DrawIndexedIndirectCommand lodAlternate{};
    float lodMaxPixels = 0, lodError = 0;
    uint32_t lodEnabled = 0;
    // Same 176-byte ABI. A pair shares bounds and projection, each record
    // selects a complementary portion of the existing 4x4 dither pattern.
    float lodFadeWidth = 0;
    uint32_t lodPart = 0; // 0: hard selection, 1: near, 2: far
    float lodScale = 1, lodShadowPixels = 0;
};
static_assert(sizeof(GpuPrimitiveDrawRecord) == 176,
    "GpuPrimitiveDrawRecord must match Metal compute layout");
// Dense output record keeps the original model index; GPU ICB encoding will
// consume it in a later, separately validated backend stage.
struct GpuCompactedDrawRecord {
    gfx::DrawIndexedIndirectCommand command{};
    uint32_t sourceIndex = 0;
};
static_assert(sizeof(GpuCompactedDrawRecord) == 24);

// Read once per process. An unknown value that is not empty turns the thing off.
struct GpuDrawPolicy {
    bool authored = true, lod = true, hiZ = true, explicitAuthored = false;
    static bool requested(const char* value);
    static bool enabled(const char* value);
    static const GpuDrawPolicy& current();
    // WebGPU is opt-in until checks on real devices: NEMI_GPU_AUTHORED_DRAWS=1 (web: ?env NEMI_GPU_AUTHORED_DRAWS=1 or the host's setenv).
    bool available(const gfx::Device& d) const;
};

// The memory and the uploads are decided by engine/fledge/draw_commands.fdg; here are the rows it works on.
class GpuSceneDrawCommands {
public:
    struct UploadStats { uint32_t records = 0, ranges = 0; size_t bytes = 0; };
    GpuSceneDrawCommands() = default;
    GpuSceneDrawCommands(const GpuSceneDrawCommands&) = delete;
    GpuSceneDrawCommands& operator=(const GpuSceneDrawCommands&) = delete;

    bool prepare(gfx::Device& device, const std::vector<GpuPrimitiveDrawRecord>& records,
                 const mat4& viewProjection, uint64_t frameSerial,
                 size_t* submissionOut = nullptr,
                 uint32_t viewportWidth = 0, uint32_t viewportHeight = 0,
                 std::span<const GpuLodLevel> levels = {});

    GpuLodRuns* lodRuns(uint64_t frame, size_t submission);
    bool compactedReady(uint64_t frameSerial, size_t submission = 0) const;
    gfx::BufferHandle compacted(uint64_t frameSerial, size_t submission = 0) const;
    gfx::BufferHandle visibleCount(uint64_t frameSerial, size_t submission = 0) const;
    UploadStats uploadStats(uint64_t frameSerial, size_t submission = 0) const;
    gfx::BufferHandle input(uint64_t frameSerial, size_t submission, size_t count) const;
    gfx::BufferHandle output(uint64_t frameSerial, size_t submission = 0) const;
    // All places in all three frames in flight, without what the processor keeps and without the kernel.
    GpuOwnedMemoryStats ownedGpuMemoryStats(const gfx::Device& dev) const;
    void release(gfx::Device& device);

private:
    struct Slot {
        std::array<int64_t, 15> row{};
        std::vector<GpuPrimitiveDrawRecord> lastRecords;   // room; the row says how many count
        std::vector<GpuLodLevel> lastLevels;
        GpuLodRuns runs;
        gfx::BufferHandle buffer(int which) const { return {uint32_t(row[size_t(which)])}; }
    };
    std::array<int64_t, 7> owner_{};
    std::array<std::vector<Slot>, 3> slots_{};
    const Slot* find(uint64_t frame, size_t submission) const;
};

} // namespace nemi::render

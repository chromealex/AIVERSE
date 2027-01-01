// TerraWeave Horizon: conservative GPU vertex range updates for
// unchanged index/cluster topology. Shared with all native games.
// No GL/Metal/Vulkan code and NO writing into global pooled geometry.
#pragma once
#include "engine/render/TerraWeaveHorizonGpuPatch.h"
#include "engine/render/Renderer3D.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace nemi::terraweave {

struct HorizonVertexUploadRange {
    uint32_t firstVertex = 0, vertexCount = 0;
};
struct HorizonVertexUploadPlan {
    std::vector<HorizonVertexUploadRange> ranges;
    size_t changedVertices = 0, updatedBytes = 0;
};

// Only the terrain vertex PREFIX may differ. Existing pooled/indirect
// model layouts, card topology, and all bounds must remain valid.
// This pure check does not access the device or mutate the resident model.
std::optional<HorizonVertexUploadPlan> planHorizonVertexUpload(
        const HorizonBake& before, const HorizonBake& after,
        const render::Model& resident,
        std::span<const render::ModelVertex> residentVertices,
        std::span<const uint32_t> residentIndices,
        const render::Model& prepared,
        size_t maxRanges = 20, uint32_t maxPercent = 35);

bool horizonCanApplyVertexUpload(
        const gfx::Device& device, const render::Model& resident,
        const render::Model& updated, const HorizonVertexUploadPlan& plan);

// Render-owner thread only. The RHI's updateBuffer does not return success;
// the planner cannot detect a device-loss failure. Caller must use the
// existing full-upload path when preflight fails and retain old CPU snapshots
// until the entire new representation is committed.
bool applyHorizonVertexUpload(
        gfx::Device& device, render::Model& resident,
        const render::Model& updated, const HorizonVertexUploadPlan& plan);

} // namespace nemi::terraweave

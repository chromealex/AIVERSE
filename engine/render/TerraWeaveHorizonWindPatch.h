// TerraWeave Horizon: bounded GPU colour-attribute updates for exact distant
// wind from an immutable PHYSIS/game wind lattice. Render-owner thread only.
// Reuses one uploaded forest vertex range, never reallocates atlas/geometry.
#pragma once
#include "engine/render/TerraWeaveVertexWind.h"
#include "engine/world/TerraWeaveWindField.h"
#include "engine/world/TerraWeaveWindUploadPolicy.h"
#include "engine/render/Model.h"
#include "engine/gfx/Gfx.h"
#include "engine/world/TerraWeaveHorizon.h"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace nemi::terraweave {

struct HorizonForestWindOverlay {
    uint32_t firstVertex=0;
    std::vector<render::ModelVertex> vertices; // contiguous forest-only copy
    std::vector<std::pair<int64_t,int64_t>> centersCm;
    uint64_t appliedRevision=0; // render presentation field revision, not bake
    // Stage38: storage exclusively while INACTIVE in the GPU LRU. The packed
    // byte stream is restored to EXACT ModelVertex bytes before reactivation.
    // Never drop vertices on an active or crossfading GPU model.
    std::vector<uint8_t> packedVertices;
    size_t packedVertexCount=0;
};

uint32_t horizonFieldWindVertexColor(
        const ForestWindState& sample,bool canopyTop);

// Build on the CPU from a not-yet-uploaded Horizon model, on the owning
// publication thread. One combined forest primitive, two cards / cluster,
// four vertices / card. Runtime source remains the normal HorizonBake.
HorizonForestWindOverlay captureHorizonForestWindOverlay(
        const HorizonBake& bake,const render::Model& prepared);

struct HorizonForestWindUploadRange {
    uint32_t firstVertex=0;  // relative to the forest-only CPU shadow
    uint32_t vertexCount=0;  // always a whole multiple of 8 card vertices
};

struct HorizonForestWindUploadPlan {
    std::vector<HorizonForestWindUploadRange> ranges;
    size_t changedClusters=0;
    size_t updatedBytes=0; // sum of selected contiguous ranges
    bool fullRangeFallback=false; // too fragmented/dense for sparse writes
};

// Pure planner: compare only RGBA8 wind attributes, since every other vertex
// field is immutable across weather updates. Group consecutive dirty clusters
// (8 vertices each) into at most maxRanges contiguous RHI writes. If the edits
// are too fragmented or cover >=70% of the region, one full-suffix write is
// cheaper than many buffer updates. The absolute 2 MiB shadow cap stays,
// while per-update bandwidth and planning thresholds are host-configurable.
std::optional<HorizonForestWindUploadPlan>
planHorizonForestWindUpload(
        std::span<const render::ModelVertex> oldVertices,
        std::span<const render::ModelVertex> newVertices,
        size_t maxRanges=8,uint32_t fullFallbackPercent=70);

// Validate the full retained model's forest suffix against the existing
// overlay. No CPU ray source is inferred from a missing/mismatched mirror.
bool horizonRetainedWindMirrorMatches(const render::Model& model,
        const HorizonForestWindOverlay& overlay) noexcept;

struct HorizonForestWindPatchResult {
    bool ready=false;        // GPU colour data matches desired revision
    bool uploaded=false;     // true iff one or more RHI writes were issued
    size_t bytes=0;          // exact total bytes sent to RHI this update
    size_t ranges=0;         // number of RHI updateBuffer calls
    size_t changedClusters=0;
    bool fullRangeFallback=false;
};

// Single-region atomic *plan* and all-range preflight. Writes use the
// checked shared-buffer update; the revision advances only after EVERY
// planned write was accepted (a refused write returns ready=false).
// No terrain vertices, atlas pixels, indices or topology are changed.
HorizonForestWindPatchResult applyHorizonForestWindOverlay(
        gfx::Device& device,render::Model& resident,
        HorizonForestWindOverlay& overlay,
        const ForestWindField* field,
        const ForestWindState& fallback,
        uint64_t desiredRevision,
        size_t remainingUploadBytes,
        const HorizonWindUploadPolicy& policy={},bool mirrorRetainedGeometry=false);

} // namespace nemi::terraweave

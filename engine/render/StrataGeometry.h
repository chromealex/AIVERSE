#pragma once
// Strata stage 1: backend-independent virtual geometry selection contract.
// This is a CPU reference/fallback, NOT GPU culling or streaming.
#include <cstdint>
#include <limits>
#include <vector>

namespace nemi::render::strata {

constexpr uint32_t invalidNode = std::numeric_limits<uint32_t>::max();

// A node represents a drawable cluster GROUP at a particular simplification
// level. Children refine the same spatial region; the parent is the fallback.
// Build/import stages must ensure parent and children cover the same surface.
struct ClusterNode {
    uint32_t firstChild = invalidNode;
    uint32_t childCount = 0;
    uint32_t firstIndex = 0;
    uint32_t indexCount = 0;
    uint32_t materialGroup = 0;
    float geometricError = 0.0f; // object-space error, nonnegative
    bool resident = false;       // set by a future residency manager
};

// The caller supplies per-node projected geometric error (in pixels), using
// the actual camera/pass projection and model transform. No camera ownership.
struct SelectionInput {
    const float* errorPixels = nullptr;
    uint32_t errorCount = 0;
    float thresholdPixels = 1.0f;
    uint32_t maxVisibleNodes = 65536;
    // Stage17.3 opt-in temporal LOD stability. A previously refined node
    // coarsens only below threshold*(1-h), while a previously coarse node
    // refines only above threshold*(1+h). Cold start uses the exact original
    // threshold; h=0 preserves all historic selector behavior.
    float hysteresisFraction = 0.f; // 0..0.45
    const uint8_t* previousRefined = nullptr;
    uint32_t previousRefinedCount = 0;
    // The caller already validated this exact hierarchy (planView caches it
    // per asset): skip the O(all nodes) topology walk on every selection.
    bool topologyValidated = false;
};
struct SelectionOutput {
    std::vector<uint32_t> nodes;
    uint32_t missingRefinements = 0;
    bool budgetExceeded = false;
    // Populated only when hysteresisFraction>0. Refined nodes are recorded
    // BEFORE frustum culling so offscreen/auxiliary camera state stays valid.
    std::vector<uint8_t> refinedNodes;
};

// Flat top-down hierarchy: child indices must be greater than parent indices.
// A conservative fallback is only possible if roots and drawable ancestors
// are resident. Invalid assets are rejected, not partially rendered.
bool validate(const std::vector<ClusterNode>& nodes, const std::vector<uint32_t>& roots);

// Reference selection intentionally skips frustum/occlusion decisions: those
// remain with existing GeometryScene/Renderer3D until GPU scene integration.
// On missing child residency or budget pressure, the resident parent is kept.
// The work is in engine/fledge/strata_tree.fdg.
bool select(const std::vector<ClusterNode>& nodes, const std::vector<uint32_t>& roots, const SelectionInput& input, SelectionOutput& out);
} // namespace nemi::render::strata

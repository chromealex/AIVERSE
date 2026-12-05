// Value types of the GameView API (GameView::AssetResidencyStats, GraphMaterialTargetInfo,
// GraphImageRootProvider are aliases of these) without GameView.h, so a header can declare functions
// that take or return them without including the whole view (build memory).
#pragma once
#include "engine/view/LiveAppearanceMaterialTarget.h"
#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace aiverse::render { struct Model; struct Material; }

namespace aiverse::game {

struct GameViewAssetResidencyStats {
    size_t loadedTypes = 0, cachedModels = 0, gpuTextures = 0, decodedCpuBytes = 0;
    size_t retiredModels=0,retirementBatches=0,retirementPeak=0;
    size_t retirementSoftLimit=0;
    uint64_t estimatedRetiredGpuBytes=0,estimatedRetirementByteLimit=0;
    uint64_t residentModelKnownBytes=0,sharedTextureRgba8Equivalent=0;
    size_t uniqueSharedTextures=0,compressedSharedTextures=0;
    size_t sharedGeometryModels=0;
    uint64_t retirementTokenFailures=0,retirementFallbackFailures=0;
    uint64_t retirementFailedFenceBatches=0;
    size_t unresolvedFailedFences=0;
    size_t pendingRolledBackImages=0;
    uint64_t imageRollbackEnqueueFailures=0;
    uint64_t imageRollbackOrphanBatches=0;
    uint64_t stagingQueueFailures=0,stagingOrphanModels=0;
    bool publicationBackpressured=false;
};

// Thin compatibility adapter: the shared engine appearance transaction
// owns publication; this adapter only resolves an already resident choice.
struct GameViewGraphMaterialTargetInfo {
    view::LiveAppearanceMaterialTarget identity;
    std::string modelPath,materialName;
    int variant=-1;
    size_t proceduralLive=0,proceduralTombstones=0,pendingImageRetirement=0;
};

using GameViewGraphImageRootProvider=std::function<bool(const render::Model&,std::vector<std::span<const render::Material>>&)>;

}  // namespace aiverse::game

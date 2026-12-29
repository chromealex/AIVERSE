#pragma once
// TerraWeave Caverns Stage 14: certified mixed-LOD boundary-edge subdivision.
// Supports both face orientations where collinear fine edges partition each coarse edge.
// If contours diverge, decline rather than fabricate a non-manifold bridge.
// The resulting mesh is PRESENTATION ONLY. Authoritative physics remains unchanged.
#include "engine/world/TerraWeaveCavernsSeamAudit.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <stdexcept>
#include <vector>
namespace nemi::terraweave::caverns {
struct CaveTransitionResult {
    CaveMesh coarseStitched;
    size_t splitTriangles=0;
    bool supported=false;
};
// Coarse and fine refer to chunk-local metres; world coordinate conversion
// must use each chunk's OWN sampling resolution/spacing.
CaveTransitionResult stitchCaveCollinearBoundary(
    const CaveMesh& coarse,uint32_t coarseResolution,int32_t coarseSpacingCm,
    const CaveMesh& fine,uint32_t fineResolution,int32_t fineSpacingCm,
    unsigned axis);
} // namespace nemi::terraweave::caverns

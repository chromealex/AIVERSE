#pragma once
// Stage 12: deterministic geometric seam diagnostics for cave surface chunks.
// Checks SAME-resolution shared-boundary edge segments, not LOD transitions.
#include "engine/world/TerraWeaveCavernsMesh.h"
#include <algorithm>
#include <cmath>
#include <compare>
#include <array>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <utility>
namespace nemi::terraweave::caverns {
struct CaveSeamAudit {
    size_t leftBoundaryEdges=0,rightBoundaryEdges=0;
    size_t unmatchedLeft=0,unmatchedRight=0;
    bool matched()const{return unmatchedLeft==0&&unmatchedRight==0;}
};
// Edges of an even number of triangles of one chunk do not count. b is the chunk after a along the axis (engine/fledge/cave_seam.fdg).
CaveSeamAudit auditCaveSameLodSeam(const CaveMesh& a,const CaveMesh& b,uint32_t resolution,int32_t spacingCm,unsigned axis);
} // namespace nemi::terraweave::caverns

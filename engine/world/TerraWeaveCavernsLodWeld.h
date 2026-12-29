#pragma once
// Stage 13: welded presentation vertices and conservative LOD seam avoidance.
// Instead of speculative Transvoxel transitions, promote touching chunks to
// a common sample spacing. STRATA owns visual rendering, never collision.
#include "engine/world/TerraWeaveCavernsSeamAudit.h"
#include "engine/world/TerraWeaveCavernsStreaming.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <map>
#include <queue>
#include <stdexcept>
namespace nemi::terraweave::caverns {
struct WeldResult { CaveMesh mesh; size_t merged=0,degenerates=0; };
// Vertices at the same centimetre become one, with the middle of their normals.
WeldResult weldCaveMesh(const CaveMesh& source);

struct CaveLodEntry { ChunkKey3 key{};uint32_t resolution=16;int32_t spacingCm=100; };
struct CaveLodPlan {std::vector<CaveLodEntry> entries;size_t promoted=0;};
// No transitions yet: touching chunks share the finest requested LOD.
// This is a conservative visual policy, NOT a proof of crack-free output;
// still audit real boundary meshes and normals before presentation.
CaveLodPlan planCaveSeamSafeLod(std::vector<CaveLodEntry> entries);
} // namespace nemi::terraweave::caverns

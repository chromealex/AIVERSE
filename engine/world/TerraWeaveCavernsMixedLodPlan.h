#pragma once
// TerraWeave Caverns Stage37: crack-safe, six-direction mixed-LOD visual plan.
// All vertices are generated from immutable CPU cave meshes. No GPU or
// authoritative Box3D/SpatialWorld geometry is modified in this planner.
// Compatible collinear borders are subdivided on the coarse side; divergent
// contours must be regenerated at the finest shared lattice BEFORE publish.
#include "engine/world/TerraWeaveCavernsSeamGate.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace nemi::terraweave::caverns {

struct CaveFaceKey {
    ChunkKey3 negative{},positive{};
    constexpr bool operator==(const CaveFaceKey&)const=default;
};
struct CaveMixedLodFace {
    CaveFaceKey keys{};
    unsigned axis=0;
    CaveFaceDecision decision=CaveFaceDecision::ExactMatch;
    uint32_t targetResolution=0;
    int32_t targetSpacingCm=0;
};
struct CaveMixedLodPlan {
    std::map<ChunkKey3,CaveCertifiedChunk,KeyLess> visual;
    std::vector<CaveMixedLodFace> faces;
    std::map<ChunkKey3,CaveRebuildRequest,KeyLess> rebuild;
    bool sourceConflict=false;
    bool ready()const noexcept{return !sourceConflict&&rebuild.empty();}
};

CaveMixedLodPlan planCaveMixedLodVisual(const std::vector<CaveCertifiedChunk>& residents,size_t maxChunks=1024);
} // namespace nemi::terraweave::caverns

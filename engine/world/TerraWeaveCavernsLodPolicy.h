#pragma once
// Stage 15: safe per-face LOD publication policy.
// No scene is promoted to visible until its actual shared borders have been
// certified. When the collinear transition helper declines a face, force both
// resident chunks to the finest common lattice and regenerate their meshes.
// Visual-only; STRATA does not own authoritative collision.
#include "engine/world/TerraWeaveCavernsLodTransition.h"
#include "engine/world/TerraWeaveCavernsLodWeld.h"
#include <array>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {
enum class CaveFaceDecision : uint8_t {
    ExactMatch = 0,
    Subdivided = 1,
    RegenerateAtCommonLod = 2
};
struct CaveFaceSpec {
    const CaveMesh* first=nullptr;
    uint32_t firstResolution=0;
    int32_t firstSpacingCm=0;
    const CaveMesh* second=nullptr;
    uint32_t secondResolution=0;
    int32_t secondSpacingCm=0;
};
struct CaveFaceResolution {
    CaveFaceDecision decision=CaveFaceDecision::RegenerateAtCommonLod;
    CaveMesh firstMesh{},secondMesh{};
    uint32_t commonResolution=0;
    int32_t commonSpacingCm=0;
    unsigned axis=0;
};
// Both directions of each X/Y/Z face support the same conservative
// collinear subdivision. Divergent contours still require a common lattice;
// no unsupported bridge geometry is invented.
CaveFaceResolution resolveCaveFaceLod(const CaveFaceSpec& input);

// Publication must reject stale mesh pairs even when a previous pair was
// verified. Revisions are a HOST contract, not inferred from mesh vertices.
struct CaveFaceLease {
    ChunkKey3 first{},second{};
    uint64_t firstRevision=0,secondRevision=0;
    CaveFaceDecision decision=CaveFaceDecision::RegenerateAtCommonLod;
    uint32_t commonResolution=0;
    int32_t commonSpacingCm=0;
};
inline bool caveFaceLeaseCurrent(const CaveFaceLease& lease,
                                 uint64_t firstRevision,uint64_t secondRevision){
    return firstRevision!=0&&secondRevision!=0&&
           lease.firstRevision==firstRevision&&lease.secondRevision==secondRevision;
}
} // namespace nemi::terraweave::caverns

#pragma once
// Prepare-only constrained collar. The volume owner supplies an isolated,
// already-trimmed SDF shaft section. Do not feed untrimmed shaft walls into
// this adapter or publish the collar as an overlay on the removed section.
#include "engine/world/TerraWeaveCavernsSurfaceGroup.h"
#include <cmath>
#include <span>
#include <map>
#include <set>
#include <stdexcept>
#include <vector>

namespace nemi::terraweave::caverns {
inline Vec3 rimPoint(const SurfaceVertexKey& k){
    return {fromQ16(k[0]),fromQ16(k[1]),fromQ16(k[2])};
}
// Trim an exclusively owned isolated shaft section at an exact horizontal
// plane. Owner replaces this whole source, not arbitrary intersecting cave
// chunks. Adjacent owners must use identical clipping or be absent.
std::vector<world::Triangle> trimOwnedSdfShaft(std::span<const world::Triangle> source,Real plane);
struct CaveRimTransition {
    uint64_t entranceId=0,surfaceEpoch=0,authorityRevision=0;
    std::vector<world::Triangle> triangles;
    std::set<SurfaceEdgeKey> terrainBoundary,volumeBoundary;
};
// Rings that go once around the shaft only; others are refused (engine/fledge/cave_rim.fdg).
CaveRimTransition buildCaveRimTransition(const CaveSurfaceRim& terrain,const Entrance& entrance,
        std::span<const world::Triangle> retained,Real lowerPlane,uint64_t surfaceEpoch,uint64_t authorityRevision);
// Pre-split the actual terrain boundary at the native volume grid before
// building the collar. The same refined plan MUST go to both owners.
// This addresses rim-edge crossings, not arbitrary noncollinear seams.
CaveSurfaceGroupPlan refineSurfaceGroupForRimGrid(CaveSurfaceGroupPlan plan,uint32_t resolution,int32_t spacingCm);
} // namespace nemi::terraweave::caverns

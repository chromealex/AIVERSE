#pragma once
// TerraWeave Caverns surface cut. Produces one common triangle soup for
// visual + collision adapters. Does not publish to SpatialWorld / RHI.
#include "TerraWeaveCavernsVolumeSnapshot.h"
#include "engine/world/TerraWeaveTerrainPatch.h"
#include <cmath>
#include <array>
#include <utility>
#include <tuple>
namespace nemi::terraweave::caverns {
struct CutVertexCm {double x=0,y=0,z=0;};
struct CutTriangleCm {CutVertexCm a{},b{},c{};};
struct CutSurface {
    world::Cell cell{};
    uint64_t sourceRevision=0;
    std::vector<CutTriangleCm> triangles;
    std::vector<SurfaceRectCm> dirtyRegions;
    // An integration owner must publish this single triangle list to BOTH
    // visual and physics and then refresh native navmesh. No automatic commit.
};
inline CutVertexCm toCutVertex(Vec3 p) {
    return {p.x.toDouble()*100.,p.y.toDouble()*100.,p.z.toDouble()*100.};
}
inline SurfaceRectCm entranceBounds(const Entrance& e) {
    return {e.xCm-e.radiusCm,e.zCm-e.radiusCm,e.xCm+e.radiusCm+1,e.zCm+e.radiusCm+1};
}
inline bool overlaps(SurfaceRectCm a,SurfaceRectCm b) {
    return a.minX<b.maxX && b.minX<a.maxX && a.minZ<b.maxZ && b.minZ<a.maxZ;
}
// Holes are regular polygons inside of the round shaft; pieces of neighbours keep the same corners (engine/fledge/cave_hole.fdg).
// The triangle without the holes, added to `out`. Candidates in the order of their ids.
void appendCutTerrainTriangle(std::vector<CutTriangleCm>& out,const CutTriangleCm& source,
        const std::vector<const Entrance*>& candidates,unsigned sides=16,size_t maxTriangles=200000);
// Inspect the actual clipped plane inside a shaft footprint. A heightfield
// hole must not expose a shaft that ends above or below that plane.
bool entranceIntersectsTriangleAtHeight(const CutTriangleCm& t,const Entrance& e,unsigned sides=16);
// Requires authoritative, non-LOD patch with matching original collision and
// render source. Geometry output retains world centimetres (double).
// Up to 16 sides by default, 6..32 allowed; bounded result avoids OOM.
CutSurface cutTerrainEntrances(const terraweave::TerrainPatch& patch,const std::vector<Entrance>& entrances,
                               unsigned sides=16,size_t maxTriangles=200000);
// Without certified entrances only a complete mouth strictly inside one tile is accepted.
// Incompatible or potentially Fill-sealed entrances retain solid terrain.
TerrainPatch cutCaveTerrainPatch(TerrainPatch patch,const CaveVolumeSnapshot& snapshot,uint64_t surfaceEpoch,
                                 const std::vector<Entrance>* certifiedEntrances=nullptr);
} // namespace nemi::terraweave::caverns

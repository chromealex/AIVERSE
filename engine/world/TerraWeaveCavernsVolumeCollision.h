#pragma once
// TerraWeave Caverns Stage27: one authoritative CPU cave surface converted
// to BOTH SpatialWorld triangles and Box3D static-mesh input.
// Source vertices are chunk-local METRES; world authority uses integer cm.
// No Scene::create/SpatialWorld::add here. No geometry-based games.
#include "engine/world/TerraWeaveCavernsShadowOwners.h"
#include "engine/world/TerraWeaveCavernsMesh.h"
#include "engine/world/TerraWeaveCavernsVolumeSnapshot.h"
#include <cstddef>
#include <vector>
#include <cstdint>
#include <stdexcept>
namespace nemi::terraweave::caverns {
struct CaveVolumeCollisionLimits {
    size_t maxTriangles=65534;
    size_t maxVertices=65535;
};
// Native Box3D mesh and SpatialWorld triangles are authored from the same
// integer-cm vertices and indexed winding, including floors and ceilings.
// Box3D mesh vertices are relative to the chunk origin; body position is
// the absolute signed world origin in metres.
// Vertices in the same centimetre are one (engine/fledge/cave_body.fdg).
CaveCollisionPrepared prepareCaveVolumeCollision(
    const CaveMesh& mesh,uint32_t resolution,int32_t spacingCm,
    uint64_t revision,uint32_t userData=0,
    CaveVolumeCollisionLimits limits={});
// Convenience contract: generate ONE versioned authoritative surface and
// derive the physics payload from that EXACT geometry. Visual STRATA may
// simplify a copy, but gameplay collision must use this unsimplified source.
struct CaveAuthoritativeTile {
    CaveMesh surface;
    CaveCollisionPrepared collision;
};
inline CaveAuthoritativeTile prepareCaveAuthoritativeTile(
    const CaveVolumeSnapshot& snapshot,ChunkKey3 key,
    uint32_t resolution,int32_t spacingCm,
    uint32_t userData=0,CaveVolumeCollisionLimits limits={}) {
    if(!snapshot.sourceRevision||!snapshot.generatorVersion)
        throw std::invalid_argument("Caverns authoritative snapshot version");
    CaveAuthoritativeTile result;
    result.surface=generateCaveSnapshotMesh(snapshot,key,resolution,spacingCm);
    result.collision=prepareCaveVolumeCollision(result.surface,resolution,
        spacingCm,snapshot.sourceRevision,userData,limits);
    return result;
}
} // namespace nemi::terraweave::caverns

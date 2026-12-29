#pragma once
// TerraWeave Caverns: CPU-only world-space density and marching tetrahedra mesh.
// Positive density = cave void. Visual mesh is chunk-local in metres.
#include "TerraWeaveCaverns.h"
#include <functional>
#include <span>
namespace nemi::terraweave::caverns {
struct MeshVertex { float x=0,y=0,z=0,nx=0,ny=1,nz=0; };
struct CaveMesh { ChunkKey3 key{}; std::vector<MeshVertex> vertices; std::vector<uint32_t> indices; };
// Signed centimetres to the wall, at most 100000; without a check of the settings and the place.
int64_t caveFieldCmUnchecked(const Settings& s, PointCm p);
inline int64_t caveFieldCm(const Settings& s,PointCm p) {
    validate(s);validatePoint(p);return caveFieldCmUnchecked(s,p);
}
// Marching tetrahedra (engine/fledge/cave_mesh.fdg): places are rounded to whole centimetres, so faces of neighbours agree, and
// zero-area facets are left out of the shared visual/collision source. Each three vertices are a triangle.
CaveMesh generateCaveMesh(const Settings& s,ChunkKey3 key,uint32_t resolution=16,int32_t spacingCm=100);
// The same of any field, which is asked at each corner of the lattice and around each vertex.
CaveMesh generateCaveMeshSampled(const Settings& s,ChunkKey3 key,uint32_t resolution,int32_t spacingCm,
                                 const std::function<int64_t(PointCm)>& field);
// The first corner of a chunk whose mesh is allowed.
inline PointCm caveMeshOrigin(const Settings& s,ChunkKey3 key,uint32_t resolution,int32_t spacingCm) {
    validate(s);
    if(resolution==0||resolution>64||spacingCm<=0||spacingCm>10000)
        throw std::invalid_argument("TerraWeave Caverns mesh settings");
    const int64_t span=int64_t(resolution)*spacingCm,maxKey=(kLimitCm-span-spacingCm)/span;
    if(key.x< -maxKey||key.x>maxKey||key.y< -maxKey||key.y>maxKey||
       key.z< -maxKey||key.z>maxKey)throw std::out_of_range("TerraWeave Caverns mesh extent");
    return {key.x*span,key.y*span,key.z*span};
}
// What the GPU twin found (engine/render/TerraWeaveCavernsGpuMesh.h: edgeVertices, emitTriangles) as the same mesh.
CaveMesh caveMeshFromEdges(const Settings& s,ChunkKey3 key,uint32_t resolution,int32_t spacingCm,
                           std::span<const int32_t> edges,std::span<const int32_t> triangles);
// The same of any field, which is asked again where a vertex lies on half a centimetre.
CaveMesh caveMeshFromEdges(const Settings& s,ChunkKey3 key,uint32_t resolution,int32_t spacingCm,const std::function<int64_t(PointCm)>& field,
                           std::span<const int32_t> edges,std::span<const int32_t> triangles);
} // namespace nemi::terraweave::caverns

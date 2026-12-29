#pragma once
// Pure preflight: all terrain patches come from ONE frozen Earthworks
// revision and fixed resolution. No GPU/physics mutation here.
#include "engine/world/TerraWeaveCavernsSurfaceCut.h"
#include <map>
#include <set>
#include <span>
#include <tuple>
#include <memory>
#include <string>

namespace nemi::terraweave::caverns {
using SurfaceVertexKey=std::array<int64_t,3>;
using SurfaceEdgeKey=std::pair<SurfaceVertexKey,SurfaceVertexKey>;
inline SurfaceVertexKey surfaceVertexKey(Vec3 p){return {q16(p.x),q16(p.y),q16(p.z)};}
inline SurfaceEdgeKey surfaceEdgeKey(Vec3 a,Vec3 b){
    auto x=surfaceVertexKey(a),y=surfaceVertexKey(b);
    if(y<x)std::swap(x,y);
    return {x,y};
}
// Whether two lists of triangles have the same edges in a plane (Q16). T-junctions count as different.
bool sameEdgesAt(std::span<const world::Triangle> a,std::span<const world::Triangle> b,unsigned axis,int64_t planeRaw);
struct CaveSurfaceRim {
    uint64_t entranceId=0;
    // Ordered exact Q16 vertices of the cut boundary, closed implicitly.
    std::vector<SurfaceVertexKey> ring;
};
CaveSurfaceRim extractCaveSurfaceRim(std::span<const world::Triangle> triangles,const Entrance& e);
// Native volume transition owner must supply the actual final boundary,
// not an ideal analytic circle. Exact shared Q16 edges are required.
inline bool matchesCaveSurfaceRim(const CaveSurfaceRim& rim,
        const std::set<SurfaceEdgeKey>& volumeBoundary){
    if(rim.ring.size()<3)return false;
    std::set<SurfaceEdgeKey> terrainBoundary;
    for(size_t i=0;i<rim.ring.size();++i){
        auto a=rim.ring[i],b=rim.ring[(i+1)%rim.ring.size()];
        if(b<a)std::swap(a,b);
        if(!terrainBoundary.emplace(a,b).second)return false;
    }
    return terrainBoundary==volumeBoundary;
}
struct CaveSurfaceGroupPlan {
    uint64_t soilRevision=0,authorityRevision=0,surfaceEpoch=0;
    int32_t tileMetres=0;
    uint32_t resolution=0;
    std::map<world::Cell,TerrainPatch> patches;
    std::vector<uint64_t> acceptedEntrances,rejectedEntrances;
    size_t certifiedEdges=0;
    std::vector<CaveSurfaceRim> rims;
};
CaveSurfaceGroupPlan planCaveSurfaceGroup(const EarthworksLayer& earth,const CaveVolumeSnapshot& authored,
        std::span<const world::Cell> pinned,int32_t tileMetres,uint32_t resolution,uint64_t epoch);
} // namespace nemi::terraweave::caverns

#pragma once
#include "engine/world/TerraWeaveCavernsPlanetSurface.h"
#include "engine/world/TerraWeaveCavernsSurfaceGroup.h"
#include <compare>
#include <map>
#include <set>
#include <span>

namespace nemi::terraweave::caverns {
struct CavePlanetSurfaceSlotKey {
    int face=0,x=0,z=0,size=0,level=0;
    auto operator<=>(const CavePlanetSurfaceSlotKey&)const=default;
};
// Whether that is a square of a face, and whether it lies over one of a list (engine/fledge/cave_planet.fdg).
bool isPlanetLeaf(const CavePlanetSurfaceSlotKey& key);
bool planetLeafCovered(std::span<const CavePlanetSurfaceSlotKey> list,const CavePlanetSurfaceSlotKey& key);
template<class Map>
bool planetLeafCovered(const Map& leaves,const CavePlanetSurfaceSlotKey& key){
    std::vector<CavePlanetSurfaceSlotKey> list;list.reserve(leaves.size());
    for(const auto& [k,value]:leaves){(void)value;list.push_back(k);}
    return planetLeafCovered(std::span<const CavePlanetSurfaceSlotKey>(list),key);
}
struct CavePlanetSurfaceSlot {
    CavePlanetSurfaceSlotKey key;
    std::vector<world::Triangle> bodyTriangles; // actual selected source, no skirts
};
struct CavePlanetCutSlot {
    CavePlanetSurfaceSlotKey key;
    std::vector<world::Triangle> originalBody;
    std::vector<world::Triangle> chartTriangles;
    std::vector<world::Triangle> bodyTriangles;
};
struct CavePlanetCutPlan {
    CavePlanetAnchor anchor;
    uint64_t surfaceRevision=0,authorityRevision=0,surfaceEpoch=0;
    std::map<CavePlanetSurfaceSlotKey,CavePlanetCutSlot> slots;
    std::vector<CaveSurfaceRim> rims;
    std::vector<uint64_t> accepted,rejected;
};
// Edges that only one triangle has; throws for a surface of more than one layer.
std::set<SurfaceEdgeKey> planetaryOpenEdges(std::span<const world::Triangle> triangles);
CavePlanetCutPlan planCavePlanetCut(const CavePlanetFrame& frame,const CaveVolumeSnapshot& authored,
        std::span<const CavePlanetSurfaceSlot> slots,uint64_t surfaceRevision,uint64_t epoch);
} // namespace nemi::terraweave::caverns

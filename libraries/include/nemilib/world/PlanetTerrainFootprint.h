// Read-only seam-aware mutation footprint for the canonical terrain owner.
// Never writes Surface, never estimates physical volume, no new terrain state.
#pragma once
#include "engine/fledge/PlanetTiles.h"
#include "engine/spatial/Surface.h"
#include <array>
#include <optional>
#include <span>
#include <string>
#include <vector>

namespace nemi::lib::worldprocess {
struct PlanetTerrainCorner {
    int canonical=-1; // body-local spatial::CubeSphere corner ID
    std::array<int,3> aliases{{-1,-1,-1}};
    int aliasCount=0;
    int16_t beforeHeight16=0; // exact Surface corner units (1/16 metre)
};
struct PlanetTerrainFootprint {
    int body=-1;
    std::string bodyId;
    int surfaceCell=-1;
    int faceSize=0;
    std::array<PlanetTerrainCorner,4> corners{};
    // Sorted, unique global grid cells touching any of the four vertices.
    std::vector<int> affectedCells;
};

// Requires an already-built canonical Surface snapshot. Aliases are resolved
// by spatial::CubeSphere, not by floating-point positions or world-space proximity.
// Reject inconsistent seam heights rather than silently choosing an authority.
inline std::optional<PlanetTerrainFootprint> planetTerrainFootprint(
        const game::Surface& surface,int body,int cell){
    if(!surface.sphere()||!surface.tab||body<0||
       size_t(body)>=surface.bodies.size()||size_t(body)>=surface.tab->cs.size()||
       cell<0||int64_t(cell)>=int64_t(surface.W)*surface.H)return {};
    const auto& def=surface.bodies[size_t(body)];
    const auto& cube=surface.cubeOf(body);
    const int n=def.faceSize;
    if(n<1||cube.faceSize()!=n||def.id.empty())return {};
    const size_t stride=size_t(n)+1;
    const size_t perFace=stride*stride;
    const size_t count=6*perFace;
    if(def.cornerBase>surface.corners.size()||
       count>surface.corners.size()-def.cornerBase)return {};
    int b=-1,f=-1,x=-1,y=-1;
    if(!surface.cellFace(cell,b,f,x,y)||b!=body||!cube.validCell(f,x,y))return {};
    PlanetTerrainFootprint out;
    out.body=body;out.bodyId=def.id;out.surfaceCell=cell;out.faceSize=n;
    const auto told=fledge::touchedByCell(std::span(surface.corners).subspan(def.cornerBase,count),{int64_t(def.rowBase)*surface.W,surface.W,n},f,x,y);
    if(told.empty())return {};
    const auto* row=told.data();
    for(auto& corner:out.corners){
        corner={int(row[0]),{int(row[1]),int(row[2]),int(row[3])},int(row[4]),int16_t(row[5])};row+=6;
    }
    out.affectedCells.assign(row,told.data()+told.size());
    return out;
}
} // namespace nemi::lib::worldprocess

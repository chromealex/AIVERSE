// Bounded graph-based residency on the canonical spatial::CubeSphere. No planar
// rectangles or duplicate spatial index; neighbors cross face seams.
#pragma once
#include "engine/fledge/PlanetTiles.h"
#include "engine/spatial/Surface.h"
#include <optional>
#include <set>
#include <span>
#include <tuple>
#include <vector>

namespace nemi::lib::worldprocess {
struct PlanetTerrainRegion {
    Vec3 position{}; // canonical simulation coordinate, including body anchor
    int cellRings=1; // graph distance, owner includes swept extent and margin
};
struct PlanetTerrainTileKey {
    int face=0,x=0,y=0;
    auto operator<=>(const PlanetTerrainTileKey&)const=default;
};
struct PlanetTerrainCollisionConfig {
    bool enabled=false;
    bool streamed=false;
    size_t maxResidentTiles=256;
    std::vector<PlanetTerrainRegion> regions;
    static constexpr int maxFaceSize=96; // legacy full-body mode
    static constexpr int maxStreamedFaceSize=512; // canonical GameCore limit
    static constexpr int tileSize=16;
    static constexpr int maxRings=64;
    static constexpr size_t maxRegions=1024,maxVisits=262144,maxTiles=1024;
};
// The rows of a body for planet_tiles.fdg.
inline fledge::PlanetRows planetRows(const game::Surface& surface,int body){
    const auto& def=surface.bodies[size_t(body)];return {int64_t(def.rowBase)*surface.W,surface.W,def.faceSize};
}
inline int planetTerrainCell(const game::Surface& surface,int body,Vec3 position){
    if(!surface.tab||body<0||size_t(body)>=surface.bodies.size()||
       !game::Surface::onSphere(position)||surface.bodyAt(position)!=body)return -1;
    const auto local=position-game::Surface::anchor(body);
    const auto limit=Real::fromInt(1500);
    if(local==Vec3{}||fxAbs(local.x)>limit||fxAbs(local.y)>limit||fxAbs(local.z)>limit)return -1;
    return surface.cellAt(position);
}
inline std::optional<PlanetTerrainTileKey> planetTerrainTile(const game::Surface& surface,int body,int cell){
    int b=-1,f=-1,x=-1,y=-1;
    if(cell<0||int64_t(cell)>=int64_t(surface.W)*surface.H||
       !surface.cellFace(cell,b,f,x,y)||b!=body)return {};
    constexpr int tile=PlanetTerrainCollisionConfig::tileSize;
    return PlanetTerrainTileKey{f,x/tile*tile,y/tile*tile};
}
inline std::optional<std::set<PlanetTerrainTileKey>> planPlanetTerrainTiles(
        const game::Surface& surface,int body,const PlanetTerrainCollisionConfig& config){
    using C=PlanetTerrainCollisionConfig;
    if(!surface.tab||body<0||size_t(body)>=surface.bodies.size()||
       !config.maxResidentTiles||config.maxResidentTiles>C::maxTiles)return {};
    const int n=surface.bodies[size_t(body)].faceSize;
    if(n<2||n>(config.streamed?C::maxStreamedFaceSize:C::maxFaceSize))return {};
    const auto listed=[](const std::vector<int32_t>& rows)->std::optional<std::set<PlanetTerrainTileKey>>{
        if(rows.empty())return {};
        std::set<PlanetTerrainTileKey> tiles;
        for(size_t i=0;i<rows.size();i+=3)tiles.insert(tiles.end(),{rows[i],rows[i+1],rows[i+2]});
        return tiles;
    };
    if(!config.streamed)return config.regions.empty()?listed(fledge::allPieces(n,int32_t(config.maxResidentTiles))):std::nullopt;
    if(config.regions.empty()||config.regions.size()>C::maxRegions)return {};
    const auto rows=planetRows(surface,body);
    std::vector<int32_t> cells,rings;
    for(const auto& region:config.regions){
        const int cell=planetTerrainCell(surface,body,region.position);
        if(cell<0||region.cellRings<1||region.cellRings>C::maxRings||!planetTerrainTile(surface,body,cell))return {};
        cells.push_back(int32_t(cell-rows.before));rings.push_back(region.cellRings);
    }
    const std::span<const int32_t> around(surface.tab->nb);
    return listed(fledge::piecesNear(around.subspan(size_t(rows.before)*8,size_t(6)*size_t(n)*size_t(surface.W)*8),rows,int32_t(config.maxResidentTiles),cells,rings));
}
} // namespace nemi::lib::worldprocess

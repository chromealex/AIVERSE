// Conservative discrete geometry preview for the existing terrain owner.
// Never publishes Surface or changes ECS. The owner must explicitly adopt
// the centimetre-quantized triangular volume convention before committing.
#pragma once
#include "GranularPlanetTerrainTransfer.h"
#include <algorithm>
#include <memory>
#include <span>

namespace nemi::granular {
struct PlanetSoilGeometryPreview {
    std::shared_ptr<const game::Surface> surface;
    std::vector<int> affectedCells;
    uint64_t movedVolumeCm3=0;
    int32_t heightDelta16=0;
};
// Build ONE bounded uniform corner edit (1..32 height quanta, 1/16 m).
// The exact accounting here is for the specified cm-quantized triangle mesh,
// NOT analytic bilinear Surface volume or TerraWeave's planar Earthworks.
// The caller supplies its authoritative bedrock and height bounds in Surface
// units, and must validate revision/recipe and all dependent owner updates.
// No edit is returned if even this quantum exceeds the mass budget.
inline std::optional<PlanetSoilGeometryPreview> previewPlanetSoilGeometry(
        const game::Surface& source,const PlanetSoilTarget& target,
        int32_t quanta,int16_t minimumHeight16,int16_t maximumHeight16){
    if(quanta<1||quanta>32||minimumHeight16>maximumHeight16||
       !target.volumeBudgetCm3||
       (target.direction!=PlanetSoilDirection::Dig&&target.direction!=PlanetSoilDirection::Fill))return {};
    const auto footprint=lib::worldprocess::planetTerrainFootprint(source,target.body,target.surfaceCell);
    if(!footprint||footprint->bodyId!=target.bodyId||
       target.footprint.bodyId!=target.bodyId||target.footprint.surfaceCell!=target.surfaceCell||
       target.footprint.faceSize!=footprint->faceSize||
       target.footprint.affectedCells!=footprint->affectedCells)return {};
    for(size_t i=0;i<footprint->corners.size();++i){
        const auto& a=footprint->corners[i];const auto& b=target.footprint.corners[i];
        if(a.canonical!=b.canonical||a.aliases!=b.aliases||
           a.aliasCount!=b.aliasCount||a.beforeHeight16!=b.beforeHeight16)return {};
    }
    const int32_t delta=target.direction==PlanetSoilDirection::Fill?quanta:-quanta;
    const size_t base=source.bodies[size_t(target.body)].cornerBase;
    // Snapshot only; topology tables stay shared and immutable.
    auto candidate=std::make_shared<game::Surface>(source);
    std::vector<int32_t> corners;
    for(const auto& corner:footprint->corners)corners.insert(corners.end(),corner.aliases.begin(),corner.aliases.begin()+corner.aliasCount);
    const std::vector<int64_t> cells(footprint->affectedCells.begin(),footprint->affectedCells.end());
    const auto& def=source.bodies[size_t(target.body)];const size_t side=size_t(def.faceSize)+1;
    // A geometry change below the integer volume resolution is not free soil.
    const auto moved=fledge::digSoil(std::span(candidate->corners).subspan(base,6*side*side),{int64_t(def.rowBase)*source.W,source.W,def.faceSize},def.radius,
        cells,corners,delta,minimumHeight16,maximumHeight16,int64_t(std::min<uint64_t>(target.volumeBudgetCm3,INT64_MAX)));
    if(!moved)return {};
    return PlanetSoilGeometryPreview{std::move(candidate),footprint->affectedCells,uint64_t(moved),delta};
}
} // namespace nemi::granular

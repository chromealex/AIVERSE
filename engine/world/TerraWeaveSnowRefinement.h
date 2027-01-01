#pragma once
// Which tiles need a finer grid because snow on them has tracks; independent of cameras. In Fledge: engine/fledge/snow_grid.fdg, SnowGround.cpp.
#include "TerraWeave.h"
#include "TerraWeaveSnowNestedGrid.h"
#include <cstdint>
#include <span>
#include <vector>

namespace nemi::terraweave {
constexpr int64_t snowRefinementWorldLimitCm=100000000;
struct SnowRefinementConfig {
    uint32_t factor=1; // disabled by default; 2..8 nested subdivisions
    uint32_t reservedIdsPerTile=0; // host reserves this entire disjoint block
    uint32_t maxMarkedTiles=4096;
};
struct SnowRefinedTile {
    uint32_t resolution=0;
    uint8_t fineEdges=0;
    bool operator==(const SnowRefinedTile&)const=default;
};
struct SnowMarkedTile {
    int32_t x=0,z=0,fineEdges=0;
    bool operator==(const SnowMarkedTile&)const=default;
};
struct SnowRefinementPlan {
    uint32_t base=0,fine=0,reservedIds=0,maxMarkedTiles=0;
    int32_t tileMetres=0;
    std::vector<SnowMarkedTile> marked; // by x, then z
    bool legalTile(int64_t x,int64_t z)const noexcept; // in the world where things collide
    SnowRefinedTile tile(int32_t x,int32_t z)const noexcept;
    bool valid()const noexcept;
};
bool initSnowRefinementPlan(uint32_t base,int32_t tileMetres,SnowRefinementConfig cfg,SnowRefinementPlan& out);
// Marks the tiles that the rectangles touch, edges included. False leaves the plan as it is: too many tiles, or a rectangle is upside down.
bool markSnowRefinementRects(SnowRefinementPlan& plan,std::span<const RectCm> rects);
inline bool markSnowRefinementRect(SnowRefinementPlan& plan,int64_t minX,int64_t minZ,int64_t maxX,int64_t maxZ){
    const RectCm rect{minX,minZ,maxX,maxZ};
    return markSnowRefinementRects(plan,{&rect,1});
}
} // namespace nemi::terraweave

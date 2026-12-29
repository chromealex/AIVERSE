#pragma once
// Snow heights of cells in whole centimetres, blended between their middles. In Fledge: engine/fledge/snow_ground.fdg, SnowGround.cpp.
#include "TerraWeave.h"
#include <cstdint>
#include <optional>
#include <vector>

namespace nemi::terraweave {
struct SnowHeightLattice {
    int32_t originX=0,originZ=0,width=0,height=0,cellMetres=1;
    std::vector<uint16_t> depthsCm;
    static constexpr int64_t worldLimitCm=1000000000;
    static constexpr uint64_t maxCells=262144;
    bool valid()const noexcept {
        return width>0&&height>0&&cellMetres>0&&
               uint64_t(width)*uint64_t(height)==depthsCm.size()&&depthsCm.size()<=maxCells;
    }
    bool sameGrid(const SnowHeightLattice& b)const noexcept{
        return originX==b.originX&&originZ==b.originZ&&width==b.width&&
               height==b.height&&cellMetres==b.cellMetres;
    }
    bool sameGeometry(const SnowHeightLattice& b)const noexcept{
        return sameGrid(b)&&depthsCm==b.depthsCm;
    }
    int32_t offsetCm(int64_t xCm,int64_t zCm)const noexcept; // 0 outside
};
// Where the ground changes; a changed cell reaches one cell to each side of its middle. Bounds are inclusive for tile-edge overlap.
// Nullopt = full invalidation.
std::optional<std::vector<RectCm>> snowLatticeDirty(const SnowHeightLattice& old,const SnowHeightLattice& next);
} // namespace nemi::terraweave

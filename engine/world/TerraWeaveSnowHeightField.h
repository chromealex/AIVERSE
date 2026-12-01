#pragma once
// Immutable derived snow heights for TerraWeave's planar terrain owner.
// No soil mutation, no new snow mass, no render-time simulation.
// Fixed/int math, global cell-centred bilinear interpolation; outside
// PHYSIS coverage is zero. Exact shared-coordinate samples across tiles.
#include "../physis/Physis.h"
#include "TerraWeave.h"
#include "TerraWeaveSnowLattice.h"
#include <algorithm>
#include <memory>
#include <optional>
#include <vector>

namespace aiverse::terraweave {
// Keep standalone interpolation limits tied to both canonical owners.
static_assert(SnowHeightLattice::worldLimitCm==kWorldLimitCm);
static_assert(SnowHeightLattice::maxCells==physis::snowpackMaxCells);
struct SnowHeightField : SnowHeightLattice {
    uint64_t climateTick=0;
};
// Capture at the completed PHYSIS barrier. Missing/dead cells have zero
// snow; malformed live cells reject the ENTIRE capture. Dormant cells
// retain their committed depth. Empty non-snow worlds are not a valid input.
inline std::shared_ptr<const SnowHeightField> freezeSnowHeightField(const World& world){
    const auto* climate=world.resourceConst<physis::State>();
    const auto* snow=world.resourceConst<physis::SnowpackState>();
    if(!climate||!snow||!physis::validSnowpackConfig(snow->config)||snow->lastTick!=climate->tick||
       climate->settings.width<=0||climate->settings.height<=0||
       climate->settings.cellSizeMeters<=0||climate->cells.size()>physis::snowpackMaxCells||
       int64_t(climate->settings.originX)+climate->settings.width>std::numeric_limits<int32_t>::max()||
       int64_t(climate->settings.originZ)+climate->settings.height>std::numeric_limits<int32_t>::max()||
       uint64_t(climate->settings.width)*uint64_t(climate->settings.height)!=climate->cells.size())
        return {};
    auto out=std::make_shared<SnowHeightField>();
    const auto& s=climate->settings;
    out->originX=s.originX;out->originZ=s.originZ;out->width=s.width;
    out->height=s.height;out->cellMetres=s.cellSizeMeters;out->climateTick=climate->tick;
    out->depthsCm.resize(climate->cells.size());
    for(size_t i=0;i<climate->cells.size();++i){
        const auto e=climate->cells[i];
        if(!world.alive(e))continue;
        const auto* c=world.tryGetConst<physis::Cell>(e);
        physis::SnowSurfaceSample value;
        if(!c||c->x!=s.originX+int32_t(i%size_t(s.width))||
           c->z!=s.originZ+int32_t(i/size_t(s.width))||
           !physis::snowSurfaceAt(world,e,value)||value.depth>Fixed::fromInt(200))
            return {};
        out->depthsCm[i]=uint16_t((value.depth.raw*100+Fixed::kOne/2)/Fixed::kOne);
    }
    return out;
}

// A changed sample can affect interpolation one cell either side of its
// centre. Merge into row runs, including zero->snow and snow->zero. Bounds
// are inclusive for tile-edge comparisons. A changed grid needs full
// invalidation, represented by nullopt, NOT an empty dirty list.
inline std::optional<std::vector<RectCm>> snowHeightDirty(const SnowHeightField& old,
                                                         const SnowHeightField& next){
    return snowLatticeDirty<RectCm>(old,next);
}
} // namespace aiverse::terraweave

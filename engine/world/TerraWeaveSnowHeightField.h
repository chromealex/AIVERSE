#pragma once
// Immutable derived snow heights for TerraWeave's planar terrain owner.
// No soil mutation, no new snow mass, no render-time simulation.
// Fixed/int math, global cell-centred bilinear interpolation; outside
// PHYSIS coverage is zero. Exact shared-coordinate samples across tiles.
#include "../physis/Physis.h"
#include "TerraWeave.h"
#include <algorithm>
#include <memory>
#include <optional>
#include <vector>

namespace aiverse::terraweave {
struct SnowHeightField {
    int32_t originX=0,originZ=0,width=0,height=0,cellMetres=1;
    uint64_t climateTick=0;
    // Quantized centimetres of physical depth (not SWE or optical depth).
    std::vector<uint16_t> depthsCm;
    bool valid()const noexcept{
        return width>0&&height>0&&cellMetres>0&&
            uint64_t(width)*uint64_t(height)==depthsCm.size()&&depthsCm.size()<=physis::snowpackMaxCells;
    }
    bool sameGrid(const SnowHeightField& b)const noexcept{
        return originX==b.originX&&originZ==b.originZ&&width==b.width&&
               height==b.height&&cellMetres==b.cellMetres;
    }
    bool sameGeometry(const SnowHeightField& b)const noexcept{
        return sameGrid(b)&&depthsCm==b.depthsCm;
    }
    int32_t at(int64_t x,int64_t z)const noexcept{
        const int64_t lx=x-originX,lz=z-originZ;
        if(lx<0||lz<0||lx>=width||lz>=height)return 0;
        return depthsCm[size_t(lz)*size_t(width)+size_t(lx)];
    }
    int32_t offsetCm(int64_t xCm,int64_t zCm)const noexcept {
        if(!valid()||
           xCm< -kWorldLimitCm||xCm>kWorldLimitCm||zCm< -kWorldLimitCm||zCm>kWorldLimitCm)
            return 0;
        const int64_t step=int64_t(cellMetres)*100,half=step/2;
        const int64_t x=physis::floorDiv(xCm-half,step),z=physis::floorDiv(zCm-half,step);
        const int64_t u=(xCm-half-x*step)*Fixed::kOne/step;
        const int64_t v=(zCm-half-z*step)*Fixed::kOne/step;
        const int64_t one=Fixed::kOne;
        const int64_t h0=int64_t(at(x,z))*(one-u)+int64_t(at(x+1,z))*u;
        const int64_t h1=int64_t(at(x,z+1))*(one-u)+int64_t(at(x+1,z+1))*u;
        return int32_t((h0*(one-v)+h1*v+one*one/2)/(one*one));
    }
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
    if(!old.valid()||!next.valid()||!old.sameGrid(next))return {};
    std::vector<RectCm> out;
    const int64_t step=int64_t(next.cellMetres)*100,half=step/2;
    for(int32_t z=0;z<next.height;++z){
        for(int32_t x=0;x<next.width;){
            const auto idx=size_t(z)*size_t(next.width)+size_t(x);
            if(old.depthsCm[idx]==next.depthsCm[idx]){++x;continue;}
            const int32_t first=x++;
            while(x<next.width&&old.depthsCm[size_t(z)*size_t(next.width)+size_t(x)]!=
                  next.depthsCm[size_t(z)*size_t(next.width)+size_t(x)])++x;
            // Keep computation bounded even for very fragmented fields.
            if(out.size()>=4096)return {};
            // Grid origin may be far outside TerraWeave's admitted extent;
            // clamp before multiplying so arbitrary PHYSIS coordinates do
            // not overflow signed centimetres.
            const auto cm=[&](int64_t v){
                const int64_t limit=kWorldLimitCm/step+3;
                return std::clamp(v,-limit,limit)*step;
            };
            const int64_t rz=int64_t(next.originZ)+z;
            out.push_back({cm(int64_t(next.originX)+first)-half,cm(rz)-half,
                           cm(int64_t(next.originX)+x)+half,cm(rz+1)+half});
        }
    }
    return out;
}
} // namespace aiverse::terraweave

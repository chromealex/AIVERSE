#pragma once
// Standalone integer snow height lattice. Derived geometry only.
// Samples are centimetres; interpolate cell centres in Q16, outside zero.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

namespace aiverse::terraweave {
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
    int32_t at(int64_t x,int64_t z)const noexcept{
        const int64_t lx=x-originX,lz=z-originZ;
        if(lx<0||lz<0||lx>=width||lz>=height)return 0;
        return depthsCm[std::size_t(lz)*std::size_t(width)+std::size_t(lx)];
    }
    int32_t offsetCm(int64_t xCm,int64_t zCm)const noexcept{
        if(!valid()||xCm< -worldLimitCm||xCm>worldLimitCm||
           zCm< -worldLimitCm||zCm>worldLimitCm)return 0;
        const int64_t step=int64_t(cellMetres)*100,half=step/2;
        const auto floor=[](int64_t n,int64_t d){return n/d-(n%d<0?1:0);};
        const int64_t x=floor(xCm-half,step),z=floor(zCm-half,step);
        constexpr int64_t one=65536;
        const int64_t u=(xCm-half-x*step)*one/step;
        const int64_t v=(zCm-half-z*step)*one/step;
        const int64_t h0=int64_t(at(x,z))*(one-u)+int64_t(at(x+1,z))*u;
        const int64_t h1=int64_t(at(x,z+1))*(one-u)+int64_t(at(x+1,z+1))*u;
        return int32_t((h0*(one-v)+h1*v+one*one/2)/(one*one));
    }
};
// Changed cell influence extends one cell either side of its centre.
// Rect is the owner's four-coordinate aggregate (minX,minZ,maxX,maxZ).
// Bounds are inclusive for tile-edge overlap. Nullopt = full invalidation.
template<class Rect>
inline std::optional<std::vector<Rect>> snowLatticeDirty(const SnowHeightLattice& old,
                                                        const SnowHeightLattice& next){
    if(!old.valid()||!next.valid()||!old.sameGrid(next))return {};
    std::vector<Rect> out;
    const int64_t step=int64_t(next.cellMetres)*100,half=step/2;
    for(int32_t z=0;z<next.height;++z){
        for(int32_t x=0;x<next.width;){
            const auto idx=std::size_t(z)*std::size_t(next.width)+std::size_t(x);
            if(old.depthsCm[idx]==next.depthsCm[idx]){++x;continue;}
            const int32_t first=x++;
            while(x<next.width&&old.depthsCm[std::size_t(z)*std::size_t(next.width)+std::size_t(x)]!=
                  next.depthsCm[std::size_t(z)*std::size_t(next.width)+std::size_t(x)])++x;
            if(out.size()>=4096)return {};
            // Clamp extreme source coordinates before conversion to cm.
            const auto cm=[&](int64_t v){
                const int64_t limit=SnowHeightLattice::worldLimitCm/step+3;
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

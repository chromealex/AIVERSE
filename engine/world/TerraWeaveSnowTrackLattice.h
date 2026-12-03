#pragma once
// Sparse fine snow relief for the existing planar height overlay.
// Depressions and mean corrections are centimetre presentation samples;
// never feed them back into authoritative SWE, density or load forces.
#include "TerraWeaveSnowLattice.h"
#include <map>
#include <utility>
#include <limits>

namespace aiverse::terraweave {
struct SnowTrackLattice {
    using Key=std::pair<int64_t,int64_t>; // global lattice x,z
    using Values=std::map<Key,uint16_t>;
    uint32_t subdivisions=0; // zero disables fine relief
    Values depressions,meanCorrections;
    bool operator==(const SnowTrackLattice&)const=default;

    static int64_t floor(int64_t n,int64_t d)noexcept{return n/d-(n%d<0?1:0);}
    // The global lattice is continuous across climate cells, negative
    // coordinates and terrain tile seams. Quantize only the final sample.
    static int32_t sample(const Values& values,int64_t xCm,int64_t zCm,
                          int32_t cellMetres,uint32_t scale)noexcept{
        constexpr int64_t one=65536,limit=SnowHeightLattice::worldLimitCm;
        if(values.empty()||cellMetres<=0||!scale||scale>1024||
           xCm< -limit||xCm>limit||zCm< -limit||zCm>limit)return 0;
        const int64_t step=int64_t(cellMetres)*100;
        const int64_t gx=floor(xCm*int64_t(scale)*one,step)-one/2;
        const int64_t gz=floor(zCm*int64_t(scale)*one,step)-one/2;
        const int64_t x=floor(gx,one),z=floor(gz,one),u=gx-x*one,v=gz-z*one;
        const auto at=[&](int64_t i,int64_t j)->int64_t{
            const auto it=values.find({i,j});return it==values.end()?0:it->second;
        };
        const int64_t a=at(x,z)*(one-u)+at(x+1,z)*u;
        const int64_t b=at(x,z+1)*(one-u)+at(x+1,z+1)*u;
        return int32_t((a*(one-v)+b*v+one*one/2)/(one*one));
    }
    int32_t offsetCm(int32_t base,int64_t xCm,int64_t zCm,int32_t cellMetres)const noexcept{
        if(base<=0||!subdivisions||subdivisions>1024)return base;
        // The coarse mean already includes physical compaction. Add a
        // small approximate mean correction before subtracting local shape
        // so the residual is not interpreted as another mass/bulk loss.
        const auto mean=sample(meanCorrections,xCm,zCm,cellMetres,1);
        const auto depression=sample(depressions,xCm,zCm,cellMetres,subdivisions);
        return std::clamp(base+mean-depression,0,20000);
    }
};

// Include all changed/removed fine samples AND mean-correction samples.
// Every sample affects the interval one lattice spacing around its
// centre; round bounds outwards. Nullopt asks for full invalidation.
template<class Rect>
inline bool appendSnowTrackDirty(const SnowTrackLattice& old,const SnowTrackLattice& next,
                                int32_t cellMetres,std::vector<Rect>& out){
    if(cellMetres<=0||old.subdivisions!=next.subdivisions||next.subdivisions>1024)return false;
    if(!next.subdivisions)return old.depressions.empty()&&next.depressions.empty()&&
        old.meanCorrections.empty()&&next.meanCorrections.empty();
    const int64_t step=int64_t(cellMetres)*100;
    const auto changed=[&](const SnowTrackLattice::Values& a,const SnowTrackLattice::Values& b,uint32_t scale){
        auto i=a.begin(),j=b.begin();
        while(i!=a.end()||j!=b.end()){
            SnowTrackLattice::Key key;
            if(j==b.end()||(i!=a.end()&&i->first<j->first)){key=i->first;++i;}
            else if(i==a.end()||j->first<i->first){key=j->first;++j;}
            else {
                if(i->second==j->second){++i;++j;continue;}
                key=i->first;++i;++j;
            }
            if(out.size()>=4096)return false;
            const int64_t limit=SnowHeightLattice::worldLimitCm*int64_t(scale)/step+4;
            const auto bound=[&](int64_t p,int64_t delta){
                return SnowTrackLattice::floor((2*std::clamp(p,-limit,limit)+delta)*step,2*int64_t(scale));
            };
            out.push_back({bound(key.first,-1)-1,bound(key.second,-1)-1,
                           bound(key.first,3)+2,bound(key.second,3)+2});
        }
        return true;
    };
    return changed(old.depressions,next.depressions,next.subdivisions)&&
           changed(old.meanCorrections,next.meanCorrections,1);
}
} // namespace aiverse::terraweave

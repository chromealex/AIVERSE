#pragma once
// Camera-independent snow contact refinement. Integer chart topology only.
// A fine tile uses a nested grid. On an unrefined edge collapse boundary
// vertices to the canonical coarse vertices; omit zero-area triangles.
// Both owners then share the actual edge segments, not just interpolated Y.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <utility>

namespace aiverse::terraweave {
constexpr uint8_t snowEdgeWest=1,snowEdgeEast=2,snowEdgeSouth=4,snowEdgeNorth=8;
constexpr uint8_t snowAllEdges=15;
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
inline bool validSnowNestedGrid(uint32_t base,uint32_t fine,uint8_t edges)noexcept{
    return base>=2&&fine>base&&fine<=129&&(fine-1)%(base-1)==0&&
        (fine-1)/(base-1)<=8&&!(edges&~snowAllEdges);
}
inline uint32_t snowNestedTriangleCount(uint32_t base,uint32_t fine,uint8_t edges)noexcept{
    if(!validSnowNestedGrid(base,fine,edges))return 0;
    uint32_t coarseEdges=0;
    for(uint8_t bit=1;bit<=8;bit<<=1)coarseEdges+=(edges&bit)==0;
    return 2*(fine-1)*(fine-1)-coarseEdges*(fine-base);
}
struct SnowGridTriangle {uint32_t a=0,b=0,c=0;};
template<class Visitor>
inline bool visitSnowNestedTriangles(uint32_t base,uint32_t fine,uint8_t edges,Visitor&& visit){
    const auto expected=snowNestedTriangleCount(base,fine,edges);
    if(!expected)return false;
    const uint32_t end=fine-1,ratio=end/(base-1);
    const auto vertex=[&](uint32_t x,uint32_t z){
        if((x==0&&!(edges&snowEdgeWest))||(x==end&&!(edges&snowEdgeEast)))z=z/ratio*ratio;
        if((z==0&&!(edges&snowEdgeSouth))||(z==end&&!(edges&snowEdgeNorth)))x=x/ratio*ratio;
        return z*fine+x;
    };
    uint32_t count=0;
    const auto emit=[&](uint32_t a,uint32_t b,uint32_t c){
        const int ax=int(a%fine),az=int(a/fine),bx=int(b%fine),bz=int(b/fine),cx=int(c%fine),cz=int(c/fine);
        const int cross=(bz-az)*(cx-ax)-(bx-ax)*(cz-az); // +Y winding
        if(cross<0)return false;
        if(cross){visit(SnowGridTriangle{a,b,c});++count;}
        return true;
    };
    for(uint32_t z=0;z<end;++z)for(uint32_t x=0;x<end;++x){
        const auto a=vertex(x,z),b=vertex(x+1,z),c=vertex(x+1,z+1),d=vertex(x,z+1);
        if(!emit(a,c,b)||!emit(a,d,c))return false;
    }
    return count==expected;
}

struct SnowRefinementPlan {
    using Key=std::pair<int32_t,int32_t>;
    uint32_t base=0,fine=0,reservedIds=0,maxMarkedTiles=0;
    int32_t tileMetres=0;
    std::map<Key,uint8_t> marked;
    static int64_t floor(int64_t n,int64_t d)noexcept{return n/d-(n%d<0?1:0);}
    bool legalTile(int64_t x,int64_t z)const noexcept{
        if(tileMetres<16||tileMetres>4096||x<-100000000||x>100000000||z<-100000000||z>100000000)return false;
        const int64_t s=int64_t(tileMetres)*100;
        return x*s>=-snowRefinementWorldLimitCm&&x*s<=snowRefinementWorldLimitCm-s&&
               z*s>=-snowRefinementWorldLimitCm&&z*s<=snowRefinementWorldLimitCm-s;
    }
    SnowRefinedTile tile(int32_t x,int32_t z)const noexcept{
        const auto it=marked.find({x,z});
        return it==marked.end()?SnowRefinedTile{base,0}:SnowRefinedTile{fine,it->second};
    }
    bool valid()const noexcept{
        if(tileMetres<16||tileMetres>4096||!validSnowNestedGrid(base,fine,0)||
           reservedIds<2*(fine-1)*(fine-1)||reservedIds>65534||
           !maxMarkedTiles||maxMarkedTiles>4096||marked.size()>maxMarkedTiles)return false;
        for(const auto& [key,mask]:marked){
            const auto [x,z]=key;
            if(!legalTile(x,z)||(mask&~snowAllEdges))return false;
            const auto match=[&](uint8_t bit,int64_t nx,int64_t nz,uint8_t opposite){
                if(!legalTile(nx,nz))return true;
                const auto n=marked.find({int32_t(nx),int32_t(nz)});
                return bool(mask&bit)==(n!=marked.end()&&bool(n->second&opposite));
            };
            if(!match(snowEdgeWest,int64_t(x)-1,z,snowEdgeEast)||
               !match(snowEdgeEast,int64_t(x)+1,z,snowEdgeWest)||
               !match(snowEdgeSouth,x,int64_t(z)-1,snowEdgeNorth)||
               !match(snowEdgeNorth,x,int64_t(z)+1,snowEdgeSouth))return false;
        }
        return true;
    }
};
inline bool initSnowRefinementPlan(uint32_t base,int32_t tileMetres,SnowRefinementConfig cfg,SnowRefinementPlan& out){
    if(base<2||base>129||cfg.factor<2||cfg.factor>8)return false;
    SnowRefinementPlan next;
    next.base=base;next.fine=(base-1)*cfg.factor+1;next.tileMetres=tileMetres;
    next.reservedIds=cfg.reservedIdsPerTile;next.maxMarkedTiles=cfg.maxMarkedTiles;
    if(!next.valid())return false;
    out=std::move(next);return true;
}
// Inclusive physical support rectangle. The caller discards the candidate
// plan on failure. Mark the same edge from either side independently of
// streaming/pins. Clamp to supported collision extent before arithmetic.
inline bool markSnowRefinementRect(SnowRefinementPlan& plan,int64_t minX,int64_t minZ,int64_t maxX,int64_t maxZ){
    if(minX>maxX||minZ>maxZ||plan.tileMetres<16||plan.tileMetres>4096||
       !plan.maxMarkedTiles||plan.maxMarkedTiles>4096)return false;
    constexpr int64_t lim=snowRefinementWorldLimitCm;
    if(maxX< -lim||maxZ< -lim||minX>lim||minZ>lim)return true;
    minX=std::max(minX,-lim);minZ=std::max(minZ,-lim);
    maxX=std::min(maxX,lim);maxZ=std::min(maxZ,lim);
    const int64_t s=int64_t(plan.tileMetres)*100;
    const int64_t legalMin=-(lim/s); // ceil(-lim/s) for positive s
    const int64_t legalMax=SnowRefinementPlan::floor(lim-s,s);
    const int64_t x0=std::max(legalMin,SnowRefinementPlan::floor(minX-1,s));
    const int64_t z0=std::max(legalMin,SnowRefinementPlan::floor(minZ-1,s));
    const int64_t x1=std::min(legalMax,SnowRefinementPlan::floor(maxX,s));
    const int64_t z1=std::min(legalMax,SnowRefinementPlan::floor(maxZ,s));
    if(x1<x0||z1<z0)return true;
    if(uint64_t(x1-x0+1)*uint64_t(z1-z0+1)>plan.maxMarkedTiles)return false;
    for(int64_t z=z0;z<=z1;++z)for(int64_t x=x0;x<=x1;++x){
        const int64_t ox=x*s,oz=z*s;
        uint8_t edges=0;
        if(minX<=ox&&ox<=maxX)edges|=snowEdgeWest;
        if(minX<=ox+s&&ox+s<=maxX)edges|=snowEdgeEast;
        if(minZ<=oz&&oz<=maxZ)edges|=snowEdgeSouth;
        if(minZ<=oz+s&&oz+s<=maxZ)edges|=snowEdgeNorth;
        const auto key=SnowRefinementPlan::Key{int32_t(x),int32_t(z)};
        if(plan.marked.size()>=plan.maxMarkedTiles&&!plan.marked.contains(key))return false;
        plan.marked[key]|=edges;
    }
    return true;
}
} // namespace aiverse::terraweave

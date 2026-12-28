#pragma once
#include "GridLinks.h"
#include "engine/fledge/GridWays.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace nemi::nav {

// Grid navigation on 8-connected grids: the searches of the Fledge package
// `navigation` (engine/fledge/GridWays.h) for a NavGrid with GridLinks. All
// costs are integers and every tie is broken by cell index / neighbour order,
// so results are identical on every platform and the GPU twins
// (GpuGridNavigation.h, GpuGridPathQueries.h) give the same.
//
// Step rules (the classic grid rules MapGrid uses): straight step 10, diagonal
// 14, multiplied by the cost of the cell entered (1..255, 0 = blocked); a
// diagonal step needs both orthogonal cells passable (no corner cutting).
// Neighbour order k: E, W, S(+y), N(-y), SE, SW, NE, NW.
inline constexpr uint32_t kGridInfinity=0xffffffffu;
inline constexpr std::array<int,8> kGridDx{1,-1,0,0,1,-1,1,-1};
inline constexpr std::array<int,8> kGridDy{0,0,1,-1,1,1,-1,-1};

struct NavGrid {
    uint32_t width=0,height=0;
    std::vector<uint8_t> cost;   // per cell, 0 = blocked
    NavGrid()=default;
    NavGrid(uint32_t w,uint32_t h,uint8_t fill=1):width(w),height(h),cost(size_t(w)*h,fill){
        if(!w||!h||uint64_t(w)*h>0x7fffffffu)throw std::invalid_argument("invalid nav grid");
    }
    uint32_t cells()const{return width*height;}
    bool passable(int x,int y)const{return x>=0&&y>=0&&uint32_t(x)<width&&uint32_t(y)<height&&cost[size_t(y)*width+uint32_t(x)]!=0;}
    // Step u -> neighbour k: target cell (or -1) and cost.
    int32_t step(uint32_t u,int k,uint32_t& c)const{
        const int x=int(u%width),y=int(u/width),nx=x+kGridDx[size_t(k)],ny=y+kGridDy[size_t(k)];
        if(!passable(nx,ny))return -1;
        if(k>=4&&(!passable(nx,y)||!passable(x,ny)))return -1;
        const uint32_t v=uint32_t(ny)*width+uint32_t(nx);
        c=(k>=4?14u:10u)*cost[v];
        return int32_t(v);
    }
};

inline fledge::GridCosts gridCosts(const NavGrid& g,const GridLinks* links=nullptr){
    fledge::GridCosts out{g.width,g.height,g.cost,{}};
    if(links)for(const GridLink& l:links->links())out.joins.push_back({l.from,l.to,l.cost,l.bidirectional,l.ticks,l.enabled});
    return out;
}

// viaLink (only with links): per cell of the path, link index + 1 when the
// step into that cell crossed an off-mesh link, else 0.
struct GridPath {std::vector<uint32_t> cells;uint32_t cost=kGridInfinity;std::vector<uint32_t> viaLink;bool found()const{return cost!=kGridInfinity;}};

inline GridPath gridPathOf(const fledge::GridWay& way,bool links){
    GridPath out;
    if(!way.found())return out;
    out.cost=uint32_t(std::min<int64_t>(way.cost,kGridInfinity-1));
    out.cells.assign(way.cells.begin(),way.cells.end());
    if(links)for(int32_t join:way.joins)out.viaLink.push_back(uint32_t(join+1));
    return out;
}
// One path. GridSearch::Free gives only the turns, each in line of sight of
// the one before; all others give every cell.
inline GridPath gridFind(const NavGrid& g,fledge::GridSearch search,uint32_t start,uint32_t goal,const GridLinks* links=nullptr){
    if(start>=g.cells()||goal>=g.cells())return {};
    return gridPathOf(fledge::gridWay(gridCosts(g,links),search,int32_t(start),int32_t(goal)),links&&!links->empty());
}
inline GridPath gridAStar(const NavGrid& g,uint32_t start,uint32_t goal,const GridLinks* links=nullptr){
    return gridFind(g,fledge::GridSearch::Cheapest,start,goal,links);
}

// Integration field: value[x] = cost of the cheapest path from x into any goal
// (goal cells 0, unreachable kGridInfinity), and the directions that follow it:
// the neighbour k (0..7), kGridFlowLink + e for the off-mesh edge e (GridLinks
// edge index), kGridFlowNone for goals, blocked and unreachable cells. The GPU
// twin writes the same values and codes.
inline constexpr uint32_t kGridFlowLink=8,kGridFlowNone=0xffffffffu;
struct GridFlow {std::vector<uint32_t> cost,direction;};
inline GridFlow gridFlow(const NavGrid& g,const std::vector<uint32_t>& goals,const GridLinks* links=nullptr){
    std::vector<int32_t> to;
    for(uint32_t c:goals)if(c<g.cells())to.push_back(int32_t(c));
    const auto field=fledge::gridField(gridCosts(g,links),to);
    GridFlow out;
    out.cost.reserve(g.cells());out.direction.assign(g.cells(),kGridFlowNone);
    for(int64_t v:field.cost)out.cost.push_back(v<0?kGridInfinity:uint32_t(v));
    for(uint32_t x=0;x<g.cells();++x){
        const int32_t next=field.next[x];
        if(next<0)continue;
        uint32_t best=kGridInfinity;
        for(int k=0;k<8;++k){
            uint32_t c=0;
            if(g.step(x,k,c)==next){best=c;out.direction[x]=uint32_t(k);}
        }
        if(links)links->forOut(x,[&](uint32_t e){
            const auto& l=links->edge(e);
            if(l.to==uint32_t(next)&&links->enabled(e)&&l.cost<best){best=l.cost;out.direction[x]=kGridFlowLink+e;}
        });
    }
    return out;
}

// Cost of walking a cell path with the step rules; kGridInfinity if a step is illegal.
inline uint32_t gridPathCost(const NavGrid& g,const std::vector<uint32_t>& cells){
    if(cells.empty())return kGridInfinity;
    uint64_t sum=0;
    for(size_t i=1;i<cells.size();++i){
        bool ok=false;
        for(int k=0;k<8&&!ok;++k){uint32_t c=0;if(g.step(cells[i-1],k,c)==int32_t(cells[i])){sum+=c;ok=true;}}
        if(!ok)return kGridInfinity;
    }
    return uint32_t(std::min<uint64_t>(sum,kGridInfinity-1));
}

// Cost of a cell path whose steps may cross off-mesh links (viaLink as in GridPath).
inline uint32_t gridPathCostLinked(const NavGrid& g,const std::vector<uint32_t>& cells,const std::vector<uint32_t>& viaLink,const GridLinks& links){
    if(cells.empty()||viaLink.size()!=cells.size())return kGridInfinity;
    uint64_t sum=0;
    for(size_t i=1;i<cells.size();++i){
        if(viaLink[i]){
            const GridLink& l=links.link(viaLink[i]-1);
            const bool fwd=l.from==cells[i-1]&&l.to==cells[i],back=l.bidirectional&&l.to==cells[i-1]&&l.from==cells[i];
            if(!l.enabled||!(fwd||back)||!g.cost[cells[i]])return kGridInfinity;
            sum+=l.cost;continue;
        }
        bool ok=false;
        for(int k=0;k<8&&!ok;++k){uint32_t c=0;if(g.step(cells[i-1],k,c)==int32_t(cells[i])){sum+=c;ok=true;}}
        if(!ok)return kGridInfinity;
    }
    return uint32_t(std::min<uint64_t>(sum,kGridInfinity-1));
}

} // namespace nemi::nav

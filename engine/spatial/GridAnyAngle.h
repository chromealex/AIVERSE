#pragma once
#include "BestFirstSearch.h"
#include "GridLineOfSight.h"
#include "GridPathfinding.h"
#include <cstdint>
#include <tuple>
#include <vector>

namespace aiverse::spatial {

// Any-angle grid paths (SPATIUM stage 46): line of sight, Theta* (Nash et al.,
// "Theta*: Any-Angle Path Planning on Grids") and string pulling on NavGrid.
// Any-angle paths run through cell centres on the grid's passability (cost 0
// = blocked; cell weights are not used); a segment is legal when
// gridLineWalk accepts it with NavGrid's step rule (no corner cutting).
// Lengths are integers: gridEuclid(a, b) = floor(sqrt(100 * (dx^2 + dy^2))),
// so a straight step is 10 and a diagonal 14 like the grid costs. Every value
// is integer and every tie is broken by (f, h, cell), so results are
// identical on all platforms and in the GPU twin (GpuGridPathQueries.h).
inline constexpr uint32_t kGridAnyAngleMaxSide=4096;   // keeps 100 * (dx^2 + dy^2) in 32 bits

inline uint32_t gridIsqrt(uint32_t v){
    uint32_t res=0,bit=1u<<30;
    while(bit>v)bit>>=2;
    while(bit){
        if(v>=res+bit){v-=res+bit;res=(res>>1)+bit;}
        else res>>=1;
        bit>>=2;
    }
    return res;
}
inline uint32_t gridEuclid(const NavGrid& g,uint32_t a,uint32_t b){
    const int dx=int(a%g.width)-int(b%g.width),dy=int(a/g.width)-int(b/g.width);
    return gridIsqrt(100u*uint32_t(dx*dx+dy*dy));
}
// One king move between adjacent cells with NavGrid's rule.
inline bool gridCanStep(const NavGrid& g,int ax,int ay,int bx,int by){
    if(!g.passable(bx,by))return false;
    if(ax!=bx&&ay!=by&&(!g.passable(bx,ay)||!g.passable(ax,by)))return false;
    return true;
}
inline bool gridLineOfSight(const NavGrid& g,uint32_t a,uint32_t b){
    const int ax=int(a%g.width),ay=int(a/g.width),bx=int(b%g.width),by=int(b/g.width);
    auto pass=[&](int x,int y){return g.passable(x,y);};
    return gridLineWalk(ax,ay,bx,by,pass,pass,[&](int x0,int y0,int x1,int y1){return gridCanStep(g,x0,y0,x1,y1);});
}

struct GridAnyPath {
    std::vector<uint32_t> vertices;   // start .. goal, each consecutive pair in line of sight
    uint32_t cost=kGridInfinity;      // sum of gridEuclid over the segments
    uint32_t expanded=0;
    bool found()const{return cost!=kGridInfinity;}
};
inline uint32_t gridAnyPathLength(const NavGrid& g,const std::vector<uint32_t>& v){
    uint64_t s=0;
    for(size_t i=1;i<v.size();++i)s+=gridEuclid(g,v[i-1],v[i]);
    return uint32_t(std::min<uint64_t>(s,kGridInfinity-1));
}

// Basic Theta*: A* over the 8-connected grid where a successor may take its
// parent's parent when the two see each other. maxExpanded bounds the work
// (0 = unbounded); a budget hit returns not found.
inline GridAnyPath gridThetaStar(const NavGrid& g,uint32_t start,uint32_t goal,uint32_t maxExpanded=0){
    GridAnyPath out;
    if(g.width>kGridAnyAngleMaxSide||g.height>kGridAnyAngleMaxSide)throw std::invalid_argument("Theta* grid too large");
    if(start>=g.cells()||goal>=g.cells()||!g.cost[start]||!g.cost[goal])return out;
    const uint32_t n=g.cells();
    std::vector<uint32_t> gs(n,kGridInfinity),parent(n,kGridInfinity);
    std::vector<uint8_t> closed(n,0);
    using QE=std::tuple<uint32_t,uint32_t,uint32_t>;   // f, h, cell
    SearchFrontier<QE> open;
    gs[start]=0;parent[start]=start;
    open.push({gridEuclid(g,start,goal),gridEuclid(g,start,goal),start});
    bool reached=false;
    runBestFirstSearch(open,maxExpanded?size_t(maxExpanded):~size_t(0),
        [&](const QE& e){
            const uint32_t u=std::get<2>(e);
            if(closed[u]||std::get<0>(e)!=gs[u]+std::get<1>(e))return SearchStep::Skip;
            closed[u]=1;++out.expanded;
            if(u==goal){reached=true;return SearchStep::Stop;}
            return SearchStep::Expand;
        },
        [&](const QE& e,auto& q){
            const uint32_t u=std::get<2>(e),p=parent[u];
            for(int k=0;k<8;++k){
                uint32_t c=0;const int32_t sv=g.step(u,k,c);
                if(sv<0)continue;
                const uint32_t v=uint32_t(sv);
                if(closed[v])continue;
                uint32_t nd,np;
                if(gridLineOfSight(g,p,v)){nd=gs[p]+gridEuclid(g,p,v);np=p;}
                else{nd=gs[u]+gridEuclid(g,u,v);np=u;}
                if(nd<gs[v]){
                    gs[v]=nd;parent[v]=np;
                    const uint32_t h=gridEuclid(g,v,goal);
                    q.push({nd+h,h,v});
                }
            }
        });
    if(!reached)return out;
    out.cost=gs[goal];
    for(uint32_t c=goal;;c=parent[c]){out.vertices.push_back(c);if(c==start)break;}
    std::reverse(out.vertices.begin(),out.vertices.end());
    return out;
}

// String pulling of a cell path on NavGrid with the shared greedy window
// (stringPullIndices): the result starts at cells[0] and keeps only the
// cells needed for line of sight.
inline std::vector<uint32_t> gridStringPull(const NavGrid& g,const std::vector<uint32_t>& cells,size_t window=~size_t(0)){
    std::vector<uint32_t> out;
    if(cells.empty())return out;
    out.push_back(cells[0]);
    for(size_t j:stringPullIndices(cells.size(),window,[&](size_t i,size_t j){return gridLineOfSight(g,cells[i],cells[j]);}))out.push_back(cells[j]);
    return out;
}

} // namespace aiverse::spatial

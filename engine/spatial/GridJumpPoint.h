#pragma once
#include "BestFirstSearch.h"
#include "GridPathfinding.h"
#include <cstdint>
#include <tuple>
#include <vector>

namespace aiverse::spatial {

// Jump Point Search (SPATIUM stage 46; Harabor & Grastien 2011) on NavGrid
// with NavGrid's step rule (a diagonal needs both orthogonal cells open, so
// paths never cut corners). JPS needs a uniform-cost grid: every open cell
// must have the same cost c (cost 0 = blocked); then step costs are 10c / 14c
// and JPS returns the same optimal cost as gridAStar while expanding only jump
// points. gridJumpPointSearch reports `uniform == false` (and searches
// nothing) on a weighted grid; use gridAStar there.
//
// Pruning and jumping follow the corner-free variant: straight moves stop at
// a cell with a forced neighbour (an open side cell whose cell behind is
// blocked), diagonal moves stop where a straight jump along either component
// finds a jump point. Ties: (f, h, cell). The path is expanded back to every
// grid cell, so it compares with gridAStar / gridPathCost directly. The GPU
// twin (GpuGridPathQueries.h) runs the same search per thread.
struct GridJumpPath {
    std::vector<uint32_t> cells;       // start .. goal, every cell
    std::vector<uint32_t> jumpPoints;  // start .. goal, the expanded jump points on the path
    uint32_t cost=kGridInfinity;
    uint32_t expanded=0;
    bool uniform=true;
    bool found()const{return cost!=kGridInfinity;}
};

namespace grid_jps_detail {
inline bool open(const NavGrid& g,int x,int y){return g.passable(x,y);}
inline bool legal(const NavGrid& g,int x,int y,int dx,int dy){
    if(!open(g,x+dx,y+dy))return false;
    return !(dx&&dy)||(open(g,x+dx,y)&&open(g,x,y+dy));
}
// Straight jump from (x,y) along (dx,0) or (0,dy): first stop cell or -1.
inline int32_t jumpStraight(const NavGrid& g,int x,int y,int dx,int dy,uint32_t goal){
    for(;;){
        if(!legal(g,x,y,dx,dy))return -1;
        x+=dx;y+=dy;
        const uint32_t c=uint32_t(y)*g.width+uint32_t(x);
        if(c==goal)return int32_t(c);
        if(dx){
            if((open(g,x,y-1)&&!open(g,x-dx,y-1))||(open(g,x,y+1)&&!open(g,x-dx,y+1)))return int32_t(c);
        }else{
            if((open(g,x-1,y)&&!open(g,x-1,y-dy))||(open(g,x+1,y)&&!open(g,x+1,y-dy)))return int32_t(c);
        }
    }
}
// Jump from (x,y) along any of the 8 directions.
inline int32_t jump(const NavGrid& g,int x,int y,int dx,int dy,uint32_t goal){
    if(!(dx&&dy))return jumpStraight(g,x,y,dx,dy,goal);
    for(;;){
        if(!legal(g,x,y,dx,dy))return -1;
        x+=dx;y+=dy;
        const uint32_t c=uint32_t(y)*g.width+uint32_t(x);
        if(c==goal)return int32_t(c);
        if(jumpStraight(g,x,y,dx,0,goal)>=0||jumpStraight(g,x,y,0,dy,goal)>=0)return int32_t(c);
    }
}
inline int sgn(int v){return (v>0)-(v<0);}
// Pruned successor directions of (x,y) reached from (px,py); all 8 legal at the start.
inline int directions(const NavGrid& g,int x,int y,int px,int py,bool root,int (&out)[8][2]){
    int n=0;
    auto add=[&](int dx,int dy){out[n][0]=dx;out[n][1]=dy;++n;};
    if(root){
        for(int k=0;k<8;++k)if(legal(g,x,y,kGridDx[size_t(k)],kGridDy[size_t(k)]))add(kGridDx[size_t(k)],kGridDy[size_t(k)]);
        return n;
    }
    const int dx=sgn(x-px),dy=sgn(y-py);
    if(dx&&dy){
        const bool v=open(g,x,y+dy),h=open(g,x+dx,y);
        if(v)add(0,dy);
        if(h)add(dx,0);
        if(v&&h&&open(g,x+dx,y+dy))add(dx,dy);
    }else if(dx){
        const bool next=open(g,x+dx,y),top=open(g,x,y+1),bottom=open(g,x,y-1);
        if(next){
            add(dx,0);
            if(top&&open(g,x+dx,y+1))add(dx,1);
            if(bottom&&open(g,x+dx,y-1))add(dx,-1);
        }
        if(top)add(0,1);
        if(bottom)add(0,-1);
    }else{
        const bool next=open(g,x,y+dy),right=open(g,x+1,y),left=open(g,x-1,y);
        if(next){
            add(0,dy);
            if(right&&open(g,x+1,y+dy))add(1,dy);
            if(left&&open(g,x-1,y+dy))add(-1,dy);
        }
        if(right)add(1,0);
        if(left)add(-1,0);
    }
    return n;
}
} // namespace grid_jps_detail

// Uniform cost of the grid's open cells, or 0 when they differ (or none is open).
inline uint32_t gridUniformCost(const NavGrid& g){
    uint32_t c=0;
    for(uint8_t v:g.cost){if(!v)continue;if(!c)c=v;else if(c!=v)return 0;}
    return c;
}

inline GridJumpPath gridJumpPointSearch(const NavGrid& g,uint32_t start,uint32_t goal,uint32_t maxExpanded=0){
    using namespace grid_jps_detail;
    GridJumpPath out;
    const uint32_t unit=gridUniformCost(g);
    if(!unit){out.uniform=false;return out;}
    if(start>=g.cells()||goal>=g.cells()||!g.cost[start]||!g.cost[goal])return out;
    const uint32_t n=g.cells();
    std::vector<uint32_t> gs(n,kGridInfinity),parent(n,kGridInfinity);
    std::vector<uint8_t> closed(n,0);
    using QE=std::tuple<uint32_t,uint32_t,uint32_t>;   // f, h, cell
    SearchFrontier<QE> q;
    auto h=[&](uint32_t c){return gridOctile(g,c,goal)*unit;};
    gs[start]=0;parent[start]=start;q.push({h(start),h(start),start});
    bool reached=false;
    runBestFirstSearch(q,maxExpanded?size_t(maxExpanded):~size_t(0),
        [&](const QE& e){
            const uint32_t u=std::get<2>(e);
            if(closed[u]||std::get<0>(e)!=gs[u]+std::get<1>(e))return SearchStep::Skip;
            closed[u]=1;++out.expanded;
            if(u==goal){reached=true;return SearchStep::Stop;}
            return SearchStep::Expand;
        },
        [&](const QE& e,auto& open){
            const uint32_t u=std::get<2>(e);
            const int x=int(u%g.width),y=int(u/g.width),px=int(parent[u]%g.width),py=int(parent[u]/g.width);
            int dirs[8][2];
            const int count=directions(g,x,y,px,py,u==start,dirs);
            for(int k=0;k<count;++k){
                const int32_t j=jump(g,x,y,dirs[k][0],dirs[k][1],goal);
                if(j<0||closed[uint32_t(j)])continue;
                const uint32_t v=uint32_t(j),nd=gs[u]+gridOctile(g,u,v)*unit;
                if(nd<gs[v]){gs[v]=nd;parent[v]=u;const uint32_t hv=h(v);open.push({nd+hv,hv,v});}
            }
        });
    if(!reached)return out;
    out.cost=gs[goal];
    for(uint32_t c=goal;;c=parent[c]){out.jumpPoints.push_back(c);if(c==start)break;}
    std::reverse(out.jumpPoints.begin(),out.jumpPoints.end());
    out.cells.push_back(start);
    for(size_t i=1;i<out.jumpPoints.size();++i){
        int x=int(out.jumpPoints[i-1]%g.width),y=int(out.jumpPoints[i-1]/g.width);
        const int tx=int(out.jumpPoints[i]%g.width),ty=int(out.jumpPoints[i]/g.width);
        const int dx=sgn(tx-x),dy=sgn(ty-y);
        while(x!=tx||y!=ty){x+=dx;y+=dy;out.cells.push_back(uint32_t(y)*g.width+uint32_t(x));}
    }
    return out;
}

} // namespace aiverse::spatial

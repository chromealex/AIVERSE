#pragma once
#include "BestFirstSearch.h"
#include "GridPathfinding.h"
#include <cstdint>
#include <tuple>
#include <vector>

namespace aiverse::spatial {

// Bidirectional A* (SPATIUM stage 46): one A* from the start over forward
// edges and one from the goal over reverse edges, both on SearchFrontier.
// Every relaxation that reaches a node labelled by the other side offers a
// meeting cost mu. With consistent heuristics every unexplored path costs at
// least the smallest f on either frontier, so the search stops as soon as one
// frontier's smallest f reaches mu; mu is then optimal.
// Expansion alternates to the side with the smaller frontier (forward on
// ties); entries order by (f, h, node). Deterministic and integer only; the
// grid form has a GPU twin (GpuGridPathQueries.h).
//
// Graph contract: forward(u, visit) calls visit(v, cost) for edges u->v,
// backward(v, visit) calls visit(u, cost) for edges u->v; hForward(v) bounds
// the cost v->goal, hBackward(v) the cost start->v (both consistent).
struct BidirectionalPath {
    std::vector<uint32_t> nodes;   // start .. goal
    uint32_t cost=kGridInfinity;
    uint32_t expanded=0;           // both sides
    uint32_t meet=kGridInfinity;
    bool found()const{return cost!=kGridInfinity;}
};

template<class Forward,class Backward,class HF,class HB>
BidirectionalPath bidirectionalAStar(uint32_t nodes,uint32_t start,uint32_t goal,Forward&& forward,Backward&& backward,
                                     HF&& hForward,HB&& hBackward,uint32_t maxExpanded=0){
    BidirectionalPath out;
    if(start>=nodes||goal>=nodes)return out;
    if(start==goal){out.nodes={start};out.cost=0;out.meet=start;return out;}
    using QE=std::tuple<uint32_t,uint32_t,uint32_t>;   // f, h, node
    struct Side {std::vector<uint32_t> g,parent;std::vector<uint8_t> closed;SearchFrontier<QE> open;};
    Side s[2];
    for(auto& x:s){x.g.assign(nodes,kGridInfinity);x.parent.assign(nodes,kGridInfinity);x.closed.assign(nodes,0);}
    auto h=[&](int side,uint32_t v){return side?uint32_t(hBackward(v)):uint32_t(hForward(v));};
    s[0].g[start]=0;s[0].open.push({h(0,start),h(0,start),start});
    s[1].g[goal]=0;s[1].open.push({h(1,goal),h(1,goal),goal});
    uint32_t mu=kGridInfinity,meet=kGridInfinity;
    auto stale=[&](int side,const QE& e){const uint32_t v=std::get<2>(e);return s[side].closed[v]||std::get<0>(e)!=s[side].g[v]+std::get<1>(e);};
    auto clean=[&](int side){while(!s[side].open.empty()&&stale(side,s[side].open.top()))s[side].open.pop();};
    for(;;){
        clean(0);clean(1);
        if(s[0].open.empty()||s[1].open.empty())break;
        if(std::get<0>(s[0].open.top())>=mu||std::get<0>(s[1].open.top())>=mu)break;
        if(maxExpanded&&out.expanded>=maxExpanded)return BidirectionalPath{};
        const int side=s[0].open.size()<=s[1].open.size()?0:1;
        Side& me=s[side];const Side& other=s[side^1];
        const uint32_t u=std::get<2>(me.open.pop());
        me.closed[u]=1;++out.expanded;
        auto relax=[&](uint32_t v,uint32_t cost){
            if(v>=nodes||me.closed[v])return;
            const uint64_t nd64=uint64_t(me.g[u])+cost;
            if(nd64>=kGridInfinity)return;
            const uint32_t nd=uint32_t(nd64);
            if(nd<me.g[v]){
                me.g[v]=nd;me.parent[v]=u;
                const uint32_t hv=h(side,v);me.open.push({nd+hv,hv,v});
                if(other.g[v]!=kGridInfinity){
                    const uint64_t c=uint64_t(nd)+other.g[v];
                    if(c<mu){mu=uint32_t(c);meet=v;}
                }
            }
        };
        if(side==0)forward(u,relax);else backward(u,relax);
    }
    if(mu==kGridInfinity)return BidirectionalPath{out.nodes,kGridInfinity,out.expanded,kGridInfinity};
    out.cost=mu;out.meet=meet;
    for(uint32_t c=meet;c!=kGridInfinity;c=s[0].parent[c])out.nodes.push_back(c);
    std::reverse(out.nodes.begin(),out.nodes.end());
    for(uint32_t c=s[1].parent[meet];c!=kGridInfinity;c=s[1].parent[c])out.nodes.push_back(c);
    return out;
}

// Grid form with NavGrid's step rule (step into v costs 10 / 14 x cost[v]) and
// the octile heuristic on both sides; its cost equals gridAStar's.
inline BidirectionalPath gridBidirectionalAStar(const NavGrid& g,uint32_t start,uint32_t goal,uint32_t maxExpanded=0){
    if(start>=g.cells()||goal>=g.cells()||!g.cost[start]||!g.cost[goal])return {};
    return bidirectionalAStar(g.cells(),start,goal,
        [&](uint32_t u,auto&& visit){for(int k=0;k<8;++k){uint32_t c=0;const int32_t v=g.step(u,k,c);if(v>=0)visit(uint32_t(v),c);}},
        [&](uint32_t v,auto&& visit){for(int k=0;k<8;++k){uint32_t c=0;const int32_t u=g.step(v,k,c);if(u>=0)visit(uint32_t(u),(k>=4?14u:10u)*g.cost[v]);}},
        [&](uint32_t v){return gridOctile(g,v,goal);},
        [&](uint32_t v){return gridOctile(g,start,v);},maxExpanded);
}

} // namespace aiverse::spatial

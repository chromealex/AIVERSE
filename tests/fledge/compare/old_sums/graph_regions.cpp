// Reference for graph_regions_test.fdg. Run with assertions enabled.
#include "engine/nav/GraphHierarchy.h"
#include "engine/nav/GraphRegionCache.h"
#include <cassert>
using namespace nemi::nav;

struct Source {
    std::vector<std::vector<GraphEdge>> rows{
        {{1,1},{3,5},{3,4}}, {}, {{6,1}}, {{4,1}}, {{5,1}}, {{6,1}}, {}};
    size_t size() const { return rows.size(); }
    bool passable(uint32_t n) const { return n<size(); }
    void neighbors(uint32_t n,std::vector<GraphEdge>& out) const { out=rows.at(n); }
};

int main() {
    Source g;
    auto group=[](uint32_t n){return ~uint64_t(n==2?1:n);};
    GraphHierarchyStats s;
    auto path=findGraphHierarchical(g,0,6,UINT32_MAX,group,&s);
    assert(path.reached && path.cost==7 && path.nodes==std::vector<uint32_t>({0,3,4,5,6}));
    assert(s.clusters==6 && s.portalEdges==6 && s.fallback && !s.usedHierarchy);
    s={};
    assert(findGraphHierarchical(g,3,6,8,group,&s).cost==3 && s.usedHierarchy && !s.fallback);
    s={};
    assert(!findGraphHierarchical(g,6,0,8,group,&s).reached && s.fallback);
    s={};
    assert(findGraphHierarchical(g,0,6,8,group,&s,2).cost==7 && !s.fallback && !s.clusters);
    assert(!findGraphHierarchical(g,0,6,8,group,&s,262145).reached);
    GraphRegionCache k(7,2);
    k.build(g,group);
    auto prefix=k.flow(0,6,1);
    assert(!prefix.reached && prefix.nodes.empty() && prefix.cost==7);
    assert(k.flow(0,0,0).reached && k.flow(0,6,4).nodes==path.nodes);
    assert(k.flow(0,4,4).cost==5 && k.flow(0,6,8).cost==7);
    assert(k.stats().flows==2 && k.stats().flowHits==2 && k.stats().flowBuilds==3);
    g.rows[3][0].cost=3;
    g.rows[4][0].cost=0;
    try { k.refresh(g,{4,3,3}); assert(false); } catch(const std::invalid_argument&) {}
    try { k.build(g,group); assert(false); } catch(const std::invalid_argument&) {}
    try { findGraphHierarchical(g,0,6,8,group); assert(false); } catch(const std::invalid_argument&) {}
    assert(k.astar(0,6,8).cost==7 && k.stats().flows==2 && !k.stats().changedNodes);
    g.rows[4][0].cost=1;
    k.refresh(g,{4,3,3});
    assert(k.stats().portalRebuilds==2 && k.stats().changedNodes==2 && !k.stats().flows);
    assert(k.hpa(0,6,8).cost==9 && k.flow(0,6,8).cost==9);
    k.refresh(g,{});
    assert(!k.stats().flows && k.stats().flowBuilds==4);
}

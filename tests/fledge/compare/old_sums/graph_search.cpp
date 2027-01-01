// Graph search reference for graph_search_test.fdg. Keep assertions enabled.
#include "engine/nav/GraphSearch.h"
#include <cassert>
#include <string>
using namespace nemi::nav;

struct Source {
    std::vector<std::vector<GraphEdge>> rows{
        {{1,6},{2,2},{3,8},{4,20}}, {{3,5}}, {{1,1}}, {{4,1}}, {}};
    size_t size() const { return rows.size(); }
    bool passable(uint32_t n) const { return n<size(); }
    void neighbors(uint32_t n,std::vector<GraphEdge>& out) const { out=rows.at(n); }
};

template<class F> void rejects(F call,const char* expected) {
    try { call(); assert(false); }
    catch (const std::invalid_argument& e) { assert(e.what()==std::string(expected)); }
}
int main() {
    std::vector<uint32_t> v(7,UINT32_MAX);
    v[6]=6;
    std::vector<std::pair<int,uint32_t>> seeds{{3,13},{1,4},{1,2},{0,2},{7,0},{-1,0},{6,6}};
    std::vector<int> seen;
    integerDijkstra(v,seeds,[&](int i,auto visit){
        seen.push_back(i);
        if(i==0){visit(2,0);visit(-1,1);visit(7,2);visit(4,UINT32_MAX);}
        if(i==1){visit(3,10);visit(6,5);}
        if(i==2){visit(4,7);visit(5,UINT32_MAX-2);}
    },8);
    assert(v==std::vector<uint32_t>({2,2,2,7,7,UINT32_MAX,6}));
    assert(seen==std::vector<int>({0,1,2,3,4}));
    v={UINT32_MAX,UINT32_MAX};
    integerDijkstra<int>(v,{{0,9}},[](int i,auto visit){if(!i)visit(1,2);},0);
    assert(v[1]==11);
    Source g;
    assert(findGraphDijkstra(g,0,4,3).cost==20);
    assert(findGraphDijkstra(g,0,4,4).cost==9);
    auto h=[](uint32_t i,uint32_t goal)->int64_t {assert(goal==4);return i==3?-1:0;};
    assert(findGraphAStar(g,0,4,UINT32_MAX,h).cost==20);
    auto f=buildGraphFlow(g,{99,4,4},2);
    assert(f.values[3]==1 && f.values[0]==20 && f.values[1]==UINT32_MAX);
    f=buildGraphFlow(g,{4},UINT32_MAX);
    assert(f.values[0]==9 && f.next[0]==2 && f.next[2]==1 && f.next[4]==UINT32_MAX);
    rejects([&]{buildGraphFlow(g,{4},0);},"Nemi flow graph budget");
    for(auto edge:{GraphEdge{0,0},GraphEdge{5,1}}){
        g.rows[0][0]=edge;
        rejects([&]{findGraphDijkstra(g,0,4,4);},"Nemi graph malformed edge");
        rejects([&]{buildGraphFlow(g,{4});},"Nemi flow malformed edge");
    }
}

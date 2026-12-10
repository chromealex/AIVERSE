// SPATIUM stage 46: pathfinding completeness. ORCA and the grid line test /
// string pulling moved from the RTS code must be bit-identical to verbatim
// copies of the old code; JPS, Theta*, bidirectional A*, LPA* and D* Lite are
// checked against gridAStar. Standalone (headers + Fixed.cpp).
#include "engine/spatial/BidirectionalSearch.h"
#include "engine/spatial/GridAnyAngle.h"
#include "engine/spatial/GridJumpPoint.h"
#include "engine/spatial/IncrementalPath.h"
#include "engine/spatial/Orca.h"
#include "tests/libraries/spatium_paths46_legacy.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>

using namespace aiverse;
using namespace aiverse::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>30)std::exit(1);}}while(0)

namespace {
struct Rng {
    uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+7){}
    uint32_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11);}
    uint32_t below(uint32_t n){return next()%n;}
    Fixed fx(int lo,int hi){return Fixed::fromRaw(int64_t(lo)*Fixed::kOne+int64_t(next()%uint32_t(int64_t(hi-lo)*Fixed::kOne)));}
};
bool same(Vec2 a,Vec2 b){return a.x.raw==b.x.raw&&a.y.raw==b.y.raw;}
NavGrid randomGrid(Rng& r,uint32_t w,uint32_t h,uint32_t wallPct,bool weighted){
    NavGrid g(w,h,1);
    for(auto& c:g.cost)c=r.below(100)<wallPct?0:uint8_t(weighted?1+r.below(4):1);
    // a few wall segments so searches meet real obstacles
    for(int k=0;k<int(w*h/200);++k){
        const uint32_t x=r.below(w),y=r.below(h),len=3+r.below(12);const bool hor=r.below(2);
        for(uint32_t i=0;i<len;++i){const uint32_t cx=hor?x+i:x,cy=hor?y:y+i;if(cx<w&&cy<h)g.cost[size_t(cy)*w+cx]=0;}
    }
    return g;
}
uint32_t openCell(Rng& r,const NavGrid& g){for(;;){const uint32_t c=r.below(g.cells());if(g.cost[c])return c;}}
} // namespace

static void orcaParity(){
    namespace L=legacy46::orca;
    Rng r(461);
    int solved=0,lp3=0;
    for(int it=0;it<20000;++it){
        const Fixed invTH=Fixed::fromRatio(1,int64_t(1+r.below(4))),invDt=Fixed::fromInt(int64_t(5+r.below(30)));
        const Vec2 pa{r.fx(-50,50),r.fx(-50,50)},va{r.fx(-4,4),r.fx(-4,4)};
        const Fixed ra=r.fx(0,2)+Fixed::fromRatio(1,4);
        std::vector<OrcaLine> now;std::vector<L::Line> old;
        const int k=int(r.below(12));
        for(int j=0;j<k;++j){
            const Vec2 pb=pa+Vec2{r.fx(-6,6),r.fx(-6,6)},vb{r.fx(-4,4),r.fx(-4,4)};
            const Fixed rb=r.fx(0,2)+Fixed::fromRatio(1,4),resp=r.below(3)?Fixed::fromRatio(1,2):Fixed::fromInt(1);
            const auto a=orcaAgentLine(pa,va,ra,pb,vb,rb,invTH,invDt,resp);
            const auto b=L::orcaLine(pa,va,ra,pb,vb,rb,invTH,invDt,resp);
            CHECK(same(a.point,b.point)&&same(a.dir,b.dir));
            now.push_back(a);old.push_back({b.point,b.dir});
        }
        const Fixed speed=r.fx(0,5)+Fixed::fromRatio(1,8);
        const Vec2 pref{r.fx(-5,5),r.fx(-5,5)};
        Vec2 res;
        const size_t fail=L::lp2(old,speed,pref,false,res);
        if(fail<old.size()){L::lp3(old,fail,speed,res);++lp3;}
        CHECK(same(orcaSolve(now,speed,pref),res));
        solved+=k>0;
    }
    CHECK(lp3>100);
    std::printf("ORCA parity: 20000 agents (%d with neighbours, %d infeasible -> lp3) bit-identical\n",solved,lp3);
}

static void lineAndPullParity(){
    Rng r(462);
    int lines=0,visible=0,pulls=0;
    for(int it=0;it<40;++it){
        NavGrid g=randomGrid(r,40+r.below(40),30+r.below(40),15,true);
        std::vector<uint8_t> soft(g.cells());for(auto& s:soft)s=r.below(9)==0;
        const auto pass=[&](int x,int y){return g.passable(x,y);};
        const auto ok=[&](int x,int y){return !soft[size_t(y)*g.width+uint32_t(x)];};
        // a canStep with a height rule, like MapGrid's cliffs
        const auto step=[&](int ax,int ay,int bx,int by){
            if(!g.passable(bx,by))return false;
            return std::abs(int(g.cost[size_t(ay)*g.width+uint32_t(ax)])-int(g.cost[size_t(by)*g.width+uint32_t(bx)]))<3;
        };
        for(int q=0;q<400;++q){
            const int x0=int(r.below(g.width)),y0=int(r.below(g.height));
            const int x1=q%2?int(r.below(g.width)):std::clamp(x0+int(r.below(13))-6,0,int(g.width)-1);
            const int y1=q%2?int(r.below(g.height)):std::clamp(y0+int(r.below(13))-6,0,int(g.height)-1);
            const bool a=gridLineWalk(x0,y0,x1,y1,pass,ok,step),b=legacy46::lineWalkable(x0,y0,x1,y1,pass,ok,step);
            CHECK(a==b);++lines;visible+=a;
        }
        for(int q=0;q<20;++q){
            const auto p=gridAStar(g,openCell(r,g),openCell(r,g));
            if(!p.found())continue;
            for(size_t window:{size_t(3),size_t(48),p.cells.size()}){
                auto vis=[&](size_t i,size_t j){return gridLineOfSight(g,p.cells[i],p.cells[j]);};
                CHECK(stringPullIndices(p.cells.size(),window,vis)==legacy46::stringPull(p.cells.size(),window,vis));
                ++pulls;
            }
            const auto pulled=gridStringPull(g,p.cells);
            CHECK(pulled.front()==p.cells.front()&&pulled.back()==p.cells.back());
            for(size_t i=1;i<pulled.size();++i)CHECK(gridLineOfSight(g,pulled[i-1],pulled[i]));
        }
    }
    std::printf("grid line test: %d lines identical (%d walkable); string pulling: %d pulls identical\n",lines,visible,pulls);
}

static void jumpPoint(){
    Rng r(463);
    int queries=0,found=0;uint64_t jpsExpanded=0,astarCells=0;
    for(int it=0;it<60;++it){
        NavGrid g=randomGrid(r,20+r.below(90),20+r.below(70),it%3==0?5:25,false);
        if(it%4==1)for(auto& c:g.cost)if(c)c=3;   // uniform but not 1
        for(int q=0;q<25;++q){
            const uint32_t s=openCell(r,g),t=q%7==0?s:openCell(r,g);
            const auto a=gridAStar(g,s,t);const auto j=gridJumpPointSearch(g,s,t);
            CHECK(j.uniform);
            CHECK(a.found()==j.found());
            if(a.found()&&j.found()){
                CHECK(a.cost==j.cost);
                CHECK(gridPathCost(g,j.cells)==j.cost||(s==t&&j.cells.size()==1));
                CHECK(j.cells.front()==s&&j.cells.back()==t);
                jpsExpanded+=j.expanded;astarCells+=a.cells.size();++found;
            }
            ++queries;
        }
    }
    NavGrid weighted=randomGrid(r,30,30,10,true);
    CHECK(!gridJumpPointSearch(weighted,openCell(r,weighted),openCell(r,weighted)).uniform);
    std::printf("JPS: %d queries, %d paths, costs equal A* (%llu jump points expanded)\n",queries,found,(unsigned long long)jpsExpanded);
}

static void thetaStar(){
    Rng r(464);
    int queries=0,found=0,shorter=0;
    for(int it=0;it<40;++it){
        NavGrid g=randomGrid(r,20+r.below(70),20+r.below(60),it%2?10:25,false);
        for(int q=0;q<20;++q){
            const uint32_t s=openCell(r,g),t=openCell(r,g);
            const auto a=gridAStar(g,s,t);const auto th=gridThetaStar(g,s,t);
            CHECK(a.found()==th.found());
            if(th.found()){
                CHECK(th.vertices.front()==s&&th.vertices.back()==t);
                for(size_t i=1;i<th.vertices.size();++i)CHECK(gridLineOfSight(g,th.vertices[i-1],th.vertices[i]));
                CHECK(gridAnyPathLength(g,th.vertices)==th.cost);
                CHECK(th.cost<=a.cost+uint32_t(th.vertices.size()));   // floor rounding per segment
                shorter+=th.cost<a.cost;++found;
            }
            ++queries;
        }
    }
    CHECK(shorter>found/2);
    std::printf("Theta*: %d queries, %d paths in line of sight, %d shorter than the grid path\n",queries,found,shorter);
}

static void bidirectional(){
    Rng r(465);
    int queries=0,found=0;uint64_t be=0;
    for(int it=0;it<50;++it){
        NavGrid g=randomGrid(r,20+r.below(80),20+r.below(60),it%3?20:35,it%2==0);
        for(int q=0;q<20;++q){
            const uint32_t s=openCell(r,g),t=q%9==0?s:openCell(r,g);
            const auto a=gridAStar(g,s,t);const auto b=gridBidirectionalAStar(g,s,t);
            CHECK(a.found()==b.found());
            if(a.found()&&b.found()){
                CHECK(a.cost==b.cost);
                CHECK(b.nodes.front()==s&&b.nodes.back()==t);
                CHECK(s==t||gridPathCost(g,b.nodes)==b.cost);
                be+=b.expanded;++found;
            }
            ++queries;
        }
    }
    std::printf("bidirectional A*: %d queries, %d paths, costs equal A* (%llu expansions)\n",queries,found,(unsigned long long)be);
}

static void incremental(){
    Rng r(466);
    int rounds=0,changes=0;uint64_t lpaPops=0,freshPops=0;
    for(int it=0;it<24;++it){
        NavGrid g=randomGrid(r,20+r.below(40),20+r.below(40),15,it%2==0);
        const uint32_t s=openCell(r,g),t=openCell(r,g);
        NavGrid gl=g,gd=g;
        GridLpaStar lpa;lpa.reset(gl,s,t);
        GridDStarLite dsl;dsl.reset(gd,s,t);
        uint32_t robot=s;
        for(int round=0;round<12;++round){
            const uint32_t lc=lpa.compute(),dc=dsl.compute();
            const auto al=gridAStar(gl,s,t),ad=gridAStar(gd,robot,t);
            CHECK(lc==al.cost);
            CHECK(dc==ad.cost);
            if(al.found()){const auto p=lpa.path();CHECK(!p.empty()&&p.front()==s&&p.back()==t&&gridPathCost(gl,p)==lc);}
            if(ad.found()){
                const auto p=dsl.path();
                CHECK(!p.empty()&&p.front()==robot&&p.back()==t&&(p.size()==1||gridPathCost(gd,p)==dc));
                if(p.size()>2){robot=p[std::min<size_t>(p.size()-1,1+r.below(4))];dsl.moveStart(robot);}
            }
            const uint32_t before=lpa.stats().expanded;
            // change a burst of cells near the current path (and some anywhere)
            for(int c=0;c<6;++c){
                const uint32_t cell=r.below(g.cells());
                if(cell==s||cell==t||cell==robot)continue;
                const uint8_t v=uint8_t(r.below(3)==0?0:1+r.below(it%2==0?4:1));
                lpa.setCell(cell,v);dsl.setCell(cell,v);++changes;
            }
            lpa.compute();
            lpaPops+=lpa.stats().expanded-before;
            GridLpaStar fresh;NavGrid gf=gl;fresh.reset(gf,s,t);fresh.compute();freshPops+=fresh.stats().expanded;
            ++rounds;
        }
    }
    CHECK(lpaPops<freshPops);
    std::printf("LPA* / D* Lite: %d rounds, %d cell changes, costs equal A* (LPA* repair %llu pops vs %llu from scratch)\n",
                rounds,changes,(unsigned long long)lpaPops,(unsigned long long)freshPops);
}

int main(){
    orcaParity();
    lineAndPullParity();
    jumpPoint();
    thetaStar();
    bidirectional();
    incremental();
    if(failures){std::printf("spatium_paths46: %d failure(s)\n",failures);return 1;}
    std::printf("spatium_paths46: all checks passed\n");
    return 0;
}

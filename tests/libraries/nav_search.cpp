// NAV (engine/nav): ORCA and the grid line test / string pulling moved from the RTS code must be bit-identical to verbatim
// copies of the old code.
#include "engine/nav/BestFirstSearch.h"
#include "engine/nav/GridLineOfSight.h"
#include "engine/fledge/Crowd.h"
#include "tests/libraries/nav_search_legacy.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <random>
#include <vector>

using namespace nemi;
using namespace nemi::nav;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>30)std::exit(1);}}while(0)

namespace {
struct Grid {
    uint32_t width,height;
    std::vector<uint8_t> cost;
    Grid(uint32_t w,uint32_t h):width(w),height(h),cost(size_t(w)*h,1){}
    bool passable(int x,int y)const{return x>=0&&y>=0&&uint32_t(x)<width&&uint32_t(y)<height&&cost[size_t(y)*width+uint32_t(x)]!=0;}
};
struct Rng {
    uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+7){}
    uint32_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11);}
    uint32_t below(uint32_t n){return next()%n;}
    Real fx(int lo,int hi){return fromQ16(int64_t(lo)*kQ16One+int64_t(next()%uint32_t(int64_t(hi-lo)*kQ16One)));}
};
bool same(Vec2 a,Vec2 b){return q16(a.x)==q16(b.x)&&q16(a.y)==q16(b.y);}
Grid randomGrid(Rng& r,uint32_t w,uint32_t h,uint32_t wallPct,bool weighted){
    Grid g(w,h);
    for(auto& c:g.cost)c=r.below(100)<wallPct?0:uint8_t(weighted?1+r.below(4):1);
    // a few wall segments so searches meet real obstacles
    for(int k=0;k<int(w*h/200);++k){
        const uint32_t x=r.below(w),y=r.below(h),len=3+r.below(12);const bool hor=r.below(2);
        for(uint32_t i=0;i<len;++i){const uint32_t cx=hor?x+i:x,cy=hor?y:y+i;if(cx<w&&cy<h)g.cost[size_t(cy)*w+cx]=0;}
    }
    return g;
}
} // namespace

static void orcaParity(){
    namespace L=legacy46::orca;
    Rng r(461);
    int solved=0,lp3=0;
    for(int it=0;it<20000;++it){
        const Real invTH=Real::fromRatio(1,int64_t(1+r.below(4))),invDt=Real::fromInt(int64_t(5+r.below(30)));
        const Vec2 pa{r.fx(-50,50),r.fx(-50,50)},va{r.fx(-4,4),r.fx(-4,4)};
        const Real ra=r.fx(0,2)+Real::fromRatio(1,4);
        std::vector<fledge::CrowdOther<Real>> now;std::vector<L::Line> old;
        const int k=int(r.below(12));
        for(int j=0;j<k;++j){
            const Vec2 pb=pa+Vec2{r.fx(-6,6),r.fx(-6,6)},vb{r.fx(-4,4),r.fx(-4,4)};
            const Real rb=r.fx(0,2)+Real::fromRatio(1,4),resp=r.below(3)?Real::fromRatio(1,2):Real::fromInt(1);
            const auto b=L::orcaLine(pa,va,ra,pb,vb,rb,invTH,invDt,resp);
            now.push_back({pb,vb,rb,resp});old.push_back({b.point,b.dir});
        }
        const Real speed=r.fx(0,5)+Real::fromRatio(1,8);
        const Vec2 pref{r.fx(-5,5),r.fx(-5,5)};
        Vec2 res;
        const size_t fail=L::lp2(old,speed,pref,false,res);
        if(fail<old.size()){L::lp3(old,fail,speed,res);++lp3;}
        CHECK(same(fledge::keepClear<Real>({pa,va,pref,ra,speed},now,invTH,invDt),res));
        solved+=k>0;
    }
    CHECK(lp3>100);
    std::printf("ORCA parity: 20000 agents (%d with neighbours, %d infeasible -> lp3) bit-identical\n",solved,lp3);
}

static void lineAndPullParity(){
    Rng r(462);
    int lines=0,visible=0,pulls=0;
    for(int it=0;it<40;++it){
        Grid g=randomGrid(r,40+r.below(40),30+r.below(40),15,true);
        std::vector<uint8_t> soft(g.cost.size());for(auto& s:soft)s=r.below(9)==0;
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
            // a walk over open cells
            std::vector<std::pair<int,int>> way;
            int x=int(r.below(g.width)),y=int(r.below(g.height));
            const int dx=r.below(2)?1:-1,dy=r.below(2)?1:-1;
            for(int k=0;k<120&&pass(x,y);++k){
                way.push_back({x,y});
                const int nx=x+(r.below(3)?dx:0),ny=y+(r.below(3)?dy:0);
                if(pass(nx,ny))x=nx,y=ny;
            }
            if(way.size()<2)continue;
            const auto always=[](int,int){return true;};
            auto vis=[&](size_t i,size_t j){return gridLineWalk(way[i].first,way[i].second,way[j].first,way[j].second,pass,always,step);};
            for(size_t window:{size_t(3),size_t(48),way.size()}){
                CHECK(stringPullIndices(way.size(),window,vis)==legacy46::stringPull(way.size(),window,vis));
                ++pulls;
            }
        }
    }
    std::printf("grid line test: %d lines identical (%d walkable); string pulling: %d pulls identical\n",lines,visible,pulls);
}

int main(){
    orcaParity();
    lineAndPullParity();
    if(failures){std::printf("nav_search: %d failure(s)\n",failures);return 1;}
    std::printf("nav_search: all checks passed\n");
    return 0;
}

// Off-mesh links: the navigation-mesh route with MeshLinks against its geometry, and the off-mesh planner moved from nav-links
// against a verbatim copy of the old code. Links on grids, spheres and in volumes are tested in the package `navigation` of
// Fledge and by the kernel tests in tests/fledge/kernels.
#include "engine/nav/GraphSearch.h"
#include "engine/nav/NavMesh.h"
#include "engine/nav/OffMeshLinks.h"
#include "tests/libraries/nav_links_legacy.h"
#include <cstdio>
#include <cstdlib>
#include <queue>
#include <vector>

using namespace nemi;
using namespace nemi::nav;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>30)std::exit(1);}}while(0)

namespace {
struct Rng {
    uint64_t s;explicit Rng(uint64_t seed):s(seed*0x9e3779b97f4a7c15ull+7){}
    uint32_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return uint32_t(s>>11);}
    uint32_t below(uint32_t n){return next()%n;}
};
} // namespace

static void meshRoutes(){
    // two platforms (x 0..7 and 12..19) at different heights, a gap between them; links bridge the gap
    struct Two {
        void spans(int32_t x,int32_t z,std::vector<Span>& out)const{
            if(x<8)out.push_back({Real{},uint16_t(z>=6&&z<8&&x<5?1:0)});
            else if(x>=12)out.push_back({Real::fromInt(3),0});
        }
        bool link(int32_t x0,int32_t,uint32_t,int32_t x1,int32_t,uint32_t)const{return (x0<8)==(x1<8)&&(x0>=12)==(x1>=12);}
    } src;
    Config cfg;cfg.width=20;cfg.depth=14;cfg.tile=8;
    Mesh m;std::string err;CHECK(m.build(src,cfg,&err));
    Query q;q.margin=Real::fromRatio(1,4);q.yTolerance=Real::fromInt(1);
    const Vec3 a{Real::fromInt(2),Real{},Real::fromInt(2)},b{Real::fromInt(17),Real::fromInt(3),Real::fromInt(11)};
    Route r;
    CHECK(!m.findRoute(a,b,q,r));   // no link: unreachable
    MeshLink jump;jump.from={Real::fromInt(7)+Real::fromRatio(1,2),Real{},Real::fromInt(10)};jump.to={Real::fromInt(12)+Real::fromRatio(1,2),Real::fromInt(3),Real::fromInt(10)};jump.bidirectional=true;
    MeshLink tele;tele.from={Real::fromInt(1),Real{},Real::fromInt(1)};tele.to={Real::fromInt(18),Real::fromInt(3),Real::fromInt(1)};tele.cost=Real::fromInt(40);
    m.setLinks({jump,tele});
    CHECK(m.findRoute(a,b,q,r));
    CHECK(r.legs.size()==3&&r.legs[1].isLink()&&r.legs[1].link==0&&!r.legs[1].reverse);
    if(r.legs.size()==3){
        CHECK(r.legs[0].points.front()==a&&r.legs[0].points.back()==jump.from);
        CHECK(r.legs[2].points.front()==jump.to&&r.legs[2].points.back()==b);
    }
    Route back;CHECK(m.findRoute(b,a,q,back));
    CHECK(back.legs.size()==3&&back.legs[1].link==0&&back.legs[1].reverse);   // only the two-way jump leads back
    // cheap teleport wins once it is cheaper than walking to the jump
    m.setLinks({jump,[&]{auto t=tele;t.cost=Real::fromInt(1);return t;}()});
    Route t;CHECK(m.findRoute(a,b,q,t));CHECK(t.legs.size()==3&&t.legs[1].link==1);
    m.setLinkEnabled(1,false);CHECK(m.findRoute(a,b,q,t)&&t.legs[1].link==0);
    m.setLinkEnabled(0,false);CHECK(!m.findRoute(a,b,q,t));
    // area filter: area 1 strip (z 6..7 on the left platform) closed for this agent; the walk detours or fails
    m.setLinkEnabled(0,true);
    Query q2=q;q2.areaMask=~0ull^2ull;
    Route f;CHECK(m.findRoute(a,b,q2,f));
    for(uint32_t id:f.corridor)CHECK(m.rect(id).area!=1);
    Route open;CHECK(m.findRoute(a,b,q,open));
    bool crossesStrip=false;for(uint32_t id:open.corridor)crossesStrip|=m.rect(id).area==1;CHECK(crossesStrip);   // without the filter the straight way crosses it
    std::printf("NAV links: navigation-mesh routes over jump / teleport links (one-way, two-way, toggles, area filter)\n");
}

static void movedPlanner(){
    // planWithLinks / stepLinkTraversal moved from nav-links: identical outputs on random inputs
    size_t compared=0;
    for(int sc=0;sc<200;++sc){
        Rng r(5000+sc);
        NavLinkSet now;legacy_nav_links::NavLinkSet old;
        const int n=1+int(r.below(8));
        for(int i=1;i<=n;++i){
            NavLink l;l.id=i;l.from={Real::fromInt(int(r.below(40))),Real{},Real::fromInt(int(r.below(40)))};
            l.to={Real::fromInt(int(r.below(40))),Real::fromInt(int(r.below(4))),Real::fromInt(int(r.below(40)))};
            if(l.from==l.to)l.to.x+=Real::fromInt(1);
            l.kind=LinkKind(r.below(6));l.cost=Real::fromInt(int(r.below(3)));l.bidirectional=r.below(2);l.enabled=r.below(5)!=0;
            l.traverseTicks=1+r.below(40);l.arcHeight=Real::fromInt(int(r.below(3)));
            now[i]=l;
            legacy_nav_links::NavLink o;o.id=l.id;o.from=l.from;o.to=l.to;o.kind=legacy_nav_links::LinkKind(uint8_t(l.kind));o.cost=l.cost;
            o.bidirectional=l.bidirectional;o.enabled=l.enabled;o.traverseTicks=l.traverseTicks;o.arcHeight=l.arcHeight;
            old[i]=o;
        }
        const Real reach=Real::fromInt(int(5+r.below(30)));
        auto mesh=[&](Vec3 p,Vec3 q)->std::optional<Real>{const Real d=(q-p).length();if(d>reach)return std::nullopt;return d;};
        const Vec3 s{Real::fromInt(int(r.below(40))),Real{},Real::fromInt(int(r.below(40)))},t{Real::fromInt(int(r.below(40))),Real{},Real::fromInt(int(r.below(40)))};
        const auto a=planWithLinks(now,s,t,mesh);const auto b=legacy_nav_links::planWithLinks(old,s,t,mesh);
        CHECK(bool(a)==bool(b));
        if(a&&b){
            CHECK(q16(a->cost)==q16(b->cost)&&a->legs.size()==b->legs.size());
            for(size_t i=0;i<a->legs.size()&&i<b->legs.size();++i)
                CHECK(uint8_t(a->legs[i].kind)==uint8_t(b->legs[i].kind)&&a->legs[i].target==b->legs[i].target&&a->legs[i].link==b->legs[i].link&&a->legs[i].reverse==b->legs[i].reverse);
        }
        const int64_t id=1+int64_t(r.below(uint32_t(n)));const bool rev=r.below(2);
        LinkTraversal ta;legacy_nav_links::LinkTraversal tb;
        const bool sa=beginLink(ta,now,id,rev,10),sb=legacy_nav_links::beginLink(tb,old,id,rev,10);
        CHECK(sa==sb);
        for(uint32_t tick=11;sa&&tick<60;++tick){
            const bool door=r.below(3)!=0;
            const auto x=stepLinkTraversal(now,ta,tick,door);const auto y=legacy_nav_links::stepLinkTraversal(old,tb,tick,door);
            CHECK(bool(x)==bool(y));
            if(x&&y)CHECK(x->position==y->position&&x->finished==y->finished&&x->waiting==y->waiting);
            if(!x||x->finished)break;
        }
        ++compared;
    }
    std::printf("NAV links: moved off-mesh planner and traversal equal the legacy nav-links code (%zu cases)\n",compared);
}

int main(){
    meshRoutes();
    movedPlanner();
    if(failures){std::fprintf(stderr,"%d failure(s)\n",failures);return 1;}
    std::printf("NAV links PASS\n");
    return 0;
}

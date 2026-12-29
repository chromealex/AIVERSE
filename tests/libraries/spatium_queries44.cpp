// SPATIUM stage 44: PVS against brute-force oracles. Standalone (headers only).
#include "engine/spatial/PotentiallyVisibleSet.h"
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <random>
#include <set>
#include <vector>

using namespace nemi;
using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)


// ---------------------------------------------------------------- PVS
struct RoomGrid {
    int gx,gy,gz;double L=10;
    struct Rect {double u0,u1,v0,v1;};
    std::map<std::pair<uint32_t,int>,Rect> walls;   // (lower cell, axis) -> portal
    std::vector<PvsPortal> portals;
    uint32_t cell(int i,int j,int k)const{return uint32_t(i+gx*(j+gy*k));}
    uint32_t cells()const{return uint32_t(gx*gy*gz);}
    void addPortal(int i,int j,int k,int axis,Rect r){
        int d[3]={0,0,0};d[axis]=1;
        const uint32_t a=cell(i,j,k),b=cell(i+d[0],j+d[1],k+d[2]);
        walls[{a,axis}]=r;
        const double plane=(axis==0?i+1:axis==1?j+1:k+1)*L;
        const int ua=(axis+1)%3,va=(axis+2)%3;
        PvsPortal p;p.a=a;p.b=b;
        const double uv[4][2]={{r.u0,r.v0},{r.u1,r.v0},{r.u1,r.v1},{r.u0,r.v1}};
        for(auto& c:uv){PortalGraph::Vec3 v{};v[axis]=plane;v[ua]=c[0];v[va]=c[1];p.polygon.push_back(v);}
        portals.push_back(p);
    }
};

static RoomGrid randomRooms(std::mt19937_64& rng,int gx,int gy,int gz,double prob){
    RoomGrid g;g.gx=gx;g.gy=gy;g.gz=gz;
    std::uniform_real_distribution<double> u(0,1);
    for(int k=0;k<gz;++k)for(int j=0;j<gy;++j)for(int i=0;i<gx;++i)for(int axis=0;axis<3;++axis){
        const int idx[3]={i,j,k},lim[3]={gx,gy,gz};
        if(idx[axis]+1>=lim[axis]||u(rng)>prob)continue;
        const int ua=(axis+1)%3,va=(axis+2)%3;
        auto span=[&](int a,double& lo,double& hi){
            const double base=idx[a]*g.L;
            const double w=1.5+u(rng)*5;
            lo=base+0.5+u(rng)*(g.L-1-w);hi=lo+w;
        };
        RoomGrid::Rect r;span(ua,r.u0,r.u1);span(va,r.v0,r.v1);
        g.addPortal(i,j,k,axis,r);
    }
    return g;
}

// Ray walk through the rooms: every cell entered before the first wall hit
// is truly visible from the start cell.
static void sampleTruth(const RoomGrid& g,std::mt19937_64& rng,std::vector<uint8_t>& truth,int raysPerCell){
    std::uniform_real_distribution<double> u(0,1),s(-1,1);
    const uint32_t C=g.cells();
    for(int k0=0;k0<g.gz;++k0)for(int j0=0;j0<g.gy;++j0)for(int i0=0;i0<g.gx;++i0){
        const uint32_t a=g.cell(i0,j0,k0);
        truth[std::size_t(a)*C+a]=1;
        for(int r=0;r<raysPerCell;++r){
            int c[3]={i0,j0,k0};const int lim[3]={g.gx,g.gy,g.gz};
            double p[3],d[3];
            for(int q=0;q<3;++q){p[q]=(c[q]+0.001+0.998*u(rng))*g.L;d[q]=s(rng);}
            for(int step=0;step<64;++step){
                double best=1e300,second=1e300;int ax=-1;
                for(int q=0;q<3;++q){
                    if(d[q]==0)continue;
                    const double plane=(d[q]>0?c[q]+1:c[q])*g.L;
                    const double t=(plane-p[q])/d[q];
                    if(t<best){second=best;best=t;ax=q;}else if(t<second)second=t;
                }
                if(ax<0||second-best<1e-9)break;     // edge/corner crossing: ambiguous
                double hit[3];for(int q=0;q<3;++q)hit[q]=p[q]+d[q]*best;
                int n[3]={c[0],c[1],c[2]};n[ax]+=d[ax]>0?1:-1;
                if(n[ax]<0||n[ax]>=lim[ax])break;
                const uint32_t lower=d[ax]>0?g.cell(c[0],c[1],c[2]):g.cell(n[0],n[1],n[2]);
                auto it=g.walls.find({lower,ax});
                if(it==g.walls.end())break;
                const int ua=(ax+1)%3,va=(ax+2)%3;const auto& R=it->second;
                const double m=1e-7;
                if(!(hit[ua]>R.u0+m&&hit[ua]<R.u1-m&&hit[va]>R.v0+m&&hit[va]<R.v1-m))break;
                for(int q=0;q<3;++q){p[q]=hit[q];c[q]=n[q];}
                truth[std::size_t(a)*C+g.cell(c[0],c[1],c[2])]=1;
            }
        }
    }
}

static void testPvs(){
    // Deterministic corner case: (0,0)->(1,0)->(1,1)->(0,1) needs the line
    // to go +x then back -x: (0,0) cannot see (0,1).
    {
        RoomGrid g;g.gx=2;g.gy=2;g.gz=1;
        g.addPortal(0,0,0,0,{1,2,4,6});     // x-wall between (0,0)-(1,0), y in [1,2]
        g.addPortal(1,0,0,1,{4,6,18,19});   // y-wall between (1,0)-(1,1), x in [18,19] (u=z,v=x)
        g.addPortal(0,1,0,0,{18,19,4,6});   // x-wall between (0,1)-(1,1), y in [18,19]
        const auto pvs=PotentiallyVisibleSet::build(g.cells(),g.portals);
        CHECK(pvs.visible(g.cell(0,0,0),g.cell(1,0,0)));
        CHECK(pvs.visible(g.cell(0,0,0),g.cell(1,1,0)));
        CHECK(!pvs.visible(g.cell(0,0,0),g.cell(0,1,0)));
        CHECK(!pvs.visible(g.cell(0,1,0),g.cell(0,0,0)));
        // Straight corridor with centred small portals: all visible.
        RoomGrid h;h.gx=5;h.gy=1;h.gz=1;
        for(int i=0;i<4;++i)h.addPortal(i,0,0,0,{4.5,5.5,4.5,5.5});
        const auto line=PotentiallyVisibleSet::build(h.cells(),h.portals);
        CHECK(line.visible(0,4));CHECK(line.visiblePairCount()==25);
    }
    std::mt19937_64 rng(44006);
    std::size_t truthPairs=0,pvsPairs=0,reachPairs=0,runtimeChecks=0,runtimeViolations=0,visits=0;
    for(int scene=0;scene<4;++scene){
        const RoomGrid g=scene<2?randomRooms(rng,6,5,2,0.6):randomRooms(rng,4,4,3,0.5);
        const uint32_t C=g.cells();
        PvsBuildStats st;
        const auto pvs=PotentiallyVisibleSet::build(C,g.portals,{},&st);
        visits+=st.visits;
        CHECK(st.budgetExhaustedCells==0);
        std::vector<uint8_t> truth(std::size_t(C)*C,0);
        sampleTruth(g,rng,truth,4000);
        for(uint32_t a=0;a<C;++a)for(uint32_t b=0;b<C;++b){
            if(truth[std::size_t(a)*C+b]){++truthPairs;CHECK(pvs.visible(a,b));}
            CHECK(pvs.visible(a,b)==pvs.visible(b,a));
        }
        pvsPairs+=pvs.visiblePairCount();
        // Graph reachability (upper bound without geometry).
        const auto graph=makePortalGraph(C,g.portals);
        for(uint32_t a=0;a<C;++a){
            std::vector<uint8_t> seen(C,0);std::vector<uint32_t> stack{a};seen[a]=1;
            while(!stack.empty()){const uint32_t c=stack.back();stack.pop_back();++reachPairs;
                for(const auto& p:g.portals){if(p.a==c&&!seen[p.b]){seen[p.b]=1;stack.push_back(p.b);}if(p.b==c&&!seen[p.a]){seen[p.a]=1;stack.push_back(p.a);}}}
            // Runtime from-point walk stays inside the precomputed set.
            std::uniform_real_distribution<double> u(0.01,0.99);
            const int i=int(a)%g.gx,j=int(a)/g.gx%g.gy,k=int(a)/(g.gx*g.gy);
            for(int s=0;s<20;++s){
                const PortalGraph::Vec3 eye{(i+u(rng))*g.L,(j+u(rng))*g.L,(k+u(rng))*g.L};
                for(uint32_t c:graph.visibleCells(a,eye,{})){++runtimeChecks;if(!pvs.visible(a,c))++runtimeViolations;}
            }
        }
        // Serialization round trip and corruption detection.
        const auto words=pvs.serialize();
        PotentiallyVisibleSet back;
        CHECK(PotentiallyVisibleSet::load(words,back)==PvsLoadError::None);CHECK(back==pvs);
        PotentiallyVisibleSet fromBytes;
        CHECK(PotentiallyVisibleSet::loadBytes(pvs.serializeBytes(),fromBytes)==PvsLoadError::None);CHECK(fromBytes==pvs);
        auto bad=words;bad[0]^=1;CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::BadMagic);
        bad=words;bad[1]=2;CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::BadVersion);
        bad=words;bad[3]+=1;CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::BadHeader);
        bad=words;bad.pop_back();CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::SizeMismatch);
        bad=words;bad[PotentiallyVisibleSet::kHeaderWords+1]^=0x10;CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::BadChecksum);
        CHECK(PotentiallyVisibleSet::load(std::span<const uint32_t>(words.data(),3),back)==PvsLoadError::TooShort);
        auto badBytes=pvs.serializeBytes();badBytes.pop_back();
        CHECK(PotentiallyVisibleSet::loadBytes(badBytes,back)==PvsLoadError::SizeMismatch);
        CHECK(back==pvs);   // failed loads left it untouched
        if(C%32){   // padding bit set, checksum recomputed by re-serializing via a forged copy
            bad=words;bad[PotentiallyVisibleSet::kHeaderWords+pvs.wordsPerRow()-1]|=0x80000000u;
            // recompute FNV-1a checksum exactly as the format defines
            uint32_t h=2166136261u;for(std::size_t w=0;w<bad.size();++w){if(w==5)continue;for(int q=0;q<4;++q){h^=(bad[w]>>(8*q))&0xffu;h*=16777619u;}}
            bad[5]=h;CHECK(PotentiallyVisibleSet::load(bad,back)==PvsLoadError::BadPadding);
        }
        // Exhausted budget falls back to graph reachability (conservative).
        if(scene==0){
            PvsBuildOptions tiny;tiny.visitBudgetPerCell=1;PvsBuildStats ts;
            const auto coarse=PotentiallyVisibleSet::build(C,g.portals,tiny,&ts);
            CHECK(ts.budgetExhaustedCells>0);
            for(uint32_t x=0;x<C;++x)for(uint32_t y=0;y<C;++y)if(pvs.visible(x,y))CHECK(coarse.visible(x,y));
        }
        std::printf("pvs scene %d: %u cells, %zu portals, %zu bytes, visits=%zu clippedAway=%zu\n",scene,C,g.portals.size(),pvs.byteSize(),st.visits,st.clippedAway);
    }
    CHECK(runtimeViolations==0);
    CHECK(pvsPairs<reachPairs);
    std::printf("pvs: sampled truly-visible ordered pairs=%zu all marked; pvs pairs=%zu; graph-reachable pairs=%zu; runtime PortalGraph cells checked=%zu violations=%zu; visits=%zu\n",
        truthPairs,pvsPairs,reachPairs,runtimeChecks,runtimeViolations,visits);
}

int main(){
    testPvs();
    if(failures){std::printf("spatium_queries44: %d FAILURES\n",failures);return 1;}
    std::printf("spatium_queries44: all checks passed\n");
    return 0;
}

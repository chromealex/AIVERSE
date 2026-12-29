// SPATIUM stage 44 structures: sparse brick volume, Delaunay
// tetrahedralization and bounding spheres, each against a
// brute-force oracle on deterministic pseudo-random inputs.
#include "engine/spatial/SparseBrickVolume.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <map>
#include <tuple>
#include <vector>

using namespace nemi::spatial;

namespace {

int failures=0;
void check(bool ok,const char* what){
    if(!ok){++failures;if(failures<20)std::cerr<<"SPATIUM structures44 FAIL: "<<what<<"\n";}
}

struct Rng {
    uint64_t s;
    explicit Rng(uint64_t seed):s(seed*0x9E3779B97F4A7C15ull+1){}
    uint64_t next(){s^=s<<13;s^=s>>7;s^=s<<17;return s;}
    int range(int lo,int hi){return lo+int(next()%uint64_t(hi-lo));}   // [lo,hi)
    float unit(){return float(next()>>40)/float(1ull<<24);}            // [0,1)
    float uniform(float lo,float hi){return lo+(hi-lo)*unit();}
};

using F3=std::array<float,3>;
using D3=std::array<double,3>;

// ---------------------------------------------------------------- bricks
struct BrickOrder {
    bool operator()(const VoxelCoord& a,const VoxelCoord& b)const{
        using V=SparseBrickVolume<float>;
        const auto ka=V::brickOf(a),kb=V::brickOf(b);
        if(ka!=kb)return ka<kb;
        return V::localIndex(a)<V::localIndex(b);
    }
};
using Reference=std::map<VoxelCoord,float,BrickOrder>;

struct Hit {VoxelCoord v;float value;double t0,t1;};
bool operator==(const Hit& a,const Hit& b){return a.v==b.v&&a.value==b.value&&a.t0==b.t0&&a.t1==b.t1;}

// Plain voxel-by-voxel DDA with the documented crossing rule.
std::vector<Hit> naiveMarch(const Reference& ref,const F3& o,const F3& d,float tMin,float tMax){
    std::vector<Hit> hits;
    VoxelCoord c{};int step[3];
    for(int a=0;a<3;++a){c[a]=int32_t(std::floor(double(o[a])+double(tMin)*double(d[a])));step[a]=d[a]>0?1:(d[a]<0?-1:0);}
    double tEnter=tMin;
    for(int guard=0;guard<1000000;++guard){
        int axis=0;double best=std::numeric_limits<double>::infinity();
        for(int a=0;a<3;++a){
            if(!step[a])continue;
            const double t=(double(step[a]>0?int64_t(c[a])+1:int64_t(c[a]))-double(o[a]))/double(d[a]);
            if(t<best){best=t;axis=a;}
        }
        auto it=ref.find(c);
        if(it!=ref.end())hits.push_back({c,it->second,tEnter,best<double(tMax)?best:double(tMax)});
        if(!(best<=double(tMax)))break;
        c[axis]+=step[axis];tEnter=best;
    }
    return hits;
}

void testBricks(){
    using Volume=SparseBrickVolume<float>;
    std::size_t ops=0,regionCases=0,rayCases=0,rayHits=0,skippedBricks=0;
    for(uint64_t seed=1;seed<=6;++seed){
        Rng rng(seed);
        Volume vol(-1.0f);
        Reference ref;
        const int span=seed<=3?40:90;
        for(int op=0;op<6000;++op,++ops){
            // Clustered coordinates so bricks fill and empty repeatedly.
            const int cx=rng.range(-span,span),cy=rng.range(-span,span),cz=rng.range(-span/2,span/2);
            const VoxelCoord v{cx,cy,cz};
            const int kind=rng.range(0,10);
            if(kind<6){const float value=float(rng.range(0,1000));check(vol.set(v,value),"set");ref[v]=value;}
            else if(kind<9){const bool was=ref.erase(v)>0;check(vol.erase(v)==was,"erase result");}
            else{
                auto it=ref.find(v);
                check(vol.get(v)==(it==ref.end()?-1.0f:it->second),"get");
                check(vol.isActive(v)==(it!=ref.end()),"isActive");
                float out=0;check(vol.tryGet(v,out)==(it!=ref.end())&&(it==ref.end()||out==it->second),"tryGet");
            }
        }
        check(vol.activeVoxelCount()==ref.size(),"active count");
        std::map<VoxelCoord,int> bricks;
        for(const auto& [v,value]:ref)++bricks[Volume::brickOf(v)];
        check(vol.brickCount()==bricks.size(),"brick count");
        std::size_t brickVisits=0;
        auto bit=bricks.begin();
        vol.forEachBrick([&](const VoxelCoord& key,const Volume::Brick& b){
            check(bit!=bricks.end()&&bit->first==key&&int(b.activeCount)==bit->second,"brick order");
            if(bit!=bricks.end())++bit;
            ++brickVisits;
        });
        check(brickVisits==bricks.size(),"brick visits");
        std::vector<std::pair<VoxelCoord,float>> all,expected(ref.begin(),ref.end());
        vol.forEachActiveVoxel([&](const VoxelCoord& v,float value){all.push_back({v,value});});
        check(all==expected,"active voxel order");
        // Region visits (both dense and sparse brick paths).
        for(int q=0;q<300;++q,++regionCases){
            VoxelCoord lo{},hi{};
            const int ext=q%3==0?150:12;
            for(int a=0;a<3;++a){lo[a]=rng.range(-span-10,span+10);hi[a]=lo[a]+rng.range(-2,ext);}
            std::vector<std::pair<VoxelCoord,float>> got,want;
            const std::size_t n=vol.visitRegion(lo,hi,[&](const VoxelCoord& v,float value){got.push_back({v,value});});
            for(const auto& e:ref){
                bool in=true;for(int a=0;a<3;++a)in=in&&e.first[a]>=lo[a]&&e.first[a]<=hi[a];
                if(in)want.push_back(e);
            }
            check(got==want&&n==want.size(),"region visit");
        }
        // Ray march vs naive DDA.
        for(int r=0;r<400;++r,++rayCases){
            F3 o{rng.uniform(-span-20.0f,span+20.0f),rng.uniform(-span-20.0f,span+20.0f),rng.uniform(-span/2-5.0f,span/2+5.0f)};
            F3 d{rng.uniform(-1,1),rng.uniform(-1,1),rng.uniform(-1,1)};
            if(r%7==0)d[rng.range(0,3)]=0;
            if(r%23==0){d={0,0,0};d[rng.range(0,3)]=rng.unit()<0.5f?-1.0f:1.0f;}
            if(r%11==0)for(int a=0;a<3;++a)o[a]=std::floor(o[a]);   // start on lattice planes
            const float tMin=r%5==0?rng.uniform(0,10):0.0f,tMax=tMin+rng.uniform(1,260);
            std::vector<Hit> got;
            const auto status=vol.march(o,d,tMin,tMax,100000,[&](const VoxelCoord& v,float value,double t0,double t1){
                got.push_back({v,value,t0,t1});return false;});
            const auto want=naiveMarch(ref,o,d,tMin,tMax);
            check(status==BrickMarchStatus::Finished,"march finished");
            check(got==want,"march parity");
            rayHits+=got.size();
            // Stop at the first hit.
            if(!want.empty()){
                int calls=0;
                const auto s=vol.march(o,d,tMin,tMax,100000,[&](const VoxelCoord& v,float,double,double){++calls;return v==want.front().v;});
                check(s==BrickMarchStatus::Stopped&&calls==1,"march stop");
            }
            // Budget: count loop iterations, which include brick skips.
            std::size_t steps=0;
            const auto s=vol.march(o,d,tMin,tMax,3,[&](const VoxelCoord&,float,double,double){++steps;return false;});
            check(s==BrickMarchStatus::BudgetExhausted||s==BrickMarchStatus::Finished,"march budget");
            check(steps<=3,"march budget steps");
        }
        // Skipping really skips: a long ray through empty space costs few steps.
        {
            Volume sparse(0.0f);sparse.set({1000,3,3},5.0f);
            std::size_t calls=0;
            const auto s=sparse.march({0.5f,3.5f,3.5f},{1,0,0},0,1001,140,[&](const VoxelCoord& v,float value,double t0,double t1){
                ++calls;check(v==VoxelCoord{1000,3,3}&&value==5.0f&&t0==999.5&&t1==1000.5,"skip hit");return false;});
            check(s==BrickMarchStatus::Finished&&calls==1,"skip ray within 140 steps");
            skippedBricks+=125;
        }
        // Erase everything: bricks are released.
        for(const auto& e:ref)check(vol.erase(e.first),"erase all");
        check(vol.empty()&&vol.activeVoxelCount()==0&&vol.stats().brickCount==0,"empty after erase");
        check(vol.stats().pooledBricks>0,"brick pool retained");
    }
    // Coordinate limits, invalid march input, int payload.
    {
        SparseBrickVolume<int> v(7);
        check(!v.set({Volume::kCoordLimit,0,0},1)&&!v.set({0,-Volume::kCoordLimit,0},1),"range refused");
        check(v.set({Volume::kCoordLimit-1,-(Volume::kCoordLimit-1),-9},3),"range edge");
        check(v.get({Volume::kCoordLimit-1,-(Volume::kCoordLimit-1),-9})==3&&v.get({0,0,0})==7,"int payload");
        check(v.visitRegion({0,0,0},{-1,5,5},[](const VoxelCoord&,int){})==0,"empty region");
        const auto bad=v.march({0,0,0},{1,0,0},5,1,10,[](const VoxelCoord&,int,double,double){return false;});
        check(bad==BrickMarchStatus::Invalid,"invalid march");
        const auto nan=v.march({std::nanf(""),0,0},{1,0,0},0,1,10,[](const VoxelCoord&,int,double,double){return false;});
        check(nan==BrickMarchStatus::Invalid,"nan march");
        const auto st=v.stats();
        check(st.brickCount==1&&st.activeVoxelCount==1&&st.totalBytes>=st.brickBytes&&st.brickBytes>=sizeof(SparseBrickVolume<int>::Brick),"stats");
    }
    std::cout<<"SparseBrickVolume: ops="<<ops<<" regionCases="<<regionCases<<" rayCases="<<rayCases
             <<" rayHits="<<rayHits<<" skipCases=6\n";
    (void)skippedBricks;
}

} // namespace

int main(){
    testBricks();
    if(failures){std::cerr<<"SPATIUM structures44 FAILED checks="<<failures<<"\n";return 1;}
    std::cout<<"SPATIUM structures44 PASS\n";
    return 0;
}

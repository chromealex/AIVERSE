// SPATIUM swept broad phase (exact TOI) and pair begin/end events.
#include "engine/spatial/PairEvents.h"
#include "engine/spatial/SweepAndPrune.h"
#include "engine/spatial/SweptBroadphase.h"
#include <cstdlib>
#include <iostream>
#include <random>

using namespace aiverse::lib::algorithms;
namespace sp=aiverse::spatial;
static void check(bool ok,const char* what){if(!ok){std::cerr<<"SPATIUM swept/events failure: "<<what<<"\n";std::exit(1);}}
using Box=SpatialGrid<3,uint32_t>::Bounds;
using Body=SweptBody<3,uint32_t>;

// Independent oracle with __int128: entry/exit times as fractions.
struct Frac {__int128 n,d;}; // d>0
static bool lessF(Frac a,Frac b){return a.n*b.d<b.n*a.d;}
static bool oracle(const Box& a,const std::array<int64_t,3>& d,const Box& b,Frac& enter){
    Frac lo{0,1},hi{1,1};
    for(int i=0;i<3;++i){
        if(d[i]==0){if(a.min[i]>b.max[i]||a.max[i]<b.min[i])return false;continue;}
        Frac e{__int128(b.min[i])-a.max[i],d[i]},x{__int128(b.max[i])-a.min[i],d[i]};
        if(d[i]<0){std::swap(e,x);}
        if(e.d<0){e.n=-e.n;e.d=-e.d;}
        if(x.d<0){x.n=-x.n;x.d=-x.d;}
        if(lessF(lo,e))lo=e;
        if(lessF(x,hi))hi=x;
        if(lessF(hi,lo))return false;
    }
    enter=lo;return true;
}
static bool sameTime(const sp::ExactRatio& r,Frac f){
    const __int128 n=r.negative?-__int128(r.numerator):__int128(r.numerator);
    return n*f.d==f.n*__int128(r.denominator);
}
int main(){
    std::mt19937_64 rng(11);
    auto box=[&](int64_t range,int64_t ext){Box b;for(int i=0;i<3;++i){b.min[i]=int64_t(rng()%uint64_t(range))-range/2;b.max[i]=b.min[i]+int64_t(rng()%uint64_t(ext));}return b;};
    for(int round=0;round<4;++round){
        std::vector<Body> movers;
        for(uint32_t i=0;i<300;++i){
            Body b{i,box(1500,60),{}};
            for(int a=0;a<3;++a)b.delta[a]=int64_t(rng()%800)-400;
            if(i%10==0)b.delta={0,0,0};
            if(round==3)for(int a=0;a<3;++a){b.start.min[a]*=int64_t(1)<<48;b.start.max[a]*=int64_t(1)<<48;b.delta[a]*=int64_t(1)<<48;}
            movers.push_back(b);
        }
        std::vector<BvhEntry<3,uint32_t>> statics;
        for(uint32_t i=0;i<200;++i){auto b=box(1500,200);if(round==3)for(int a=0;a<3;++a){b.min[a]*=int64_t(1)<<48;b.max[a]*=int64_t(1)<<48;}statics.push_back({100000+i,b});}
        Bvh<3,uint32_t> tree;tree.build(statics,4);
        const auto contacts=sweptContacts<3,uint32_t>(movers,&tree);
        size_t expected=0;
        for(size_t i=0;i<movers.size();++i){
            for(size_t j=i+1;j<movers.size();++j){
                std::array<int64_t,3> rel{};for(int a=0;a<3;++a)rel[a]=movers[i].delta[a]-movers[j].delta[a];
                Frac f;
                if(!oracle(movers[i].start,rel,movers[j].start,f))continue;
                ++expected;
                bool found=false;
                for(const auto& c:contacts)if(!c.againstStatic&&c.a==movers[i].id&&c.b==movers[j].id){found=sameTime(c.time,f);break;}
                check(found,"mover pair contact with exact time");
            }
            for(const auto& s:statics){
                Frac f;
                if(!oracle(movers[i].start,movers[i].delta,s.bounds,f))continue;
                ++expected;
                bool found=false;
                for(const auto& c:contacts)if(c.againstStatic&&c.a==movers[i].id&&c.b==s.id){found=sameTime(c.time,f);break;}
                check(found,"static contact with exact time");
            }
        }
        check(contacts.size()==expected,"no extra contacts");
        check(expected>20,"non-trivial swept scene");
        for(size_t k=1;k<contacts.size();++k)check(!(contacts[k].time<contacts[k-1].time),"sorted by time of impact");
    }
    // Pair events over a persistent SAP.
    SweepAndPrune<3,uint32_t> sap;
    PairEvents<uint32_t> events;
    std::vector<std::pair<uint32_t,Box>> objects;
    for(uint32_t i=0;i<400;++i)objects.push_back({i,box(3000,80)});
    std::vector<std::pair<uint32_t,uint32_t>> previous;
    for(int frame=0;frame<30;++frame){
        for(auto& o:objects)for(int a=0;a<3;++a){const int64_t s=int64_t(rng()%41)-20;o.second.min[a]+=s;o.second.max[a]+=s;}
        std::vector<BvhEntry<3,uint32_t>> rows;for(auto& o:objects)rows.push_back({o.first,o.second});
        sap.update(rows);
        std::vector<std::pair<uint32_t,uint32_t>> found;sap.pairs(found);
        events.update(found);
        std::vector<std::pair<uint32_t,uint32_t>> brute;
        for(size_t i=0;i<objects.size();++i)for(size_t j=i+1;j<objects.size();++j){
            bool ov=true;for(int a=0;a<3;++a)if(objects[i].second.max[a]<objects[j].second.min[a]||objects[j].second.max[a]<objects[i].second.min[a])ov=false;
            if(ov)brute.emplace_back(objects[i].first,objects[j].first);
        }
        check(events.pairs()==brute,"current pairs equal brute force");
        std::vector<std::pair<uint32_t,uint32_t>> in,out;
        std::set_difference(brute.begin(),brute.end(),previous.begin(),previous.end(),std::back_inserter(in));
        std::set_difference(previous.begin(),previous.end(),brute.begin(),brute.end(),std::back_inserter(out));
        check(events.began()==in&&events.ended()==out,"began/ended events");
        previous=brute;
    }
    events.remove(objects[0].first);
    for(const auto& p:events.pairs())check(p.first!=objects[0].first&&p.second!=objects[0].first,"remove drops pairs");
    std::cout<<"SPATIUM swept broad phase and pair events PASS\n";
}

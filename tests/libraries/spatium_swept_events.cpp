// SPATIUM pair begin/end events.
#include "engine/spatial/PairEvents.h"
#include "engine/spatial/Bvh.h"
#include <cstdlib>
#include <iostream>
#include <random>

using namespace nemi::lib::algorithms;
static void check(bool ok,const char* what){if(!ok){std::cerr<<"SPATIUM swept/events failure: "<<what<<"\n";std::exit(1);}}
using Box=SpatialGrid<3,uint32_t>::Bounds;

int main(){
    std::mt19937_64 rng(11);
    auto box=[&](int64_t range,int64_t ext){Box b;for(int i=0;i<3;++i){b.min[i]=int64_t(rng()%uint64_t(range))-range/2;b.max[i]=b.min[i]+int64_t(rng()%uint64_t(ext));}return b;};
    // Pair events over the pairs of a tree.
    PairEvents<uint32_t> events;
    std::vector<std::pair<uint32_t,Box>> objects;
    for(uint32_t i=0;i<400;++i)objects.push_back({i,box(3000,80)});
    std::vector<std::pair<uint32_t,uint32_t>> previous;
    for(int frame=0;frame<30;++frame){
        for(auto& o:objects)for(int a=0;a<3;++a){const int64_t s=int64_t(rng()%41)-20;o.second.min[a]+=s;o.second.max[a]+=s;}
        std::vector<BvhEntry<3,uint32_t>> rows;for(auto& o:objects)rows.push_back({o.first,o.second});
        Bvh<3,uint32_t> tree;tree.build(rows,4);
        std::vector<std::pair<uint32_t,uint32_t>> found;tree.selfPairs(found);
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

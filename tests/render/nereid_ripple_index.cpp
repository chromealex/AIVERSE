#include "engine/world/NereidRippleIndex.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>
using namespace aiverse::world;
void check(bool ok,const char* why){if(!ok)throw std::runtime_error(why);}
int main(){
    std::vector<NereidRippleIndexEntry> entries;
    for(size_t i=0;i<256;++i){
        double x=1e8+double(i%64)*37,z=-1e8+double(i%11)*17;
        double r=double(i%9)+.5;
        entries.push_back({1+i/64,x-r,x+r,z-r,z+r,i});
    }
    // Long interval must survive prefix pruning despite many short intervals.
    entries[0]={1,1e8,1e8+3000,-1e8,-1e8+3000,0};
    NereidRippleIndex index;index.rebuild(entries);
    size_t checks=0,inspected=0;
    for(uint64_t body=0;body<=5;++body)for(int x=0;x<=70;++x)for(int z=0;z<=12;++z){
        double a=1e8+x*35,b=a+9,c=-1e8+z*15,d=c+12;
        std::vector<size_t> expected,actual;
        for(const auto& e:entries)if(e.body==body&&e.minX<=b&&e.maxX>=a&&e.minZ<=d&&e.maxZ>=c)expected.push_back(e.index);
        check(index.query(body,a,b,c,d,[&](size_t i){actual.push_back(i);},inspected),"valid query");
        std::sort(actual.begin(),actual.end());check(actual==expected,"exact AABB query parity");
        ++checks;
    }
    check(inspected<checks*entries.size()/4,"broad-phase inspected reduction");
    size_t visits=0,n=0;
    check(index.query(1,1e8,1e8,-1e8,-1e8,[&](size_t){++visits;},n)&&visits>0,"inclusive boundary");
    entries[0].minX=std::numeric_limits<double>::quiet_NaN();index.rebuild(entries);
    check(!index.query(1,0,1,0,1,[](size_t){},n),"invalid index falls back");
    index.rebuild({});check(index.query(1,0,1,0,1,[](size_t){throw std::runtime_error("empty visit");},n),"empty");
    std::cout<<"PASS ripple index "<<checks<<" queries, "<<inspected<<" inspected entries\n";
}

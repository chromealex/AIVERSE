// Presentation-only interval index; no simulation/ECS or renderer dependency.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace aiverse::world {
struct NereidRippleIndexEntry {
    uint64_t body=0;
    double minX=0,maxX=0,minZ=0,maxZ=0;
    size_t index=0;
    double prefixMaxX=0;
};
class NereidRippleIndex {
    std::vector<NereidRippleIndexEntry> entries_;
    bool valid_=true;
public:
    void rebuild(std::vector<NereidRippleIndexEntry> entries){
        valid_=true;
        for(const auto& e:entries)
            if(!std::isfinite(e.minX)||!std::isfinite(e.maxX)||
               !std::isfinite(e.minZ)||!std::isfinite(e.maxZ)||
               e.minX>e.maxX||e.minZ>e.maxZ){valid_=false;break;}
        if(!valid_){entries_.clear();return;}
        std::sort(entries.begin(),entries.end(),[](const auto& a,const auto& b){
            if(a.body!=b.body)return a.body<b.body;
            if(a.minX!=b.minX)return a.minX<b.minX;
            return a.index<b.index;
        });
        for(size_t i=0;i<entries.size();++i)
            entries[i].prefixMaxX=i&&entries[i-1].body==entries[i].body?
                std::max(entries[i-1].prefixMaxX,entries[i].maxX):entries[i].maxX;
        entries_=std::move(entries);
    }
    // False means the caller must use the original exhaustive path.
    // Inclusive AABBs are only a broad phase; exact annulus filtering follows.
    template<class Visit>
    bool query(uint64_t body,double minX,double maxX,double minZ,double maxZ,
               Visit&& visit,size_t& inspected)const{
        if(!valid_||!std::isfinite(minX)||!std::isfinite(maxX)||
           !std::isfinite(minZ)||!std::isfinite(maxZ)||minX>maxX||minZ>maxZ)return false;
        const auto first=std::lower_bound(entries_.begin(),entries_.end(),body,
            [](const auto& e,uint64_t b){return e.body<b;});
        const auto last=std::upper_bound(first,entries_.end(),body,
            [](uint64_t b,const auto& e){return b<e.body;});
        auto it=std::lower_bound(first,last,minX,
            [](const auto& e,double x){return e.prefixMaxX<x;});
        for(;it!=last&&it->minX<=maxX;++it){
            ++inspected;
            if(it->maxX>=minX&&it->minZ<=maxZ&&it->maxZ>=minZ)visit(it->index);
        }
        return true;
    }
};
}

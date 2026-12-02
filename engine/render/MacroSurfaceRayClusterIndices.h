#pragma once
// Exact oriented source-triangle identity for a selected STRATA index range.
// This is CPU provenance, not a visibility or GPU residency certificate.
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace aiverse::render::macro {
inline constexpr uint32_t maxSurfaceRayClusterSourceFaces=2048;
inline constexpr uint32_t maxSurfaceRayClusterSourceCatalogFaces=4096;
inline constexpr uint32_t maxSurfaceRayClusterFaces=128;
inline constexpr uint32_t maxSurfaceRayClusterNodeVisits=1024;
inline constexpr uint32_t maxSurfaceRayClusterCertifiedFaces=4096;
using SurfaceRayIndexTriangle=std::array<uint32_t,3>;
inline SurfaceRayIndexTriangle orientedSurfaceRayTriangle(SurfaceRayIndexTriangle t)noexcept{
    const auto at=std::min_element(t.begin(),t.end())-t.begin();
    return {t[at],t[(at+1)%3],t[(at+2)%3]};
}
struct SurfaceRayClusterIndexMatch {
    std::array<uint32_t,maxSurfaceRayClusterFaces> sourceFaces{};
    uint32_t count=0;
};
class SurfaceRayClusterIndexLookup {
    struct Entry {SurfaceRayIndexTriangle key{};uint32_t face=0;};
    std::array<Entry,maxSurfaceRayClusterSourceFaces> entries_{};
    uint32_t count_=0;
public:
    bool build(std::span<const SurfaceRayIndexTriangle> source)noexcept{
        count_=0;
        if(source.empty()||source.size()>entries_.size())return false;
        for(uint32_t i=0;i<source.size();++i){
            const auto t=source[i];
            if(t[0]==t[1]||t[1]==t[2]||t[2]==t[0])return false;
            entries_[i]={orientedSurfaceRayTriangle(t),i};
        }
        const auto end=entries_.begin()+source.size();
        std::sort(entries_.begin(),end,[](const Entry& a,const Entry& b){return a.key<b.key;});
        for(auto it=entries_.begin()+1;it!=end;++it)if((it-1)->key==it->key)return false;
        count_=uint32_t(source.size());return true;
    }
    bool match(std::span<const uint32_t> indices,SurfaceRayClusterIndexMatch& out)const noexcept{
        out={};
        if(!count_||indices.empty()||indices.size()%3u||indices.size()/3u>maxSurfaceRayClusterFaces)return false;
        SurfaceRayClusterIndexMatch next{};
        std::array<bool,maxSurfaceRayClusterSourceFaces> seen{};
        const auto end=entries_.begin()+count_;
        for(size_t i=0;i<indices.size();i+=3){
            const SurfaceRayIndexTriangle key=orientedSurfaceRayTriangle({indices[i],indices[i+1],indices[i+2]});
            const auto it=std::lower_bound(entries_.begin(),end,key,[](const Entry& e,const SurfaceRayIndexTriangle& t){return e.key<t;});
            if(it==end||it->key!=key||seen[it->face])return false;
            seen[it->face]=true;next.sourceFaces[next.count++]=it->face;
        }
        out=next;return true;
    }
};
} // namespace aiverse::render::macro

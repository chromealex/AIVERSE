// Fixed-topology GPU BVH candidate. Input triangle order is preserved:
// static CPU prefix followed by actual GPU-produced primitive ranges.
// This is topology only, not a valid BVH until all positions/bounds are
// produced. Never pass the unrefitted nodes to a lighting consumer.
#pragma once
#include "GiGpuBvhValidator.h"
#include <span>

namespace aiverse::render {
struct GiGpuCasterRefitLevel {uint32_t first=0,count=0;};
struct GiGpuCasterRefitTopology {
    std::vector<GiGpuBvhNode> nodes;
    std::vector<GiGpuCasterRefitLevel> levels; // breadth-first; dispatch in reverse
    uint32_t triangleCount=0;
};
inline bool makeGiGpuCasterRefitTopology(size_t triangleCount,GiGpuCasterRefitTopology& out){
    if(!triangleCount||triangleCount>GiGpuBvh::kMaxPagedTriangles)return false;
    try{
        GiGpuCasterRefitTopology next;
        next.triangleCount=uint32_t(triangleCount);
        struct Pending {uint32_t first,count;};
        std::vector<Pending> pending{{0,next.triangleCount}};
        next.nodes.emplace_back();
        size_t first=0;
        while(first<pending.size()){
            const size_t last=pending.size();
            if(next.levels.size()>=GiGpuBvh::kGpuStackCapacity)return false;
            next.levels.push_back({uint32_t(first),uint32_t(last-first)});
            for(size_t i=first;i<last;++i){
                const auto p=pending[i];
                if(p.count<=GiGpuBvh::kLeafSize){
                    next.nodes[i].meta={0,0,p.first,p.count};
                }else{
                    const uint32_t left=uint32_t(pending.size()),n=p.count/2;
                    next.nodes[i].meta={left,left+1,0,0};
                    pending.push_back({p.first,n});
                    pending.push_back({p.first+n,p.count-n});
                    next.nodes.resize(pending.size());
                }
            }
            first=last;
        }
        if(next.nodes.size()>2*triangleCount+4096)return false;
        out=std::move(next);return true;
    }catch(const std::exception&){return false;}
}
inline bool giGpuCasterTriangleFinite(const GiGpuBvhTri& t)noexcept{
    for(const auto v:{t.a,t.b,t.c})
        if(!std::isfinite(v.x)||!std::isfinite(v.y)||!std::isfinite(v.z)||
           std::abs(v.x)>50000000.f||std::abs(v.y)>50000000.f||std::abs(v.z)>50000000.f)
            return false;
    for(float a:{t.albedo.x,t.albedo.y,t.albedo.z})
        if(!std::isfinite(a)||a<0||a>10000.f)return false;
    return true;
}
// CPU parity oracle for the same bottom-up refit. It rebuilds the canonical
// topology locally, so no externally modified node/level metadata is trusted.
inline bool refitGiGpuCasterCpuReference(std::span<const GiGpuBvhTri> triangles,GiGpuBvh& out){
    GiGpuCasterRefitTopology topology;
    if(!makeGiGpuCasterRefitTopology(triangles.size(),topology))return false;
    for(const auto& t:triangles)if(!giGpuCasterTriangleFinite(t))return false;
    try{
        GiGpuBvh next;next.nodes=std::move(topology.nodes);
        next.triangles.assign(triangles.begin(),triangles.end());
        const auto xyz=[](float4 p){return float3{p.x,p.y,p.z};};
        for(auto level=topology.levels.rbegin();level!=topology.levels.rend();++level)
            for(uint32_t i=level->first;i<level->first+level->count;++i){
                auto& n=next.nodes[i];
                float3 lo{},hi{};
                if(n.meta[3]){
                    lo=hi=xyz(next.triangles[n.meta[2]].a);
                    for(uint32_t j=0;j<n.meta[3];++j){
                        const auto& t=next.triangles[n.meta[2]+j];
                        for(auto p:{t.a,t.b,t.c}){lo=min3(lo,xyz(p));hi=max3(hi,xyz(p));}
                    }
                }else{
                    const auto& a=next.nodes[n.meta[0]];const auto& b=next.nodes[n.meta[1]];
                    lo=min3(xyz(a.lo),xyz(b.lo));hi=max3(xyz(a.hi),xyz(b.hi));
                }
                n.lo={lo.x,lo.y,lo.z,0};n.hi={hi.x,hi.y,hi.z,0};
            }
        const auto v=giValidateGpuBvh(next,GiGpuBvh::kMaxPagedTriangles);
        if(!v.valid||v.referencedTriangles!=triangles.size())return false;
        out=std::move(next);return true;
    }catch(const std::exception&){return false;}
}
} // namespace aiverse::render

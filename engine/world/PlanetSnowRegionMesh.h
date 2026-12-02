#pragma once
// Shared, bounded physical chart-region projection. No camera, RHI,
// physics scene or ECS dependency. Fine cells replace the coarse triangles.
#include "TerraWeavePlanetSnowMesh.h"
#include <map>
#include <span>
#include <utility>

namespace aiverse::terraweave {
constexpr size_t planetSnowRegionMaxVertices=65536,planetSnowRegionMaxTriangles=131072;
constexpr size_t planetSnowRenderMaxLeaves=4096,planetSnowRenderMaxBytes=256ull*1024*1024;
struct PlanetSnowRegionRect {
    int face=0,x=0,y=0,width=0,height=0;
};
inline bool validPlanetSnowRegionRect(int n,PlanetSnowRegionRect r)noexcept{
    return n>=2&&n<=512&&r.face>=0&&r.face<6&&r.x>=0&&r.y>=0&&
        r.width>0&&r.height>0&&r.width<=16&&r.height<=16&&r.x<=n-r.width&&r.y<=n-r.height;
}
// Reject dropped odd-sized quadtree strips, duplicates, holes, and excess
// whole-body work rather than silently showing coarse or missing terrain.
inline bool validPlanetSnowRegionCover(int n,std::span<const PlanetSnowRegionRect> regions){
    if(n<2||n>512||regions.empty()||regions.size()>planetSnowRenderMaxLeaves)return false;
    std::vector<uint8_t> occupied(size_t(6)*n*n);
    size_t count=0;
    for(auto r:regions){
        if(!validPlanetSnowRegionRect(n,r))return false;
        for(int y=r.y;y<r.y+r.height;++y)for(int x=r.x;x<r.x+r.width;++x){
            auto& bit=occupied[(size_t(r.face)*n+y)*n+x];
            if(bit)return false;
            bit=1;++count;
        }
    }
    return count==occupied.size();
}
struct PlanetSnowRegionSample {
    PlanetSnowPoint position{};
    uint32_t depthRaw=0;
    bool operator==(const PlanetSnowRegionSample&)const=default;
};
struct PlanetSnowRegionVertex {
    PlanetSnowRegionSample sample;
    uint32_t aRaw=0,bRaw=0; // absolute face chart in Q16 cell units
};
struct PlanetSnowRegionMesh {
    std::vector<PlanetSnowRegionVertex> vertices;
    std::vector<uint32_t> indices;
};
// coarse(face,x,y) -> optional<PlanetSnowRegionSample>; fine(face,x,y)
// -> const PlanetSnowCellMesh* or null. Both come from one immutable snapshot.
// Weld by chart coordinate, NOT by rounded world position, and reject any
// inconsistent shared vertex. Keep the existing outward (00,11) diagonal.
template<class Coarse,class Fine>
inline std::optional<PlanetSnowRegionMesh> buildPlanetSnowRegionMesh(
        int n,PlanetSnowRegionRect r,Coarse&& coarse,Fine&& fine){
    if(!validPlanetSnowRegionRect(n,r))return {};
    constexpr uint32_t missing=std::numeric_limits<uint32_t>::max();
    PlanetSnowRegionMesh out;
    std::map<std::pair<uint32_t,uint32_t>,uint32_t> welded;
    const auto vertex=[&](uint32_t a,uint32_t b,const PlanetSnowRegionSample& value){
        if(!validPlanetSnowPoint(value.position)||value.depthRaw>planetSnowMeshMaxDepth)return missing;
        const auto key=std::pair{a,b};
        if(const auto it=welded.find(key);it!=welded.end())
            return out.vertices[it->second].sample==value?it->second:missing;
        if(out.vertices.size()>=planetSnowRegionMaxVertices)return missing;
        const auto index=uint32_t(out.vertices.size());
        out.vertices.push_back({value,a,b});welded.emplace(key,index);return index;
    };
    const auto triangle=[&](uint32_t a,uint32_t b,uint32_t c){
        if(a==missing||b==missing||c==missing||a==b||b==c||a==c||
           out.indices.size()/3>=planetSnowRegionMaxTriangles||
           !planetSnowOutward(out.vertices[a].sample.position,out.vertices[b].sample.position,
                              out.vertices[c].sample.position))return false;
        out.indices.insert(out.indices.end(),{a,b,c});return true;
    };
    const auto baseVertex=[&](int x,int y){
        const auto v=coarse(r.face,x,y);
        return v?vertex(uint32_t(x)*planetSnowMeshOne,uint32_t(y)*planetSnowMeshOne,*v):missing;
    };
    for(int y=r.y;y<r.y+r.height;++y)for(int x=r.x;x<r.x+r.width;++x){
        const auto* mesh=fine(r.face,x,y);
        if(!mesh){
            const auto a=baseVertex(x,y),b=baseVertex(x+1,y),c=baseVertex(x,y+1),d=baseVertex(x+1,y+1);
            if(!triangle(a,c,d)||!triangle(a,d,b))return {};
            continue;
        }
        const auto count=planetSnowMeshTriangleCount(mesh->factor,mesh->fineEdges);
        if(!count||mesh->indices.size()!=size_t(count)*3||count>planetSnowRegionMaxTriangles-out.indices.size()/3||
           mesh->vertices.empty()||mesh->vertices.size()>size_t(mesh->factor+1)*(mesh->factor+1))return {};
        std::vector<uint32_t> remap;remap.reserve(mesh->vertices.size());
        for(const auto& v:mesh->vertices){
            if(v.uRaw>planetSnowMeshOne||v.vRaw>planetSnowMeshOne)return {};
            const auto index=vertex(uint32_t(x)*planetSnowMeshOne+v.uRaw,uint32_t(y)*planetSnowMeshOne+v.vRaw,
                                    {v.position,v.depthRaw});
            if(index==missing)return {};
            remap.push_back(index);
        }
        for(size_t i=0;i<mesh->indices.size();i+=3){
            const auto a=mesh->indices[i],b=mesh->indices[i+1],c=mesh->indices[i+2];
            if(a>=remap.size()||b>=remap.size()||c>=remap.size()||!triangle(remap[a],remap[b],remap[c]))return {};
        }
    }
    return out;
}
} // namespace aiverse::terraweave

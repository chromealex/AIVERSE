#pragma once
// Derived physical triangles: retain the original coarse chord surface,
// refine only marked cells, and displace by the committed contact residual.
// This header has no ECS, renderer, physics, or camera dependency.
#include "TerraWeaveSnowNestedGrid.h"
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <vector>

namespace aiverse::terraweave {
constexpr uint32_t planetSnowMeshOne=65536;
constexpr int64_t planetSnowMeshExtent=1500ll*planetSnowMeshOne;
constexpr uint32_t planetSnowMeshMaxDepth=200u*planetSnowMeshOne;
constexpr size_t planetSnowMeshMaxTriangles=4000000;
using PlanetSnowPoint=std::array<int64_t,3>; // body-local Q16 metres
struct PlanetSnowMeshVertex {
    PlanetSnowPoint position{};
    uint32_t depthRaw=0,uRaw=0,vRaw=0;
    bool operator==(const PlanetSnowMeshVertex&)const=default;
};
struct PlanetSnowCellMesh {
    uint32_t factor=0;uint8_t fineEdges=0;
    std::vector<PlanetSnowMeshVertex> vertices;
    std::vector<uint32_t> indices;
    bool operator==(const PlanetSnowCellMesh&)const=default;
};
inline bool validPlanetSnowMeshFactor(uint32_t factor)noexcept{
    return factor>=2&&factor<=128&&!(factor&(factor-1));
}
inline uint32_t planetSnowMeshTriangleCount(uint32_t factor,uint8_t edges)noexcept{
    return validPlanetSnowMeshFactor(factor)?snowNestedTriangleCountLimited(2,factor+1,edges,128):0;
}
inline bool validPlanetSnowPoint(const PlanetSnowPoint& p)noexcept{
    for(const auto x:p)if(x< -planetSnowMeshExtent||x>planetSnowMeshExtent)return false;
    return true;
}
// Signed round-half-up, independent of edge traversal direction.
inline int64_t planetSnowRound(int64_t value)noexcept{
    constexpr int64_t one=planetSnowMeshOne;
    const auto adjusted=value+one/2;
    return adjusted/one-(adjusted%one<0);
}
struct PlanetSnowChord {
    // Coarse top points in (00,10,01,11) order. Preserve the existing
    // (00,11) diagonal and interpolate the actual chord, not a new sphere.
    std::array<PlanetSnowPoint,4> top{};
    std::array<uint32_t,4> depthRaw{};
    bool valid()const noexcept{
        for(size_t i=0;i<4;++i)if(!validPlanetSnowPoint(top[i])||depthRaw[i]>planetSnowMeshMaxDepth)return false;
        return true;
    }
    std::optional<PlanetSnowMeshVertex> sample(uint32_t u,uint32_t v,
            const PlanetSnowPoint& radialUp,int64_t residual)const noexcept{
        constexpr int64_t one=planetSnowMeshOne;
        if(u>one||v>one||!valid())return {};
        for(auto x:radialUp)if(x< -one||x>one)return {};
        const std::array<int64_t,4> weights{one-std::max(u,v),u>=v?int64_t(u-v):0,
            v>u?int64_t(v-u):0,std::min(u,v)};
        PlanetSnowMeshVertex out;out.uRaw=u;out.vRaw=v;
        int64_t depth=0;
        for(size_t i=0;i<4;++i)depth+=weights[i]*depthRaw[i];
        depth=planetSnowRound(depth);
        const auto offset=std::clamp<int64_t>(residual,-depth,std::min<int64_t>(depth,planetSnowMeshMaxDepth-depth));
        out.depthRaw=uint32_t(depth+offset);
        for(size_t axis=0;axis<3;++axis){
            int64_t value=0;for(size_t i=0;i<4;++i)value+=weights[i]*top[i][axis];
            out.position[axis]=planetSnowRound(value)+planetSnowRound(offset*radialUp[axis]);
        }
        if(!validPlanetSnowPoint(out.position))return {};
        return out;
    }
};
// Validate nondegenerate outward-facing triangles in body-local space.
// Wide float arithmetic is admission-only, never a simulation input.
inline bool planetSnowOutward(const PlanetSnowPoint& a,const PlanetSnowPoint& b,const PlanetSnowPoint& c)noexcept{
    const double ux=double(b[0]-a[0]),uy=double(b[1]-a[1]),uz=double(b[2]-a[2]);
    const double vx=double(c[0]-a[0]),vy=double(c[1]-a[1]),vz=double(c[2]-a[2]);
    return (uy*vz-uz*vy)*double(a[0])+(uz*vx-ux*vz)*double(a[1])+(ux*vy-uy*vx)*double(a[2])>0;
}
template<class Sample>
inline std::optional<PlanetSnowCellMesh> buildPlanetSnowCellMesh(uint32_t factor,uint8_t edges,Sample&& sample){
    const auto triangles=planetSnowMeshTriangleCount(factor,edges);
    if(!triangles)return {};
    PlanetSnowCellMesh out;out.factor=factor;out.fineEdges=edges;
    const uint32_t side=factor+1,missing=std::numeric_limits<uint32_t>::max();
    std::vector<uint32_t> remap(size_t(side)*side,missing);
    out.vertices.reserve(remap.size());out.indices.reserve(size_t(triangles)*3);
    bool good=true;
    const auto vertex=[&](uint32_t i){
        auto& dst=remap[i];if(dst!=missing)return dst;
        const uint32_t u=(i%side)*planetSnowMeshOne/factor,v=(i/side)*planetSnowMeshOne/factor;
        auto value=sample(u,v);
        if(!value||value->uRaw!=u||value->vRaw!=v||value->depthRaw>planetSnowMeshMaxDepth||
           !validPlanetSnowPoint(value->position)){good=false;return missing;}
        dst=uint32_t(out.vertices.size());out.vertices.push_back(*value);return dst;
    };
    const bool topology=visitSnowNestedTrianglesLimited(2,side,edges,128,[&](SnowGridTriangle t){
        if(!good)return;
        const auto a=vertex(t.a),b=vertex(t.b),c=vertex(t.c);
        if(!good)return;
        if(!planetSnowOutward(out.vertices[a].position,out.vertices[b].position,out.vertices[c].position)){good=false;return;}
        out.indices.insert(out.indices.end(),{a,b,c});
    });
    if(!topology||!good||out.indices.size()!=size_t(triangles)*3)return {};
    return out;
}
} // namespace aiverse::terraweave

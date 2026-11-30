// Read-only triangle views of the ACTUAL selected clipmap index ranges.
// Used by consumers such as MACRO to sample existing surfaces, not to
// create a second Model, persistent mesh or independently selected LOD.
// CPU reference only: this is not GPU frontmost visibility/provenance.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"

namespace aiverse::render {
struct GeometryClipmapSurfaceVertex {
    int64_t worldXcm=0,worldZcm=0;
    float heightMetres=0;
};
struct GeometryClipmapSurfaceTriangle {
    std::array<GeometryClipmapSurfaceVertex,3> vertices{};
    uint32_t level=0,firstIndex=0;
    bool transition=false;
};
struct GeometryClipmapSurfaceTriangleBudget {
    size_t maxTriangles=262144;
};
struct GeometryClipmapSurfaceVisitStats {
    size_t triangles=0;
    bool complete=false;
};

// Exact read of an unmorphed lattice vertex, in the same R32F metres
// representation as the published GPU atlas. No sample of unselected LOD.
inline GeometryClipmapSurfaceVertex geometryClipmapSurfaceVertex(
        GeometryClipmapHeightPages& pages,const GeometryClipmapGpuView& view,
        uint32_t level,GeometryClipmapVertex v) {
    const auto& p=view.window.plan;
    if(level>=p.count||v.x>4*p.quarterCells||v.z>4*p.quarterCells||
       pages.stamp()!=view.window.stamp)
        throw std::invalid_argument("GeometryClipmap stale surface vertex");
    const auto& l=p.levels[level];
    const int64_t x=l.originXcm+v.x*l.spacingCm,z=l.originZcm+v.z*l.spacingCm;
    float height=float(pages.sampleCm(l.spacingCm,x,z))*0.01f;
    if(view.displacement) {
        const uint32_t n=4*p.quarterCells+1;
        const auto tx=geometryClipmapHeightTexel(x,l.spacingCm,n);
        const auto tz=geometryClipmapHeightTexel(z,l.spacingCm,n);
        const float delta=view.displacement->metres.at((size_t(level)*n+tz)*n+tx);
        if(delta!=0.f)height+=delta;
    }
    return {x,z,height};
}

inline std::array<double,3> geometryClipmapSurfaceNormal(const GeometryClipmapSurfaceTriangle& t) {
    const auto& a=t.vertices[0];const auto& b=t.vertices[1];const auto& c=t.vertices[2];
    const double ux=double(b.worldXcm-a.worldXcm)*0.01,uy=double(b.heightMetres)-a.heightMetres,
                 uz=double(b.worldZcm-a.worldZcm)*0.01;
    const double vx=double(c.worldXcm-a.worldXcm)*0.01,vy=double(c.heightMetres)-a.heightMetres,
                 vz=double(c.worldZcm-a.worldZcm)*0.01;
    const double nx=uy*vz-uz*vy,ny=uz*vx-ux*vz,nz=ux*vy-uy*vx;
    const double length=std::sqrt(nx*nx+ny*ny+nz*nz);
    if(!(length>0)||!std::isfinite(length))return {0,1,0};
    const double sign=ny<0?-1.0:1.0;
    return {sign*nx/length,sign*ny/length,sign*nz/length};
}

// Coordinates are converted exactly as the regular/transition vertex
// shaders do; local positions are suitable for projected triangle sampling.
inline std::array<float,3> geometryClipmapSurfacePosition(
        GeometryClipmapSurfaceVertex v,GeometryClipmapRenderOriginCm origin) {
    return {float(v.worldXcm-origin.x)*0.01f,
            v.heightMetres-float(origin.y)*0.01f,
            float(v.worldZcm-origin.z)*0.01f};
}

// The source's exact index set, not a second coverage planner. Refuse a
// stale lease or morphing lattice (displaced leases always use morph zero).
// Corrected seam triangles are read from the actual replacement indices.
// Count all selected triangles before invoking visitor: overbudget is
// atomic refusal, not an apparently complete prefix. The visitor can
// stop early explicitly (stats.complete remains false). This does not
// prove occlusion, GPU raster visibility or authorize base suppression.
template<class Visitor>
GeometryClipmapSurfaceVisitStats visitGeometryClipmapSurfaceTriangles(
        GeometryClipmapGpuRenderer& owner,GeometryClipmapHeightPages& pages,
        const GeometryClipmapGpuLease& view,
        const std::shared_ptr<const GeometryClipmapMaskedPlan>& mask,
        float effectiveMorphCells,GeometryClipmapSurfaceTriangleBudget budget,Visitor&& visit) {
    GeometryClipmapSurfaceVisitStats stats;
    if(!owner.owns(view)||!owner.ownsHeightSource(pages)||!owner.blockTemplates()||
       pages.stamp()!=view->window.stamp||!std::isfinite(effectiveMorphCells)||effectiveMorphCells<0||
       (!view->displacement&&effectiveMorphCells!=0.f)||
       (!view->displacement&&mask&&mask->morphCells!=0.f)||
       budget.maxTriangles>size_t(16)*257*257*2+262144||
       (mask&&!owner.ownsMasked(view,*mask)))return stats;
    const auto& p=view->window.plan;
    const auto& mesh=*owner.blockTemplates();
    size_t required=0;
    if(mask){
        for(const auto& block:mask->blocks)
            required+=mesh.blocks(p.levels[block.level].topology)[block.block].indexCount/3;
        if(mask->transition.indices.size()%3)return stats;
        required+=mask->transition.indices.size()/3;
        for(auto index:mask->transition.indices)if(index>=mask->transition.vertices.size())return stats;
        for(const auto& v:mask->transition.vertices){
            const auto part=[](float f,float limit){return std::isfinite(f)&&std::trunc(f)==f&&std::abs(f)<=limit;};
            if(!part(v.xHigh,15259.f)||!part(v.zHigh,15259.f)||!part(v.xLow,65535.f)||
               !part(v.zLow,65535.f)||!std::isfinite(v.heightMetres)||std::abs(v.heightMetres)>10000.f)
                return stats;
            const int64_t x=int64_t(v.xHigh)*65536+int64_t(v.xLow);
            const int64_t z=int64_t(v.zHigh)*65536+int64_t(v.zLow);
            if(x< -kGeometryClipmapLimitCm||x>kGeometryClipmapLimitCm||
               z< -kGeometryClipmapLimitCm||z>kGeometryClipmapLimitCm)return stats;
        }
    }else for(uint32_t level=0;level<p.count;++level)
        required+=mesh.indices(p.levels[level].topology).size()/3;
    if(required>budget.maxTriangles)return stats;
    auto emit=[&](uint32_t level,uint32_t first,std::span<const uint32_t> indices){
        for(size_t i=0;i<indices.size();i+=3){
            GeometryClipmapSurfaceTriangle t;
            t.level=level;t.firstIndex=first+uint32_t(i);
            for(size_t v=0;v<3;++v)t.vertices[v]=geometryClipmapSurfaceVertex(pages,*view,level,
                                                                               mesh.vertex(indices[i+v]));
            ++stats.triangles;
            if(!visit(t))return false;
        }
        return true;
    };
    if(mask){
        for(const auto& d:mask->blocks){
            const auto topology=p.levels[d.level].topology;
            const auto& block=mesh.blocks(topology)[d.block];
            if(!emit(d.level,block.firstIndex,mesh.indices(topology).subspan(block.firstIndex,block.indexCount)))
                return stats;
        }
        for(size_t i=0;i<mask->transition.indices.size();i+=3){
            GeometryClipmapSurfaceTriangle t;
            t.transition=true;t.level=p.count;t.firstIndex=uint32_t(i);
            for(size_t v=0;v<3;++v){
                const auto& a=mask->transition.vertices[mask->transition.indices[i+v]];
                t.vertices[v]={int64_t(a.xHigh)*65536+int64_t(a.xLow),
                               int64_t(a.zHigh)*65536+int64_t(a.zLow),a.heightMetres};
            }
            ++stats.triangles;if(!visit(t))return stats;
        }
    }else for(uint32_t level=0;level<p.count;++level)
        if(!emit(level,0,mesh.indices(p.levels[level].topology)))return stats;
    stats.complete=stats.triangles==required;return stats;
}
} // namespace aiverse::render

// Read-only triangle views of the ACTUAL selected clipmap index ranges.
// Used by consumers such as MACRO to sample existing surfaces, not to
// create a second Model, persistent mesh or independently selected LOD.
// CPU reference only: this is not GPU frontmost visibility/provenance.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"

namespace nemi::render {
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
    bool allowReferenceMorph=false; // opt-in CPU reference, not exact GPU proof
};
struct GeometryClipmapSurfaceVisitStats {
    size_t triangles=0;
    bool complete=false;
    bool heightReferenceOnly=false; // at least one rounding-dependent spatial morph
};

// Read the selected lattice vertex in the same R32F metres domain as
// the published atlas. Optional morph is the common CPU reference; only
// invariant heights are independent of native interpolation rounding.
inline GeometryClipmapSurfaceVertex geometryClipmapSurfaceVertex(
        GeometryClipmapHeightPages& pages,const GeometryClipmapGpuView& view,
        uint32_t level,GeometryClipmapVertex v,float effectiveMorphCells=0.f,
        int64_t maskedTileSpanCm=0,bool* invariant=nullptr) {
    const auto& p=view.window.plan;
    if(level>=p.count||v.x>4*p.quarterCells||v.z>4*p.quarterCells||
       pages.stamp()!=view.window.stamp)
        throw std::invalid_argument("GeometryClipmap stale surface vertex");
    const auto& l=p.levels[level];
    const int64_t x=l.originXcm+v.x*l.spacingCm,z=l.originZcm+v.z*l.spacingCm;
    if(view.bakedMorph){
        if(view.displacement||view.bakedMorph->source!=&pages||
           !geometryClipmapBakedMorphMatches(*view.bakedMorph,view.window,{effectiveMorphCells,maskedTileSpanCm}))
            throw std::invalid_argument("GeometryClipmap incompatible baked morph surface");
        if(invariant)*invariant=true; // read the actual uploaded value, no shader interpolation
        return {x,z,geometryClipmapBakedMorphHeight(*view.bakedMorph,level,x,z)};
    }
    const auto morphed=clipmap_transition_detail::vertexMorphHeight(p,level,v,maskedTileSpanCm,
        view.displacement?0.f:effectiveMorphCells,pages);
    if(invariant)*invariant=morphed.invariant;
    float height=morphed.metres;
    if(view.displacement) {
        const uint32_t n=4*p.quarterCells+1;
        const auto tx=geometryClipmapHeightTexel(x,l.spacingCm,n);
        const auto tz=geometryClipmapHeightTexel(z,l.spacingCm,n);
        const float delta=view.displacement->metres.at((size_t(level)*n+tz)*n+tx);
        if(delta!=0.f)height+=delta;
    }
    return {x,z,height};
}

std::array<double,3> geometryClipmapSurfaceNormal(const GeometryClipmapSurfaceTriangle& t);

// Coordinates are converted exactly as the regular/transition vertex
// shaders do; local positions are suitable for projected triangle sampling.
std::array<float,3> geometryClipmapSurfacePosition(
        GeometryClipmapSurfaceVertex v,GeometryClipmapRenderOriginCm origin);
// Places, clip coordinates, normal and tangent (engine/fledge/ground_triangle.fdg).
struct GeometryClipmapSeenTriangle {
    float3 place[3],normal,tangent;
    float4 clip[3];
};
bool geometryClipmapSeenTriangle(const GeometryClipmapSurfaceTriangle& triangle,GeometryClipmapRenderOriginCm origin,
        const std::array<float,16>& vp,const std::array<std::array<float,2>,3>& materialUv,GeometryClipmapSeenTriangle& out);
bool geometryClipmapSeamVertexGood(const float (&highLowHeight)[5]) noexcept; // xHigh, zHigh, xLow, zLow, height

// Adapter to the existing MACRO ScreenSurfaceVertex contract (or an
// equivalent caller-owned vertex type). Deliberately header-only and
// generic because MACRO's implementation is on its own feature branch.
// Caller supplies ACTUAL material UVs in one consistent unwrapped chart;
// this function does not guess the material for a mixed-control triangle.
// Use the original MACRO sampleProjectedTriangle / makeScreenPoint
// APIs after integration. Reject eye-plane clipping here, as does MACRO's
// reference sampler. This is not a native raster/occlusion certificate.
template<class ScreenSurfaceVertex>
bool geometryClipmapProjectedTriangle(const GeometryClipmapSurfaceTriangle& triangle,
        GeometryClipmapRenderOriginCm origin,const std::array<float,16>& vp,
        const std::array<std::array<float,2>,3>& materialUv,ScreenSurfaceVertex (&out)[3]) {
    GeometryClipmapSeenTriangle t;
    if(!geometryClipmapSeenTriangle(triangle,origin,vp,materialUv,t))return false;
    for(size_t i=0;i<3;++i){
        auto& dst=out[i];
        dst={};
        dst.position={t.place[i].x,t.place[i].y,t.place[i].z};
        dst.normal={t.normal.x,t.normal.y,t.normal.z};
        // MACRO's bitangent = cross(normal,tangent)*sign; PBR terrain
        // uses cross(tangent,normal), hence the handedness is -1.
        dst.tangent={t.tangent.x,t.tangent.y,t.tangent.z,-1.f};
        dst.uv={materialUv[i][0],materialUv[i][1]};
        dst.clip={t.clip[i].x,t.clip[i].y,t.clip[i].z,t.clip[i].w};
    }
    return true;
}

// The source's exact index set, not a second coverage planner. By default
// retain the strict no-morph contract; explicitly allow the CPU spatial
// morph reference for consumers that do not certify GPU visibility.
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
       effectiveMorphCells>float(view->window.plan.quarterCells-1)||
       (view->bakedMorph&&!mask)||
       (!view->displacement&&!view->bakedMorph&&effectiveMorphCells!=0.f&&!budget.allowReferenceMorph)||
       (!view->displacement&&mask&&mask->morphCells!=effectiveMorphCells)||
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
        for(const auto& v:mask->transition.vertices)
            if(!geometryClipmapSeamVertexGood({v.xHigh,v.zHigh,v.xLow,v.zLow,v.heightMetres}))return stats;
    }else for(uint32_t level=0;level<p.count;++level)
        required+=mesh.indices(p.levels[level].topology).size()/3;
    if(required>budget.maxTriangles)return stats;
    auto emit=[&](uint32_t level,uint32_t first,std::span<const uint32_t> indices){
        for(size_t i=0;i<indices.size();i+=3){
            GeometryClipmapSurfaceTriangle t;
            t.level=level;t.firstIndex=first+uint32_t(i);
            for(size_t v=0;v<3;++v){
                bool invariant=false;
                t.vertices[v]=geometryClipmapSurfaceVertex(pages,*view,level,mesh.vertex(indices[i+v]),
                    effectiveMorphCells,mask?mask->tileSpanCm:0,&invariant);
                stats.heightReferenceOnly|=!invariant;
            }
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
} // namespace nemi::render

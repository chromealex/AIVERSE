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
    auto sample=[&](int64_t spacing,int64_t wx,int64_t wz){return pages.sampleCm(spacing,wx,wz);};
    const auto morphed=clipmap_transition_detail::vertexMorphHeight(p,level,v,maskedTileSpanCm,
        view.displacement?0.f:effectiveMorphCells,sample);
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
    if(origin.x< -kGeometryClipmapLimitCm||origin.x>kGeometryClipmapLimitCm||
       origin.z< -kGeometryClipmapLimitCm||origin.z>kGeometryClipmapLimitCm||
       origin.y<std::numeric_limits<int32_t>::min()||origin.y>std::numeric_limits<int32_t>::max()||
       !std::all_of(vp.begin(),vp.end(),[](float v){return std::isfinite(v);}))return false;
    std::array<std::array<float,3>,3> p{};
    for(size_t i=0;i<3;++i){
        const auto& v=triangle.vertices[i];
        if(v.worldXcm< -kGeometryClipmapLimitCm||v.worldXcm>kGeometryClipmapLimitCm||
           v.worldZcm< -kGeometryClipmapLimitCm||v.worldZcm>kGeometryClipmapLimitCm||
           !std::isfinite(v.heightMetres)||!std::isfinite(materialUv[i][0])||!std::isfinite(materialUv[i][1]))
            return false;
        p[i]=geometryClipmapSurfacePosition(v,origin);
    }
    using D3=std::array<double,3>;
    const auto sub=[](const auto& a,const auto& b){return D3{
        double(a[0])-b[0],double(a[1])-b[1],double(a[2])-b[2]};};
    const auto cross=[](D3 a,D3 b){return D3{a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};};
    const auto unit=[](D3& a){
        const double n=std::sqrt(a[0]*a[0]+a[1]*a[1]+a[2]*a[2]);
        if(!(n>1e-20)||!std::isfinite(n))return false;
        for(auto& x:a)x/=n;
        return true;
    };
    auto normal=cross(sub(p[1],p[0]),sub(p[2],p[0]));
    if(!unit(normal))return false;
    if(normal[1]<0)for(auto& x:normal)x=-x;
    D3 tangent{1-normal[0]*normal[0],-normal[0]*normal[1],-normal[0]*normal[2]};
    if(tangent[0]*tangent[0]+tangent[1]*tangent[1]+tangent[2]*tangent[2]<1e-8)
        tangent={-normal[2]*normal[0],-normal[2]*normal[1],1-normal[2]*normal[2]};
    if(!unit(tangent))return false;
    ScreenSurfaceVertex next[3]{};
    for(size_t i=0;i<3;++i){
        std::array<float,4> clip{};
        const float local[4]={p[i][0],p[i][1],p[i][2],1.f};
        for(size_t row=0;row<4;++row){
            for(size_t col=0;col<4;++col)clip[row]+=vp[col*4+row]*local[col];
            if(!std::isfinite(clip[row]))return false;
        }
        if(!(clip[3]>0))return false;
        auto& dst=next[i];
        dst.position={local[0],local[1],local[2]};
        dst.normal={float(normal[0]),float(normal[1]),float(normal[2])};
        // MACRO's bitangent = cross(normal,tangent)*sign; PBR terrain
        // uses cross(tangent,normal), hence the handedness is -1.
        dst.tangent={float(tangent[0]),float(tangent[1]),float(tangent[2]),-1.f};
        dst.uv={materialUv[i][0],materialUv[i][1]};
        dst.clip={clip[0],clip[1],clip[2],clip[3]};
    }
    for(size_t i=0;i<3;++i)out[i]=next[i];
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
} // namespace aiverse::render

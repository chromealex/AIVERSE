// Bounded CPU extraction for the exact selected ordinary clipmap lattice.
// No GPU mesh, no new terrain source, no camera-frustum pruning of casters.
#pragma once
#include "engine/render/GeometryClipmapMaskedCoverage.h"
#include "engine/render/GeometryClipmapBakedMorph.h"

namespace aiverse::render {
inline constexpr size_t kGeometryClipmapOccluderTriangleLimit=8192;
inline constexpr size_t kGeometryClipmapOccluderExpandedLimit=65536;
struct GeometryClipmapOccluderTriangle {
    std::array<std::array<float,3>,3> vertices{};
};

inline std::optional<std::vector<GeometryClipmapOccluderTriangle>>
extractGeometryClipmapMaskedOccluders(GeometryClipmapHeightPages& pages,
        const GeometryClipmapBlockTemplates& mesh,const GeometryClipmapHeightWindow& window,
        const GeometryClipmapMaskedPlan& mask,GeometryClipmapRenderOriginCm origin,
        size_t maxTriangles=kGeometryClipmapOccluderTriangleLimit,
        std::span<const float> displacement={},const GeometryClipmapBakedMorph* baked=nullptr) {
    try {
        const auto& p=window.plan;
        if(!maxTriangles||maxTriangles>kGeometryClipmapOccluderExpandedLimit||
           !mask.selected()||!window.stamp.epoch||mask.window!=window||pages.stamp()!=window.stamp||
           !mask.coverageVersion||mesh.quarterCells()!=p.quarterCells||
           mask.tileSpanCm<=0||mask.tileSpanCm>409600||
           !std::isfinite(mask.morphCells)||mask.morphCells<0||
           mask.morphCells>float(p.quarterCells-1)||
           (!mask.transition.empty()&&mask.morphCells!=0.f)||
           (!displacement.empty()&&!mask.transition.empty())||
           !mask.clipmapTriangles||mask.clipmapTriangles>maxTriangles||
           mask.suppressed.empty()||mask.suppressed.size()>maxTriangles||
           mask.blocks.size()>maxTriangles||
           !std::is_sorted(mask.suppressed.begin(),mask.suppressed.end())||
           std::adjacent_find(mask.suppressed.begin(),mask.suppressed.end())!=mask.suppressed.end()||
           mask.transition.indices.size()%3||mask.transition.indices.size()/3>maxTriangles||
           mask.transition.vertices.size()>3*maxTriangles||
           (mask.transition.empty()!=mask.transition.vertices.empty()))return {};
        validateGeometryClipmapHeightPlan(p,pages.worldLimitCm());
        const uint32_t n=4*p.quarterCells+1;
        if(!displacement.empty()&&displacement.size()!=size_t(n)*n*p.count)return {};
        if(baked&&(!displacement.empty()||!mask.transition.empty()||baked->source!=&pages||
           !geometryClipmapBakedMorphMatches(*baked,window,{mask.morphCells,mask.tileSpanCm})))return {};
        const std::array<float,16> identity{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
        // Check the same snapped topology, effective morph and integer
        // rebase as raster U0. Displaced draws always use morph zero.
        const float effectiveMorph=displacement.empty()&&!baked?mask.morphCells:0.f;
        for(uint32_t level=0;level<p.count;++level)
            (void)makeGeometryClipmapDrawUniforms(p,level,identity,origin,effectiveMorph,{},mask.tileSpanCm);
        auto sample=[&](int64_t spacing,int64_t x,int64_t z){return pages.sampleCm(spacing,x,z);};
        std::vector<GeometryClipmapOccluderTriangle> out;
        out.reserve(size_t(mask.clipmapTriangles));
        std::map<GeometryClipmapTileKey,uint64_t> area;
        const int64_t span=mask.tileSpanCm;
        const uint64_t fullArea=uint64_t(2)*uint64_t(span)*uint64_t(span);
        // The vertex shader receives origin Y already rounded in the U0 float.
        // Materialize the same binary32 before subtracting; Apple Clang can
        // otherwise fuse the unit conversion and subtraction into one FMA.
        const volatile float storedOriginY=float(origin.y)*0.01f;
        const float originY=storedOriginY;
        const auto append=[&](const std::array<GeometryClipmapSeamPoint,3>& t) {
            if(out.size()>=maxTriangles)return false;
            const auto x0=std::min({t[0].x,t[1].x,t[2].x}),x1=std::max({t[0].x,t[1].x,t[2].x});
            const auto z0=std::min({t[0].z,t[1].z,t[2].z}),z1=std::max({t[0].z,t[1].z,t[2].z});
            if(x0< -pages.worldLimitCm()||z0< -pages.worldLimitCm()||
               x1>pages.worldLimitCm()||z1>pages.worldLimitCm()||x0>=x1||z0>=z1)return false;
            const auto tx=geometryClipmapFloorDiv(x0,span),tz=geometryClipmapFloorDiv(z0,span);
            if(x1>(tx+1)*span||z1>(tz+1)*span)return false;
            const GeometryClipmapTileKey key{int32_t(tx),int32_t(tz)};
            if(!std::binary_search(mask.suppressed.begin(),mask.suppressed.end(),key))return false;
            const auto a=clipmap_transition_detail::area2(t[0],t[1],t[2]);
            if(a>=0)return false; // original Y-up winding; no degenerate casters
            auto& covered=area[key];
            if(uint64_t(-a)>fullArea-covered)return false;
            GeometryClipmapOccluderTriangle tri;
            for(size_t k=0;k<3;++k) {
                if(!std::isfinite(t[k].heightMetres)||std::abs(t[k].heightMetres)>10010.f)return false;
                tri.vertices[k]={float(t[k].x-origin.x)*0.01f,
                    t[k].heightMetres-originY,float(t[k].z-origin.z)*0.01f};
            }
            // Large rebased coordinates can collapse a narrow triangle in
            // float32. Never publish a silently incomplete shadow surface.
            const auto& v=tri.vertices;
            const double crossXZ=(double(v[1][0])-v[0][0])*(double(v[2][2])-v[0][2])-
                                 (double(v[1][2])-v[0][2])*(double(v[2][0])-v[0][0]);
            if(!(crossXZ<0.0))return false;
            covered+=uint64_t(-a);out.push_back(tri);return true;
        };
        std::optional<std::pair<uint32_t,uint32_t>> previous;
        for(const auto& draw:mask.blocks) {
            if(draw.level>=p.count)return {};
            const auto key=std::pair{draw.level,draw.block};
            if(previous&&*previous>=key)return {};
            previous=key;
            const auto& l=p.levels[draw.level];
            const auto blocks=mesh.blocks(l.topology);
            if(draw.block>=blocks.size())return {};
            const auto& b=blocks[draw.block];
            const auto idx=mesh.indices(l.topology).subspan(b.firstIndex,b.indexCount);
            for(size_t i=0;i<idx.size();i+=3) {
                std::array<GeometryClipmapSeamPoint,3> points{};
                for(size_t k=0;k<3;++k) {
                    const auto v=mesh.vertex(idx[i+k]);
                    const int64_t x=l.originXcm+v.x*l.spacingCm,z=l.originZcm+v.z*l.spacingCm;
                    float h=0.f;
                    if(baked)h=geometryClipmapBakedMorphHeight(*baked,draw.level,x,z);
                    else {
                        const auto morphed=clipmap_transition_detail::vertexMorphHeight(p,draw.level,v,
                            mask.tileSpanCm,effectiveMorph,sample);
                        // Native shader morph is still strict: only invariant
                        // values are admitted without an exact upload receipt.
                        if(!morphed.invariant)return {};
                        h=morphed.metres;
                    }
                    if(!displacement.empty()) {
                        const auto ax=geometryClipmapHeightTexel(x,l.spacingCm,n);
                        const auto az=geometryClipmapHeightTexel(z,l.spacingCm,n);
                        const float delta=displacement[(size_t(draw.level)*n+az)*n+ax];
                        if(!std::isfinite(delta)||std::abs(delta)>10.f)return {};
                        if(delta!=0.f)h+=delta; // same R32F publication arithmetic
                    }
                    points[k]={x,z,h};
                }
                if(!append(points))return {};
            }
        }
        // Transition triangles already REPLACE the corresponding blocks.
        // Reconstruct the very same split world-cm vertex inputs as VS.
        const auto& seam=mask.transition;
        for(size_t i=0;i<seam.indices.size();i+=3) {
            std::array<GeometryClipmapSeamPoint,3> points{};
            for(size_t k=0;k<3;++k) {
                const auto id=seam.indices[i+k];if(id>=seam.vertices.size())return {};
                const auto& v=seam.vertices[id];
                const auto integral=[](float f,float limit) {
                    return std::isfinite(f)&&std::abs(f)<=limit&&std::trunc(f)==f;
                };
                if(!integral(v.xHigh,32768.f)||!integral(v.zHigh,32768.f)||
                   !integral(v.xLow,65535.f)||!integral(v.zLow,65535.f))return {};
                const int64_t x=int64_t(v.xHigh)*65536+int64_t(v.xLow);
                const int64_t z=int64_t(v.zHigh)*65536+int64_t(v.zLow);
                points[k]={x,z,v.heightMetres};
                if(geometryClipmapTransitionVertex(points[k])!=v)return {};
            }
            if(!append(points))return {};
        }
        if(out.size()!=mask.clipmapTriangles||area.size()!=mask.suppressed.size()||
           pages.stamp()!=window.stamp)return {};
        for(const auto& [key,covered]:area){(void)key;if(covered!=fullArea)return {};}
        return out;
    } catch(const std::logic_error&) {return {};}
}
} // namespace aiverse::render

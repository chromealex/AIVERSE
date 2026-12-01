// Explicit visibility-only Clipmap -> existing Luma/GI BVH packet.
// Host supplies the COMPLETE remaining scene caster roster at the same
// committed presentation barrier. No implicit production activation.
#pragma once
#include "engine/render/GeometryClipmapGpuRenderer.h"
#include "engine/render/GeometryClipmapOccluderTriangles.h"
#include "engine/render/GiGpuBvhValidator.h"

namespace aiverse::render {
struct GeometryClipmapLumaSceneCaster {
    GiGpuBvhTri triangle{};
    // Only the replaceable ground-heightfield owner may carry this tile
    // identity. Protected cave/mesh/STRATA/objects remain untagged.
    std::optional<GeometryClipmapTileKey> fallbackHeightfieldTile;
};
struct GeometryClipmapLumaSceneCasters {
    std::span<const GeometryClipmapLumaSceneCaster> triangles;
    GeometryClipmapRenderOriginCm origin{};
    bool complete=false; // explicit host certification; not inferred here
};
inline std::optional<std::vector<GiGpuBvhTri>> collectGeometryClipmapLumaOccluders(
        const GeometryClipmapGpuRenderer& owner,const GeometryClipmapGpuLease& view,
        const GeometryClipmapMaskedPlan& mask,GeometryClipmapHeightPages& pages,
        GeometryClipmapRenderOriginCm origin,const GeometryClipmapLumaSceneCasters& scene,
        size_t maxTriangles=GiGpuBvh::kMaxTriangles) {
    if(!scene.complete||scene.origin.x!=origin.x||scene.origin.y!=origin.y||scene.origin.z!=origin.z||
       scene.triangles.size()>65536||!maxTriangles||maxTriangles>GiGpuBvh::kMaxPagedTriangles||
       !owner.ownsHeightSource(pages)||!owner.ownsMasked(view,mask)||!owner.blockTemplates())return {};
    std::span<const float> displacement;
    if(view->displacement) {
        if(!geometryClipmapDisplacementCurrent(view->displacement,view->window.plan,view->observerId))
            return {};
        displacement=view->displacement->metres;
        if(displacement.empty())return {};
    }
    // Never truncate the geometry or keep the old fallback casters under
    // replacement tiles. Every other caster (including off-camera ones)
    // is retained and charged against the same physical BVH capacity.
    std::vector<GiGpuBvhTri> packed;
    packed.reserve(maxTriangles);
    const auto valid=[](float4 v,bool colour) {
        const auto f=[colour](float x) {
            return std::isfinite(x)&&(colour?(x>=0.f&&x<=10000.f):std::abs(x)<=50000000.f);
        };
        return f(v.x)&&f(v.y)&&f(v.z)&&std::isfinite(v.w);
    };
    if(!std::is_sorted(mask.suppressed.begin(),mask.suppressed.end()))return {};
    for(const auto& caster:scene.triangles) {
        if(caster.fallbackHeightfieldTile&&std::binary_search(mask.suppressed.begin(),
                mask.suppressed.end(),*caster.fallbackHeightfieldTile))continue;
        if(packed.size()>=maxTriangles)return {};
        const auto& t=caster.triangle;
        if(!valid(t.a,false)||!valid(t.b,false)||!valid(t.c,false)||!valid(t.albedo,true))return {};
        packed.push_back(t);
    }
    if(packed.size()>=maxTriangles)return {};
    auto terrain=extractGeometryClipmapMaskedOccluders(pages,*owner.blockTemplates(),view->window,
        mask,origin,maxTriangles-packed.size(),displacement);
    if(!terrain)return {};
    const auto vertex=[](const std::array<float,3>& v){return float4{v[0],v[1],v[2],0.f};};
    for(const auto& t:*terrain)packed.push_back({vertex(t.vertices[0]),vertex(t.vertices[1]),
        vertex(t.vertices[2]),{0.f,0.f,0.f,0.f}}); // no authored bounce albedo
    return packed;
}
static_assert(kGeometryClipmapOccluderExpandedLimit==GiGpuBvh::kMaxPagedTriangles);
inline std::optional<GiGpuBvh> buildGeometryClipmapLumaOccluders(
        const GeometryClipmapGpuRenderer& owner,const GeometryClipmapGpuLease& view,
        const GeometryClipmapMaskedPlan& mask,GeometryClipmapHeightPages& pages,
        GeometryClipmapRenderOriginCm origin,const GeometryClipmapLumaSceneCasters& scene,
        size_t maxTriangles=GiGpuBvh::kMaxTriangles) {
    if(maxTriangles>GiGpuBvh::kMaxTriangles)return {};
    auto packed=collectGeometryClipmapLumaOccluders(owner,view,mask,pages,origin,scene,maxTriangles);
    if(!packed)return {};
    auto bvh=GiGpuBvh::fromPackedTriangles(std::move(*packed));
    if(!giValidateGpuBvh(bvh).valid)return {};
    return bvh;
}
} // namespace aiverse::render

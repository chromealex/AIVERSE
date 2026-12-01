#pragma once
// Bounded CPU certificate for the first history route of direct graph
// samples. No previous-view ray retrace, new texture, GPU wait or model
// ownership. Only equal physical ray grids (or integer orthographic pan).
#include "MacroRigidMotion.h"
#include "engine/gfx/Gfx.h"
#include <memory>

namespace aiverse::render::macro {
struct SurfaceRayHistoryProof {
    // Opaque exact immutable SurfaceRayBinding owner, not a graph hash
    // or a borrowed Model pointer. Keeps only CPU program/provenance
    // alive; the existing Model/RHI still owns all texture resources.
    std::shared_ptr<const void> generation;
    mat4 projection{};
    float3 ray{}; // actual ortho toward vector / perspective eye
    gfx::BufferHandle vertex{},index{};
    uint64_t geometryRevision=0,materialRevision=0;
    uint32_t firstIndex=0;
    int32_t baseVertex=0;
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
};
inline bool validSurfaceRayHistoryProof(const SurfaceRayHistoryProof& p)noexcept{
    return p.generation&&p.vertex.valid()&&p.index.valid()&&p.baseVertex>=0&&
        p.width&&p.height&&p.width<=32768u&&p.height<=32768u&&
        finiteTemporalMatrix(p.projection)&&std::isfinite(p.ray.x)&&
        std::isfinite(p.ray.y)&&std::isfinite(p.ray.z)&&
        (!p.orthographic||std::abs(dot(p.ray,p.ray)-1.f)<=1e-4f);
}
inline bool sameSurfaceRayHistoryGeneration(const SurfaceRayHistoryProof& a,
        const SurfaceRayHistoryProof& b)noexcept{
    return a.generation&&b.generation&&a.generation==b.generation&&
        !a.generation.owner_before(b.generation)&&!b.generation.owner_before(a.generation)&&
        a.vertex==b.vertex&&a.index==b.index&&a.geometryRevision==b.geometryRevision&&
        a.materialRevision==b.materialRevision&&a.firstIndex==b.firstIndex&&
        a.baseVertex==b.baseVertex;
}
// All physical derivative/projection coefficients, source pose and
// ray direction must be unchanged. For ortho pan only clip XY translation
// may differ, by an integer texel in the unflipped native grid. A small
// numerical tolerance (0.0001 pixel) admits float matrix roundoff; the
// consumer independently requires actual full-hit provenance and D32
// agreement at the one matched previous texel. No subpixel resampling.
inline bool surfaceRayHistoryPixelShift(const SurfaceRayHistoryProof& previous,
        const SurfaceRayHistoryProof& current,const mat4& previousWorld,const mat4& currentWorld,
        float2& out)noexcept{
    out={};
    if(!validSurfaceRayHistoryProof(previous)||!validSurfaceRayHistoryProof(current)||
       !sameSurfaceRayHistoryGeneration(previous,current)||
       previous.width!=current.width||previous.height!=current.height||
       previous.orthographic!=current.orthographic||previous.zeroToOne!=current.zeroToOne||
       previous.ray.x!=current.ray.x||previous.ray.y!=current.ray.y||previous.ray.z!=current.ray.z||
       !rigidTemporalTransform(previousWorld)||!rigidTemporalTransform(currentWorld)||
       !sameTemporalTransform(previousWorld,currentWorld))return false;
    if(sameTemporalTransform(previous.projection,current.projection))return true;
    if(!current.orthographic)return false;
    const auto& a=previous.projection;const auto& b=current.projection;
    if(a.at(3,0)!=0.f||a.at(3,1)!=0.f||a.at(3,2)!=0.f||a.at(3,3)!=1.f)return false;
    for(int col=0;col<4;++col)for(int row=0;row<4;++row){
        if(col==3&&(row==0||row==1))continue;
        if(a.at(row,col)!=b.at(row,col))return false;
    }
    const double x=(double(a.at(0,3))-b.at(0,3))*double(current.width)*.5;
    const double y=(double(a.at(1,3))-b.at(1,3))*double(current.height)*.5;
    const double ix=std::round(x),iy=std::round(y);
    if(std::abs(x-ix)>1e-4||std::abs(y-iy)>1e-4||
       std::abs(ix)>=current.width||std::abs(iy)>=current.height)return false;
    out={float(ix),float(iy)};return true;
}
} // namespace aiverse::render::macro

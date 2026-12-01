#pragma once
// Bounded CPU certificate for the first history route of direct graph
// samples. No previous-view ray retrace, new texture, GPU wait or model
// ownership. Only equal material-local ray grids (or integer orthographic shifts).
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
    uint32_t firstIndex=0,indexCount=0;
    int32_t baseVertex=0;
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
};
inline bool validSurfaceRayHistoryProof(const SurfaceRayHistoryProof& p)noexcept{
    return p.generation&&p.vertex.valid()&&p.index.valid()&&p.baseVertex>=0&&p.indexCount&&p.indexCount%3u==0&&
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
        a.indexCount==b.indexCount&&a.baseVertex==b.baseVertex;
}
// A translated rigid receiver can share the previous material-local ray
// lattice. Keep the 3x3 world basis and all linear clip coefficients
// EXACTLY equal: rotations, scale, shear and zoom are not certified.
// Compare clip translations in double without a rounded mat4 product,
// which could hide a depth delta. The existing per-pixel full-hit/owner
// and two-ULP D32 guard remains mandatory; no subpixel resampling.
inline bool surfaceRayHistoryPixelShift(const SurfaceRayHistoryProof& previous,
        const SurfaceRayHistoryProof& current,const mat4& previousWorld,const mat4& currentWorld,
        float2& out)noexcept{
    out={};
    if(!validSurfaceRayHistoryProof(previous)||!validSurfaceRayHistoryProof(current)||
       !sameSurfaceRayHistoryGeneration(previous,current)||
       previous.width!=current.width||previous.height!=current.height||
       previous.orthographic!=current.orthographic||previous.zeroToOne!=current.zeroToOne||
       !rigidTemporalTransform(previousWorld)||!rigidTemporalTransform(currentWorld))return false;
    const auto& a=previous.projection;const auto& b=current.projection;
    for(int col=0;col<3;++col){
        for(int row=0;row<3;++row)
            if(previousWorld.at(row,col)!=currentWorld.at(row,col))return false;
        for(int row=0;row<4;++row)
            if(a.at(row,col)!=b.at(row,col))return false;
    }
    const double t[3]={double(previousWorld.at(0,3))-currentWorld.at(0,3),
                       double(previousWorld.at(1,3))-currentWorld.at(1,3),
                       double(previousWorld.at(2,3))-currentWorld.at(2,3)};
    if(current.orthographic){
        if(previous.ray.x!=current.ray.x||previous.ray.y!=current.ray.y||
           previous.ray.z!=current.ray.z||
           a.at(3,0)!=0.f||a.at(3,1)!=0.f||a.at(3,2)!=0.f||
           a.at(3,3)!=1.f||b.at(3,3)!=1.f)return false;
    }else{
        // Same eye relative to the translated material. A camera moving
        // independently changes the physical perspective rays.
        if(double(previous.ray.x)-current.ray.x!=t[0]||
           double(previous.ray.y)-current.ray.y!=t[1]||
           double(previous.ray.z)-current.ray.z!=t[2])return false;
    }
    double delta[4]{};
    for(int row=0;row<4;++row){
        delta[row]=double(a.at(row,3))-b.at(row,3);
        for(int col=0;col<3;++col)delta[row]+=double(a.at(row,col))*t[col];
    }
    // Perspective admits only a completely unchanged local clip mapping
    // (camera/receiver co-translation). Ortho can additionally shift by
    // whole native texels, with unchanged clip Z/W in both cases.
    if(delta[2]!=0.||delta[3]!=0.)return false;
    if(!current.orthographic)return delta[0]==0.&&delta[1]==0.;
    const double x=delta[0]*double(current.width)*.5;
    const double y=delta[1]*double(current.height)*.5;
    const double ix=std::round(x),iy=std::round(y);
    if(std::abs(x-ix)>1e-4||std::abs(y-iy)>1e-4||
       std::abs(ix)>=current.width||std::abs(iy)>=current.height)return false;
    out={float(ix),float(iy)};return true;
}
} // namespace aiverse::render::macro

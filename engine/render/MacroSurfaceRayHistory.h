#pragma once
// Bounded CPU certificate for the first history route of direct graph
// samples. No previous-view ray retrace, new texture, GPU wait or model
// ownership. Exact material-local ray grids and separately opted-in bounded
// previous native hit point matching.
#include "MacroRigidMotion.h"
#include "MacroSurfaceRayClusterHistory.h"
#include "engine/gfx/Gfx.h"
#include <memory>
#include <algorithm>
#include <bit>

namespace aiverse::render::macro {
struct SurfaceRayPlanarChart;
struct SurfaceRayTrianglePatch;
class SurfaceRayProgram;
struct SurfaceRayHistoryProof {
    // Opaque exact immutable SurfaceRayBinding owner, not a graph hash
    // or a borrowed Model pointer. Keeps only CPU program/provenance
    // alive; the existing Model/RHI still owns all texture resources.
    std::shared_ptr<const void> generation;
    // Stage 20O1: optional exact selected planar chart and aliased CPU
    // program. Neither participates in the existing Stage 20N mappings.
    std::shared_ptr<const SurfaceRayPlanarChart> planarChart;
    std::shared_ptr<const SurfaceRayTrianglePatch> trianglePatch; // Stage 20P1 reference-only indexed geometry proof
    std::shared_ptr<const SurfaceRayProgram> planarProgram;
    mat4 projection{};
    float3 ray{}; // actual ortho toward vector / perspective eye
    float featureMetres=0.f; // immutable program minimum morphology scale
    gfx::BufferHandle vertex{},index{};
    uint64_t geometryRevision=0,materialRevision=0;
    uint32_t firstIndex=0,indexCount=0;
    int32_t baseVertex=0;
    uint32_t width=0,height=0;
    bool orthographic=false,zeroToOne=true;
    bool nativeJitterGrid=false; // distinct colour/depth history route
    float2 jitterUv{}; // actual raster projection NDC jitter / 2
    bool strataPairedOnly=false; // live exact cluster receipt; NEVER approximate/grid history
};
// Strictly inside half a native texel, so stable and native texel
// indices have a one-to-one relationship even at viewport edges.
inline bool validSurfaceRayNativeJitter(float2 uv,uint32_t width,uint32_t height)noexcept{
    return width&&height&&std::isfinite(uv.x)&&std::isfinite(uv.y)&&
        (uv.x!=0.f||uv.y!=0.f)&&std::abs(double(uv.x)*width)<.499&&std::abs(double(uv.y)*height)<.499;
}
inline bool surfaceRayHistoryGridMatches(const SurfaceRayHistoryProof& p,bool nativeJitter,float2 phase)noexcept{
    return p.nativeJitterGrid==nativeJitter&&p.jitterUv.x==phase.x&&p.jitterUv.y==phase.y&&
        (nativeJitter?validSurfaceRayNativeJitter(phase,p.width,p.height):(phase.x==0.f&&phase.y==0.f));
}
inline bool validSurfaceRayHistoryProof(const SurfaceRayHistoryProof& p)noexcept{
    return p.generation&&(!p.strataPairedOnly||(!p.planarChart&&p.trianglePatch&&p.planarProgram))&&
        p.vertex.valid()&&p.index.valid()&&p.baseVertex>=0&&p.indexCount&&p.indexCount%3u==0&&
        p.width&&p.height&&p.width<=32768u&&p.height<=32768u&&
        std::isfinite(p.featureMetres)&&p.featureMetres>=0.f&&
        surfaceRayHistoryGridMatches(p,p.nativeJitterGrid,p.jitterUv)&&
        finiteTemporalMatrix(p.projection)&&std::isfinite(p.ray.x)&&
        std::isfinite(p.ray.y)&&std::isfinite(p.ray.z)&&
        (!p.orthographic||std::abs(dot(p.ray,p.ray)-1.f)<=1e-4f);
}
inline bool sameSurfaceRayHistoryGeneration(const SurfaceRayHistoryProof& a,
        const SurfaceRayHistoryProof& b)noexcept{
    return a.generation&&b.generation&&a.generation==b.generation&&
        !a.generation.owner_before(b.generation)&&!b.generation.owner_before(a.generation)&&
        a.vertex==b.vertex&&sameSurfaceRayGeometryRange(a,b)&&a.geometryRevision==b.geometryRevision&&
        a.materialRevision==b.materialRevision&&
        a.indexCount==b.indexCount&&a.baseVertex==b.baseVertex&&a.featureMetres==b.featureMetres;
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
    if(previous.strataPairedOnly||current.strataPairedOnly||
       !validSurfaceRayHistoryProof(previous)||!validSurfaceRayHistoryProof(current)||
       !sameSurfaceRayHistoryGeneration(previous,current)||
       previous.width!=current.width||previous.height!=current.height||
       previous.nativeJitterGrid||current.nativeJitterGrid||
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
// Stage 20N: bounded approximate previous-native-hit matching, not
// a previous-view graph retrace. Reject poorly invertible projections.
inline bool surfaceRayPointInverse(const mat4& a,mat4& inv)noexcept{
    if(!finiteTemporalMatrix(a))return false;
    inv=a.inverse();
    if(!finiteTemporalMatrix(inv))return false;
    for(int row=0;row<4;++row)for(int col=0;col<4;++col){
        double ab=0.,ba=0.;
        for(int k=0;k<4;++k){ab+=double(a.at(row,k))*inv.at(k,col);ba+=double(inv.at(row,k))*a.at(k,col);}
        const double target=row==col?1.:0.;
        if(std::abs(ab-target)>1e-4||std::abs(ba-target)>1e-4)return false;
    }
    return true;
}
inline mat4 surfaceRayPointClipDelta(const mat4& mapped,const mat4& currentInverse)noexcept{
    // Keep small camera/object motion separate from the identity. Subtract
    // the diagonal before rounding to float so sub-ULP motion survives.
    mat4 delta;
    for(int row=0;row<4;++row)for(int col=0;col<4;++col){
        double value=row==col?-1.:0.;
        for(int k=0;k<4;++k)value+=double(mapped.at(row,k))*currentInverse.at(k,col);
        delta.at(row,col)=float(value);
    }
    return delta;
}
inline bool surfaceRayHistoryPointProjection(const SurfaceRayHistoryProof& previous,
        const SurfaceRayHistoryProof& current,const mat4& previousWorld,const mat4& currentWorld,
        mat4& mapped,mat4& inverse,float& tolerance,mat4* priorClip=nullptr)noexcept{
    tolerance=0.f;
    if(!validSurfaceRayHistoryProof(previous)||!validSurfaceRayHistoryProof(current)||
       !sameSurfaceRayHistoryGeneration(previous,current)||previous.nativeJitterGrid!=current.nativeJitterGrid||
       previous.width!=current.width||
       previous.height!=current.height||previous.orthographic!=current.orthographic||
       previous.zeroToOne!=current.zeroToOne||!(current.featureMetres>0.f)||
       !rigidTemporalTransform(previousWorld)||!rigidTemporalTransform(currentWorld))return false;
    mat4 currentInverse,worldInverse;
    if(!surfaceRayPointInverse(current.projection,currentInverse)||
       !surfaceRayPointInverse(currentWorld,worldInverse))return false;
    const auto candidate=previous.projection*previousWorld*worldInverse;
    if(!surfaceRayPointInverse(candidate,inverse))return false;
    const float limit=std::min(0.00005f,current.featureMetres/64.f);
    if(!(limit>0.f))return false;
    // Project homogeneous clip coordinates directly. A world-space divide
    // and a second projection introduce avoidable D32 rounding at the hit.
    if(priorClip)*priorClip=surfaceRayPointClipDelta(candidate,currentInverse);
    mapped=candidate;tolerance=limit;return true;
}
// CPU reference of the metric guard. The inverse mapped projection
// reconstructs the prior hit in CURRENT world coordinates. D32, owner
// and full-hit route checks are separate prerequisites.
inline bool surfaceRayPointUnproject(const mat4& inv,float2 uv,float depth,bool zeroToOne,float3& out,
        float* reserve=nullptr)noexcept{
    if(reserve)*reserve=0.f;
    const float4 clip{uv.x*2.f-1.f,uv.y*2.f-1.f,zeroToOne?depth:depth*2.f-1.f,1.f};
    const auto q=inv*clip;
    if(!(q.w>1e-6f)||!std::isfinite(q.w)||!std::isfinite(q.x)||!std::isfinite(q.y)||!std::isfinite(q.z))return false;
    out={q.x/q.w,q.y/q.w,q.z/q.w};
    if(!std::isfinite(out.x)||!std::isfinite(out.y)||!std::isfinite(out.z))return false;
    if(reserve){
        // Account for cancellation in inverse projection (e.g. a tiny
        // chart at the origin with a 1200 m orthographic clip range).
        // A reserve based only on the reconstructed coordinate is unsafe.
        float terms[4]{};
        const float input[4]={clip.x,clip.y,clip.z,clip.w};
        for(int row=0;row<4;++row)for(int col=0;col<4;++col)
            terms[row]+=std::abs(inv.at(row,col)*input[col]);
        constexpr float relative=1e-6f;
        const float den=q.w-relative*terms[3];
        if(!(den>1e-6f))return false;
        const float m=std::max({std::abs(out.x),std::abs(out.y),std::abs(out.z)});
        // Euclidean reserve for all three coordinates; conservative
        // engineering margin, not a proof of matrix inversion accuracy.
        *reserve=2.f*relative*(std::max({terms[0],terms[1],terms[2]})+m*terms[3])/den;
        if(!std::isfinite(*reserve)||*reserve<0.f)return false;
    }
    return true;
}
// CPU reference of the native-centre nearest previous texel lookup.
// Reproject the actual hit, never the bilinear colour sample or velocity.
struct SurfaceRayPointCandidate {
    uint32_t x=0,y=0;
    float2 uv{};
    float expectedDepth=1.f;
};
inline bool surfaceRayHistoryPointCandidate(const mat4& currentInverse,const mat4& priorMapped,
        float2 currentUv,float currentDepth,bool zeroToOne,uint32_t width,uint32_t height,
        SurfaceRayPointCandidate& out)noexcept{
    out={};
    if(!width||!height||width>32768u||height>32768u||
       !(currentUv.x>=0.f&&currentUv.x<=1.f&&currentUv.y>=0.f&&currentUv.y<=1.f)||
       !(currentDepth>=0.f&&currentDepth<1.f))return false;
    float3 world;
    if(!surfaceRayPointUnproject(currentInverse,currentUv,currentDepth,zeroToOne,world))return false;
    const float4 clip{currentUv.x*2.f-1.f,currentUv.y*2.f-1.f,
                      zeroToOne?currentDepth:currentDepth*2.f-1.f,1.f};
    const auto motion=surfaceRayPointClipDelta(priorMapped,currentInverse)*clip;
    const float4 p{clip.x+motion.x,clip.y+motion.y,clip.z+motion.z,1.f+motion.w};
    if(!(p.w>1e-5f)||!std::isfinite(p.w)||!std::isfinite(p.x)||
       !std::isfinite(p.y)||!std::isfinite(p.z))return false;
    const float2 texel{1.f/float(width),1.f/float(height)};
    const float2 uv{p.x/p.w*.5f+.5f,p.y/p.w*.5f+.5f};
    const float z=clip.z+(motion.z-clip.z*motion.w)/p.w;
    const float d=zeroToOne?z:z*.5f+.5f;
    if(!(d>=0.f&&d<1.f&&uv.x>texel.x*.5f&&uv.y>texel.y*.5f&&
         uv.x<1.f-texel.x*.5f&&uv.y<1.f-texel.y*.5f))return false;
    const float x=std::floor((uv.x/texel.x-.5f)+.5f);
    const float y=std::floor((uv.y/texel.y-.5f)+.5f);
    if(!(x>=0.f&&x<float(width)&&y>=0.f&&y<float(height)))return false;
    out={uint32_t(x),uint32_t(y),{(x+.5f)*texel.x,(y+.5f)*texel.y},d};
    return true;
}
inline bool surfaceRayPointDepthInterval(float d,float2& out)noexcept{
    if(!(d>=0.f&&d<1.f))return false;
    const auto bits=std::bit_cast<uint32_t>(d==0.f?0.f:d);
    out={std::bit_cast<float>(bits>2u?bits-2u:0u),std::bit_cast<float>(std::min(bits+2u,0x3f800000u))};
    return out.y<1.f;
}
inline bool surfaceRayHistoryPointMatch(const mat4& currentInverse,const mat4& priorInverse,
        float2 currentUv,float2 priorUv,float currentDepth,float priorDepth,bool zeroToOne,float limit)noexcept{
    if(!(limit>0.f&&std::isfinite(limit)))return false;
    float2 cd{},pd{};
    if(!surfaceRayPointDepthInterval(currentDepth,cd)||!surfaceRayPointDepthInterval(priorDepth,pd))return false;
    float3 c,o,cl,ch,ol,oh;
    float rc=0,ro=0,rcl=0,rch=0,rol=0,roh=0;
    if(!surfaceRayPointUnproject(currentInverse,currentUv,currentDepth,zeroToOne,c,&rc)||
       !surfaceRayPointUnproject(priorInverse,priorUv,priorDepth,zeroToOne,o,&ro)||
       !surfaceRayPointUnproject(currentInverse,currentUv,cd.x,zeroToOne,cl,&rcl)||
       !surfaceRayPointUnproject(currentInverse,currentUv,cd.y,zeroToOne,ch,&rch)||
       !surfaceRayPointUnproject(priorInverse,priorUv,pd.x,zeroToOne,ol,&rol)||
       !surfaceRayPointUnproject(priorInverse,priorUv,pd.y,zeroToOne,oh,&roh))return false;
    const auto len=[](float3 v){return std::sqrt(dot(v,v));};
    const auto mag=[](float3 v){return std::max({std::abs(v.x),std::abs(v.y),std::abs(v.z)});};
    const float uncertainty=std::max(len(cl-c),len(ch-c))+std::max(len(ol-o),len(oh-o));
    const float rounding=std::max(mag(c),mag(o))*1e-6f+
        2.f*(rc+ro)+std::max(rcl,rch)+std::max(rol,roh);
    return len(c-o)+uncertainty+rounding<=limit;
}
} // namespace aiverse::render::macro

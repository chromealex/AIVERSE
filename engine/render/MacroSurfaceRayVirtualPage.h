#pragma once
// Immutable GPU-ready page of the exact selected patch, independent of view.
// RGBA32F integer fetches: two header texels, ten per face, two per BVH node.
#include "MacroSurfaceRayPlanarModel.h"
#include "MacroSurfaceRayVirtualBvh.h"

namespace aiverse::render::macro {
static_assert(maxSurfaceRayVirtualFaces==maxSurfaceRayTriangleVirtualPatchFaces);
inline constexpr uint32_t surfaceRayVirtualPageWidth=64;
inline constexpr uint32_t maxSurfaceRayVirtualPageHeight=(2u+10u*maxSurfaceRayVirtualFaces+
    2u*maxSurfaceRayVirtualNodes+surfaceRayVirtualPageWidth-1u)/surfaceRayVirtualPageWidth;
inline constexpr size_t maxSurfaceRayVirtualPageBytes=surfaceRayVirtualPageWidth*maxSurfaceRayVirtualPageHeight*16u;
inline constexpr size_t maxSurfaceRayVirtualPrograms=2;
struct SurfaceRayVirtualPage {
    float4 info{}; // face count, BVH node count, width, height
    std::vector<float4> texels;
    SurfaceRayVirtualBvh bvh{};
};
inline bool packSurfaceRayVirtualPage(const SurfaceRayTrianglePatch& patch,SurfaceRayVirtualPage& out)noexcept{
    out={};
    if(!validSurfaceRayTrianglePatch(patch)||patch.faces.size()<3||patch.faces.size()>maxSurfaceRayVirtualFaces)return false;
    try{
        SurfaceRayVirtualPage staged;
        const uint32_t count=uint32_t(patch.faces.size());
        std::array<SurfaceRayVirtualBounds,maxSurfaceRayVirtualFaces> bounds{};
        const auto v3=[](float3 v){return VirtualVec3{v.x,v.y,v.z};};
        const auto reference=v3(patch.faces[0].chart.n);
        double maxOrigin=0.,maxDeviation=0.,uvMetres=0.;
        for(uint32_t i=0;i<count;++i){
            const auto& face=patch.faces[i];const auto& c=face.chart;
            if(!(c.tileMetres.x>=1e-6f&&c.tileMetres.y>=1e-6f&&c.tileMetres.x<=1.f&&c.tileMetres.y<=1.f&&
                 surfaceRayPlanarFinite(c.originUv)&&std::abs(c.originUv.x)<=16.f&&std::abs(c.originUv.y)<=16.f))return false;
            SurfaceRayVirtualFaceInput input;input.origin=v3(c.origin);input.u=v3(c.u);input.v=v3(c.v);input.n=v3(c.n);
            maxOrigin=std::max(maxOrigin,std::sqrt(virtualDot(input.origin,input.origin)));
            VirtualVec3 delta{};for(uint32_t k=0;k<3;++k)delta[k]=input.n[k]-reference[k];
            maxDeviation=std::max(maxDeviation,std::sqrt(virtualDot(delta,delta)));
            for(uint32_t j=0;j<3;++j){
                const auto uv=c.corners[j];const auto n=face.normals[j];
                if(!surfaceRayPlanarFinite(uv)||std::abs(uv.x)>16.f||std::abs(uv.y)>16.f||
                   !surfaceRayPlanarFinite(n)||std::abs(dot(n,n)-1.f)>1e-4f)return false;
                input.metres[j]={double((uv.x-c.originUv.x)*c.tileMetres.x),double((uv.y-c.originUv.y)*c.tileMetres.y)};
                uvMetres=std::max(uvMetres,double((std::abs(uv.x)+std::abs(c.originUv.x))*c.tileMetres.x+
                    (std::abs(uv.y)+std::abs(c.originUv.y))*c.tileMetres.y));
            }
            if(!surfaceRayVirtualExpandedBounds(input,bounds[i]))return false;
        }
        if(!buildSurfaceRayVirtualBvh(std::span<const SurfaceRayVirtualBounds>(bounds.data(),count),staged.bvh))return false;
        const uint32_t height=(2u+10u*count+2u*staged.bvh.count+surfaceRayVirtualPageWidth-1u)/surfaceRayVirtualPageWidth;
        staged.info={float(count),float(staged.bvh.count),float(surfaceRayVirtualPageWidth),float(height)};
        staged.texels.resize(surfaceRayVirtualPageWidth*height);
        staged.texels[0]={float(count),float(staged.bvh.count),float(maxOrigin)+1e-6f,float(uvMetres)+1e-6f};
        staged.texels[1]={float(reference[0]),float(reference[1]),float(reference[2]),float(maxDeviation)+1e-5f};
        for(uint32_t i=0;i<count;++i){
            const auto& face=patch.faces[i];const auto& c=face.chart;auto* d=staged.texels.data()+2u+10u*i;
            d[0]={c.origin.x,c.origin.y,c.origin.z,1.f};
            d[1]={c.u.x,c.u.y,c.u.z,c.originUv.x};d[2]={c.v.x,c.v.y,c.v.z,c.originUv.y};
            d[3]={c.n.x,c.n.y,c.n.z,0.f};d[4]={c.tileMetres.x,c.tileMetres.y,0.f,0.f};
            d[5]={c.corners[0].x,c.corners[0].y,c.corners[1].x,c.corners[1].y};
            d[6]={c.corners[2].x,c.corners[2].y,0.f,0.f};
            for(uint32_t j=0;j<3;++j)d[7+j]={face.normals[j].x,face.normals[j].y,face.normals[j].z,0.f};
        }
        for(uint32_t i=0;i<staged.bvh.count;++i){
            const auto& n=staged.bvh.nodes[i];auto* d=staged.texels.data()+2u+10u*count+2u*i;
            d[0]={n.bounds.lo[0],n.bounds.lo[1],n.bounds.lo[2],float(n.skip)};
            d[1]={n.bounds.hi[0],n.bounds.hi[1],n.bounds.hi[2],float(n.face)};
        }
        out=std::move(staged);return true;
    }catch(...){return false;}
}
} // namespace aiverse::render::macro

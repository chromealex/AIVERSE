#pragma once
#include "CubeSphere.h"
#include "GpuComputeKernel.h"
#include "GpuFixedPoint.h"

namespace aiverse::spatial {

// GPU twin of CubeSphere::cellFromDir (SPATIUM stage 48): one thread per direction, the same face choice
// (largest |component|, ties X then Y then Z), exact Fixed dot with the face axes, Fixed division (xDiv) and
// binary search in the cell-edge warp table, so every cell id equals the CPU bit for bit. Directions are any
// Fixed vectors (zero gives the face 0 centre cell, as on the CPU).
// dirs: two uvec4 per direction {x lo, x hi, y lo, y hi}, {z lo, z hi, 0, 0}; warp: faceSize + 1 uvec2 (raw);
// cells: one uint per direction.
struct alignas(16) GpuCubeSphereParams {
    std::array<uint32_t,4> info{};          // directions, faceSize, 0, 0
};
inline std::vector<std::array<uint32_t,2>> packGpuCubeSphereWarp(const CubeSphere& cs){
    std::vector<std::array<uint32_t,2>> w;
    for(int k=0;k<=cs.faceSize();++k){const uint64_t r=uint64_t(cs.edgeWarp(k).raw);w.push_back({uint32_t(r),uint32_t(r>>32)});}
    return w;
}
inline std::array<std::array<uint32_t,4>,2> packGpuCubeSphereDir(Vec3 d){
    auto lo=[](Fixed f){return uint32_t(uint64_t(f.raw));};
    auto hi=[](Fixed f){return uint32_t(uint64_t(f.raw)>>32);};
    return {{{lo(d.x),hi(d.x),lo(d.y),hi(d.y)},{lo(d.z),hi(d.z),0,0}}};
}

namespace gpu_cube_sphere_detail {
inline constexpr char kDecl[]=R"S(
void faceAxes(int f,OUT(ivec3) n,OUT(ivec3) u,OUT(ivec3) v){
    if(f==0){n=ivec3(1,0,0);u=ivec3(0,0,-1);v=ivec3(0,-1,0);}
    else if(f==1){n=ivec3(-1,0,0);u=ivec3(0,0,1);v=ivec3(0,-1,0);}
    else if(f==2){n=ivec3(0,1,0);u=ivec3(1,0,0);v=ivec3(0,0,1);}
    else if(f==3){n=ivec3(0,-1,0);u=ivec3(1,0,0);v=ivec3(0,0,-1);}
    else if(f==4){n=ivec3(0,0,1);u=ivec3(1,0,0);v=ivec3(0,-1,0);}
    else{n=ivec3(0,0,-1);u=ivec3(-1,0,0);v=ivec3(0,-1,0);}
}
uvec2 dotAxis(uvec2 x,uvec2 y,uvec2 z,ivec3 b){
    uvec2 r=uvec2(0u,0u);
    if(b.x!=0)r=xAdd(r,b.x>0?x:xNeg(x));
    if(b.y!=0)r=xAdd(r,b.y>0?y:xNeg(y));
    if(b.z!=0)r=xAdd(r,b.z>0?z:xNeg(z));
    return r;
}
)S";
inline constexpr char kBody[]=R"S(
    if(i>=p.info.x)return;
    uvec4 a0=dirs[2u*i],a1=dirs[2u*i+1u];
    uvec2 x=a0.xy,y=a0.zw,z=a1.xy;
    int n=int(p.info.y);
    uvec2 ax=xAbs(x),ay=xAbs(y),az=xAbs(z);
    if(xIsZero(ax)&&xIsZero(ay)&&xIsZero(az)){cells[i]=uint((n/2)*n+n/2);return;}
    int f;
    if(!xLt(ax,ay)&&!xLt(ax,az))f=xNegative(x)?1:0;
    else if(!xLt(ay,az))f=xNegative(y)?3:2;
    else f=xNegative(z)?5:4;
    ivec3 fn,fu,fv;faceAxes(f,fn,fu,fv);
    uvec2 dn=dotAxis(x,y,z,fn);
    int cxy[2];
    for(int k=0;k<2;++k){
        uvec2 du=dotAxis(x,y,z,k==0?fu:fv);
        uvec2 sw=xClamp(xDiv(du,dn),warp[0],warp[n]);
        int lo=0,hi=n;
        while(hi-lo>1){int mid=(lo+hi)/2;if(xLe(warp[mid],sw))lo=mid;else hi=mid;}
        cxy[k]=lo;
    }
    cells[i]=uint(f*n*n+cxy[1]*n+cxy[0]);
)S";
inline std::string source(bool metal){
    return gpuKernelSource(metal,{{"uvec4","dirs"},{"uvec2","warp"},{"uint","cells",false}},"uvec4 info;",
                           std::string(kGpuFixedFunctions)+kDecl,kBody);
}
} // namespace gpu_cube_sphere_detail

class GpuCubeSphere {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{{gpu_cube_sphere_detail::source(true),gpu_cube_sphere_detail::source(false),3}},"SPATIUM GPU cube-sphere");
    }
    bool cellFromDir(gfx::Device& d,gfx::BufferHandle dirs,gfx::BufferHandle warp,gfx::BufferHandle cells,const GpuCubeSphereParams& p){
        using gpu_query_detail::bufferFits;
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||!gpuBuffersDistinct({dirs,warp,cells})||
           !bufferFits(d,dirs,size_t(p.info[0])*32)||!bufferFits(d,warp,(size_t(p.info[1])+1)*8)||
           !bufferFits(d,cells,size_t(p.info[0])*4))return false;
        return set_.encode(d,0,{dirs,warp,cells},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace aiverse::spatial

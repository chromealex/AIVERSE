#pragma once
#include "CubeSphere.h"
#include "GpuComputeKernel.h"
#include "engine/compute/shaders/generated/cube_sphere.h"

namespace nemi::spatial {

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
    for(int k=0;k<=cs.faceSize();++k){const uint64_t r=uint64_t(q16(cs.edgeWarp(k)));w.push_back({uint32_t(r),uint32_t(r>>32)});}
    return w;
}
inline std::array<std::array<uint32_t,4>,2> packGpuCubeSphereDir(Vec3 d){
    auto lo=[](Real f){return uint32_t(uint64_t(q16(f)));};
    auto hi=[](Real f){return uint32_t(uint64_t(q16(f))>>32);};
    return {{{lo(d.x),hi(d.x),lo(d.y),hi(d.y)},{lo(d.z),hi(d.z),0,0}}};
}

class GpuCubeSphere {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,3);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{compute::cube_sphere::cells()},"SPATIUM GPU cube-sphere");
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

} // namespace nemi::spatial

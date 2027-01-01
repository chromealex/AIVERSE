#pragma once
#include "SphereTopology.h"
#include "GpuComputeKernel.h"
#include "engine/compute/shaders/generated/geodesic_sphere.h"

namespace nemi::spatial {

// GPU twin of GeodesicSphere::cellFromDir (SPATIUM stage 49): one thread per direction. The direction is reduced
// exactly like GeodesicSphere::reduceDir (arithmetic shift until every component is below 2^24), the face is the
// largest exact 64-bit dot with the 20 face centroids (lowest face on ties), then the same greedy walk over the
// neighbour CSR (largest dot, lowest id on ties, at most GeodesicSphere::walkLimit steps). Cell ids equal the CPU bit
// for bit. All loops have fixed bounds and every table index is clamped (mobile drivers).
// dirs: two uvec4 per direction (packGpuCubeSphereDir layout); centres: uvec4 {x, y, z, 0} as int bits;
// faces: 20 uvec4 {centroid x, y, z, start cell}; first: cellCount + 1 uint; adj: neighbour ids; cells: one uint.
struct alignas(16) GpuGeodesicSphereParams {
    std::array<uint32_t,4> info{};          // directions, cellCount, 0, 0
};
struct GpuGeodesicSpherePacket {
    std::vector<std::array<uint32_t,4>> centres, faces;
    std::vector<uint32_t> first, adj;
};
inline GpuGeodesicSpherePacket packGpuGeodesicSphere(const GeodesicSphere& g){
    GpuGeodesicSpherePacket p;
    for(const auto& c:g.centres())p.centres.push_back({uint32_t(c[0]),uint32_t(c[1]),uint32_t(c[2]),0u});
    for(int f=0;f<20;++f){const auto& c=g.faceCentres()[size_t(f)];
        p.faces.push_back({uint32_t(c[0]),uint32_t(c[1]),uint32_t(c[2]),g.faceStarts()[size_t(f)]});}
    p.first=g.neighbourFirst();p.adj=g.neighbourList();
    return p;
}

class GpuGeodesicSphere {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,6);}
    bool initialize(gfx::Device& d){
        return supported(d)&&set_.create(d,{compute::geodesic_sphere::cells()},"SPATIUM GPU geodesic sphere");
    }
    // first must hold cellCount + 1 entries; centres cellCount; adj first[cellCount] (checked by the caller's pack).
    bool cellFromDir(gfx::Device& d,gfx::BufferHandle dirs,gfx::BufferHandle centres,gfx::BufferHandle faces,
                     gfx::BufferHandle first,gfx::BufferHandle adj,gfx::BufferHandle cells,const GpuGeodesicSphereParams& p){
        return set_.ready(d)&&gpuSphereCells(d,set_.kernels(),{dirs,centres,faces,first,adj,cells},p.info);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace nemi::spatial

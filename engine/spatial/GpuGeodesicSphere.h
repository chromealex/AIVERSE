#pragma once
#include "SphereTopology.h"
#include "GpuComputeKernel.h"
#include "GpuFixedPoint.h"

namespace aiverse::spatial {

// GPU twin of GeodesicSphere::cellFromDir (SPATIUM stage 49): one thread per direction. The direction is reduced
// exactly like GeodesicSphere::reduceDir (arithmetic shift until every component is below 2^24), the face is the
// largest exact 64-bit dot with the 20 face centroids (lowest face on ties), then the same greedy walk over the
// neighbour CSR (largest dot, lowest id on ties). Cell ids equal the CPU bit for bit.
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

namespace gpu_geodesic_sphere_detail {
inline constexpr char kDecl[]=R"S(
uvec2 sMul(int a,int b){
    uvec2 m=mul32(uint(a<0?-a:a),uint(b<0?-b:b));
    return ((a<0)!=(b<0))?xNeg(m):m;
}
uvec2 sDot(ivec3 a,ivec3 b){return xAdd(xAdd(sMul(a.x,b.x),sMul(a.y,b.y)),sMul(a.z,b.z));}
uvec2 sShr1(uvec2 a){return uvec2((a.x>>1)|(a.y<<31),uint(int(a.y)>>1));}
bool sBig(uvec2 a){return xLe(uvec2(0x01000000u,0u),a)||xLe(a,uvec2(0xff000000u,0xffffffffu));}
)S";
inline constexpr char kBody[]=R"S(
    if(i>=p.info.x)return;
    uvec4 a0=dirs[2u*i],a1=dirs[2u*i+1u];
    uvec2 x=a0.xy,y=a0.zw,z=a1.xy;
    for(int k=0;k<64&&(sBig(x)||sBig(y)||sBig(z));++k){x=sShr1(x);y=sShr1(y);z=sShr1(z);}
    ivec3 d=ivec3(int(x.x),int(y.x),int(z.x));
    uint face=0u;uvec2 best=sDot(ivec3(int(faces[0].x),int(faces[0].y),int(faces[0].z)),d);
    for(uint f=1u;f<20u;++f){
        uvec2 s=sDot(ivec3(int(faces[f].x),int(faces[f].y),int(faces[f].z)),d);
        if(xLt(best,s)){best=s;face=f;}
    }
    uint cur=faces[face].w;
    uvec4 cv=centres[cur];uvec2 cd=sDot(ivec3(int(cv.x),int(cv.y),int(cv.z)),d);
    for(uint guard=0u;guard<=p.info.y;++guard){
        uint next=cur;uvec2 nd=cd;
        for(uint j=first[cur];j<first[cur+1u];++j){
            uint u=adj[j];uvec4 uv=centres[u];uvec2 s=sDot(ivec3(int(uv.x),int(uv.y),int(uv.z)),d);
            if(xLt(nd,s)||(!xLt(s,nd)&&!xLt(nd,s)&&u<next)){next=u;nd=s;}
        }
        if(next==cur)break;
        cur=next;cd=nd;
    }
    cells[i]=cur;
)S";
inline std::string source(bool metal){
    return gpuKernelSource(metal,{{"uvec4","dirs"},{"uvec4","centres"},{"uvec4","faces"},{"uint","first"},{"uint","adj"},
                                  {"uint","cells",false}},"uvec4 info;",std::string(kGpuFixedFunctions)+kDecl,kBody);
}
} // namespace gpu_geodesic_sphere_detail

class GpuGeodesicSphere {
    GpuKernelSet set_;
public:
    static bool supported(const gfx::Device& d){return gpuKernelSupported(d,6);}
    bool initialize(gfx::Device& d){
        if(!supported(d))return false;
        return set_.initialize(d,{{gpu_geodesic_sphere_detail::source(true),gpu_geodesic_sphere_detail::source(false),6}},
                               "SPATIUM GPU geodesic sphere");
    }
    // first must hold cellCount + 1 entries; centres cellCount; adj first[cellCount] (checked by the caller's pack).
    bool cellFromDir(gfx::Device& d,gfx::BufferHandle dirs,gfx::BufferHandle centres,gfx::BufferHandle faces,
                     gfx::BufferHandle first,gfx::BufferHandle adj,gfx::BufferHandle cells,const GpuGeodesicSphereParams& p){
        using gpu_query_detail::bufferFits;
        if(!set_.ready(d)||!d.frameSerial()||!p.info[0]||!p.info[1]||!gpuBuffersDistinct({dirs,centres,faces,first,adj,cells})||
           !bufferFits(d,dirs,size_t(p.info[0])*32)||!bufferFits(d,centres,size_t(p.info[1])*16)||!bufferFits(d,faces,20*16)||
           !bufferFits(d,first,(size_t(p.info[1])+1)*4)||!bufferFits(d,cells,size_t(p.info[0])*4))return false;
        return set_.encode(d,0,{dirs,centres,faces,first,adj,cells},&p,sizeof p,p.info[0]);
    }
    void shutdown(gfx::Device& d){set_.shutdown(d);}
};

} // namespace aiverse::spatial

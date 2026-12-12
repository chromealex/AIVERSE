// Modeling library: GPU twin of volume surface extraction (volumeCsgGeometry in libraries/modeling/VolumeCsg.cpp),
// Vulkan / GLES 3.1 / Metal from one kernel body.
//
// The CPU meshes a volume with the shared Caverns marching tetrahedra (generateCaveMeshSampled, one chunk of up to 64
// cells: the whole volume up to 64 cells, otherwise one 16-cell brick at a time). Its sampler is the float node lattice
// of the volume, trilinearly interpolated and rounded to integer micrometres. This twin reuses the Caverns GPU mesh
// kernels (engine/render/TerraWeaveCavernsGpuMesh.h: per-cube counts, CPU prefix, emission in the CPU's triangle
// order) and swaps their cave-field normal probe for the same trilinear lattice probe:
//  - quantize: chunk samples llround(double(value) * 1e6) from the lattice, computed exactly in integers from the
//    float bits (mantissa * 10^6, then a rounding shift), so samples and vertex positions are bit-identical to the CPU
//    for the same lattice (positions: up to 1 cm, i.e. 1/100 cell, on the exact rational ties the Caverns twin flags);
//  - normals: trilinear probe in float (std::lerp's formula), check 1e-4 like the Caverns mesh.
// Check: Tolerance (derived visual geometry). Fixture: tests/render/compute_gpu_modeling_fixture.h, which also runs the
// whole GPU volume (GpuSdfField lattice -> this mesh) against the CPU mesh within a geometric tolerance.
#pragma once
#include "GpuSdfField.h"
#include "engine/render/TerraWeaveCavernsGpuMesh.h"

namespace aiverse::modeling {

// Leading fields are the Caverns kernel parameters (GpuCaveParams layout); lattice is the volume node lattice.
struct alignas(16) GpuVolumeMeshParams {
    terraweave::caverns::GpuCaveParams cave{};
    std::array<uint32_t, 4> lattice{};   // n (cells per axis; the lattice has n + 1 nodes per axis), 0, 0, 0
};

// One chunk of a volume with n cells per axis: the whole volume (n <= 64, key 0, resolution n) or a brick
// (key = brick index, resolution 16). Same extent rules as generateCaveMeshSampled with 100 cm per cell.
inline GpuVolumeMeshParams gpuVolumeMeshParams(uint32_t n, terraweave::caverns::ChunkKey3 key, uint32_t resolution) {
    GpuVolumeMeshParams p;
    p.cave = terraweave::caverns::gpuCaveChunkParams({}, key, resolution, 100);
    p.lattice = {n, 0, 0, 0};
    return p;
}

namespace gpu_volume_mesh_detail {
inline constexpr char kFunctions[] = R"S(
// @functions
#ifdef __METAL_VERSION__
#define MDL_FIELD_ARG ,device const float* field
#define MDL_FIELD_PASS ,field
#else
#define MDL_FIELD_ARG
#define MDL_FIELD_PASS
#endif
// llround(double(v) * 1e6): v = m * 2^e exactly, m * 10^6 < 2^44, then round half away from zero.
uvec2 mdlQuantize(float v){
    uint b=floatBitsToUint(v);uint ex=(b>>23)&255u;
    if(ex==0u||ex==255u)return uvec2(0u,0u);
    uvec2 m=lMul(LU((b&0x7fffffu)|0x800000u),LU(1000000u));
    int e=int(ex)-150;
    uvec2 r;
    if(e>=0){r=m;for(int k=0;k<e&&k<19;++k)r=xAdd(r,r);}
    else{
        uint k=uint(-e);
        if(k>=45u)r=uvec2(0u,0u);
        else r=lShr(xAdd(m,xAdd(lMask(k-1u),LU(1u))),k);
    }
    return (b>>31)!=0u?xNeg(r):r;
}
float mdlLerp(float a,float b,float t){   // std::lerp (libstdc++)
    if((a<=0.0&&b>=0.0)||(a>=0.0&&b<=0.0))return t*b+(1.0-t)*a;
    if(t==1.0)return b;
    float x=a+t*(b-a);
    if((t>1.0)==(b>a))return b<x?x:b;
    return x<b?x:b;
}
float mdlNode(int x,int y,int z,int n MDL_FIELD_ARG){
    x=clamp(x,0,n);y=clamp(y,0,n);z=clamp(z,0,n);
    uint s=uint(n+1);
    return field[(uint(z)*s+uint(y))*s+uint(x)];
}
// The CPU sampler at an integer centimetre point: lattice coordinate q * 0.01, trilinear, then micrometres.
uvec2 mdlProbe(C3 q,int n MDL_FIELD_ARG){
    float fn=float(n);
    float x=clamp(float(int(q.x.x))*0.01,0.0,fn);
    float y=clamp(float(int(q.y.x))*0.01,0.0,fn);
    float z=clamp(float(int(q.z.x))*0.01,0.0,fn);
    int i=min(int(x),n-1);int j=min(int(y),n-1);int k=min(int(z),n-1);
    float tx=x-float(i);float ty=y-float(j);float tz=z-float(k);
    float r00=mdlLerp(mdlNode(i,j,k,n MDL_FIELD_PASS),mdlNode(i+1,j,k,n MDL_FIELD_PASS),tx);
    float r10=mdlLerp(mdlNode(i,j+1,k,n MDL_FIELD_PASS),mdlNode(i+1,j+1,k,n MDL_FIELD_PASS),tx);
    float r01=mdlLerp(mdlNode(i,j,k+1,n MDL_FIELD_PASS),mdlNode(i+1,j,k+1,n MDL_FIELD_PASS),tx);
    float r11=mdlLerp(mdlNode(i,j+1,k+1,n MDL_FIELD_PASS),mdlNode(i+1,j+1,k+1,n MDL_FIELD_PASS),tx);
    return mdlQuantize(mdlLerp(mdlLerp(r00,r10,ty),mdlLerp(r01,r11,ty),tz));
}
)S";
// Chunk samples ((resolution + 1)^3, x fastest) from the volume lattice.
inline constexpr char kQuantize[] = R"S(
    uint res3=p.chunk.x;uint m=res3+1u;
    if(i>=m*m*m)return;
    int n=int(p.lattice.x);
    int span=int(res3);
    int kx=int(p.origin.x)/(span*100);int ky=int(p.origin.z)/(span*100);int kz=int(p.originZ.x)/(span*100);
    int x=kx*span+int(i%m);int y=ky*span+int((i/m)%m);int z=kz*span+int(i/(m*m));
    samples[i]=mdlQuantize(mdlNode(x,y,z,n MDL_FIELD_PASS));
)S";
inline constexpr char kParams[] = "uvec4 info; uvec4 chance; uvec4 band; uvec4 chunk; uvec4 origin; uvec4 originZ; uvec4 lattice;";

// lattice: the kernel binds the volume lattice `field` (the probe functions read it).
inline std::string decl(bool emit, bool lattice) {
    using namespace terraweave::caverns::gpu_cave_detail;
    return std::string(spatial::kGpuFixedFunctions) + kGpuInt64Functions + kField + (emit ? kEmitFunctions : "") +
           (lattice ? kFunctions : "");
}
// The Caverns emission body with its normal probe on the volume lattice instead of the cave field.
inline std::string emitBody() {
    std::string body = terraweave::caverns::gpu_cave_detail::kEmit;
    const std::string from = "cavField(s,Q)", to = "mdlProbe(Q,mdlN MDL_FIELD_PASS)";
    size_t at = 0, replaced = 0;
    while ((at = body.find(from, at)) != std::string::npos) { body.replace(at, from.size(), to); at += to.size(); ++replaced; }
    if (replaced != 6) return {};   // the Caverns body changed shape: refuse to build a wrong kernel
    return "    int mdlN=int(p.lattice.x);\n" + body;
}
inline std::string src(bool metal, std::initializer_list<spatial::GpuKernelBinding> b, const std::string& body, bool emit,
                       bool lattice) {
    return spatial::gpuKernelSource(metal, b, kParams, decl(emit, lattice), body);
}
} // namespace gpu_volume_mesh_detail

class GpuVolumeMesh {
    spatial::GpuKernelSet set_;
    enum K { Quantize, Count, Emit };
public:
    static bool supported(const gfx::Device& d) { return spatial::gpuKernelSupported(d, 5); }
    bool initialize(gfx::Device& d) {
        if (!supported(d)) return false;
        using namespace gpu_volume_mesh_detail;
        const std::string emit = emitBody();
        if (emit.empty()) return false;
        auto pair = [](std::initializer_list<spatial::GpuKernelBinding> b, const std::string& body, uint32_t n, bool e, bool l) {
            return spatial::GpuKernelSet::Source{src(true, b, body, e, l), src(false, b, body, e, l), n};
        };
        return set_.initialize(d, {
            pair({{"float", "field"}, {"uvec2", "samples", false}}, kQuantize, 2, false, true),
            pair({{"uvec2", "samples"}, {"uint", "counts", false}}, terraweave::caverns::gpu_cave_detail::kCount, 2, false, false),
            pair({{"uvec2", "samples"}, {"uint", "offsets"}, {"float", "verts", false}, {"int", "tris", false}, {"float", "field"}}, emit, 5, true, true),
        }, "GPU modeling volume mesh");
    }
    static uint32_t sampleCount(const GpuVolumeMeshParams& p) { const uint32_t m = p.cave.chunk[0] + 1; return m * m * m; }
    static uint32_t cubeCount(const GpuVolumeMeshParams& p) { return p.cave.chunk[0] * p.cave.chunk[0] * p.cave.chunk[0]; }
    // field: the volume lattice, (n + 1)^3 floats (GpuSdfField values with closeBoundary); samples: int64 per chunk node.
    bool quantize(gfx::Device& d, gfx::BufferHandle field, gfx::BufferHandle samples, const GpuVolumeMeshParams& p) {
        const size_t nodes = size_t(p.lattice[0] + 1) * (p.lattice[0] + 1) * (p.lattice[0] + 1);
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || p.lattice[0] < 1 || !spatial::gpuBuffersDistinct({field, samples})) return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, field, nodes * 4) || !bufferFits(d, samples, size_t(sampleCount(p)) * 8)) return false;
        return set_.encode(d, Quantize, {field, samples}, &p, sizeof p, sampleCount(p));
    }
    bool countTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle counts, const GpuVolumeMeshParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || !spatial::gpuBuffersDistinct({samples, counts})) return false;
        if (!spatial::gpu_query_detail::bufferFits(d, counts, size_t(cubeCount(p)) * 4)) return false;
        return set_.encode(d, Count, {samples, counts}, &p, sizeof p, cubeCount(p));
    }
    // offsets: terraweave::caverns::gpuCavePrefix of the counts; verts: 18 floats and tris: 10 ints per candidate
    // triangle; gpuCaveCompact turns them into the CPU mesh layout (chunk-local cells, like generateCaveMeshSampled).
    bool emitTriangles(gfx::Device& d, gfx::BufferHandle samples, gfx::BufferHandle offsets, gfx::BufferHandle verts,
                       gfx::BufferHandle tris, gfx::BufferHandle field, uint32_t total, const GpuVolumeMeshParams& p) {
        if (!set_.ready(d) || !d.frameSerial() || !p.cave.chunk[0] || !total ||
            !spatial::gpuBuffersDistinct({samples, offsets, verts, tris, field}))
            return false;
        using spatial::gpu_query_detail::bufferFits;
        if (!bufferFits(d, verts, size_t(total) * 72) || !bufferFits(d, tris, size_t(total) * 40)) return false;
        return set_.encode(d, Emit, {samples, offsets, verts, tris, field}, &p, sizeof p, cubeCount(p));
    }
    void shutdown(gfx::Device& d) { set_.shutdown(d); }
};

} // namespace aiverse::modeling

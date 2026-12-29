#pragma once
#include "spatium_gpu45_common.h"
#include "engine/spatial/GpuMeshSdf.h"
#include <cmath>

namespace nemi::spatial::test45 {
// Closed UV sphere (CCW outward) plus a closed box, both watertight.
inline void testMesh(std::vector<std::array<float,3>>& pos,std::vector<uint32_t>& idx,uint32_t seg){
    const float pi=3.14159265f;
    const uint32_t base=uint32_t(pos.size());
    pos.push_back({0,0,1.5f});
    for(uint32_t r=1;r<seg;++r)for(uint32_t s=0;s<2*seg;++s){
        const float th=pi*float(r)/float(seg),ph=pi*float(s)/float(seg);
        pos.push_back({1.5f*std::sin(th)*std::cos(ph),1.5f*std::sin(th)*std::sin(ph),1.5f*std::cos(th)});
    }
    pos.push_back({0,0,-1.5f});
    const uint32_t ring=2*seg,south=uint32_t(pos.size()-1);
    auto at=[&](uint32_t r,uint32_t s){return base+1+(r-1)*ring+(s%ring);};
    for(uint32_t s=0;s<ring;++s)idx.insert(idx.end(),{base,at(1,s),at(1,s+1)});
    for(uint32_t r=1;r+1<seg;++r)for(uint32_t s=0;s<ring;++s){idx.insert(idx.end(),{at(r,s),at(r+1,s),at(r+1,s+1)});idx.insert(idx.end(),{at(r,s),at(r+1,s+1),at(r,s+1)});}
    for(uint32_t s=0;s<ring;++s)idx.insert(idx.end(),{south,at(seg-1,s+1),at(seg-1,s)});
    const uint32_t b=uint32_t(pos.size());
    for(int k=0;k<8;++k)pos.push_back({2.5f+((k&1)?1.0f:-1.0f),((k&2)?0.7f:-0.7f),((k&4)?1.2f:-1.2f)});
    const uint32_t f[12][3]={{0,2,3},{0,3,1},{4,5,7},{4,7,6},{0,1,5},{0,5,4},{2,6,7},{2,7,3},{0,4,6},{0,6,2},{1,3,7},{1,7,5}};
    for(auto& t:f)idx.insert(idx.end(),{b+t[0],b+t[1],b+t[2]});
}
inline void runMeshSdf(gfx::Device& d){
    if(!GpuMeshSdf::supported(d)){std::cout<<"SPATIUM GPU mesh SDF SKIP\n";return;}
    GpuMeshSdf gs;require(gs.initialize(d),"compile mesh SDF kernels",d);
    std::vector<std::array<float,3>> pos;std::vector<uint32_t> idx;testMesh(pos,idx,24);
    MeshSdf mesh;mesh.build(pos,idx);
    SdfVolume vol;vol.bake(mesh,{-2.5f,-2.5f,-2.5f},0.125f,56,40,40);
    Buffers b(d);
    GpuMeshSdfBuffers mb{b.upload(mesh.hierarchy().nodes),b.upload(mesh.hierarchy().order),b.upload(mesh.triangles()),b.make(vol.values.size()*4)};
    GpuSdfParams p{};p.dims={vol.nx,vol.ny,vol.nz,uint32_t(mesh.hierarchy().nodes.size())};p.origin={vol.origin[0],vol.origin[1],vol.origin[2],vol.h};
    submit(d,[&]{return gs.bake(d,mb,p,uint32_t(mesh.triangles().size()));});
    const auto got=b.read<float>(mb.values,vol.values.size());
    size_t exact=0;
    for(size_t k=0;k<got.size();++k){
        const float w=vol.values[k];
        require(std::fabs(got[k]-w)<=1e-5f*(1+std::fabs(w)),"GPU SDF value "+std::to_string(k)+" gpu "+std::to_string(got[k])+" cpu "+std::to_string(w),d);
        exact+=got[k]==w;
    }
    // Trilinear samples.
    Rng r(17);std::vector<std::array<float,4>> pts(5000);
    for(auto& q:pts)q={r.unit()*7-3,r.unit()*5.5f-3,r.unit()*5.5f-3,0};
    const auto vb=b.upload(vol.values),pb=b.upload(pts),ob=b.make(pts.size()*4);
    GpuSdfParams sp=p;sp.dims[3]=uint32_t(pts.size());
    submit(d,[&]{return gs.sample(d,vb,pb,ob,sp);});
    const auto s=b.read<float>(ob,pts.size());
    for(size_t k=0;k<pts.size();++k){
        const float w=vol.sample({pts[k][0],pts[k][1],pts[k][2]});
        require(std::fabs(s[k]-w)<=1e-5f*(1+std::fabs(w)),"GPU SDF sample "+std::to_string(k),d);
    }
    gs.shutdown(d);
    std::cout<<"SPATIUM GPU mesh SDF parity PASS ("<<got.size()<<" grid points, "<<exact<<" bit-identical, rest within 1e-5; 5000 trilinear samples)\n";
}
} // namespace nemi::spatial::test45

#pragma once
// SPATIUM stage 49 GPU twin: GeodesicSphere::cellFromDir (face pick + greedy walk) against the CPU.
#include "spatium_gpu45_common.h"
#include "engine/spatial/GpuCubeSphere.h"
#include "engine/spatial/GpuGeodesicSphere.h"

namespace aiverse::spatial::test49 {
using test45::Buffers;using test45::Rng;using test45::require;using test45::submit;

inline void runGeodesic(gfx::Device& d){
    if(!GpuGeodesicSphere::supported(d)){std::cout<<"SPATIUM GPU geodesic sphere SKIP (unsupported)\n";return;}
    GpuGeodesicSphere g;require(g.initialize(d),"compile geodesic sphere kernel",d);
    size_t total=0;
    for(int n:{1,2,5,16,64,200}){
        GeodesicSphere gs(n);Rng r(uint32_t(n)*131u+5u);
        std::vector<Vec3> dirs;
        for(int k=0;k<6000;++k){
            const int64_t scale=k%4==0?1:k%4==1?65536:k%4==2?1000:int64_t(1)<<40;
            dirs.push_back({Fixed::fromRaw(r.range(-65536,65536)*scale/65536),Fixed::fromRaw(r.range(-65536,65536)*scale/65536),
                            Fixed::fromRaw(r.range(-65536,65536)*scale/65536)});
        }
        for(int c=0;c<gs.cellCount()&&c<4000;++c){
            const auto p=gs.cellCentre(c);
            dirs.push_back({Fixed::fromRaw(p[0]),Fixed::fromRaw(p[1]),Fixed::fromRaw(p[2])});
            // midpoints between neighbours: ties and near-ties between two cells
            int nb[8];const int k=gs.neighbors(c,nb);
            if(k){const auto q=gs.cellCentre(nb[0]);dirs.push_back({Fixed::fromRaw(p[0]+q[0]),Fixed::fromRaw(p[1]+q[1]),Fixed::fromRaw(p[2]+q[2])});}
        }
        dirs.push_back(Vec3{});
        std::vector<std::array<uint32_t,4>> packed;std::vector<uint32_t> want;
        for(const auto& v:dirs){auto pk=packGpuCubeSphereDir(v);packed.push_back(pk[0]);packed.push_back(pk[1]);want.push_back(uint32_t(gs.cellFromDir(v)));}
        const auto pk=packGpuGeodesicSphere(gs);
        Buffers b(d);
        auto db=b.upload(packed),cb=b.upload(pk.centres),fb=b.upload(pk.faces),firstB=b.upload(pk.first),ab=b.upload(pk.adj),
             ob=b.make(want.size()*4);
        GpuGeodesicSphereParams p{};p.info={uint32_t(want.size()),uint32_t(gs.cellCount()),0,0};
        submit(d,[&]{return g.cellFromDir(d,db,cb,fb,firstB,ab,ob,p);});
        require(b.read<uint32_t>(ob,want.size())==want,"GPU geodesic cellFromDir equals CPU n="+std::to_string(n),d);
        total+=want.size();
    }
    g.shutdown(d);
    std::cout<<"SPATIUM GPU geodesic sphere cellFromDir parity PASS ("<<total<<" directions, bit-identical)\n";
}
inline void runStage49(gfx::Device& d){runGeodesic(d);}
} // namespace aiverse::spatial::test49

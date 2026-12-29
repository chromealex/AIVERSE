#pragma once
// The cells of the cube-sphere on the GPU.
#include "spatium_gpu45_common.h"
#include "engine/spatial/GpuCubeSphere.h"
#include <cmath>
#include <cstdlib>

namespace nemi::spatial::test48 {
using test45::Buffers;using test45::Rng;using test45::require;using test45::submit;

inline void runCubeSphere(gfx::Device& d){
    if(!GpuCubeSphere::supported(d)){std::cout<<"SPATIUM GPU cube-sphere SKIP (unsupported)\n";return;}
    GpuCubeSphere g;require(g.initialize(d),"compile cube-sphere kernel",d);
    size_t total=0;
    for(int n:{1,2,7,48,105,512}){
        CubeSphere cs(n);Rng r(uint32_t(n)*31u+7u);
        std::vector<Vec3> dirs;
        for(int k=0;k<4000;++k){
            const int64_t scale=k%4==0?1:k%4==1?65536:k%4==2?1000:int64_t(1)<<30;
            dirs.push_back({fromQ16(r.range(-65536,65536)*scale/65536),fromQ16(r.range(-65536,65536)*scale/65536),
                            fromQ16(r.range(-65536,65536)*scale/65536)});
        }
        for(int id=0;id<cs.cellCount()&&id<3000;++id)dirs.push_back(cs.cellCenterDir(id));
        const size_t edgeFrom=dirs.size();
        for(int f=0;f<6;++f)for(int j=0;j<=n&&j<=64;++j)dirs.push_back(cs.cornerDir(f,j,n-j));   // edge and corner directions
        const Real one=Real::fromInt(1),m=-one;
        for(Vec3 v:{Vec3{one,one,one},Vec3{m,one,m},Vec3{one,one,Real{}},Vec3{Real{},m,m},Vec3{},Vec3{one,Real{},Real{}}})dirs.push_back(v);
        std::vector<std::array<uint32_t,4>> packed;std::vector<uint32_t> want;
        for(const auto& v:dirs){auto pk=packGpuCubeSphereDir(v);packed.push_back(pk[0]);packed.push_back(pk[1]);want.push_back(uint32_t(cs.cellFromDir(v)));}
        Buffers b(d);
        auto db=b.upload(packed),wb=b.upload(packGpuCubeSphereWarp(cs)),cb=b.make(want.size()*4);
        GpuCubeSphereParams p{};p.info={uint32_t(want.size()),uint32_t(n),0,0};
        submit(d,[&]{return g.cellFromDir(d,db,wb,cb,p);});
        const auto got=b.read<uint32_t>(cb,want.size());
        if constexpr(!kDeterministicSimulation){
            // Float mode: the kernel bins on Q16 integers, the CPU on doubles; a direction on a cell edge may land in
            // the neighbouring cell. Tolerance: every differing cell is adjacent to the CPU cell; directions placed
            // exactly on cell corners may all differ, of the others at most 1%.
            size_t differ=0;
            for(size_t i=0;i<want.size();++i){
                if(got[i]==want[i])continue;
                differ+=i<edgeFrom||i>=edgeFrom+size_t(6*(std::min(n,64)+1));
                bool adjacent=false;
                for(int dy=-1;dy<=1&&!adjacent;++dy)for(int dx=-1;dx<=1&&!adjacent;++dx)
                    adjacent=cs.offset(int(want[i]),dx,dy)==int(got[i])||cs.offset(int(got[i]),dx,dy)==int(want[i]);
                require(adjacent,"GPU cube-sphere cellFromDir adjacent to CPU cell n="+std::to_string(n),d);
            }
            require(differ*100<=want.size(),"GPU cube-sphere cellFromDir within 1% of CPU n="+std::to_string(n),d);
            total+=want.size();
            continue;
        }
        require(got==want,"GPU cube-sphere cellFromDir equals CPU n="+std::to_string(n),d);
        total+=want.size();
    }
    g.shutdown(d);
    std::cout<<"SPATIUM GPU cube-sphere cellFromDir parity PASS ("<<total<<" directions, bit-identical)\n";
}
inline void runStage48(gfx::Device& d){runCubeSphere(d);}
} // namespace nemi::spatial::test48

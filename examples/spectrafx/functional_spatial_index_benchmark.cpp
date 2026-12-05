// CPU broad-phase workload diagnostic, not an optical renderer or GPU timing test.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalSpatialIndex.h"
#include <chrono>
#include <cstdio>
#include <vector>
using namespace aiverse::spectra::functional;
static unsigned countBits(uint64_t bits){unsigned n=0;while(bits){bits&=bits-1;++n;}return n;}
static unsigned lowestBit(uint64_t bits){unsigned n=0;if(!(bits&0xffffffffull)){n+=32;bits>>=32;}if(!(bits&65535u)){n+=16;bits>>=16;}if(!(bits&255u)){n+=8;bits>>=8;}if(!(bits&15u)){n+=4;bits>>=4;}if(!(bits&3u)){n+=2;bits>>=2;}if(!(bits&1u))++n;return n;}
static bool inside(const GpuPart& a,float3 q){
    const float x=(q.x-a.centerShape.x)/a.radiusStrength.x,y=(q.y-a.centerShape.y)/a.radiusStrength.y,z=(q.z-a.centerShape.z)/a.radiusStrength.z;
    return std::abs(x)<a.flags.y&&std::abs(y)<1&&std::abs(z)<a.flags.z;
}
static uint64_t scan(const GpuProgram& p,float3 q){uint64_t hit=0;for(unsigned i=0;i<p.count;++i)if(inside(p.parts[i],q))hit|=uint64_t(1)<<i;return hit;}
static uint64_t indexed(const GpuProgram& p,const SpatialIndex& grid,float3 q){uint64_t hit=0,bits=spatialCandidates(grid,q,p.count);while(bits){const unsigned i=lowestBit(bits);bits&=bits-1;if(inside(p.parts[i],q))hit|=uint64_t(1)<<i;}return hit;}
static bool bench(const char* label,const Definition& d){
    GpuProgram p;SpatialIndex grid;if(!compileGpuProgramContinuous(d,2.1f,2.5f,p)||!buildSpatialIndex(p,grid))return false;
    std::vector<float3> positions;positions.reserve(64*64*64);
    uint64_t visits=0,hits=0;
    for(int z=0;z<64;++z)for(int y=0;y<64;++y)for(int x=0;x<64;++x){
        const float3 q=grid.lo+float3{grid.span.x*(x+.5f)/64,grid.span.y*(y+.5f)/64,grid.span.z*(z+.5f)/64};
        const uint64_t a=scan(p,q),b=indexed(p,grid,q);if(a!=b)return false;
        visits+=countBits(spatialCandidates(grid,q,p.count));hits+=countBits(a);positions.push_back(q);
    }
    double times[2][5]{};volatile uint64_t checksum=0;
    for(unsigned rep=0;rep<5;++rep)for(unsigned order=0;order<2;++order){
        const unsigned mode=(rep+order)%2;const auto begin=std::chrono::steady_clock::now();uint64_t sum=0;
        for(const auto q:positions)sum+=mode?indexed(p,grid,q):scan(p,q);
        checksum=sum;times[mode][rep]=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
    }
    for(auto& t:times)std::sort(t,t+5);
    const double n=double(positions.size());
    std::printf("%s parts=%u points=%zu avg_candidates=%.6f avg_exact=%.6f skipped=%.6f full_ms=%.3f indexed_ms=%.3f speedup=%.3f checksum=%llu\n",label,p.count,positions.size(),visits/n,hits/n,1-double(visits)/(n*p.count),times[0][2],times[1][2],times[0][2]/times[1][2],(unsigned long long)checksum);
    return true;
}
int main(){
    Definition sparse;Part p;p.duration=5;p.density=1;p.strength={1,1,1,.5f};p.radius={.14f,.14f,.14f};
    for(unsigned i=0;i<64;++i){p.center={float(i%4),float((i/4)%4),float(i/16)};sparse.parts[sparse.count++]=p;}
    Definition dense=sparse;for(auto& part:dense.parts){part.center={0,0,0};part.radius={1,1,1};}
    return bench("fireNetwork",examples::fireNetwork())&&bench("sparse64",sparse)&&bench("dense64",dense)?0:1;
}

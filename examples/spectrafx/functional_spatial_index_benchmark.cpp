// Rays through a field with and without its grid of cells: the same picture, and how long it takes on the processor.
#include "functional_fire.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <vector>
using namespace nemi::spectra::functional;
static bool bench(const char* label,const Definition& d){
    constexpr float seconds=2.1f,level=2.5f;constexpr int size=48;
    GpuProgram p;SpatialIndex grid;Field fields[2];
    if(!compileGpuProgram(d,seconds,level,p)||!buildSpatialIndex(p,grid)||!fields[0].compile(d)||!fields[1].compile(d,true))return false;
    const float3 span=p.hi-p.lo;
    std::vector<nemi::spectra::volume::RayResult> pictures[2];double times[2][5]{};
    for(unsigned rep=0;rep<5;++rep)for(unsigned order=0;order<2;++order){
        const unsigned mode=(rep+order)%2;auto& picture=pictures[mode];picture.assign(size*size,{});
        const auto begin=std::chrono::steady_clock::now();
        for(int y=0;y<size;++y)for(int x=0;x<size;++x){
            const float3 eye{p.lo.x+span.x*(x+.5f)/size,p.lo.y+span.y*(y+.5f)/size,p.lo.z-1};
            if(!fields[mode].march(eye,{0,0,1},0,span.z+2,seconds,level,64,1,picture[size_t(y)*size+x]))return false;
        }
        times[mode][rep]=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
    }
    for(size_t i=0;i<pictures[0].size();++i){
        const auto &a=pictures[0][i],&b=pictures[1][i];
        if(a.alpha!=b.alpha||a.radiance.x!=b.radiance.x||a.radiance.y!=b.radiance.y||a.radiance.z!=b.radiance.z)return false;
    }
    for(auto& t:times)std::sort(t,t+5);
    std::printf("%s parts=%u parts_per_cell=%.3f worthwhile=%d full_ms=%.3f indexed_ms=%.3f speedup=%.3f\n",label,p.count,grid.parts/64.,grid.worthwhile,times[0][2],times[1][2],times[0][2]/times[1][2]);
    return true;
}
int main(){
    Definition sparse;Part p;p.duration=5;p.density=1;p.strength={1,1,1,.5f};p.radius={.14f,.14f,.14f};
    for(unsigned i=0;i<64;++i){p.center={float(i%4),float((i/4)%4),float(i/16)};sparse.parts[sparse.count++]=p;}
    Definition dense=sparse;for(auto& part:dense.parts){part.center={0,0,0};part.radius={1,1,1};}
    return bench("fireNetwork",examples::fireNetwork())&&bench("sparse64",sparse)&&bench("dense64",dense)?0:1;
}

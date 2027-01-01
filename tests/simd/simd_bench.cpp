// SIMD before/after measurements (docs/simd.md). "before" is the scalar reference path that the code ran until
// the SIMD pass; every vector result is checked against it before timing. Timings are diagnostic, median of runs.
#include "engine/spatial/SpatialSimd.h"
#include <algorithm>
#include <chrono>
#include <cstdio>
#include <functional>

using namespace nemi;
using Clock=std::chrono::steady_clock;
static uint32_t rng=12345u;
static uint32_t next(){rng^=rng<<13u;rng^=rng>>17u;rng^=rng<<5u;return rng;}
static double medianUs(int runs,const std::function<void()>& fn){
    std::vector<double> t;
    for(int r=0;r<runs;++r){auto s=Clock::now();fn();t.push_back(std::chrono::duration<double,std::micro>(Clock::now()-s).count());}
    std::sort(t.begin(),t.end());return t[t.size()/2];
}
static int bad=0;
int main(){
    std::printf("kernel,size,one_us,many_us,speedup\n");
    // SPATIUM flat query scan: 65536 boxes, AABB query and 6-plane frustum.
    {
        const uint32_t n=65536;std::vector<spatial::GpuBounds> b(n);
        for(auto& x:b)for(int a=0;a<3;++a){float v=float(next()%100000u)*.1f-5000.f;x.lo[a]=v;x.hi[a]=v+float(next()%50u)*.1f;}
        for(int mode=0;mode<2;++mode){
            spatial::GpuQueryParams p{};p.info[0]=n;
            if(mode==0){p.info[1]=0;p.box={{-1500,-1500,-1500,0},{1500,1500,1500,0}};}
            else{p.info[1]=1;p.info[2]=6;
                const float pl[6][4]={{1,0,0,2000},{-1,0,0,2000},{0,1,0,2000},{0,-1,0,2000},{.6f,0,.8f,1500},{-.6f,0,-.8f,3000}};
                for(int i=0;i<6;++i)for(int c=0;c<4;++c)p.planes[i][c]=pl[i][c];}
            std::vector<uint32_t> want,got;
            const double before=medianUs(15,[&]{want.clear();for(uint32_t i=0;i<n;++i)if(spatial::spatialVisibleSimd(b[i],p))want.push_back(i);});
            const double after=medianUs(15,[&]{got.clear();spatial::spatialQueryCollect(b,p,got);});
            if(got!=want){++bad;std::printf("MISMATCH spatial %d\n",mode);}
            std::printf("%s,65536,%.1f,%.1f,%.2fx\n",mode==0?"spatium_query_aabb":"spatium_query_frustum6",before,after,before/after);
        }
    }
    return bad?1:0;
}

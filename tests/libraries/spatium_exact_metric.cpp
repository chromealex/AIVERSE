// SPATIUM exact integer metric.
#include "engine/spatial/ExactIntegerMetric.h"
#include "engine/spatial/GpuQueryTypes.h"
#include "engine/spatial/GpuMortonBvhTypes.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <random>

namespace sp=nemi::spatial;

static void check(bool ok,const char* what){
    if(!ok){std::cerr<<"SPATIUM exact metric failure: "<<what<<"\n";std::exit(1);}
}

static_assert(sp::kMaxGpuQueryEntries+1<=65535u*64u,
              "1-D query dispatches must fit the portable 65535-group limit");
static_assert(sp::exactMul64(~0ull,~0ull)==sp::ExactU128{~0ull-1,1});

#if defined(__SIZEOF_INT128__)
__extension__ typedef unsigned __int128 U128Ref;
#endif

static void multiply(){
#if defined(__SIZEOF_INT128__)
    std::mt19937_64 rng(7);
    for(int i=0;i<100000;++i){
        const uint64_t a=rng()>>(rng()%64),b=rng()>>(rng()%64);
        const U128Ref r=U128Ref(a)*b;
        const auto e=sp::exactMul64(a,b);
        check(e.high==uint64_t(r>>64)&&e.low==uint64_t(r),"mul64");
    }
#endif
    sp::ExactSquaredDistance d;
    for(int i=0;i<4;++i)d.addSquare(~0ull);
    // 4*(2^64-1)^2 = 2^130 - 2^67 + 4
    check(d.carry==3&&d.high==~0ull-7&&d.low==4,"192-bit accumulation");
}

int main(){
    multiply();
    std::cout<<"SPATIUM exact metric OK\n";
}

#pragma once
#include "engine/fx/SpectraFunctionalSpatialIndex.h"
#include "examples/spectrafx/functional_fire.h"
namespace aiverse::spectra::functional::tests {
inline uint64_t exactPackedCandidates(const GpuProgram& p,float3 q){
    uint64_t bits=0;
    for(unsigned i=0;i<p.count;++i){const auto& a=p.parts[i];
        const float x=(q.x-a.centerShape.x)/a.radiusStrength.x,y=(q.y-a.centerShape.y)/a.radiusStrength.y,z=(q.z-a.centerShape.z)/a.radiusStrength.z;
        if(std::abs(x)<a.flags.y&&std::abs(y)<1&&std::abs(z)<a.flags.z)bits|=uint64_t(1)<<i;
    }return bits;
}
inline uint64_t unpackSpatialBits(render::float4 v){return uint64_t(v.x)|(uint64_t(v.y)<<16u)|(uint64_t(v.z)<<32u)|(uint64_t(v.w)<<48u);}
inline uint64_t shaderSpatialCandidates(const render::float4* rows,float3 p,unsigned count){
    const float3 q{(p.x-rows[0].x)/rows[1].x,(p.y-rows[0].y)/rows[1].y,(p.z-rows[0].z)/rows[1].z};
    if(!(q.x>=0&&q.x<=1&&q.y>=0&&q.y<=1&&q.z>=0&&q.z<=1))return allPartBits(count);
    const auto axis=[](float v){return unsigned(std::clamp(std::floor(v*4),0.f,3.f));};
    return unpackSpatialBits(rows[2+spatialCell(axis(q.x),axis(q.y),axis(q.z))])&allPartBits(count);
}
template<class Check> void spatialIndexContracts(Check check){
    check(allPartBits(0)==0&&allPartBits(64)==~uint64_t(0));
    for(unsigned i=0;i<64;++i)check(unpackSpatialBits(packSpatialBits(uint64_t(1)<<i))==(uint64_t(1)<<i));
    check(unpackSpatialBits(packSpatialBits(~uint64_t(0)))==~uint64_t(0));
    GpuProgram program;SpatialIndex grid;
    check(!buildSpatialIndex(program,grid)&&!grid.ready);
    check(spatialCandidates(grid,{},64)==~uint64_t(0));
    Definition sparse;Part p;p.duration=5;p.density=1;p.strength={1,1,1,.5f};p.radius={.14f,.14f,.14f};
    for(unsigned i=0;i<64;++i){p.center={float(i%4),float((i/4)%4),float(i/16)};sparse.parts[sparse.count++]=p;}
    std::array<render::float4,kSpatialRows> rows{};
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid));packSpatialIndex(grid,rows.data());
    for(unsigned i=0;i<64;++i){const auto q=sparse.parts[i].center;const auto mask=shaderSpatialCandidates(rows.data(),q,64);check(mask==(uint64_t(1)<<i));}
    check(shaderSpatialCandidates(rows.data(),{-100,0,0},64)==~uint64_t(0));
    check(shaderSpatialCandidates(rows.data(),{std::numeric_limits<float>::quiet_NaN(),0,0},64)==~uint64_t(0));
    const Definition defs[]={examples::fire(),examples::fireNetwork(),sparse};
    for(const auto& def:defs)for(float t:{1.8f,2.1f,2.4f})for(float level:{0.f,.5f,1.f,1.5f,2.f,2.5f,3.f}){
        check(compileGpuProgramContinuous(def,t,level,program)&&buildSpatialIndex(program,grid));packSpatialIndex(grid,rows.data());
        for(int z=0;z<=24;++z)for(int y=0;y<=24;++y)for(int x=0;x<=24;++x){
            // Sample all grid planes, including boundaries. Query is post-transport.
            const float3 q=grid.lo+float3{grid.span.x*x/24,grid.span.y*y/24,grid.span.z*z/24};
            const auto full=exactPackedCandidates(program,q),mask=shaderSpatialCandidates(rows.data(),q,program.count);
            check((full&~mask)==0);
            check((full&~spatialCandidates(grid,q,program.count))==0);
        }
        for(unsigned i=0;i<program.count;++i){const auto& a=program.parts[i];const float3 c{a.centerShape.x,a.centerShape.y,a.centerShape.z};
            const float3 r{a.radiusStrength.x*a.flags.y,a.radiusStrength.y,a.radiusStrength.z*a.flags.z};
            for(int z=-1;z<=1;++z)for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x){
                const float3 q=c+float3{r.x*x*.999999f,r.y*y*.999999f,r.z*z*.999999f};
                check((exactPackedCandidates(program,q)&~shaderSpatialCandidates(rows.data(),q,program.count))==0);
            }
        }
    }
    check(compileGpuProgram(examples::fireNetwork(),2.1f,3,program)&&buildSpatialIndex(program,grid)&&!spatialIndexWorthwhile(grid,program.count));
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid)&&spatialIndexWorthwhile(grid,program.count));
    Definition dense=sparse;for(auto& part:dense.parts){part.center={0,0,0};part.radius={1,1,1};}
    check(compileGpuProgram(dense,1,3,program)&&buildSpatialIndex(program,grid)&&!spatialIndexWorthwhile(grid,program.count));
    // Large coordinates and sub-unit parts must fail conservatively or retain candidates.
    sparse.origin={999999,999999,999999};
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid));packSpatialIndex(grid,rows.data());
    for(unsigned i=0;i<program.count;++i){const auto a=program.parts[i].centerShape;const float3 q{a.x,a.y,a.z};check((exactPackedCandidates(program,q)&~shaderSpatialCandidates(rows.data(),q,program.count))==0);}
    program.parts[0].radiusStrength.x=0;check(!buildSpatialIndex(program,grid)&&!grid.ready);
}
}

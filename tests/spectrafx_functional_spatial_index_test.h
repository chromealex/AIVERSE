#pragma once
#include "engine/fx/SpectraFunctionalVolume.h"
#include "examples/spectrafx/functional_fire.h"
namespace nemi::spectra::functional::tests {
inline uint64_t exactPackedCandidates(const GpuProgram& p,float3 q){
    uint64_t bits=0;
    for(unsigned i=0;i<p.count;++i){const auto& a=p.parts[i];
        const float x=(q.x-a.centerShape.x)/a.radiusStrength.x,y=(q.y-a.centerShape.y)/a.radiusStrength.y,z=(q.z-a.centerShape.z)/a.radiusStrength.z;
        if(std::abs(x)<a.flags.y&&std::abs(y)<1&&std::abs(z)<a.flags.z)bits|=uint64_t(1)<<i;
    }return bits;
}
using examples::cellCandidates;
template<class Check> void spatialIndexContracts(Check check){
    GpuProgram program;SpatialIndex grid;
    check(!buildSpatialIndex(program,grid)&&!grid.parts);
    Definition sparse;Part p;p.duration=5;p.density=1;p.strength={1,1,1,.5f};p.radius={.14f,.14f,.14f};
    for(unsigned i=0;i<64;++i){p.center={float(i%4),float((i/4)%4),float(i/16)};sparse.parts[sparse.count++]=p;}
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid));
    for(unsigned i=0;i<64;++i){const auto q=sparse.parts[i].center;const auto mask=cellCandidates(grid,q);check(mask==(uint64_t(1)<<i));}
    check(cellCandidates(grid,{-100,0,0})==~uint64_t(0));
    check(cellCandidates(grid,{std::numeric_limits<float>::quiet_NaN(),0,0})==~uint64_t(0));
    const Definition defs[]={examples::fire(),examples::fireNetwork(),sparse};
    for(const auto& def:defs)for(float t:{1.8f,2.1f,2.4f})for(float level:{0.f,.5f,1.f,1.5f,2.f,2.5f,3.f}){
        check(compileGpuProgram(def,t,level,program)&&buildSpatialIndex(program,grid));
        for(int z=0;z<=24;++z)for(int y=0;y<=24;++y)for(int x=0;x<=24;++x){
            // Sample all grid planes, including boundaries. Query is post-transport.
            const float3 q=float3{grid.rows[0].x+grid.rows[1].x*x/24,grid.rows[0].y+grid.rows[1].y*y/24,grid.rows[0].z+grid.rows[1].z*z/24};
            const auto full=exactPackedCandidates(program,q),mask=cellCandidates(grid,q);
            check((full&~mask)==0);
        }
        for(unsigned i=0;i<program.count;++i){const auto& a=program.parts[i];const float3 c{a.centerShape.x,a.centerShape.y,a.centerShape.z};
            const float3 r{a.radiusStrength.x*a.flags.y,a.radiusStrength.y,a.radiusStrength.z*a.flags.z};
            for(int z=-1;z<=1;++z)for(int y=-1;y<=1;++y)for(int x=-1;x<=1;++x){
                const float3 q=c+float3{r.x*x*.999999f,r.y*y*.999999f,r.z*z*.999999f};
                check((exactPackedCandidates(program,q)&~cellCandidates(grid,q))==0);
            }
        }
    }
    check(compileGpuProgram(examples::fireNetwork(),2.1f,3,program)&&buildSpatialIndex(program,grid)&&!grid.worthwhile);
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid)&&grid.worthwhile);
    Definition dense=sparse;for(auto& part:dense.parts){part.center={0,0,0};part.radius={1,1,1};}
    check(compileGpuProgram(dense,1,3,program)&&buildSpatialIndex(program,grid)&&!grid.worthwhile);
    // Large coordinates and sub-unit parts must fail conservatively or retain candidates.
    sparse.origin={999999,999999,999999};
    check(compileGpuProgram(sparse,1,3,program)&&buildSpatialIndex(program,grid));
    for(unsigned i=0;i<program.count;++i){const auto a=program.parts[i].centerShape;const float3 q{a.x,a.y,a.z};check((exactPackedCandidates(program,q)&~cellCandidates(grid,q))==0);}
    program.parts[0].radiusStrength.x=0;check(!buildSpatialIndex(program,grid)&&!grid.parts);
    // A field with cells looks like one without.
    for(const auto& def:defs){
        Field plain,indexed;check(plain.compile(def)&&indexed.compile(def,true));
        volume::RayResult a,b;
        for(int y=0;y<=8;++y)for(int x=-4;x<=4;++x)for(float level:{0.f,1.5f,3.f}){
            const float3 eye{.15f*x,.25f*y,-2};
            check(plain.march(eye,{0,0,1},0,6,2.1f,level,48,2,a)&&indexed.march(eye,{0,0,1},0,6,2.1f,level,48,2,b));
            check(a.alpha==b.alpha&&a.radiance.x==b.radiance.x&&a.radiance.y==b.radiance.y&&a.radiance.z==b.radiance.z&&a.steps==b.steps);
        }
    }
}
}

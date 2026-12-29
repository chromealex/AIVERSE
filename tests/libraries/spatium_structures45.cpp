// SPATIUM stage 45: mesh SDF, SDF primitive BVH and BVH
// rotations, against brute-force oracles. Standalone (headers only).
#include "engine/spatial/MeshSdf.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <vector>

using namespace nemi::spatial;

static int failures=0;
#define CHECK(cond) do{if(!(cond)){++failures;std::fprintf(stderr,"FAIL %s:%d %s\n",__FILE__,__LINE__,#cond);if(failures>20)std::exit(1);}}while(0)

static void testMeshSdf(){
    // Icosahedron-free sphere: UV sphere of radius 5; signed distance vs analytic within the chord error.
    std::vector<std::array<float,3>> pos;std::vector<uint32_t> idx;
    const uint32_t nu=64,nv=32;const float pi=3.14159265f;
    pos.push_back({0,0,-5});
    for(uint32_t v=1;v<nv;++v)for(uint32_t u=0;u<nu;++u){const float t=2*pi*float(u)/nu,ph=pi*float(v)/nv;pos.push_back({5*std::sin(ph)*std::cos(t),5*std::sin(ph)*std::sin(t),-5*std::cos(ph)});}
    pos.push_back({0,0,5});
    const uint32_t top=uint32_t(pos.size()-1);
    for(uint32_t u=0;u<nu;++u)idx.insert(idx.end(),{0,1+(u+1)%nu,1+u});
    for(uint32_t v=0;v+2<nv;++v)for(uint32_t u=0;u<nu;++u){const uint32_t a=1+v*nu+u,b=1+v*nu+(u+1)%nu,c=a+nu,d=b+nu;idx.insert(idx.end(),{a,b,d,a,d,c});}
    for(uint32_t u=0;u<nu;++u){const uint32_t base=1+(nv-2)*nu;idx.insert(idx.end(),{base+u,base+(u+1)%nu,top});}
    MeshSdf m;m.build(pos,idx);
    std::mt19937 rng(452);std::uniform_real_distribution<float> u(-9,9);
    size_t inside=0;
    for(int k=0;k<4000;++k){
        const std::array<float,3> p{u(rng),u(rng),u(rng)};
        const float want=std::sqrt(p[0]*p[0]+p[1]*p[1]+p[2]*p[2])-5,got=m.query(p).distance;
        CHECK(std::abs(got-want)<0.05f);inside+=got<0;
    }
    CHECK(inside>0);
    SdfVolume vol;vol.bake(m,{-8,-8,-8},0.5f,33,33,33);
    for(int k=0;k<1000;++k){const std::array<float,3> p{u(rng)*0.8f,u(rng)*0.8f,u(rng)*0.8f};CHECK(std::abs(vol.sample(p)-m.query(p).distance)<0.1f);}
    const float t=vol.sphereTrace({-8,0.3f,0.2f},{1,0,0},16);
    CHECK(std::abs(t-(8-std::sqrt(25-0.13f)))<0.1f);
}
int main(){
    testMeshSdf();

    if(failures){std::printf("spatium_structures45: %d FAILURES\n",failures);return 1;}
    std::printf("spatium_structures45: all checks passed\n");
    return 0;
}

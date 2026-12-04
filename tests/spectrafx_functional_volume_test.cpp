#include "examples/spectrafx/functional_fire.h"
#include <cmath>
#include <cstdlib>
using namespace aiverse::spectra::functional;
static void check(bool b){if(!b)std::abort();}
int main(){
    Definition d; Part p; p.center={0,0,0};p.radius={1,1,1};
    p.start=1;p.duration=2;p.period=3;p.density=2;p.temperature=3;p.emission={4,2,1};
    p.strength={0,1,0,.5f};d.parts[d.count++]=p;
    Field f; Sample s;
    check(f.compile(d));check(f.sample({},0,0,s)&&s.density==0);
    check(f.sample({},2,0,s)&&std::abs(s.density-2)<1e-5f);
    check(f.sample({},5,0,s)&&std::abs(s.density-2)<1e-5f);
    check(f.sample({},3.5f,0,s)&&s.density==0);
    check(f.sample({5,0,0},2,0,s)&&s.density==0);
    d.parts[0].radius.x=0;check(!f.compile(d));check(f.sample({},2,0,s)&&s.density==2);
    aiverse::spectra::volume::RayResult ray;
    check(f.march({0,0,-2},{0,0,1},0,4,2,0,32,1,ray)&&ray.alpha>0&&ray.alpha<1&&ray.radiance.x>0);
    check(f.march({0,0,-2},{0,0,1},0,1,2,0,32,1,ray)&&ray.alpha==0);
    check(f.compile(examples::fire()));
    Sample a,b;check(f.sample({0,.2f,0},2.1f,3,a));check(f.sample({0,.2f,0},.2f,0,b));
    check(f.sample({0,.2f,0},2.1f,3,b)&&a.density==b.density&&a.emission.x==b.emission.x);
    check(a.emission.x>0&&std::isfinite(a.temperature));
    check(!f.sample({},0,4,s));
}

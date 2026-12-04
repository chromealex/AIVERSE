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
    Definition masked;
    Part hot;hot.duration=10;hot.strength={1,1,1,.5f};hot.density=1;
    masked.parts[masked.count++]=hot;
    Mask cut;cut.radius={.5f,.5f,.5f};cut.invert=true;cut.start=1;
    cut.duration=2;cut.period=0;cut.feather=0;
    masked.masks[masked.maskCount++]=cut;masked.globalMaskBits=1;
    check(f.compile(masked));
    check(f.sample({},0,0,s)&&s.density==1);
    check(f.sample({},1.5f,0,s)&&s.density==0);
    check(f.sample({},3,0,s)&&s.density==1);
    masked.globalMaskBits=0;masked.parts[0].maskBits=1;
    check(f.compile(masked)&&f.sample({},2,0,s)&&s.density==0);
    masked.parts[0].maskBits=2;check(!f.compile(masked));
    Definition column;Part sheet;sheet.shape=PartShape::TaperedColumn;
    sheet.duration=4;sheet.strength={1,1,1,.5f};
    sheet.density=1;sheet.temperature=10;sheet.taper=.8f;
    sheet.thermalKelvin=2400;sheet.thermalGain=8;sheet.cooling=.75f;
    column.parts[column.count++]=sheet;
    check(f.compile(column));
    Sample bottom,top;
    check(f.sample({0,-.4f,0},1,0,bottom)&&f.sample({0,.4f,0},1,0,top));
    check(bottom.temperature>top.temperature&&bottom.emission.x>top.emission.x);
    check(f.sample({.5f,-.4f,0},1,0,s)&&s.density>0);
    check(f.sample({.5f,.4f,0},1,0,s)&&s.density==0);
    column.parts[0].taper=1;check(!f.compile(column));
    check(f.sample({0,0,0},1,0,s)&&s.emission.x>0);
    check(thermalTint(2400).y>thermalTint(1000).y);
    SheetShape flat;flat.folds=0;flat.breakup=0;flat.thickness=.1f;
    check(flat.valid());
    check(sheetSupport(0,0,0,1,0,.7f,flat,0)>.5f);
    check(sheetSupport(0,0,.5f,1,0,.7f,flat,0)==0);
    check(sheetSupport(0,1,0,1,0,.7f,flat,0)==0);
    flat.yaw=1.5707963f;
    check(sheetSupport(.5f,0,0,1,0,.7f,flat,0)==0);
    check(sheetSupport(0,0,.4f,1,0,.7f,flat,0)>0);
    flat.thickness=0;check(!flat.valid());
    check(sheetNoise(-1.25f,2.7f,3.8f)==sheetNoise(-1.25f,2.7f,3.8f));
    check(f.compile(examples::fire()));
}

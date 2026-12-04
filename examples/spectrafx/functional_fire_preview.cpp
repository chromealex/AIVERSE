// Standalone CPU preview of the actual authored functional Field, not a GPU capture.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalRayBins.h"
#include <fstream>
#include <vector>
#include <cstdlib>
#include <iostream>
using namespace aiverse::spectra::functional;
using V=aiverse::render::float3;
int main(int argc,char** argv){
    const float t=argc>1?std::atof(argv[1]):2.1f;
    const float yaw=argc>2?std::atof(argv[2]):.3f;
    const char* path=argc>3?argv[3]:"functional_fire.ppm";
    const int w=argc>4?std::atoi(argv[4]):256,h=w*5/4;
    if(w<32||w>1024||!std::isfinite(t)||!std::isfinite(yaw))return 2;
    // Argument 7: sheets=0, IsoFront=1, network=2 (default).
    const int mode=argc>7?std::atoi(argv[7]):2;
    auto preset=mode==0?examples::fire():mode==1?examples::fireIso():examples::fireNetwork();
    const int steps=argc>8?std::atoi(argv[8]):192;
    if(steps<1||steps>256)return 2;
    // Optional optical A/B: zero reproduces previous scattering treatment.
    if(argc>6)preset.transport.sootAbsorption=std::atof(argv[6]);
    Field field;if(!field.compile(preset))return 3;
    // Argument 9: zero uses uniform midpoint integration, 1..16 weights hot intervals.
    const float hotWeight=argc>9?std::atof(argv[9]):0;
    if(hotWeight!=0&&!aiverse::spectra::volume::between(hotWeight,1,16))return 2;
    const bool bins=argc>10&&std::atoi(argv[10])==1;
    if(bins&&(hotWeight<1||hotWeight>8||hotWeight!=std::floor(hotWeight)))return 2;
    GpuProgram program;if(hotWeight>0&&!compileGpuProgram(preset,t,3,program))return 3;
    Lighting light;light.ambient={.10f,.11f,.14f};light.pointPosition={0,.25f,0};
    light.pointColor={1,.36f,.08f};light.pointIntensity=3.0f;light.pointRadius=1.7f;
    light.albedo=.7f;light.anisotropy=.12f;light.shadowSteps=3;
    // Optional side-lit reference, keep previous lighting as the default.
    if(argc>5&&std::atoi(argv[5])==1){
        light.ambient={.024f,.026f,.035f};
        light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1.f};
        light.sunIntensity=.48f;light.sunReach=1.35f;
        light.pointIntensity=2.1f;light.scatterFill=.15f;light.shadowSteps=5;
    }
    const float cs=std::cos(yaw),sn=std::sin(yaw);const V dir{sn,0,cs};
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> img(size_t(w)*h*3);int bad=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/float(w)*1.95f,y=2.32f-(py+.5f)/float(h)*2.42f;
        const V eye{x*cs-1.1f*sn,y,-1.1f*cs-x*sn};
        aiverse::spectra::volume::RayResult ray;
        bool ok=false;
        if(hotWeight>0){RayPlan plan;ok=(bins?planRayBins(program,eye,dir,0,2.2f,uint32_t(steps),unsigned(hotWeight),plan):planRay(program,eye,dir,0,2.2f,uint32_t(steps),hotWeight,plan))&&marchPlanned(field,plan,eye,dir,t,3,3.8f,ray,light);}
        else ok=field.march(eye,dir,0,2.2f,t,3,uint32_t(steps),3.8f,ray,light);
        if(!ok){++bad;continue;}
        const float bg=.003f+.008f*std::exp(-x*x*3-std::max(y,0.f)*2);
        const auto color=ray.radiance+V{bg,bg,bg*1.15f}*(1-ray.alpha);
        const size_t k=(size_t(py)*w+px)*3;img[k]=ton(color.x);img[k+1]=ton(color.y);img[k+2]=ton(color.z);
    }
    if(bad)return 4;
    std::ofstream out(path,std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";
    out.write(reinterpret_cast<const char*>(img.data()),img.size());return out?0:5;
}

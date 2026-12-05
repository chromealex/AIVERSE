// Standalone CPU preview of the actual authored functional Field, not a GPU capture.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalRayBins.h"
#include "engine/fx/SpectraFunctionalScreenQuality.h"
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
    GpuProgram program;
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
    // Argument 11: manual=0, auto desktop=1, auto mobile cap=2, continuous mobile=3. Arg 12: zoom-out.
    const int qualityMode=argc>11?std::atoi(argv[11]):0;
    const float zoom=argc>12?std::atof(argv[12]):1;
    if(qualityMode<0||qualityMode>3||!aiverse::spectra::volume::between(zoom,.25f,16))return 2;
    float level=3;unsigned budget=unsigned(steps);
    if(qualityMode){
        if(!compileGpuProgram(preset,t,3,program))return 3;
        aiverse::render::mat4 vp;
        vp.at(0,0)=2*cs/(1.95f*zoom);vp.at(0,2)=-2*sn/(1.95f*zoom);
        vp.at(1,1)=2/(2.42f*zoom);vp.at(1,3)=-2*1.11f/(2.42f*zoom);
        const float pixels=projectedVolumePixels(program.lo,program.hi,vp,w,h);
        auto policy=qualityMode>=2?ScreenQualityPolicy::mobile():ScreenQualityPolicy{};
        policy.enabled=true;policy.continuous=qualityMode==3;ScreenQualityDecision q;
        if(!chooseScreenQuality(policy,pixels,3,std::min(budget,128u),light.shadowSteps,{},q))return 3;
        level=q.detailLevel;budget=q.steps;light.shadowSteps=q.shadowSteps;
        std::cerr<<"pixels="<<q.pixels<<" detail="<<level<<" steps="<<budget<<" shadows="<<q.shadowSteps<<"\n";
    }
    // Optional argument 13 forces a fractional level for controlled A/B captures.
    if(argc>13)level=std::atof(argv[13]);
    if(!aiverse::spectra::volume::between(level,0,3))return 2;
    // Optional argument 14 caps shadow samples for controller trace captures.
    if(argc>14){const int cap=std::atoi(argv[14]);if(cap<0||cap>16)return 2;light.shadowSteps=std::min(light.shadowSteps,unsigned(cap));}
    if(argc>13||argc>14)std::cerr<<"effective detail="<<level<<" steps="<<budget<<" shadows="<<light.shadowSteps<<"\n";
    // Arg 15: 0 reference, 1 experimental all tiers, 2 filtered higher transitions.
    const int filterMode=argc>15?std::atoi(argv[15]):0;
    if(filterMode<0||filterMode>2)return 2;
    const bool filtered=filterMode==1||(filterMode==2&&level>=1.f);
    if(hotWeight>0&&!compileGpuProgramContinuous(preset,t,level,program))return 3;
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> img(size_t(w)*h*3);int bad=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/float(w)*1.95f*zoom,y=1.11f+(.5f-(py+.5f)/float(h))*2.42f*zoom;
        const V eye{x*cs-1.1f*sn,y,-1.1f*cs-x*sn};
        aiverse::spectra::volume::RayResult ray;
        bool ok=false;
        if(hotWeight>0){RayPlan plan;ok=(bins?planRayBins(program,eye,dir,0,2.2f,budget,unsigned(hotWeight),plan):planRay(program,eye,dir,0,2.2f,budget,hotWeight,plan))&&marchPlannedContinuous(field,plan,eye,dir,t,level,3.8f,ray,light,filtered);}
        else ok=field.marchContinuous(eye,dir,0,2.2f,t,level,budget,3.8f,ray,light,filtered);
        if(!ok){++bad;continue;}
        const float bg=.003f+.008f*std::exp(-x*x*3-std::max(y,0.f)*2);
        const auto color=ray.radiance+V{bg,bg,bg*1.15f}*(1-ray.alpha);
        const size_t k=(size_t(py)*w+px)*3;img[k]=ton(color.x);img[k+1]=ton(color.y);img[k+2]=ton(color.z);
    }
    if(bad)return 4;
    std::ofstream out(path,std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";
    out.write(reinterpret_cast<const char*>(img.data()),img.size());return out?0:5;
}

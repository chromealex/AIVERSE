// Standalone CPU render of the serialized asset/graph, not a native GPU capture.
#include "engine/fx/SpectraVolumeGraph.h"
#include "engine/fx/SpectraFunctionalVolume.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace nemi;
using namespace nemi::spectra::functional;
int main(int argc,char** argv){
    if(argc!=5)return 2;
    const float t=std::atof(argv[2]);const int w=std::atoi(argv[4]),h=w;
    if(w<32||w>512)return 2;
    SceneFunctionalAsset asset;std::string error;const auto json=Json::parseFile(argv[1]);
    bool loaded=false;
    if(nemi::spectra::volume::hasBranches(json)){
        nemi::spectra::volume::PresentationGraph graph;std::vector<std::string> errors;
        loaded=nemi::spectra::volume::compilePresentationGraph(json,Json::object(),graph,errors)&&graph.functionalVolume;
        if(loaded)asset=graph.functionalAsset;else error=errors.empty()?"No functional output":errors.front();
    }else loaded=readFunctionalAsset(json,asset,error);
    if(!loaded){std::cerr<<error<<'\n';return 3;}
    Field field;GpuProgram p;if(!field.compile(asset.definition)||!compileGpuProgram(asset.definition,t,asset.level,p)||!p.count)return 4;
    Sample ready;if(!field.sample({},t,0,ready))return 4; // the threads share the rows of this time
    Lighting light;light.ambient={.10f,.11f,.14f};light.albedo=.7f;
    light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1.f};light.sunIntensity=1.6f;light.sunReach=2.2f;light.scatterFill=.15f;light.shadowSteps=3;
    const float yaw=.3f,cs=std::cos(yaw),sn=std::sin(yaw);
    const float3 dir{sn,0,cs},right{cs,0,-sn};
    const float3 center=(p.lo+p.hi)*.5f,extent=p.hi-p.lo;
    const float width=std::abs(cs)*extent.x+std::abs(sn)*extent.z;
    const float span=std::max(width,extent.y)*1.12f;
    const float depth=(std::abs(sn)*extent.x+std::abs(cs)*extent.z)*.5f+.05f;
    std::vector<unsigned char> img(size_t(w)*h*3);unsigned bad=0;
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/w*span,y=(h*.5f-py-.5f)/h*span;
        const auto eye=center+right*x+float3{0,y,0}-dir*depth;
        nemi::spectra::volume::RayResult ray;
        if(!field.march(eye,dir,0,depth*2,t,asset.level,128,3.8f,ray,light,asset.filtered?Field::Detail::Filtered:Field::Detail::Mixed)){++bad;continue;}
        const float bg=.006f+.008f*std::exp(-2.f*(x*x+y*y)/(span*span));const float3 color=ray.radiance+float3{bg,bg,bg*1.15f}*(1-ray.alpha);
        const size_t k=(size_t(py)*w+px)*3;img[k]=ton(color.x);img[k+1]=ton(color.y);img[k+2]=ton(color.z);
    }
    if(bad)return 5;
    std::ofstream out(argv[3],std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(img.data()),img.size());
    std::cout<<"parts="<<p.count<<" masks="<<p.maskCount<<" time="<<t<<"\n";return out?0:6;
}

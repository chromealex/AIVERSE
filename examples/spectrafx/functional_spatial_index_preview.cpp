// Two pictures of one fire, without and with its grid of cells, and how many parts the cells leave for a ray. Not a GPU capture.
#include "functional_fire.h"
#include <vector>
#include <fstream>
#include <cstdio>
using namespace nemi::spectra::functional;
int main(int argc,char** argv){
    if(argc!=4)return 2;
    constexpr float seconds=2.1f,level=2.5f;
    const auto fire=examples::fireNetwork();Field fields[2];GpuProgram program;SpatialIndex grid;Sample ready;
    if(!compileGpuProgram(fire,seconds,level,program)||!buildSpatialIndex(program,grid))return 3;
    for(int j=0;j<2;++j)if(!fields[j].compile(fire,j==1)||!fields[j].sample({},seconds,0,ready))return 3; // the threads share the rows of this time
    constexpr int w=96,h=120;constexpr unsigned steps=64;
    Lighting light;light.ambient={.024f,.026f,.035f};light.pointPosition={0,.25f,0};light.pointColor={1,.36f,.08f};light.pointIntensity=2.1f;light.pointRadius=1.7f;light.albedo=.7f;light.anisotropy=.12f;light.shadowSteps=2;light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1.f};light.sunIntensity=.48f;light.sunReach=1.35f;light.scatterFill=.15f;
    const float cs=std::cos(.3f),sn=std::sin(.3f);const float3 dir=nemi::render::normalize({sn,0,cs});
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> images[2];for(auto& img:images)img.resize(size_t(w)*h*3);std::vector<unsigned char> workload(size_t(w)*h);
    uint64_t bad=0,visits=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad,visits)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/float(w)*1.95f,y=2.32f-(py+.5f)/float(h)*2.42f;
        const float3 eye{x*cs-1.1f*sn,y,-1.1f*cs-x*sn};
        const float bg=.003f+.008f*std::exp(-x*x*3-std::max(y,0.f)*2);const float3 background{bg,bg,bg*1.15f};
        const size_t k=(size_t(py)*w+px)*3;
        nemi::spectra::volume::RayResult rays[2];
        for(int j=0;j<2;++j){
            if(!fields[j].march(eye,{sn,0,cs},0,2.2f,seconds,level,steps,3.8f,rays[j],light,Field::Detail::Filtered))++bad;
            const auto color=rays[j].radiance+background*(1-rays[j].alpha);
            images[j][k]=ton(color.x);images[j][k+1]=ton(color.y);images[j][k+2]=ton(color.z);
        }
        if(rays[0].alpha!=rays[1].alpha||rays[0].radiance.x!=rays[1].radiance.x||rays[0].radiance.y!=rays[1].radiance.y||rays[0].radiance.z!=rays[1].radiance.z)++bad;
        // Without the wind that moves the places a little.
        unsigned count=0;
        for(unsigned i=0;i<steps;++i){
            auto bits=examples::cellCandidates(grid,eye+dir*((i+.5f)*2.2f/steps));
            if(bits==~uint64_t(0))continue; // beyond the box
            for(;bits;bits&=bits-1)++count;
        }
        visits+=count;workload[size_t(py)*w+px]=static_cast<unsigned char>(255.f*count/(steps*program.count));
    }
    std::printf("rays=%d mismatches=%llu parts=%u parts_per_step=%.6f exact_display=%d\n",w*h,(unsigned long long)bad,program.count,double(visits)/(double(w)*h*steps),images[0]==images[1]);
    if(bad||images[0]!=images[1])return 4;
    for(int j=0;j<2;++j){std::ofstream out(argv[j+1],std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(images[j].data()),images[j].size());if(!out)return 5;}
    std::ofstream out(argv[3],std::ios::binary);out<<"P5\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(workload.data()),workload.size());return out?0:6;
}

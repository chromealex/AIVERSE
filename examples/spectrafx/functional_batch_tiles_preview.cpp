// CPU A/B: same primary sample positions, camera and complete shadow field.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalBatchTiles.h"
#include <fstream>
#include <vector>
#include <cstdio>
using namespace aiverse::spectra::functional;
int main(int argc,char** argv){
    if(argc!=4)return 2;
    constexpr int w=144,h=96;constexpr unsigned steps=96,n=6;
    const float3 positions[n]={{-2.7f,0,-.3f},{-1.6f,.2f,.15f},{-.45f,0,-.2f},{.3f,0,.4f},{1.6f,.1f,0},{2.7f,0,-.1f}};
    const float scales[n]={.55f,.45f,.85f,.60f,.38f,.65f};
    Definition defs[n];BatchSource sources[n];
    for(unsigned i=0;i<n;++i){defs[i]=examples::fireNetwork();defs[i].origin=positions[i];defs[i].scale=scales[i];sources[i]={&defs[i],2.1f+.17f*i,2.5f,true};}
    BatchPacket packet;BatchField field;BatchTiles tiles;
    aiverse::render::mat4 vp;vp.at(0,0)=2/8.f;vp.at(1,1)=2/3.2f;vp.at(1,3)=-2*1.25f/3.2f;
    if(!compileBatch(sources,n,packet)||!field.compile(sources,n)||!buildBatchTiles(packet,vp,w,h,tiles))return 3;
    Lighting light;light.ambient={.024f,.026f,.035f};light.albedo=.7f;light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1.f};light.sunIntensity=.48f;light.sunReach=1.35f;light.shadowSteps=2;light.scatterFill=.15f;
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> images[2];for(auto& img:images)img.resize(size_t(w)*h*3);std::vector<unsigned char> workload(size_t(w)*h);
    uint64_t fullSteps=0,maskedSteps=0,fullVisits=0,maskedVisits=0,empty=0,bad=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:fullSteps,maskedSteps,fullVisits,maskedVisits,empty,bad)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float sx=(px+.5f)/w,sy=1-(py+.5f)/h,x=(sx-.5f)*8,y=(sy-.5f)*3.2f+1.25f;
        const unsigned mask=batchTileMask(tiles,sx,sy);unsigned count=0;for(unsigned i=0;i<n;++i)count+=(mask>>i)&1u;
        aiverse::spectra::volume::RayResult a,b;
        if(!field.march({x,y,-2.4f},{0,0,1},0,4.8f,steps,3.8f,a,light)||!field.march({x,y,-2.4f},{0,0,1},0,4.8f,steps,3.8f,b,light,mask)){++bad;continue;}
        if(a.alpha!=b.alpha||a.radiance.x!=b.radiance.x||a.radiance.y!=b.radiance.y||a.radiance.z!=b.radiance.z)++bad;
        fullSteps+=a.steps;maskedSteps+=b.steps;fullVisits+=a.steps*n;maskedVisits+=b.steps*count;empty+=mask==0;
        const float bg=.006f+.008f*std::exp(-x*x*.12f-std::max(y,0.f));const float3 background{bg,bg,bg*1.15f};
        const float3 colors[]={a.radiance+background*(1-a.alpha),b.radiance+background*(1-b.alpha)};
        const size_t k=(size_t(py)*w+px)*3;
        for(unsigned j=0;j<2;++j){images[j][k]=ton(colors[j].x);images[j][k+1]=ton(colors[j].y);images[j][k+2]=ton(colors[j].z);}
        workload[size_t(py)*w+px]=static_cast<unsigned char>(count*255/n);
    }
    std::printf("effects=%u parts=%u tiles=%u occupied=%u pixels=%d empty=%llu full_steps=%llu masked_steps=%llu full_visits=%llu masked_visits=%llu mismatches=%llu identical=%d\n",packet.count,packet.partCount,kBatchTileCount,tiles.occupied,w*h,(unsigned long long)empty,(unsigned long long)fullSteps,(unsigned long long)maskedSteps,(unsigned long long)fullVisits,(unsigned long long)maskedVisits,(unsigned long long)bad,images[0]==images[1]);
    if(bad||images[0]!=images[1])return 4;
    for(int j=0;j<2;++j){std::ofstream out(argv[j+1],std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(images[j].data()),images[j].size());if(!out)return 5;}
    std::ofstream out(argv[3],std::ios::binary);out<<"P5\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(workload.data()),workload.size());return out?0:6;
}

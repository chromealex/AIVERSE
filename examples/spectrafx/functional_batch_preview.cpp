// CPU reference of one common optical integral vs whole-effect alpha compositing.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalBatch.h"
#include <fstream>
#include <vector>
#include <cstdio>
#include <cstdlib>
using namespace nemi::spectra::functional;
int main(int argc,char** argv){
    if(argc!=5)return 2;
    const float t=std::atof(argv[1]);const int w=std::atoi(argv[2]),h=w*3/4,mode=std::atoi(argv[3]);
    if(w<32||w>512||mode<0||mode>2)return 2;
    Definition defs[3]={examples::fireNetwork(),examples::fireNetwork(),examples::fireNetwork()};
    defs[0].origin={-.40f,0,-.17f};defs[0].scale=.82f;
    defs[1].origin={.37f,0,.24f};defs[1].scale=.94f;defs[1].transport.sootAbsorption=.52f;
    defs[2].origin={.03f,0,.47f};defs[2].scale=.70f;defs[2].timeOffset=.31f;
    BatchSource sources[]={{&defs[0],t,2.5f,true},{&defs[1],t+.23f,1.5f,true},{&defs[2],t+.4f,1,false}};
    BatchPacket packet;Field single[3];
    if(!compileBatch(sources,3,packet))return 3;
    for(int i=0;i<3;++i){Sample ready;if(!single[i].compile(defs[i])||!single[i].sample({},sources[i].seconds,0,ready))return 3;} // the threads share the rows of this time
    Lighting light;light.ambient={.045f,.048f,.06f};light.albedo=.7f;
    // No direct light in this A/B: isolates common extinction and emission.
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> img(size_t(w)*h*3);unsigned bad=0;uint64_t used=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad,used)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/float(w)*3.2f,y=2.5f-(py+.5f)/float(h)*2.65f;
        const float3 eye{x,y,-1.7f},dir{0,0,1};
        const float bg=.006f+.008f*std::exp(-x*x*2-std::max(y,0.f));
        float3 color{bg,bg,bg*1.15f};nemi::spectra::volume::RayResult r;
        if(mode==0){if(!marchBatch(packet,eye,dir,0,3.8f,128,3.8f,r,light)){++bad;continue;}color=r.radiance+color*(1-r.alpha);used+=r.steps;}
        else{
            for(int j=0;j<3;++j){const int i=mode==1?2-j:j;
                if(!single[i].march(eye,dir,0,3.8f,sources[i].seconds,sources[i].level,128,3.8f,r,light,sources[i].filtered?Field::Detail::Filtered:Field::Detail::Mixed)){++bad;break;}
                color=r.radiance+color*(1-r.alpha);used+=r.steps;
            }
        }
        const size_t k=(size_t(py)*w+px)*3;img[k]=ton(color.x);img[k+1]=ton(color.y);img[k+2]=ton(color.z);
    }
    if(bad)return 4;
    std::ofstream out(argv[4],std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(img.data()),img.size());
    std::printf("mode=%d effects=%u parts=%u masks=%u packet_bytes=%zu primary_steps=%llu\n",mode,packet.count,packet.partCount,packet.maskCount,size_t(packet.rowCount)*sizeof(nemi::render::float4)+size_t(packet.maskCount)*sizeof(GpuMask),(unsigned long long)used);
    return out?0:5;
}

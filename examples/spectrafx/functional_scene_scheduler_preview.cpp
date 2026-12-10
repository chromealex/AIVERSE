// CPU scheduler stress and optical preview; no native GPU or FPS claim.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalSceneScheduler.h"
#include <chrono>
#include <cstdio>
#include <fstream>
#include <vector>
using namespace aiverse::spectra::functional;
struct View {aiverse::render::mat4 vp;float3 target,eye,dir,up;};
static View makeView(float x,float z){
    View v;v.target={x,.8f,z};v.dir=aiverse::render::normalize({0,-.55f,.8351647f});v.up={0,v.dir.z,-v.dir.y};v.eye=v.target-v.dir*12;
    v.vp.at(0,0)=2/16.f;v.vp.at(0,3)=-v.target.x*2/16.f;
    v.vp.at(1,1)=v.up.y*2/6.f;v.vp.at(1,2)=v.up.z*2/6.f;v.vp.at(1,3)=-aiverse::render::dot(v.up,v.target)*2/6.f;
    v.vp.at(2,1)=v.dir.y*.04f;v.vp.at(2,2)=v.dir.z*.04f;v.vp.at(2,3)=-aiverse::render::dot(v.dir,v.eye)*.04f;
    return v;
}
static bool clip(float3 eye,float3 dir,float3 lo,float3 hi,float& a,float& b){
    const float e[]={eye.x,eye.y,eye.z},d[]={dir.x,dir.y,dir.z},l[]={lo.x,lo.y,lo.z},h[]={hi.x,hi.y,hi.z};
    for(int k=0;k<3;++k){if(d[k]==0){if(e[k]<l[k]||e[k]>h[k])return false;continue;}
        const float u=(l[k]-e[k])/d[k],v=(h[k]-e[k])/d[k];a=std::max(a,std::min(u,v));b=std::min(b,std::max(u,v));if(b<=a)return false;}
    return b>a;
}
static bool capture(const SceneFunctionalPlan& plan,const View& view,const char* path){
    const auto sources=plan.sources();BatchPacket packet;BatchField field;BatchTiles tiles;
    constexpr int w=144,h=96;
    if(!compileBatch(sources.data(),plan.count,packet)||!field.compile(sources.data(),plan.count)||!buildBatchTiles(packet,view.vp,w,h,tiles))return false;
    Lighting light;light.ambient={.055f,.06f,.075f};light.albedo=.7f;
    light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1};light.sunIntensity=.48f;light.sunReach=1.35f;light.shadowSteps=plan.shadowSteps;light.scatterFill=.15f;
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> img(size_t(w)*h*3);unsigned bad=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:bad)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float sx=(px+.5f)/w,sy=1-(py+.5f)/h,x=(sx-.5f)*16,y=(sy-.5f)*6;
        const auto eye=view.eye+float3{x,0,0}+view.up*y;float a=0,b=40;
        aiverse::spectra::volume::RayResult r;
        const unsigned mask=batchTileMask(tiles,sx,sy);
        if(mask&&clip(eye,view.dir,packet.lo,packet.hi,a,b)&&!field.march(eye,view.dir,a,b,plan.primarySteps,3.8f,r,light,mask)){++bad;continue;}
        const float bg=.006f+.008f*std::exp(-x*x*.03f-y*y*.10f);const float3 color=r.radiance+float3{bg,bg,bg*1.15f}*(1-r.alpha);
        const size_t k=(size_t(py)*w+px)*3;img[k]=ton(color.x);img[k+1]=ton(color.y);img[k+2]=ton(color.z);
    }
    if(bad)return false;
    std::ofstream out(path,std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(img.data()),img.size());return bool(out);
}
int main(int argc,char** argv){
    if(argc!=4)return 2;
    SceneFunctionalScheduler scheduler;SceneFunctionalAsset asset;asset.definition=examples::fireNetwork();asset.level=2.5f;asset.filtered=true;
    if(!scheduler.registerAsset("fire",asset))return 3;
    std::vector<SceneFunctionalSource> rows;
    for(unsigned i=0;i<4096;++i)rows.push_back({std::to_string(i),"fire",1,{float(i%64)*4,0,float(i/64)*4},.75f});
    if(!scheduler.synchronize(rows))return 3;
    for(int i=0;i<21;++i)scheduler.advance(.1f);
    auto policy=ScreenQualityPolicy::mobile();policy.continuous=true;
    View views[]={makeView(12,12),makeView(240,240)};SceneFunctionalPlan plans[2];
    const auto begin=std::chrono::steady_clock::now();
    if(!scheduler.plan(views[0].vp,views[0].eye,1280,720,policy,128,8,plans[0]))return 4;
    const double cold=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-begin).count();
    const auto repeat=std::chrono::steady_clock::now();
    for(int i=0;i<50;++i)if(!scheduler.plan(views[i%2].vp,views[i%2].eye,1280,720,policy,128,8,plans[i%2]))return 4;
    const double warm=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-repeat).count()/50;
    std::printf("tracked=4096 cold_plan_ms=%.3f mean_cached_plan_ms=%.3f (CPU only)\n",cold,warm);
    std::ofstream csv(argv[3]);csv<<"camera,identity,x,z,seconds,level,primary,shadow\n";
    for(unsigned j=0;j<2;++j){const auto& p=plans[j];const auto& s=p.stats;
        std::printf("camera=%u cells=%zu visible_cells=%zu candidates=%zu visible=%zu admitted=%zu deferred=%zu parts=%u masks=%u steps=%u shadows=%u\n",j,s.worldCells,s.visibleCells,s.candidates,s.visible,s.admitted,s.deferred,s.parts,s.masks,p.primarySteps,p.shadowSteps);
        for(size_t i=0;i<p.count;++i)csv<<j<<','<<p.identities[i]<<','<<p.definitions[i].origin.x<<','<<p.definitions[i].origin.z<<','<<p.seconds[i]<<','<<p.levels[i]<<','<<p.primarySteps<<','<<p.shadowSteps<<'\n';
        if(!capture(p,views[j],argv[1+j]))return 5;
    }
    return csv?0:6;
}

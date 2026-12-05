// CPU optical reference using the packed index to select per-cell Field subsets.
// This diagnostic is not the native GPU sampler or a GPU capture.
#include "functional_fire.h"
#include "engine/fx/SpectraFunctionalSpatialIndex.h"
#include <map>
#include <vector>
#include <fstream>
#include <cstdio>
using namespace aiverse::spectra::functional;
struct IndexReference {
    Definition d;GpuProgram p;SpatialIndex grid;Field full;
    std::map<uint64_t,Field> fields;
    float seconds=2.1f,level=2.5f;
    bool init(){
        d=examples::fireNetwork();if(!full.compile(d)||!compileGpuProgramContinuous(d,seconds,level,p)||!buildSpatialIndex(p,grid))return false;
        const float t=p.time;std::array<unsigned,kMaxParts> ids{};unsigned n=0;
        for(unsigned i=0;i<d.count;++i){const auto& a=d.parts[i];float age=0;
            if(a.minDetail>p.detail||!a.age(t,age)||a.strength.at(age/a.duration)*p.globalStrength<=0)continue;
            ids[n++]=i;
        }
        if(n!=p.count)return false;
        for(auto bits:grid.cells){if(fields.count(bits))continue;Definition subset=d;subset.count=0;
            for(unsigned i=0;i<n;++i)if(bits&(uint64_t(1)<<i))subset.parts[subset.count++]=d.parts[ids[i]];
            if(!fields[bits].compile(subset))return false;
        }
        return true;
    }
    uint64_t candidates(float3 world,float lod)const{
        const auto origin=d.origin+d.drift*p.time;
        const auto local=(world-d.origin-d.drift*p.time)*(1.f/d.scale);
        return spatialCandidates(grid,origin+transportPoint(local,p.time,d.transport,lod)*d.scale,p.count);
    }
    bool sample(float3 world,float lod,bool useIndex,Sample& out)const{
        if(!useIndex)return full.sampleFiltered(world,seconds,lod,out);
        const auto bits=candidates(world,lod);const auto it=fields.find(bits);
        return (it==fields.end()?full:it->second).sampleFiltered(world,seconds,lod,out);
    }
};
static bool equal(Sample a,Sample b){return a.density==b.density&&a.scatteringDensity==b.scatteringDensity&&a.temperature==b.temperature&&a.emission.x==b.emission.x&&a.emission.y==b.emission.y&&a.emission.z==b.emission.z&&a.velocity.x==b.velocity.x&&a.velocity.y==b.velocity.y&&a.velocity.z==b.velocity.z;}
int main(int argc,char** argv){
    if(argc!=4)return 2;
    IndexReference ref;if(!ref.init())return 3;
    constexpr int w=96,h=120;constexpr unsigned steps=64;
    Lighting light;light.ambient={.024f,.026f,.035f};light.pointPosition={0,.25f,0};light.pointColor={1,.36f,.08f};light.pointIntensity=2.1f;light.pointRadius=1.7f;light.albedo=.7f;light.anisotropy=.12f;light.shadowSteps=2;light.sunDirection={-.75f,.45f,-.35f};light.sunColor={.72f,.80f,1.f};light.sunIntensity=.48f;light.sunReach=1.35f;light.scatterFill=.15f;
    const float cs=std::cos(.3f),sn=std::sin(.3f);const float3 dir=aiverse::render::normalize({sn,0,cs});
    const auto ton=[](float x){x=std::max(0.f,x*.9f);x=x/(1+x);return static_cast<unsigned char>(std::clamp(std::pow(x,1/2.2f),0.f,1.f)*255);};
    std::vector<unsigned char> images[2];for(auto& img:images)img.resize(size_t(w)*h*3);std::vector<unsigned char> workload(size_t(w)*h);
    uint64_t checks=0,bad=0,totalVisits=0,totalPrimary=0;
#ifdef _OPENMP
#pragma omp parallel for schedule(dynamic) reduction(+:checks,bad,totalVisits,totalPrimary)
#endif
    for(int py=0;py<h;++py)for(int px=0;px<w;++px){
        const float x=(px+.5f-w*.5f)/float(w)*1.95f,y=2.32f-(py+.5f)/float(h)*2.42f;
        const float3 eye{x*cs-1.1f*sn,y,-1.1f*cs-x*sn};const float ds=2.2f/steps;
        unsigned visits=0,primary=0;float trans=1;float3 radiance{};
        auto sample=[&](float3 q,float lod){Sample a,b;const bool ok=ref.sample(q,lod,false,a)&&ref.sample(q,lod,true,b);++checks;if(!ok||!equal(a,b))++bad;return b;};
        for(unsigned i=0;i<steps&&trans>1e-4f;++i){
            const auto q=eye+dir*((i+.5f)*ds);const auto s=sample(q,ref.level);
            visits+=spatialBitCount(ref.candidates(q,ref.level));++primary;
            const float sigma=s.density*3.8f,opacity=-std::expm1(-sigma*ds),integral=sigma>1e-6f?opacity/sigma:ds;
            const auto scatter=scatteringSource(light,q,dir,s.scatteringDensity*3.8f,3.8f,[&](float3 p){return sample(p,std::min(ref.level,1.f)).density;});
            radiance=radiance+(s.emission+scatter)*(integral*trans);trans*=1-opacity;
        }
        const float bg=.003f+.008f*std::exp(-x*x*3-std::max(y,0.f)*2);const float3 background{bg,bg,bg*1.15f};
        const auto indexed=radiance+background*trans;
        aiverse::spectra::volume::RayResult full;
        if(!ref.full.marchContinuous(eye,{sn,0,cs},0,2.2f,ref.seconds,ref.level,steps,3.8f,full,light,true))++bad;
        const auto baseline=full.radiance+background*(1-full.alpha);
        const size_t k=(size_t(py)*w+px)*3;
        images[0][k]=ton(baseline.x);images[0][k+1]=ton(baseline.y);images[0][k+2]=ton(baseline.z);
        images[1][k]=ton(indexed.x);images[1][k+1]=ton(indexed.y);images[1][k+2]=ton(indexed.z);
        workload[size_t(py)*w+px]=static_cast<unsigned char>(255.f*visits/(primary*ref.p.count));
        totalVisits+=visits;totalPrimary+=primary;
    }
    std::printf("optical_checks=%llu mismatches=%llu primary=%llu candidates_per_primary=%.6f exact_display=%d\n",(unsigned long long)checks,(unsigned long long)bad,(unsigned long long)totalPrimary,double(totalVisits)/totalPrimary,images[0]==images[1]);
    if(bad||images[0]!=images[1])return 4;
    for(int j=0;j<2;++j){std::ofstream out(argv[j+1],std::ios::binary);out<<"P6\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(images[j].data()),images[j].size());if(!out)return 5;}
    std::ofstream out(argv[3],std::ios::binary);out<<"P5\n"<<w<<" "<<h<<"\n255\n";out.write(reinterpret_cast<const char*>(workload.data()),workload.size());return out?0:6;
}

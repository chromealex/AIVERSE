#include "examples/spectrafx/functional_fire.h"
#include <chrono>
#include <cstdio>
#include <array>
using namespace nemi::spectra::functional;
int main(){Field f;if(!f.compile(examples::fireNetwork()))return 1;for(float level:{.5f,1.5f,2.5f}){double timings[2][5]{};volatile double checksum=0;for(int rep=0;rep<5;++rep)for(int order=0;order<2;++order){const int mode=(rep+order)%2;auto start=std::chrono::steady_clock::now();double sum=0;for(int k=0;k<8;++k)for(int y=0;y<40;++y)for(int z=-16;z<=16;++z)for(int x=-16;x<=16;++x){Sample s;float3 pos{.04f*x,.055f*y,.04f*z};bool ok=mode?f.sample(pos,1.8f+.1f*k,level,s,Field::Detail::Filtered):f.sample(pos,1.8f+.1f*k,level,s);if(!ok)return 2;sum+=s.density+s.emission.x;}checksum=sum;timings[mode][rep]=std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-start).count();}for(auto& t:timings)std::sort(t,t+5);std::printf("level=%.1f samples/run=348480 reference_ms=%.2f filtered_ms=%.2f speedup=%.3f checksum=%.3f\n",level,timings[0][2],timings[1][2],timings[0][2]/timings[1][2],double(checksum));}}

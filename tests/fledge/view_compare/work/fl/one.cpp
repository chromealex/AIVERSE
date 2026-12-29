#include <time.h>
#include "engine/fx/SpectraFunctionalVolume.h"
#include <cstdio>
#include <cstdlib>
using namespace nemi::spectra::functional;
extern "C" int n_preset(const char*,Definition*);extern "C" double n_cost(int,const Definition*,int);extern "C" int n_valid(const Definition*);
int main(int n,char**v){Definition d;n_preset("fire",&d);int w=atoi(v[1]);printf("%zu parts %zu masks %zu\n",sizeof d,d.count,d.maskCount);if(w<0){timespec a,b;clock_gettime(CLOCK_MONOTONIC,&a);int s=0;for(int i=0;i<200000;++i){s+=n_valid(&d);asm volatile("":::"memory");}clock_gettime(CLOCK_MONOTONIC,&b);printf("valid %g ns %d\n",((b.tv_sec-a.tv_sec)*1e9+b.tv_nsec-a.tv_nsec)/200000,s);}else printf("%g\n",n_cost(w,&d,atoi(v[2])));}

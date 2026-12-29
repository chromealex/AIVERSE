#include <initializer_list>
#include <cstdint>
#include <cstdio>
#include <limits>
#include "engine/spatial/HomogeneousClip.h"
using namespace nemi::spatial;uint64_t s=88172645463325252ull,h=1469598103934665603ull;
int64_t nx(){s^=s<<13;s^=s>>7;s^=s<<17;return int64_t(s>>1);}struct Q{float x,y,z,w;};
int main(){for(int i=0;i<20000;++i){float m[16],c[6];for(auto&v:m)v=float(nx()%17-8)*.25f;if(i%200==0)m[i/200%16]=std::numeric_limits<float>::infinity();
 for(int a=0;a<3;++a){c[a*2]=float(nx()%65-32)*.25f;c[a*2+1]=c[a*2]+float(nx()%17)*.25f;}
 for(auto d:{ClipDepth::MinusOneToOne,ClipDepth::ZeroToOne}){bool o=homogeneousBoxOutside([&](unsigned k){float x=c[k&1],y=c[2+(k>>1&1)],z=c[4+(k>>2&1)];auto r=[&](int j){return m[j]*x+m[j+4]*y+m[j+8]*z+m[j+12];};return Q{r(0),r(1),r(2),r(3)};},d);h=(h^uint64_t(o))*1099511628211ull;}}
 printf("%llu\n",(unsigned long long)h);}

#include "iface.h"
#include <cstdio>
std::vector<uint8_t> old_atlas();bool old_mesh(const std::string&,std::vector<float>&,std::vector<uint32_t>&);
uint32_t h;void f(const void*p,size_t n){auto b=(const uint8_t*)p;for(size_t i=0;i<n;++i)h=(h^b[i])*16777619u;}
int main(){h=2166136261u;auto a=old_atlas();f(a.data(),a.size());printf("atlas %zu %08x\n",a.size(),h);size_t t=0;for(auto n:{"cube","sphere","capsule","cylinder","plane","quad"}){std::vector<float>v;std::vector<uint32_t>i;old_mesh(n,v,i);t+=i.size();}printf("corners %zu\n",t);}

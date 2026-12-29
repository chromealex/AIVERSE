#include <vector>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
void old_run(unsigned,std::vector<uint32_t>&); void new_run(unsigned,std::vector<uint32_t>&); double old_time(int); double new_time(int);
int main(int c,char**v){ unsigned a=atoi(v[1]),b=atoi(v[2]); int bad=0; size_t words=0;
 for(unsigned s=a;s<b;++s){ std::vector<uint32_t> x,y; old_run(s,x); new_run(s,y); words+=x.size(); if(x!=y){ if(bad++<5){ size_t i=0; while(i<x.size()&&i<y.size()&&x[i]==y[i])++i; printf("seed %u: %zu %zu differ at %zu: %x %x\n",s,x.size(),y.size(),i,i<x.size()?x[i]:0,i<y.size()?y[i]:0);} } }
 printf("%u cases, %zu numbers, %d differ\n",b-a,words,bad);
 if(c>3) for(int n:{4,16,64}){ double o=old_time(n),w=new_time(n); printf("%d: %.2f -> %.2f us, %.2f\n",n,o,w,w/o);} }

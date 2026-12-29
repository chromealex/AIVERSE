#include "sim.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <cmath>
void old_side(uint64_t,int,int,Out&);void new_side(uint64_t,int,int,Out&);
int main(int c,char**v){int a=atoi(v[1]),b=atoi(v[2]),kind=atoi(v[3]);int bad=0;long n=0;double worst=0;
 if(c>5){for(int s=a;s<b;++s){double x=1e9,y=1e9;long n=0;for(int r=0;r<9;++r){Out o,w;o.keep=w.keep=false;old_side(s,kind,120,o);for(int q=0;q<(getenv("PROF")?300:1);++q)new_side(s,kind,120,w);x=std::min(x,o.seconds*1e9/o.count);y=std::min(y,w.seconds*1e9/w.count);n=o.count;}printf("%d n %ld old %.1f new %.1f  extra us per update %.2f\n",s,n,x,y,(y-x)*n/120/1000);}return 0;}if(c>4){Out o,w;o.keep=w.keep=false;for(int r=0;r<5;++r)for(int s=a;s<b;++s){old_side(s,kind,120,o);new_side(s,kind,120,w);}printf("ns per particle and step: old %.1f new %.1f (%ld %ld)\n",o.seconds*1e9/o.count,w.seconds*1e9/w.count,o.count,w.count);return 0;}
 for(int s=a;s<b;++s){Out o,w;old_side(s,kind,90,o);new_side(s,kind,90,w);n+=o.count;for(size_t i=0;i<o.rows.size();++i){auto&x=o.rows[i];auto&y=w.rows[i];if(x.size()==y.size()&&!memcmp(x.data(),y.data(),x.size()*4))continue;
   if(bad++<6){printf("seed %d step %zu sizes %zu %zu",s,i,x.size()/16,y.size()/16);int k=0;for(size_t j=0;j<std::min(x.size(),y.size())&&k<4;++j)if(memcmp(&x[j],&y[j],4)){printf(" [%zu.%zu %.9g %.9g]",j/16,j%16,x[j],y[j]);++k;}puts("");}break;}}
 printf("%d..%d kind %d: bad %d, %ld particle steps\n",a,b,kind,bad,n);}

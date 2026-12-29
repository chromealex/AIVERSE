#include "iface.h"
#include <chrono>
#include <cstdio>
#include <random>
#include <algorithm>
static std::mt19937 r;static int k(int a,int b){return a+int(r()%unsigned(b-a+1));}static float f(float a,float b){return a+(b-a)*(r()%10007)/10006.f;}
static In make(int big){In i;i.w=big?big:k(1,3)==1?k(2,9):k(10,70);i.h=big?big:k(1,3)==1?k(2,9):k(10,45);int n=i.w*i.h;i.lh=k(0,1)?1.5f:f(.3f,3);i.corners=k(0,1);i.flat=k(0,1);i.smooth=k(0,1);
 int kindp=k(0,5);auto F=[&]{static const uint8_t v[]={1,1,1,2,0,3,5,17,9,1,2,25};return v[k(0,11)];};i.flags.resize(n);int patch=k(1,8);for(int y=0;y<i.h;++y)for(int x=0;x<i.w;++x){int j=y*i.w+x;i.flags[j]=(x%patch&&k(0,9))?i.flags[j-1]:(y%patch&&k(0,9))?i.flags[j-i.w]:F();}
 i.level.resize(n);i.height.resize(n);i.dig.resize(n);i.creep.resize(n);i.vision.resize(n);i.res.resize(n);i.amt.resize(n);for(int j=0;j<n;++j){i.level[j]=(j%i.w&&k(0,7))?i.level[j-1]:k(0,3);i.height[j]=kindp?k(-6,6):0;i.dig[j]=k(0,6)==0;i.creep[j]=k(0,6)==0;i.vision[j]=k(0,3);i.res[j]=k(-1,5);i.amt[j]=int64_t(k(-2,90))*65536/k(1,3);}
 i.corner.resize((i.w+1)*(i.h+1));for(auto&c:i.corner)c=k(-20,60);if(k(0,1)){i.paint.resize(k(0,3)?n:n/2);for(auto&p:i.paint)p=k(0,2)?255:k(0,4);}
 for(int q=0;q<8;++q){i.col[q*4]=f(0,1.2f);i.col[q*4+1]=f(0,1);i.col[q*4+2]=f(0,1);i.col[q*4+3]=k(0,2)==0;i.layer[q]=k(0,3);}i.layers=k(0,4);static const int ks[]={1,2,4,8};i.k=big?4:ks[k(0,3)];i.k2=ks[k(0,3)];i.bevel=f(0,.6f);i.wobble=k(0,3)?f(0,.5f):0;i.noise=f(0,.1f);i.seed=k(0,3)?k(0,1000):0xfffffffeu;i.lod=k(0,1)?5:1;i.waterMode=k(0,2);i.offset=f(-.3f,.1f);i.flood=k(0,1)?f(0,2):0;
 int W=i.w*i.k+1,H=i.h*i.k+1;i.sub[0]=k(0,W-2);i.sub[2]=k(i.sub[0]+1,W);i.sub[1]=k(0,H-2);i.sub[3]=k(i.sub[1]+1,H);
 i.fres=k(1,4);i.fw=std::max(1,i.w/i.fres);i.fh=std::max(1,i.h/i.fres);i.fmax=k(0,1)?2147483647:k(1,300);i.ffixed=k(0,1);for(auto*v:{&i.f1,&i.f2})if(k(0,3)){v->resize(i.fw*i.fh);for(auto&x:*v)x=k(-20,i.ffixed?70000:130);}
 i.ph1=k(0,1);i.ph2=k(0,1);i.range1=f(.1f,2);i.range2=f(.1f,2);i.sw=k(0,9);i.sh=k(1,9);i.sx=f(-3,3);i.sz=f(-3,3);i.side=f(.5f,9);i.pack.resize(i.sw*i.sh);for(auto&x:i.pack)x=k(0,30)?f(0,2):NAN;i.ice=i.pack;if(k(0,1)==0)for(auto&x:i.ice)x=f(0,1);if(k(0,9)==0)i.ice.clear();i.ownMix=k(0,1);i.tex=f(0,2);return i;}
static const char*N[]={"triangles of a piece","colours and materials","fields and creep","sight","heights as a picture","lakes","surface of lakes","snow and ice","fine samples, all","fine samples, a part","other scale","file and back","fine pictures","fine triangles","what differs"};
int main(int c,char**v){long tot=0,dif=0;int per[15]={};if(c>3){for(int co=0;co<2;++co){r.seed(5);In i=make(128);i.corners=co;i.lod=co?5:1;i.waterMode=2;i.flood=0;i.smooth=0;i.ownMix=false;i.tex=2;i.layers=4;i.bevel=.35f;i.wobble=.3f;i.noise=.04f;printf("%s\n",co?"heights at the corners":"levels");
  static const int K[]={5,5,20,50,1,3,2,10,1,2,4,1,1,10,5};
  for(int o=0;o<15;++o){double m[2]={1e18,1e18};for(int q=0;q<12;++q)for(int s=0;s<2;++s){auto a=std::chrono::steady_clock::now();(s?newSide:oldSide).timed(i,o,K[o]);m[s]=std::min(m[s],std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/K[o]);}printf("%-24s %9.1f %9.1f us %.2f\n",N[o],m[0],m[1],m[1]/m[0]);}}return 0;}
 for(int s=atoi(v[1]);s<atoi(v[2]);++s){r.seed(s);In i=make(0);for(int o=0;o<15;++o){auto a=oldSide.run(i,o),b=newSide.run(i,o);++tot;if(a!=b){++dif;if(per[o]++<1){size_t p=0;while(p<a.size()&&p<b.size()&&a[p]==b[p])++p;float x=0,y=0;p&=~3;std::memcpy(&x,a.data()+std::min(p,a.size()-4),4);std::memcpy(&y,b.data()+std::min(p,b.size()-4),4);printf("seed %d %s: sizes %zu %zu at %zu: %g %g (%dx%d corners %d smooth %d)\n",s,N[o],a.size(),b.size(),p,x,y,i.w,i.h,i.corners,i.smooth);}}}}
 printf("%ld checks, %ld different:",tot,dif);for(int q:per)printf(" %d",q);puts("");}

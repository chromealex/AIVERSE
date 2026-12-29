#include "iface.h"
#include <chrono>
#include <cstdio>
#include <random>
#include <algorithm>
#include <cmath>
static std::mt19937 r;static int k(int a,int b){return a+int(r()%unsigned(b-a+1));}static float f(float a,float b){return a+(b-a)*(r()%10007)/10006.f;}
static In make(int big,int bk){In i;i.n=big?big:k(1,3)==1?k(1,4):k(4,20);i.k=big?bk:k(0,3);if(!big&&i.k==3)i.k=4;i.ek=big?0:k(0,3)?0:k(1,4);int n=i.n;i.radius=big?float(n)*1.3f:f(3,60);i.rough=f(0,.2f);i.craters=k(0,1)?f(0,1):0;i.sea=k(0,2)?f(-1,2):-1e9f;i.seed=k(0,1)?k(0,1<<30):0xfffffff5u+k(0,9);i.moon=k(0,2)==0;
 i.corners.resize(6*(n+1)*(n+1));int up=k(0,3)*30+3;for(auto&c:i.corners)c=k(-up,up);if(!big&&k(0,9)==0)i.corners.resize(i.corners.size()/2);i.corners2=i.corners;for(int q=0;q<6;++q){int x=k(0,n),y=k(0,n),x1=k(x,n),y1=k(y,n);bool on=k(0,1);i.rect[q*4]=x;i.rect[q*4+1]=y;i.rect[q*4+2]=on?x1:-1;i.rect[q*4+3]=on?y1:-1;}
 for(auto&c:i.corners2)if(k(0,3)==0)c+=k(-9,9);int e=i.ek?i.ek:1;i.detail.resize(6*(n*e+1)*(n*e+1));for(auto&c:i.detail)c=k(-600,600);int m=n*std::max(1,i.k)+1;i.own.resize(6*m*m);for(auto&c:i.own)c=k(-400,400);
 i.flags.resize(k(0,9)||big?6*n*n:3);static const uint8_t v[]={1,1,1,2,0,3,5,17,9,1,2,25};for(size_t j=0;j<i.flags.size();++j)i.flags[j]=j&&k(0,3)?i.flags[j-1]:v[k(0,11)];
 for(int q=0;q<8;++q){i.col[q*4]=f(0,1.2f);i.col[q*4+1]=f(0,1);i.col[q*4+2]=f(0,1);i.col[q*4+3]=k(0,2)==0;i.layer[q]=k(0,3);}
 i.dirs.resize(1200);for(auto&d:i.dirs)d=k(0,20)?f(-2,2):0;for(size_t j=0;j<i.dirs.size();j+=3)if(k(0,3)==0){float m=i.dirs[j];i.dirs[j+1]=k(0,1)?m:-m;if(k(0,1))i.dirs[j+2]=m;}
 for(size_t j=0;j<i.dirs.size();j+=3)if(!i.dirs[j]&&!i.dirs[j+1]&&!i.dirs[j+2])i.dirs[j]=1;
 int G=n*std::max(1,i.k);i.face=k(0,5);i.size=big?16:std::max(1,G/k(1,4));i.x0=big?16:k(0,G-1)/i.size*i.size;i.y0=big?32:k(0,G-1)/i.size*i.size;i.r=k(1,4);for(int q=0;q<3;++q)i.bn[q]=big?64:k(1,12);return i;}
static const char*N[]={"corners","fine ground","corners changed","corners changed, fine","fine heights taken","200 places","200 rays, normals","piece of triangles","picture of a face","fog of three bodies"};
int main(int c,char**v){long tot=0,dif=0;int per[10]={};if(c>3){for(int kk:{0,4}){r.seed(5);In i=make(48,kk);i.craters=.6f;printf("%s\n",kk?"4 points for a cell":"only cells");
  static const int K[]={1,1,20,1,1,20,2,50,1,5};
  for(int o=0;o<10;++o){if(!kk&&(o==1||o==3||o==4||o==8))continue;double m[2]={1e18,1e18};for(int q=0;q<8;++q)for(int s=0;s<2;++s){auto a=std::chrono::steady_clock::now();(s?newSide:oldSide).timed(i,o,K[o]);m[s]=std::min(m[s],std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/K[o]);}printf("%-24s %9.1f %9.1f us %.2f\n",N[o],m[0],m[1],m[1]/m[0]);}}return 0;}
 for(int s=atoi(v[1]);s<atoi(v[2]);++s){r.seed(s);In i=make(0,0);for(int o=0;o<10;++o){if(o==8&&!i.k)continue;auto a=oldSide.run(i,o),b=newSide.run(i,o);++tot;if(a!=b){++dif;if(per[o]++<1){size_t p=0;while(p<a.size()&&p<b.size()&&a[p]==b[p])++p;float x=0,y=0;p&=~3;std::memcpy(&x,a.data()+std::min(p,a.size()-4),4);std::memcpy(&y,b.data()+std::min(p,b.size()-4),4);printf("seed %d %s: sizes %zu %zu at %zu: %.9g %.9g (n %d k %d made %d craters %g)\n",s,N[o],a.size(),b.size(),p,x,y,i.n,i.k,i.ek,i.craters);}}}}
 printf("%ld checks, %ld different:",tot,dif);for(int q:per)printf(" %d",q);puts("");}

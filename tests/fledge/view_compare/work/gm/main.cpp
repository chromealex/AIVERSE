#include "iface.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
static const char*N[]={"land","round land","rock","marks to dig","roads","concrete","paths","digging","seen","land changes","in view","pictures","new map","land, planet","rock, planet","marks, planet","roads, planet","paths, planet","seen, planet",""};
static int kind(const Out&a,const Out&b,double&worst,std::string&why){char t[300];if(a.raw!=b.raw){size_t p=0;while(p<a.raw.size()&&p<b.raw.size()&&a.raw[p]==b.raw[p])++p;snprintf(t,300,"raw %zu %zu at %zu",a.raw.size(),b.raw.size(),p);why=t;return 2;}
 if(a.v.size()!=b.v.size()){why="meshes "+std::to_string(a.v.size())+" "+std::to_string(b.v.size());return 2;}int r=0;for(size_t m=0;m<a.v.size();++m){auto&x=a.v[m],&y=b.v[m];if(x.size()!=y.size()||a.i[m].size()!=b.i[m].size()){snprintf(t,300,"mesh %zu: points %zu %zu corners %zu %zu",m,x.size()/6,y.size()/6,a.i[m].size(),b.i[m].size());why=t;return 2;}
  for(size_t i=0;i<x.size();++i)if(x[i]!=y[i]){r=std::max(r,1);double e=std::fabs(double(x[i])-y[i]);worst=std::max(worst,e);if(e>(i%6<3?2e-4:2e-3)||!(e==e)){snprintf(t,300,"mesh %zu point %zu.%zu: %.9g %.9g",m,i/6,i%6,x[i],y[i]);why=t;return 2;}}
  for(size_t i=0;i<a.c[m].size();++i)if(a.c[m][i]!=b.c[m][i]){r=1;for(int s=0;s<32;s+=8)if(std::abs(int(a.c[m][i]>>s&255)-int(b.c[m][i]>>s&255))>1){snprintf(t,300,"mesh %zu point %zu: colour %08x %08x",m,i,a.c[m][i],b.c[m][i]);why=t;return 2;}}
  if(a.i[m]!=b.i[m]){size_t p=0;while(a.i[m][p]==b.i[m][p])++p;snprintf(t,300,"mesh %zu corner %zu: %u %u",m,p,a.i[m][p],b.i[m][p]);why=t;return 2;}}return r;}
int main(int c,char**v){if(c>3){for(int o=0;o<19;++o){double m[2]={1e18,1e18};int reps=o==11?3:o==12||o==7||o==10?100:o==1?6:40;if(o==17||o==6)reps=60;for(int q=0;q<7;++q)for(int s=0;s<2;++s)m[s]=std::min(m[s],(s?newSide:oldSide).timed(o,reps));printf("%-16s %9.2f %9.2f us %.2f\n",N[o],m[0],m[1],m[1]/m[0]);}return 0;}
 long tot=0;int n[3][20]={};double w[20]={};for(int s=atoi(v[1]);s<atoi(v[2]);++s)for(int o=0;o<19;++o){std::string why;int q=kind(oldSide.run(s,o),newSide.run(s,o),w[o],why);++tot;if(q==2&&n[2][o]<2)printf("seed %d %s: %s\n",s,N[o],why.c_str());++n[q][o];}
 for(int o=0;o<19;++o)printf("%-16s same %d, last digits %d (%.2g), different %d\n",N[o],n[0][o],n[1][o],w[o],n[2][o]);printf("%ld checks\n",tot);}

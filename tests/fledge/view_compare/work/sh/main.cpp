#include "iface.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
static const char*N[]={"banks","under water","under cliffs","shores","triangles","pictures","one height"};
static int kind(const Out&a,const Out&b,double&worst,std::string&why){char t[300];if(a.raw!=b.raw){size_t p=0,n=0;while(p<a.raw.size()&&p<b.raw.size()&&a.raw[p]==b.raw[p])++p;for(size_t i=0;i<std::min(a.raw.size(),b.raw.size());++i)n+=a.raw[i]!=b.raw[i];snprintf(t,300,"raw %zu %zu at %zu, %zu of them: %.40s | %.40s",a.raw.size(),b.raw.size(),p,n,a.raw.size()<9000||a.raw[0]=='s'?a.raw.c_str()+p:"",b.raw.size()<9000||b.raw[0]=='s'?b.raw.c_str()+p:"");why=t;return 2;}
 if(a.f.size()!=b.f.size()||a.i.size()!=b.i.size()){snprintf(t,300,"sizes %zu %zu, %zu %zu",a.f.size(),b.f.size(),a.i.size(),b.i.size());why=t;return 2;}int r=0;
 for(size_t i=0;i<a.f.size();++i)if(a.f[i]!=b.f[i]){r=1;double e=std::fabs(double(a.f[i])-b.f[i]);worst=std::max(worst,e);size_t m=0;for(auto x:a.marks)if(x<=i)m=x;if(e>1.01||(e>2e-3&&!(a.marks.size()&&(i-m)%16>=12))){snprintf(t,300,"number %zu.%zu: %.9g %.9g",(i-m)/16,(i-m)%16,a.f[i],b.f[i]);why=t;return 2;}}
 for(size_t i=0;i<a.i.size();++i)if(a.i[i]!=b.i[i]){snprintf(t,300,"index %zu: %u %u",i,a.i[i],b.i[i]);why=t;return 2;}return r;}
int main(int c,char**v){if(c>3){for(int o=0;o<7;++o){double m[2]={1e18,1e18};int reps=o==6?20000:o==4||o==5?4:o==0?60:20;for(int q=0;q<7;++q)for(int s=0;s<2;++s)m[s]=std::min(m[s],(s?newSide:oldSide).timed(o,reps));printf("%-14s %10.3f %10.3f us %.2f\n",N[o],m[0],m[1],m[1]/m[0]);}return 0;}
 int n[3][8]={};double w[8]={};long tot=0;for(int s=atoi(v[1]);s<atoi(v[2]);++s)for(int o=0;o<7;++o){std::string why;int q=kind(oldSide.run(s,o),newSide.run(s,o),w[o],why);++tot;if(q==2&&n[2][o]<3)printf("seed %d %s: %s\n",s,N[o],why.c_str());++n[q][o];}
 for(int o=0;o<7;++o)printf("%-14s same %d, last digits %d (%.2g), different %d\n",N[o],n[0][o],n[1][o],w[o],n[2][o]);printf("%ld checks\n",tot);}

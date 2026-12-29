#include "iface.h"
#include <random>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <chrono>
static std::mt19937 r;static float u(float a,float b){return std::uniform_real_distribution<float>(a,b)(r);}static int k(int a,int b){return std::uniform_int_distribution<int>(a,b)(r);}
static long checks=0,bad=0;static void eq(bool ok,const char*w){++checks;if(!ok&&bad++<20)printf("differs: %s\n",w);}
static std::string pick(std::vector<std::string> v){return v[k(0,int(v.size())-1)];}
static std::string num(){char b[40];switch(k(0,4)){case 0:return std::to_string(k(-3,300));case 1:snprintf(b,40,"%.4f",u(-2,2));return b;case 2:snprintf(b,40,"%.6g",u(0,1)+0.001);if(strchr(b,'e'))return "0.5";return b;case 3:snprintf(b,40,"%.3f",u(-2000,2000));return b;default:return pick({"0","1","0.5","0.12"});}}
static std::string any(){return k(0,8)?num():pick({"true","false","null","\"x\"","[]","{}","[1,2,3]"});}
static std::string col(){return k(0,8)?"["+any()+","+any()+","+any()+(k(0,3)?"":",4")+"]":pick({"[1,2]","{\"a\":1,\"b\":2,\"c\":3}","null","5","\"red\""});}
static std::string obj(std::vector<std::pair<std::string,std::string>> v){std::shuffle(v.begin(),v.end(),r);std::string s="{";int n=0;for(auto&[a,b]:v)if(k(0,2)==0){if(n++)s+=",";s+="\""+a+"\":"+b;}return s+"}";}
static std::string conf(){if(k(0,15)==0)return pick({"null","[]","3","{}"});auto st=[&](std::vector<std::string> v){return k(0,9)?"\""+pick(v)+"\"":any();};
 std::string vol=k(0,5)?obj({{"enabled",k(0,2)?"true":any()},{"style",st({"shroud","clouds","x"})},{"edge",any()},{"height",any()},{"density",any()},{"explored",any()},{"scale",any()},{"coverage",any()},{"softness",any()},{"selfShadow",any()},{"ambient",any()},{"color",col()},{"wind",k(0,5)?"["+any()+","+any()+"]":any()}}):pick({"true","false","null","3"});
 return obj({{"preset",st({"classic","memory","clouds","paper","tactical","pixel","","none"})},{"show",any()},{"mode",st({"none","off","on"})},{"color",col()},{"unexplored",any()},{"explored",any()},{"style",st({"smooth","cells","grid","pattern","q"})},{"softness",k(0,5)?std::to_string(k(-3,9)):any()},{"fade",any()},{"noise",any()},{"height",any()},{"pattern",st({"flat","clouds","paper","tactical","pixel","z"})},{"patternScale",any()},{"color2",col()},{"patternContrast",any()},{"exploredColor",col()},{"edge",k(0,2)?obj({{"color",col()},{"strength",any()},{"width",any()}}):any()},{"memoryGrade",k(0,5)?obj({{"desaturate",any()},{"darken",any()},{"scanlines",any()},{"tint",col()}}):any()},{"volume",vol},{"memoryLook",k(0,5)?obj({{"tint",col()},{"opacity",any()},{"desaturate",any()}}):any()},{"grid",k(0,2)?obj({{"show",st({"all","always","none","fog"})},{"alpha",any()},{"color",col()}}):any()}});}
static bool same(const std::vector<float>&a,const std::vector<float>&b){return a.size()==b.size()&&!memcmp(a.data(),b.data(),a.size()*4);}
static void one(int s){r.seed(s);for(int i=0;i<5;++i){std::string a=conf(),b=conf(),p,q;double t=k(0,3)?u(0,50000):u(0,10);bool low=k(0,1);auto x=oldSide.look(a,b,t,low,p),y=newSide.look(a,b,t,low,q);bool ok=same(x,y)&&p==q;eq(ok,"look");if(!ok&&bad<6){printf("%s\n%s\n%s %s\n",a.c_str(),b.c_str(),p.c_str(),q.c_str());for(size_t j=0;j<x.size();++j)if(memcmp(&x[j],&y[j],4))printf(" %zu %.9g %.9g\n",j,x[j],y[j]);}}
 for(auto n:{"classic","memory","clouds","paper","tactical","pixel","","none"})eq(same(oldSide.preset(n),newSide.preset(n)),"preset");
 int w=k(1,70),h=k(1,70);B seen(w*h),t1(w*h),c1(w*h),f1(w*h);auto t2=t1,c2=c1,f2=f1;int st=1;int soft=k(0,6);float fade=k(0,5)?u(0.01f,3):0;for(int i=0;i<12;++i){if(k(0,2)==0)for(int j=0;j<k(1,300);++j)seen[k(0,w*h-1)]=uint8_t(k(0,3));eq(oldSide.same(seen,t1)==newSide.same(seen,t2),"same");float dt=i==0?1e6f*(fade>1?1:0.001f):u(0,.2f);int a=oldSide.step(seen,t1,c1,f1,dt,fade,w,h,soft,st),b=newSide.step(seen,t2,c2,f2,dt,fade,w,h,soft,st);eq(a==b&&t1==t2&&c1==c2&&f1==f2,"step");st=a&2;}
 int W=k(0,20)?k(1,60):k(200,1100),H=k(0,20)?k(1,60):k(200,1100);float A=u(0,5);auto hf=[&](float x,float z){return A*sinf(x*.7f)+cosf(z*1.3f);};std::vector<float> v1,v2;std::vector<uint32_t> i1,i2;oldSide.mesh(W,H,hf,1.3f,v1,i1);newSide.mesh(W,H,hf,1.3f,v2,i2);eq(same(v1,v2)&&i1==i2,"sheet");}
template<class F>static double best(F f,int n){double m=1e18;for(int i=0;i<30;++i){auto t=std::chrono::steady_clock::now();for(int j=0;j<n;++j)f();m=std::min(m,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t).count()/n);}return m;}
int main(int c,char**v){if(c>3){auto row=[&](const char*n,int k,auto fn){double a=best([&]{fn(oldSide);},k),d=best([&]{fn(newSide);},k);printf("%-14s %9.2f %9.2f us %.2f\n",n,a,d,d/a);};
 int w=256,h=256;B seen(w*h),t(w*h),cu(w*h),f(w*h);r.seed(3);for(auto&x:seen)x=k(0,2);
 newSide.step(seen,t,cu,f,0,1,w,h,2,1);row("unchanged",20,[&](const TSide&s){volatile bool z=s.same(seen,t);(void)z;});
 row("fade+blur",2,[&](const TSide&s){B a=t,b(w*h),g=f;s.step(seen,a,b,g,.016f,.3f,w,h,2,2);});
 row("fade alone",4,[&](const TSide&s){B a=t,b(w*h),g=f;s.step(seen,a,b,g,.016f,.3f,w,h,0,2);});
 std::function<float(float,float)> hf=[&](float x,float z){int i=int(x),j=int(z);return float(cu[size_t(j)*w+i])*.01f;};row("sheet",1,[&](const TSide&s){std::vector<float>p;std::vector<uint32_t>i;s.mesh(w,h,hf,1.3f,p,i);});
 std::string A="{\"preset\":\"clouds\",\"fade\":0.2,\"volume\":{\"style\":\"shroud\"}}",Q="{\"grid\":true}",n;row("read a look",10,[&](const TSide&s){s.look(A,Q,1,false,n);});return 0;}
 for(int i=atoi(v[1]);i<atoi(v[2]);++i)one(i);printf("%ld checks, %ld different\n",checks,bad);return bad!=0;}

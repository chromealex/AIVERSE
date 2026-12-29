#include "iface.h"
#include <random>
#include <cstdio>
#include <cstring>
#include <chrono>
#include <cstdlib>
#include <cmath>
#include <algorithm>
Side oldSideDummy;
static std::mt19937 r;static float u(float a,float b){return std::uniform_real_distribution<float>(a,b)(r);}static int k(int a,int b){return std::uniform_int_distribution<int>(a,b)(r);}
static long checks=0,bad=0;static void eq(bool ok,const char* w){++checks;if(!ok&&bad++<20)printf("differs: %s\n",w);}
static bool same(const Vol&a,const Vol&b){return !std::memcmp(a.o,b.o,16)&&a.n==b.n&&a.s.size()==b.s.size()&&(a.s.empty()||!std::memcmp(a.s.data(),b.s.data(),a.s.size()*4));}
static Vol vol(int n){Vol v;for(float&x:v.o)x=u(-9,9);v.spacing=u(.01f,2);v.n=uint32_t(n);v.s.resize(size_t(n)*n*n);int kind=k(0,3);for(float&x:v.s)x=kind==0?u(-3,3):kind==1?float(k(-9,9))*.125f:kind==2?u(-1e5f,1e5f):u(-1e-6f,1e-6f);return v;}
static Cl cloud(int n,int f,float fill){Cl c{uint32_t(n),uint32_t(f),std::vector<uint8_t>(size_t(n)*n*n*f)};for(size_t i=0;i<c.d.size();++i)c.d[i]=0;int blobs=int(fill*8)+1;for(int b=0;b<blobs;++b){int F=k(0,f-1),x=k(0,n-1),y=k(0,n-1),z=k(0,n-1),R=k(0,std::max(1,int(n*fill)));for(int Z=std::max(0,z-R);Z<=std::min(n-1,z+R);++Z)for(int Y=std::max(0,y-R);Y<=std::min(n-1,y+R);++Y)for(int X=std::max(0,x-R);X<=std::min(n-1,x+R);++X)c.d[((size_t(F)*n+Z)*n+Y)*n+X]=uint8_t(k(0,255));}return c;}
static void one(int seed){r.seed(seed);
 Vol v=vol(k(0,30)==0?k(33,60):k(3,14));
 if(k(0,3)==0){static const float odd[]={NAN,INFINITY,-INFINITY,100000.f,100000.01f,-100000.f,-0.f,1e6f,1000,.01f,.0099f,0,1000.1f};float x=odd[k(0,12)];int w=k(0,5);if(w<3)v.o[w]=x;else if(w==3)v.spacing=x;else v.s[k(0,int(v.s.size())-1)]=x;}
 if(k(0,20)==0)v.n=k(0,1)?0:uint32_t(k(-3,200));if(k(0,20)==0)v.s.pop_back();if(k(0,20)==0)v.s.clear();
 bool a=oldSide.valid(v),b=newSide.valid(v);eq(a==b,"valid");
 for(int i=0;i<10;++i){float p[3],x[4],y[4];for(int c=0;c<3;++c)p[c]=v.o[c]+(k(0,5)==0?float(k(0,int(v.n&15)))*v.spacing:u(-.2f,1.2f)*v.spacing*float(v.n&127));if(k(0,30)==0)p[0]=NAN;bool f=oldSide.sample(v,p,x),g=newSide.sample(v,p,y);eq(f==g&&!std::memcmp(x,y,16),"sample");}
 float c[4]={v.o[0]+u(-1,1),v.o[1]+u(-1,1),v.o[2]+u(-1,1),u(.05f,.6f)};std::vector<uint8_t> w1,w2;oldSide.walls(v,c,9,w1);newSide.walls(v,c,9,w2);eq(w1==w2,"walls");
 std::string x="keep",y="keep";a=oldSide.enc(v,x);b=newSide.enc(v,y);eq(a==b&&x==y,"write");
 if(!a){Vol g=vol(k(3,34));oldSide.enc(g,x);}
 eq(oldSide.json(v)==newSide.json(v),"json");
 for(int i=0;i<6;++i){std::string z=x;if(i==1)z.resize(k(0,int(z.size())));else if(i>1){int at=k(0,3)?k(0,35):k(0,int(z.size())-1);z[at]=char(k(0,3)?z[at]^(1<<k(0,7)):k(0,255));if(i>3&&z.size()>8){/*seal again*/extern uint32_t seal(const char*,size_t);uint32_t s=seal(z.data(),z.size()-4);std::memcpy(&z[z.size()-4],&s,4);}}
  Vol p{{1,2,3},4,5,{6}},q=p;std::string e1="x",e2="x";a=oldSide.dec(z,p,e1);b=newSide.dec(z,q,e2);eq(a==b&&same(p,q)&&e1==e2,"read");if(e1!=e2&&bad<20)printf("%s | %s\n",e1.c_str(),e2.c_str());}
 Cl d=cloud(k(4,24),k(1,5),u(0,.5f));if(k(0,20)==0)d.n=k(0,70);if(k(0,20)==0)d.f=k(0,40);if(k(0,20)==0&&!d.d.empty())d.d.pop_back();
 std::vector<uint32_t> s1,s2;std::vector<uint8_t> m1,m2,a1,a2;a=oldSide.bricks(d,s1,m1,a1);b=newSide.bricks(d,s2,m2,a2);eq(a==b&&s1==s2&&m1==m2&&a1==a2,"bricks");
 x=y="keep";a=oldSide.cenc(d,x);b=newSide.cenc(d,y);eq(a==b&&x==y,"cloud write");if(!a){oldSide.cenc(cloud(6,2,.3f),x);}
 for(int i=0;i<6;++i){std::string z=x;if(i==1)z.resize(k(0,int(z.size())));else if(i>1){int at=k(0,3)?k(0,20):k(0,int(z.size())-1);z[at]=char(k(0,3)?z[at]^(1<<k(0,7)):k(0,255));if(i>3&&z.size()>8){extern uint32_t seal(const char*,size_t);uint32_t s=seal(z.data(),z.size()-4);std::memcpy(&z[z.size()-4],&s,4);}}
  Cl p{1,2,{3}},q=p;std::string e1="x",e2="x";a=oldSide.cdec(z,p,e1);b=newSide.cdec(z,q,e2);eq(a==b&&p.n==q.n&&p.f==q.f&&p.d==q.d&&e1==e2,"cloud read");}
}
namespace nemi::data{uint32_t crc32(const uint8_t*,size_t);}
uint32_t seal(const char* p,size_t n){return nemi::data::crc32(reinterpret_cast<const uint8_t*>(p),n);}
template<class F>static double best(F f,int n){double m=1e18;for(int i=0;i<25;++i){auto t=std::chrono::steady_clock::now();for(int j=0;j<n;++j)f();m=std::min(m,std::chrono::duration<double,std::nano>(std::chrono::steady_clock::now()-t).count()/n);}return m;}
int main(int c,char**v){if(c>3){r.seed(5);Vol g=vol(64),small=vol(16);while(true){bool o=true;for(float&x:g.s)x=u(-3,3);for(float&x:small.s)x=u(-3,3);if(o)break;}Cl d=cloud(64,4,.12f);std::string f,cf;oldSide.enc(g,f);oldSide.cenc(d,cf);
 auto row=[&](const char* w,auto fn,int n){double a=best([&]{fn(oldSide);},n),b=best([&]{fn(newSide);},n);a=std::min(a,best([&]{fn(oldSide);},n));printf("%-16s %12.1f %12.1f ns %.2f\n",w,a,b,b/a);};
 float p[3]={small.o[0]+small.spacing*3.3f,small.o[1]+small.spacing*4.1f,small.o[2]+small.spacing*2.2f},o4[4];(void)p;(void)o4;
 row("valid+copy 64",[&](const Side&s){volatile bool z=s.valid(g);(void)z;},5);row("copy only",[&](const Side&s){Vol z=g;volatile float q=z.s[5];(void)q;},5);
 std::vector<uint8_t> t;float cc[4]={g.o[0],g.o[1],g.o[2],g.spacing};row("walls 64",[&](const Side&s){s.walls(g,cc,64,t);},1);
 row("write 64",[&](const Side&s){std::string b;s.enc(g,b);},1);row("read 64",[&](const Side&s){Vol b;std::string e;s.dec(f,b,e);},1);
 row("json 16",[&](const Side&s){s.json(small);},1);
 row("cloud write",[&](const Side&s){std::string b;s.cenc(d,b);},1);row("cloud read",[&](const Side&s){Cl b;std::string e;s.cdec(cf,b,e);},1);
 std::vector<uint32_t> s1;std::vector<uint8_t> m1,a1;row("bricks",[&](const Side&s){volatile bool z=s.bricks(d,s1,m1,a1);(void)z;},1);printf("%u bricks\n",s1[4]);return 0;}
 for(int i=atoi(v[1]);i<atoi(v[2]);++i)one(i);printf("%ld checks, %ld different\n",checks,bad);return bad!=0;}

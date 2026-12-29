#include "iface.h"
#include <random>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <chrono>
namespace nemi::data{uint32_t crc32(const uint8_t*,size_t);}
static std::mt19937 r;static float u(float a,float b){return std::uniform_real_distribution<float>(a,b)(r);}static int k(int a,int b){return std::uniform_int_distribution<int>(a,b)(r);}
static long checks=0,bad=0;static int seedNow;static void eq(bool ok,const char*w){++checks;if(!ok&&bad++<20)printf("%d differs: %s\n",seedNow,w);}
static C make(int n){C c;c.slots.resize(n*32);for(auto&x:c.slots)x=u(-5,5);c.lives.resize(n);c.tokens.resize(n);c.frame=(uint64_t(r())<<32)|r();c.seed=r();c.ord=r();c.seeded=k(0,1);c.owned=k(0,1);c.host=c.complete=true;for(float&x:c.birth)x=u(-2,2);
 for(int i=0;i<n;++i){bool alive=k(0,2);float*s=&c.slots[i*32];if(alive){s[3]=u(0,2);s[7]=s[3]+u(.01f,3);s[12]=u(0,2);c.lives[i]=s[7]-s[3];c.tokens[i]=r();c.alive.push_back(i);}else{s[3]=-1;c.lives[i]=k(0,1)?0:-1;c.tokens[i]=0;c.free.push_back(i);}}
 std::shuffle(c.free.begin(),c.free.end(),r);if(!c.owned)c.alive.clear();return c;}
static void spoil(C&c){static const float odd[]={NAN,INFINITY,-INFINITY,-1,0,-0.f,1e30f};switch(k(0,11)){case 0:c.slots[k(0,int(c.slots.size())-1)]=odd[k(0,6)];break;case 1:c.lives[k(0,int(c.lives.size())-1)]=odd[k(0,6)];break;case 2:c.birth[k(0,7)]=odd[k(0,6)];break;case 3:if(!c.free.empty())c.free[0]=k(0,int(c.lives.size())+1);break;case 4:if(!c.alive.empty())c.alive[0]=k(-1,int(c.lives.size()));break;case 5:c.tokens[k(0,int(c.tokens.size())-1)]=uint64_t(k(0,1))<<40;break;case 6:c.lives.pop_back();break;case 7:c.tokens.push_back(1);break;case 8:c.owned=!c.owned;break;case 9:c.complete=false;break;case 10:c.host=false;break;case 11:if(!c.free.empty())c.free.pop_back();}}
static bool same(const C&a,const C&b){auto m=[](auto&x,auto&y){return x.size()==y.size()&&(x.empty()||!memcmp(x.data(),y.data(),x.size()*sizeof(x[0])));};return m(a.slots,b.slots)&&m(a.lives,b.lives)&&a.frame==b.frame&&a.seed==b.seed&&a.ord==b.ord&&a.seeded==b.seeded&&a.free==b.free&&a.alive==b.alive&&a.tokens==b.tokens&&!memcmp(a.birth,b.birth,32)&&a.host==b.host&&a.complete==b.complete&&a.owned==b.owned;}
static B change(const B&x,int head,int crcAt,int from){B z=x;int w=k(0,5);if(w==0||z.empty())return z;if(w==1){z.resize(k(0,int(z.size())));return z;}if(w==2){z.push_back(3);return z;}int at=k(0,2)?k(0,std::min(head,int(z.size()))-1):k(0,int(z.size())-1);z[at]=uint8_t(k(0,2)?z[at]^(1<<k(0,7)):k(0,255));if(w>3&&int(z.size())>head){uint32_t s;if(from==0)memset(&z[crcAt],0,4);s=nemi::data::crc32(z.data()+from,z.size()-from);memcpy(&z[crcAt],&s,4);}return z;}
// numbers of a report may be written shorter: compared by value
static bool sameText(const std::string&a,const std::string&b){const char*x=a.c_str(),*y=b.c_str();while(*x&&*y){auto num=[](char c){return isdigit((unsigned char)c)||c=='-';};char*e,*f;double p=strtod(x,&e),q=strtod(y,&f);if(num(*x)&&num(*y)&&e!=x&&f!=y){if(float(p)!=float(q))return false;x=e;y=f;}else if(*x++!=*y++)return false;}return *x==*y;}
static void one(int s){seedNow=s;r.seed(s);C c=make(k(0,40)==0?k(1000,4096):k(1,12));if(k(0,2)==0)spoil(c);if(k(0,60)==0)c=C{};
 eq(oldSide.owned(c)==newSide.owned(c),"owned");
 B x{1},y{1};size_t most=k(0,5)?1u<<20:size_t(k(0,2000));uint64_t rev=(uint64_t(r())<<32)|r();bool a=oldSide.enc(c,rev,most,x),b=newSide.enc(c,rev,most,y);eq(a==b&&x==y,"write faults");
 if(a)for(int i=0;i<6;++i){B z=change(x,48,40,48);eq(oldSide.val(z)==newSide.val(z),"validate");uint32_t p[3],q[3];a=oldSide.rng(z,p);b=newSide.rng(z,q);eq(a==b&&!memcmp(p,q,12),"rng");std::vector<double> m,n;std::string j[3],l[3];B o{2},t{2};int f=k(0,20)?k(0,9):k(170,185);a=oldSide.insp(z,m,j,o,f);b=newSide.insp(z,n,l,t,f);eq(m==n,"inspect");eq(j[0]==l[0]&&j[1]==l[1],"report");eq(sameText(j[2],l[2]),"report box");eq(a==b&&o==t,"bundle");}
 std::string id(k(0,10)?k(1,40):k(0,4100),'a');for(char&h:id)h=char(k(0,255));
 x=y={1};a=oldSide.renc(c,id,x);b=newSide.renc(c,id,y);eq(a==b&&x==y,"write back");
 if(a)for(int i=0;i<6;++i){B z=change(x,32,24,32);std::string other=id;if(k(0,9)==0)other[0]^=1;C p{},q{};a=oldSide.rdec(z,other,p);b=newSide.rdec(z,other,q);eq(a==b&&same(p,q),"read back");}
 B pay(k(0,30)?k(1,60):0);for(auto&h:pay)h=k(0,255);uint32_t tick=k(0,8)?k(0,3600):uint32_t(k(-3,3700)),bu=r();x=y={1};a=oldSide.tenc(pay,tick,bu,x);b=newSide.tenc(pay,tick,bu,y);eq(a==b&&x==y,"write moment");
 if(a)for(int i=0;i<6;++i){B z=change(x,24,20,0);uint32_t t1=5,t2=5,b1=5,b2=5;B p{1},q{1};a=oldSide.tdec(z,t1,b1,p);b=newSide.tdec(z,t2,b2,q);eq(a==b&&t1==t2&&b1==b2&&p==q,"read moment");}
}
template<class F>static double best(F f){double m=1e18;for(int i=0;i<60;++i){auto t=std::chrono::steady_clock::now();f();m=std::min(m,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t).count());}return m;}
int main(int c,char**v){if(c>3){r.seed(4);C g=make(4096);g.owned=false;g.alive.clear();C w;do{w=make(4096);}while(!w.owned);B f,b,t;oldSide.enc(g,1,1u<<20,f);oldSide.renc(w,"abc",b);
 auto row=[&](const char*n,auto fn){double a=best([&]{fn(oldSide);}),d=best([&]{fn(newSide);});printf("%-14s %9.1f %9.1f us %.2f\n",n,a,d,d/a);};
 row("owned",[&](const Side&s){volatile bool z=s.owned(w);(void)z;});row("write faults",[&](const Side&s){B o;s.enc(g,1,1u<<20,o);});row("inspect+text",[&](const Side&s){std::vector<double>n;std::string j[3];B z;s.insp(f,n,j,z,60);});row("write back",[&](const Side&s){B o;s.renc(w,"abc",o);});row("read back",[&](const Side&s){C o;s.rdec(b,"abc",o);});row("write moment",[&](const Side&s){B o;s.tenc(b,3,4,o);});oldSide.tenc(b,3,4,t);row("read moment",[&](const Side&s){B o;uint32_t p,q;s.tdec(t,p,q,o);});return 0;}
 for(int i=atoi(v[1]);i<atoi(v[2]);++i)one(i);printf("%ld checks, %ld different\n",checks,bad);return bad!=0;}

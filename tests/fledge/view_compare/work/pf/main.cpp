#include "engine/view/fledge/PaintField.h"
#include "engine/core/HashPrimitives.h"
#include <random>
#include <cmath>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace nemi;
#include "old.inc"
using B=std::vector<uint8_t>;
struct O { static void cells(const B&n,const B&p,int cw,int ch,int d,B& o){int tw=cw*d,th=ch*d;for(int y=0;y<th;++y)for(int x=0;x<tw;++x){const uint8_t c=n[size_t(y/d)*cw+size_t(x/d)];const size_t i=size_t(y)*tw+x;for(int k=0;k<3;++k)o[i*4+k]=p[size_t(c)*4+k];o[i*4+3]=c;}}
 static B sea(const B& b,int id){B s(b.size()/4);for(size_t i=0;i<s.size();++i)s[i]=b[i*4+3]==id;return s;}
 static uint64_t key(const B& s){uint64_t k=kFnv64Offset;for(auto v:s)k=fnvMix64(k,v);return k;}
 static bool known(B& m,const B& t,const B* v){bool c=false;for(size_t i=0;i<m.size();++i)if(!v||(i<v->size()&&(*v)[i]==2)){uint8_t o=i<t.size()?t[i]:0;if(o!=m[i]){m[i]=o;c=true;}}return c;}
 static void field(const B& memory_,int w_,int h_,int owner,bool fresh,std::vector<float>& target,std::vector<float>& value,float dt,B& bytes,int*r){int x0=w_,y0=h_,x1=-1,y1=-1;
   for(int y=0;y<h_;++y)for(int x=0;x<w_;++x){int i=y*w_+x; if(fresh){float sum=0;for(int dy=-1;dy<=1;++dy)for(int dx=-1;dx<=1;++dx){int xx=x+dx,yy=y+dy;if(xx>=0&&yy>=0&&xx<w_&&yy<h_&&memory_[yy*w_+xx]==owner)sum+=float((dx==0?2:1)*(dy==0?2:1))/16;}target[i]=0.5f*sum+0.5f*(memory_[i]==owner?1.f:0.f);}
    float& v=value[i];v+=std::clamp(target[i]-v,-dt*5,dt*5);uint8_t a=uint8_t(std::clamp(v*255,0.f,255.f)+0.5f);if(a!=bytes[size_t(i)*4+3]){bytes[size_t(i)*4+3]=a;x0=std::min(x0,x);y0=std::min(y0,y);x1=std::max(x1,x);y1=std::max(y1,y);}} r[0]=x0;r[1]=y0;r[2]=x1;r[3]=y1;}
 static uint64_t ground(const B& f,const B* v){uint64_t k=kFnv64Offset;for(size_t i=0;i<f.size();++i)k=fnvMix64(k,uint64_t(f[i])|(uint64_t(!v||(i<v->size()&&(*v)[i]>0))<<8));return k;} };
int main(int c,char**v){int bad=0;int N=atoi(v[1]);for(int s=0;s<N;++s){std::mt19937 g(s);auto R=[&](int n){return int(g()%unsigned(n));};int w=1+R(20),h=1+R(20),d=1+R(4),ids=1+R(5);B n(w*h),p(1024);for(auto&x:n)x=R(ids);for(auto&x:p)x=R(256);B a(w*h*d*d*4),b=a;O::cells(n,p,w,h,d,a);fledge::paintCells(n,p,w,h,d,b);bool ok=a==b;int sea=R(ids+1);B so=O::sea(a,sea);ok&=O::key(so)==fledge::paintShoreMark(b,sea);B x,y(a.size());coastDistance(so,w*d,h*d,x);fledge::paintShore(b,sea,w*d,h*d,y);ok&=x==y;
  B m1(w*h),m2=m1,t(R(6)?w*h:R(w*h)),sg(R(6)?w*h:R(w*h)),b1(w*h*4),b2=b1;std::vector<float> t1(w*h),t2=t1,v1=t1,v2=t1;for(int k=0;k<8;++k){for(auto&q:t)if(R(4)==0)q=R(3);for(auto&q:sg)q=R(3);const B* sight=R(2)?&sg:nullptr;bool q1=O::known(m1,t,sight),q2=fledge::paintKnown(m2,t,sight);ok&=q1==q2&&m1==m2;bool fresh=q1||k==0;float dt=R(100)/1000.f;int r[4];int own=1+R(2);O::field(m1,w,h,own,fresh,t1,v1,dt,b1,r);if(fresh)fledge::paintLand(m2,w,h,own,t2);auto z=fledge::paintFade(v2,t2,dt*5,w,h,b2);ok&=t1==t2&&v1==v2&&b1==b2&&z.x0==r[0]&&z.y0==r[1]&&z.x1==r[2]&&z.y1==r[3];ok&=O::ground(t,sight)==fledge::paintGroundMark(t,sight);}
  if(!ok&&bad++<5)printf("seed %d differs\n",s);}printf("%d cases, %d differ\n",N,bad);
 if(c>2){int w=256,h=256;B n(w*h),p(1024,7),a(w*h*4),s,x,m(w*h),t(w*h);for(int i=0;i<w*h;++i){n[i]=(i/7+i/w/9)%5;t[i]=n[i]%3;}auto T=[&](const char* nm,auto o,auto f){double q[2]={1e9,1e9};for(int k=0;k<15;++k)for(int z=0;z<2;++z){auto A=std::chrono::steady_clock::now();z?f():o();q[z]=std::min(q[z],std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-A).count());}printf("%s %.0f -> %.0f us, %.2f\n",nm,q[0],q[1],q[1]/q[0]);};volatile uint64_t k=0;B y(w*h*4);std::vector<float> tg(w*h),vl(w*h);int r[4];
  T("cells",[&]{O::cells(n,p,w,h,1,a);},[&]{fledge::paintCells(n,p,w,h,1,a);});s=O::sea(a,1);T("shore mark",[&]{k=O::key(O::sea(a,1));},[&]{k=fledge::paintShoreMark(a,1);});T("shore",[&]{coastDistance(s,w,h,x);},[&]{fledge::paintShore(a,1,w,h,y);});T("known",[&]{k=O::known(m,t,nullptr);},[&]{k=fledge::paintKnown(m,t,nullptr);});T("land and fade",[&]{O::field(m,w,h,1,true,tg,vl,.01f,a,r);},[&]{fledge::paintLand(m,w,h,1,tg);fledge::paintFade(vl,tg,.05f,w,h,a);});T("fade",[&]{O::field(m,w,h,1,false,tg,vl,.01f,a,r);},[&]{fledge::paintFade(vl,tg,.05f,w,h,a);});T("ground mark",[&]{k=O::ground(t,nullptr);},[&]{k=fledge::paintGroundMark(t,nullptr);});}}

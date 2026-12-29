#include "iface.h"
#include "engine/ui/UiColor.h"
#include "engine/ui/UiPatch.h"
#include "engine/ui/UiTouchScroll.h"
#include "engine/ui/UiScreenReader.h"
#include "engine/fledge/MapPicture.h"
#include "engine/fledge/ParticleShapes.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <random>
void old_premul(uint8_t*,size_t);std::vector<uint8_t> old_atlas();bool old_mesh(const std::string&,std::vector<float>&,std::vector<uint32_t>&);
std::string old_describe(const Node&,const std::string&);std::string old_collapse(const std::string&);
std::vector<float> old_quads(const int*,const int*,float,float,int,int,float);bool old_valid(const int*);std::vector<int> old_samples(int,int,int,float);
struct OT;OT*ot_new();bool ot_begin(OT*,double);bool ot_end(OT*,double);std::array<float,2> ot_move(OT*,float,float,double),ot_step(OT*,float);int ot_phase(OT*);
using namespace nemi;using C=std::chrono::steady_clock;
static double ms(C::time_point a){return std::chrono::duration<double,std::milli>(C::now()-a).count();}
std::mt19937 g(7);int R(int a,int b){return a+int(g()%unsigned(b-a+1));}float F(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}
template<class A,class B>bool same(const A&a,const B&b){return a.size()==b.size()&&(a.empty()||!std::memcmp(a.data(),b.data(),a.size()*sizeof(a[0])));}
int bad=0;void ck(bool ok,const char*n){static int shown=0;if(!ok&&(++bad,shown++<20))printf("DIFF %s\n",n);}
int main(){
 {std::vector<uint8_t>a(4*1024*1024);for(auto&x:a)x=uint8_t(g());auto b=a;old_premul(b.data(),4);b=a;double o=1e9,n=1e9;std::vector<uint8_t>x,y;
  for(int k=0;k<5;++k){x=a;auto t=C::now();old_premul(x.data(),x.size()/4);o=std::min(o,ms(t));y=a;t=C::now();ui::premultiplyLinearSrgb8(y.data(),y.size()/4);n=std::min(n,ms(t));}
  ck(same(x,y),"premul");printf("premul 1M px %.2f / %.2f\n",o,n);}
 {auto t=C::now();auto a=old_atlas();double o=ms(t);t=C::now();auto b=fledge::particlePictures();double n=ms(t);t=C::now();b=fledge::particlePictures();n=ms(t);size_t d=0;for(size_t i=0;i<a.size();++i)d+=a[i]!=b[i];printf("atlas %.2f / %.2f diff %zu\n",o,n,d);ck(d==0,"atlas");}
 for(auto n:{"cube","sphere","capsule","cylinder","plane","quad","x"}){std::vector<float>v;std::vector<uint32_t>i;double o=0,w=0;bool ok=false;fledge::ParticleShape s;for(int k=0;k<200;++k){auto t=C::now();ok=old_mesh(n,v,i);o+=ms(t);t=C::now();s=fledge::particleShape(n);w+=ms(t);}
  size_t d=0;float m=0;for(size_t k=0;k<v.size()&&v.size()==s.vertices.size();++k){d+=std::memcmp(&v[k],&s.vertices[k],4)!=0;m=std::max(m,std::abs(v[k]-s.vertices[k]));}
  ck(ok==!v.empty()&&same(i,s.corners)&&v.size()==s.vertices.size()&&d==0,n);printf("mesh %s us %.2f / %.2f diff %zu max %g\n",n,o*5,w*5,d,m);}
 const char*words[]={"","Звук","a b","checked","  x\n y\t","0.5"};const char*roles[]={"button","heading","slider","text","zz","textbox"};const char*langs[]={"ru","en","ru-RU","de","r"};
 for(int k=0;k<20000;++k){Node n{roles[R(0,5)],words[R(0,5)],words[R(0,5)],words[R(0,5)],R(-1,6),bool(R(0,1)),bool(R(0,1)),bool(R(0,1)),bool(R(0,1))};std::string l=langs[R(0,4)];ui::UiNodeInfo i;i.role=n.role;i.name=n.name;i.value=n.value;i.description=n.about;i.level=n.level;i.checkable=n.a;i.checked=n.b;i.disabled=n.c;i.password=n.d;ck(old_describe(n,l)==ui::describeNode(i,l),"describe");
  std::string s;for(int j=R(0,12);j-->0;)s+=" \n\t\rabя."[R(0,8)];ck(old_collapse(s)==ui::collapse(s),"collapse");}
 double to=0,tn=0;for(int k=0;k<100000;++k){int r[16];auto rc=[&](int i,int x,int y,int w,int h){r[i]=x;r[i+1]=y;r[i+2]=w;r[i+3]=h;};int W=R(4,300),H=R(4,300);rc(0,R(0,9),R(0,9),W,H);int ix=R(0,W-2),iy=R(0,H-2),iw=R(1,W-ix),ih=R(1,H-iy);rc(4,r[0]+ix,r[1]+iy,iw,ih);rc(8,0,0,0,0);rc(12,0,0,0,0);
  if(R(0,1)&&iw>4&&ih>4)rc(8,r[4]+1+R(0,1),r[5]+1,R(1,iw-3),R(1,ih-3));if(R(0,2)==0)rc(12,r[4],r[5],R(1,iw),R(1,ih));if(R(0,30)==0)r[R(0,15)]=R(-5,400);
  ui::patch::Layout l;std::memcpy(&l,r,sizeof l);bool v=old_valid(r);ck(v==l.valid(),"valid");if(!v)continue;int m[3]={R(0,3),R(0,3),R(0,4)};float d=R(0,1)?1.f:F(.05f,4);int w=R(1,R(0,3)?400:4000),h=R(1,900);
  auto t=C::now();auto a=old_quads(r,m,512,300,w,h,d);to+=ms(t);t=C::now();auto b=l.quads({ui::patch::Mode(m[0]),ui::patch::Mode(m[1]),ui::patch::Mode(m[2])},512,300,w,h,d);tn+=ms(t);
  ck(a.size()==b.size()*8&&!std::memcmp(a.data(),b.data(),a.size()*4),"quads");if(k%20==0){int e=R(1,900),s=R(1,99);float u=F(.1f,3);int q=R(0,3);ck(same(old_samples(q,e,s,u),ui::patch::samples(ui::patch::Mode(q),e,s,u)),"samples");}}
 printf("quads us %.3f / %.3f\n",to/100,tn/100);
 to=tn=0;int ev=0;for(int k=0;k<3000;++k){OT*a=ot_new();ui::TouchScroll b;double t=F(0,1000);for(int j=0;j<60;++j){t+=R(0,9)?F(.001f,.03f):F(0,.3f);int q=R(0,9);++ev;
   if(q==0){ck(ot_begin(a,t)==b.begin(t),"begin");}else if(q==1){ck(ot_end(a,t)==b.end(t),"end");}else if(q<7){float x=F(-60,60),y=R(0,9)?F(-90,90):0;auto s=C::now();auto o=ot_move(a,x,y,t);to+=ms(s);s=C::now();auto n=b.move(x,y,t);tn+=ms(s);ck(o[0]==n.x&&o[1]==n.y,"move");}
   else{float d=F(-.001f,.05f);auto o=ot_step(a,d);auto n=b.step(d);ck(o[0]==n.x&&o[1]==n.y,"step");}ck(ot_phase(a)==int(b.phase()),"phase");}}
 printf("touch move ns %.0f / %.0f\n",to/ev*2e6,tn/ev*2e6);
 to=tn=0;for(int k=0;k<3000;++k){MapArgs A{};A.cw=R(1,200);A.ch=R(1,200);std::vector<uint8_t>cells(size_t(A.cw*A.ch)),seen(cells.size()),img;for(auto&c:cells)c=uint8_t(R(0,7));for(auto&c:seen)c=uint8_t(R(0,2));
  A.b[0]=R(0,1)?0:F(0,A.cw*.5f);A.b[1]=R(0,1)?0:F(0,A.ch*.5f);A.b[2]=R(0,1)?A.cw:A.b[0]+F(.4f,A.cw-A.b[0]);A.b[3]=R(0,1)?A.ch:A.b[1]+F(.4f,A.ch-A.b[1]);if(A.b[2]>A.cw)A.b[2]=A.cw;if(A.b[3]>A.ch)A.b[3]=A.ch;
  A.w=R(1,192);A.h=R(1,192);A.cells=&cells;if(R(0,1)){A.iw=R(1,300);A.ih=R(1,300);img.resize(size_t(A.iw*A.ih*4));for(auto&c:img)c=uint8_t(g());}A.img=&img;A.seen=R(0,3)?&seen:nullptr;
  for(int i=R(0,400);i-->0;){A.dots.insert(A.dots.end(),{F(-3,A.cw+3),F(-3,A.ch+3),F(.1f,4)});A.dc.push_back(g());}for(int i=R(0,6);i-->0;){A.marks.insert(A.marks.end(),{F(-3,A.cw+3),F(-3,A.ch+3),F(.1f,30)});A.mc.push_back(g());A.rings.push_back(uint8_t(R(0,1)));}
  for(int i=0;i<4;++i){A.quad[i*2]=F(-50,A.cw+50);A.quad[i*2+1]=F(-50,A.ch+50);}A.rect=R(0,1);
  std::vector<uint32_t>ob,op;auto t=C::now();old_map(A,ob,op);to+=ms(t);t=C::now();fledge::MapPart p{{A.b[0],A.b[1],A.b[2],A.b[3]},{A.w,A.h,A.cw,A.ch}};std::vector<uint32_t>nb(ob.size());fledge::mapGround(p,cells,img,A.iw,A.ih,nb);auto np=nb;
  if(A.seen)fledge::mapFog(p,seen,np);fledge::mapDots(p,{reinterpret_cast<const fledge::MapDisc*>(A.dots.data()),A.dc.size()},A.dc,np);fledge::mapMarks(p,{reinterpret_cast<const fledge::MapDisc*>(A.marks.data()),A.mc.size()},A.mc,A.rings,np);std::array<float,8>q;std::copy_n(A.quad,8,q.begin());fledge::mapFrame(p,q,A.rect,np);tn+=ms(t);
  ck(same(ob,nb),"map base");ck(same(op,np),"map");}
 printf("map us %.1f / %.1f\nbad %d\n",to/3,tn/3,bad);return bad!=0;}

#include "old/ground/SoftBody.h"
#include "engine/world/ground/SoftBody.h"
#include "engine/core/Archive.h"
#include <chrono>
#include <random>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
using namespace nemi;
namespace A=nemi::oldground; namespace B=nemi::ground;
template<class T> std::string bytes(T& f){std::string s;Archive a(&s);io(a,f);return s;}
#define BAD(w) do{ std::printf("DIFF %s seed %u step %d\n",w,seed,i); return 1;}while(0)
int main(int c,char**v){
 unsigned seed=c>1?atoi(v[1]):1; int rounds=c>2?atoi(v[2]):60; std::mt19937 r(seed); auto u=[&]{return std::uniform_real_distribution<float>(0,1)(r);};
 int i=0; long steps=0;
 for(size_t k=0;k<A::materials().size();++k){auto&a=A::materials()[k];auto&b=B::materials()[k]; if(std::strcmp(a.name,b.name)||std::memcmp(&a.soft,&b.soft,32))BAD("material");}
 for(size_t k=0;k<A::softMaterials().size();++k){auto&a=A::softMaterials()[k];auto&b=B::softMaterials()[k]; if(std::strcmp(a.name,b.name)||std::memcmp(&a.density,&b.density,28))BAD("soft material");}
 for(int round=0;round<rounds;++round){
  std::array<int,2> size{1+int(r()%90),1+int(r()%90)}; float cell=.01f+u()*u()*.3f,depth=u()*u()*4; const char*m=A::materials()[r()%7].name;
  A::GroundField a({size,cell,m,depth}); B::GroundField b({size,cell,m,depth});
  A::SoftBodyConfig ac; ac.at={u()*size[0]*cell,depth+u()*.5f,u()*size[1]*cell}; ac.size={.1f+u(),.1f+u(),.1f+u()}; ac.cells={1+int(r()%6),1+int(r()%6),1+int(r()%6)}; ac.material=A::softMaterials()[r()%6].name; ac.speed={u()-.5f,u()-.5f,u()-.5f};
  B::SoftBodyConfig bc; bc.at=ac.at;bc.size=ac.size;bc.cells=ac.cells;bc.material=ac.material;bc.speed=ac.speed;
  A::SoftBody p(ac); B::SoftBody q(bc);
  if(a.straightLimit()!=b.straightLimit()||a.cornerLimit()!=b.cornerLimit())BAD("limits");
  if(getenv("LOUD"))std::fprintf(stderr,"round %d\n",round);
  for(i=0;i<120;++i,++steps){ if(getenv("LOUD"))std::fprintf(stderr," %d %d %d\n",i,p.points()[0][0],p.points()[0][1]);
   int op=r()%8; float W=size[0]*cell,H=size[1]*cell;
   if(op==0){float x=u()*W,z=u()*H,R=.02f+u(),h=u()*3-1.5f;a.heap(x,z,R,h);b.heap(x,z,R,h);}
   else if(op==1&&r()%4==0){float h=u()*.2f;a.fall(h);b.fall(h);}
   else if(op<5){A::GroundTool t;t.shape=A::GroundTool::Shape(r()%4);t.at={u()*W*1.2f-.1f*W,u()*H*1.2f-.1f*H};t.along={u()-.5f,u()-.5f};if(r()%9==0)t.along={0,0};t.width=u()*.6f;t.length=u();t.radius=u()*.6f;t.load=u()*u()*20000;t.lowest=r()%3?0:u();
    if(r()%50==0)t.at[0]=NAN; if(r()%50==0)t.load=1e12f;
    B::GroundTool s;static_assert(sizeof s==sizeof t);std::memcpy(&s,&t,sizeof t);
    auto x=a.press(t);auto y=b.press(s); if(x.height!=y.height||x.sink!=y.sink||x.cells!=y.cells||x.carried!=y.carried)BAD("track");}
   if(a.step()!=b.step())BAD("step");
   std::vector<A::SoftPress> ap;std::vector<B::SoftPress> bp; for(int n=r()%3;n--;){A::SoftPress t;t.shape=A::SoftPress::Shape(r()%2);auto o=p.centre();t.at={o[0]+u()*.4f-.2f,o[1]+u()*.8f-.2f,o[2]+u()*.4f-.2f};t.half={.05f+u()*.2f,.05f+u()*.2f,.05f+u()*.2f};B::SoftPress s;std::memcpy(&s,&t,sizeof t);ap.push_back(t);bp.push_back(s);}
   { bool far=false; for(auto&o:p.points())for(int v:o)far|=std::abs(long(v))>1000000000; if(far){break;} }
   float dt=r()%5?1.f/60:1.f/(20+r()%100); bool on=round%4; 
   float f=p.step(dt,on?&a:nullptr,ap),g=q.step(dt,on?&b:nullptr,bp); if(f!=g||p.weightOnGround()!=q.weightOnGround()||p.dent()!=q.dent())BAD("force");
   if(a.checksum()!=b.checksum()||a.version()!=b.version()||p.checksum()!=q.checksum())BAD("checksum");
   float x=u()*W*1.4f-.2f*W,z=u()*H; if(a.heightAt(x,z)!=b.heightAt(x,z))BAD("height");
   if(i%30==29){ if(bytes(a)!=bytes(b)||bytes(p)!=bytes(q))BAD("bytes"); B::GroundField n; B::SoftBody o; auto s=bytes(b),t=bytes(q); {Archive z(std::as_const(s));io(z,n);if(!z.ok())BAD("read");} {Archive z(std::as_const(t));io(z,o);if(!z.ok())BAD("read body");} b=n;q=o; }
  }}
 std::printf("same: %ld steps\n",steps);
 auto time=[&](auto& f,const char*n,int k,auto run){double best=1e9;for(int j=0;j<5;++j){auto t=std::chrono::steady_clock::now();for(int i=0;i<k;++i)run(f);best=std::min(best,std::chrono::duration<double,std::milli>(std::chrono::steady_clock::now()-t).count()/k);}std::printf("%-28s %.4f ms\n",n,best);};
 A::GroundField a({{512,512},.05f,"sand",.4f});B::GroundField b({{512,512},.05f,"sand",.4f});
 for(int i=0;i<40;++i){a.heap(i%8*3+2,i/8*5+2,1.5f,3);b.heap(i%8*3+2,i/8*5+2,1.5f,3);}
 time(a,"step 512 old auto",20,[](auto&f){f.step();});time(a,"step 512 old sse2",20,[](auto&f){f.step(simd::SimdBackend::Sse2);});time(b,"step 512 new",20,[](auto&f){f.step();});
 time(a,"press foot old",300,[](auto&f){f.press({.shape=A::GroundTool::Foot,.at={9,9},.width=.3f,.length=.6f,.load=3000});});
 time(b,"press foot new",300,[](auto&f){f.press({.shape=B::GroundTool::Foot,.at={9,9},.width=.3f,.length=.6f,.load=3000});});
 A::SoftBody p({.size={1,1,1},.cells={10,10,10},.material="clay"});B::SoftBody q({.size={1,1,1},.cells={10,10,10},.material="clay"});
 time(p,"body 10^3 old",20,[](auto&f){f.step(1.f/60);});time(q,"body 10^3 new",20,[](auto&f){f.step(1.f/60);});
}

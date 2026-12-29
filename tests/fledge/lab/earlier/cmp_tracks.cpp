#include "engine/physis/PhysisSnowContactFootprint.h"
#include "engine/physis/PhysisSnowNativeLoad.h"
#include "old/physis/PhysisSnowContactFootprint.h"
#include "old/physis/PhysisSnowNativeLoad.h"
#include <chrono>
#include <cstdio>
#include <random>
using namespace nemi; namespace N=nemi::physis; namespace O=nemi::oldphy;
extern "C" void nemi_fdg_on_error(void(*)(void*,const char*),void*);
std::mt19937_64 rng; int64_t R(int64_t a,int64_t b){return a+int64_t(rng()%uint64_t(b-a+1));}
uint64_t L(uint64_t most){uint64_t v=rng()>>R(0,63);return most==UINT64_MAX?v:most?v%(most+1):0;}
#define BAD(...) do{printf("DIFF " __VA_ARGS__);puts("");exit(1);}while(0)
template<class T> std::string by(T& v){std::string s;Archive a(&s);io(a,v);return s;}
int main(int c,char**v){ rng.seed(atoi(v[1]));int rounds=atoi(v[2]);
 nemi_fdg_on_error([](void*,const char* e){printf("ERR %s\n",e);exit(2);},nullptr);
 double tn=0,to=0;long ok=0,rej=0,bins=0,tr=0,small=0;auto now=[]{return std::chrono::steady_clock::now();};
 for(int r=0;r<rounds;++r){
  // small functions
  for(int i=0;i<300;++i){ N::SnowContactConfig k;k.subdivisions=R(0,9)?R(2,300):L(2000);k.yieldPa=L(20000);k.fullPa=k.yieldPa+L(200000);k.indentationMmPerSecond=L(12000);k.maxIndentationMm=L(2100);k.fillPermille=L(1100);k.tickRate=R(0,9)?R(1,1000):L(1100);
   auto q=std::bit_cast<O::SnowContactConfig>(k); uint64_t area=R(0,20)?L(100000000000ull):rng();
   uint32_t x=L(k.subdivisions+1),z=L(k.subdivisions+1); auto bin=N::snowContactBinArea(area,k.subdivisions,x,z); if(bin!=O::snowContactBinArea(area,q.subdivisions,x,z))BAD("area");
   N::SnowContactBulk b{area%100000000001ull,0,0};b.bulk=L(b.area*200*65536);b.minimum=L(b.bulk+(R(0,20)==0));auto ob=std::bit_cast<O::SnowContactBulk>(b);
   N::SnowContactIndent t{uint32_t(L(N::snowContactMaxIndent(k))),uint32_t(L(1000*k.tickRate))};auto ot=std::bit_cast<O::SnowContactIndent>(t);
   if(N::snowContactLocalLimit(b,k)!=O::snowContactLocalLimit(ob,q))BAD("limit");
   if(N::validSnowContactConfig(k)&&R(0,1)){uint32_t f=L(1000000);N::recoverSnowContactIndent(t,b,f,k);O::recoverSnowContactIndent(ot,ob,f,q);if(memcmp(&t,&ot,8))BAD("recover");}
   uint64_t f=L(R(0,9)?1000000000000ull:UINT64_MAX),cov=L(bin+1);if(N::compactSnowContact(b,t,bin,f,cov,k)!=O::compactSnowContact(ob,ot,bin,f,cov,q)||memcmp(&b,&ob,24)||memcmp(&t,&ot,8))BAD("press");
   N::SnowContactRectangle w{{1,2},(uint32_t)L(65536),(uint32_t)L(65536),0,0,L(1000000000001ull)};w.u1=w.u0+L(9000);w.v1=w.v0+L(9000);auto a1=N::rasterizeSnowContactRectangle(w,area,5,k);auto a2=O::rasterizeSnowContactRectangle(*(O::SnowContactRectangle*)(void*)&w,area,5,q);
   if(!a1!=!a2)BAD("raster ok");if(a1){++small;if(a1->size()!=a2->size())BAD("raster n");for(size_t j=0;j<a1->size();++j)if(by((*a1)[j])!=by((*a2)[j]))BAD("raster");}
   std::vector<N::NativeSnowBinLoad> l(R(0,R(0,20)?20:300));for(auto& e:l)e={L(100000000)+(R(0,99)>0),L(100000)+(R(0,99)>0),0};std::vector<O::NativeSnowBinLoad> ol;for(auto& e:l)ol.push_back(std::bit_cast<O::NativeSnowBinLoad>(e));
   uint64_t want=R(0,1)?L(1000000):l.size()+L(1000),g1=0,g2=0;bool b1=N::allocateNativeSnowArea(l,want,g1),b2=O::allocateNativeSnowArea(ol,want,g2);if(b1!=b2||g1!=g2)BAD("spread");if(b1&&memcmp(l.data(),ol.data(),l.size()*24))BAD("spread v");
   uint64_t imp=rng()>>R(0,63);uint32_t hz=L(1100);g1=g2=0;if(N::nativeSnowLoadFromImpulse(imp,hz,g1)!=O::nativeSnowLoadFromImpulse(imp,hz,g2)||g1!=g2)BAD("impulse");}
  // ticks
  bool big=r%8==7;World w;N::SnowContactState s;auto& k=s.config;k.subdivisions=big?64:R(2,20);k.tickRate=R(1,120);k.yieldPa=R(0,9000);k.fullPa=R(9001,200000);k.indentationMmPerSecond=R(0,10000);k.maxIndentationMm=R(1,2000);k.fillPermille=R(0,1000);s.topology=N::SnowContactTopology(R(0,1));
  O::SnowContactState os;os.config=std::bit_cast<O::SnowContactConfig>(k);os.topology=O::SnowContactTopology(s.topology);w.setResource<N::SnowContactState>(s);w.setResource<O::SnowContactState>(os);
  std::vector<Entity> cells;for(int i=big?200:R(1,30);i--;){if(R(0,3)==0)w.destroy(w.create());cells.push_back(w.create());}
  struct Col{N::SnowContactBulk b;uint32_t fresh;bool active;};std::map<uint64_t,Col> cn;for(auto e:cells){Col q;q.b.area=R(int64_t(k.subdivisions)*k.subdivisions,big?1000000:R(0,1)?40000:100000000);q.b.minimum=q.b.area*L(65536);q.b.bulk=q.b.minimum+L(q.b.area*65536*3);q.active=R(0,8);q.fresh=0;cn[e.packed()]=q;} auto co=cn;
  std::vector<Entity> slots;for(int i=big?4096:R(0,200);i--;){Entity e=w.create();slots.push_back(e);w.add<N::SnowLoadContact>(e,N::SnowLoadContact{});w.add<O::SnowLoadContact>(e,O::SnowLoadContact{});}
  for(uint64_t t=1;t<=(big?8:25);++t){
   for(auto& [e,q]:cn){q.fresh=R(0,2)?0:L(3000);if(R(0,30)==0)q.active=!q.active;co[e].fresh=q.fresh;co[e].active=q.active;}
   for(auto e:slots){N::SnowLoadContact l;l.active=R(0,5);l.completedTick=R(0,9)?t:t-1;l.site={cells[R(0,cells.size()-1)],uint16_t(R(0,k.subdivisions-1)),uint16_t(big?R(0,k.subdivisions-1):R(0,1))};if(R(0,20000)==0)l.site.u=k.subdivisions;auto& q=cn[l.site.column.packed()];l.coveredAreaCm2=1+L(q.b.area/k.subdivisions/k.subdivisions-1+(R(0,9999)==0)*5);l.normalLoadMilliN=R(0,9)?l.coveredAreaCm2*R(0,30000):0;if(R(0,20000)==0)l.completedTick=t+1;
    w.get<N::SnowLoadContact>(e)=l;w.get<O::SnowLoadContact>(e)=*(O::SnowLoadContact*)(void*)&l;}
   if(R(0,40)==0&&cells.size()>1){auto e=cells.back();cells.pop_back();w.destroy(e);}
   auto a=now();auto p=N::planSnowContactTick(w,t,s.topology,[&](Entity e,N::SnowContactColumnInput& i){auto f=cn.find(e.packed());if(f==cn.end())return false;i={f->second.b,f->second.fresh,f->second.active};return true;});
   auto b=now();auto q=O::planSnowContactTick(w,t,os.topology,[&](Entity e,O::SnowContactColumnInput& i){auto f=co.find(e.packed());if(f==co.end())return false;i={std::bit_cast<O::SnowContactBulk>(f->second.b),f->second.fresh,f->second.active};return true;});
   auto d=now();tn+=std::chrono::duration<double,std::milli>(b-a).count();to+=std::chrono::duration<double,std::milli>(d-b).count();
   if(!p!=!q)BAD("plan ok %d round %d tick %d",bool(p),r,int(t));
   if(!p){++rej;w.resource<N::SnowContactState>()->lastTick=t;w.resource<O::SnowContactState>()->lastTick=t;continue;}
   ++ok;bins+=p->compactedBins;tr+=p->next.tracks.size();
   if(by(p->next)!=by(q->next)||p->compactedBins!=q->compactedBins||p->columns.size()!=q->columns.size())BAD("plan round %d tick %d",r,int(t));
   for(size_t i=0;i<p->columns.size();++i){auto& x=p->columns[i];auto& y=q->columns[i];if(!(x.column==y.column)||x.area!=y.area||x.bulk!=y.bulk||x.originalBulk!=y.originalBulk)BAD("columns");
     auto put=[&](auto& m){auto& z=m[x.column.packed()].b;z.bulk=s.topology==N::SnowContactTopology::Plane?(x.bulk+x.area-1)/x.area*x.area:x.bulk;};put(cn);put(co);}
   for(int i=0;i<9&&!p->next.tracks.empty();++i){auto site=p->next.tracks[R(0,p->next.tracks.size()-1)].site;site.u+=R(0,1);if(N::snowTrackDepthRaw(p->next,site)!=O::snowTrackDepthRaw(q->next,{site.column,site.u,site.v}))BAD("depth");}
   w.setResource<N::SnowContactState>(p->next);w.setResource<O::SnowContactState>(q->next);
  }}
 printf("same: plans %ld, rejected %ld, bins %ld, tracks %ld, footprints %ld; new %.1f old %.1f ms\n",ok,rej,bins,tr,small,tn,to);}

#include "tests/fledge/trace_device.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/bounced_light.h"
#include "engine/render/GiMainGpuBridge.h"
#include "engine/render/GiGeometryScene.h"
#include "engine/render/GiGpuPagedCasterPacket.h"
#include "gi_trial.h"
#include <cmath>
using namespace nemi; using namespace nemi::render;
struct Card : TraceDevice {
  bool resident=true;
  bool supportsStorageUniformCompute(uint32_t) const override { return true; }
  bool supportsResidentCompute() const override { return resident; }
  bool canUpdateSharedBuffers() const override { return true; }
};
struct Dice { int64_t x; int64_t next(){ x=(x*1103515245+12345)&0x7FFFFFFF; return x>>4; } int some(int64_t n){ return int(next()%n); }
 float number(int s){ return float(some(2*s*1000+1)-s*1000)*0.001f; } float3 point(int s){ float x=number(s),y=number(s),z=number(s); return {x,y,z}; } };
struct H { int64_t* h; void put(int64_t n){ h[0]=int64_t((uint64_t(h[0])*1000003+(uint64_t(n)&0xFFFFFFFFFFull))&0xFFFFFFFFFFFull);} void f(float x){ uint32_t w; memcpy(&w,&x,4); put(x==0?0:w);} void s(const char*c){for(;*c;++c)put(uint8_t(*c));} };
bool change(Dice& d,GiGeometryScene& s,int big){
  int64_t id=d.some(14); if(d.some(6)==0)id=-1-id; int kind=d.some(12); if(kind==0)return s.removeChunk(uint64_t(id));
  int count=kind==1?big:d.some(24); float3 m=d.point(24); int size=1+d.some(6); int bad=d.some(25);
  std::vector<StaticShadowGeometry::Triangle> t; for(int i=0;i<count;++i){ float3 a=m+d.point(size); float3 b=m+d.point(size); float3 c=m+d.point(size); t.push_back({a,b,c,uint32_t(d.some(3))}); }
  std::vector<float3> col; if(bad!=3)for(int i=0;i<3;++i){ float3 p=d.point(1); col.push_back({std::fabs(p.x),bad==1?-1.f:std::fabs(p.y),std::fabs(p.z)}); }
  if(bad==2&&count)t[0].surface=3;
  try{ s.replaceChunk(uint64_t(id),t,col); return true; }catch(const std::exception&){ return false; }
}
std::vector<GiMovingLight> lamps(Dice& d){ std::vector<GiMovingLight> o; int n=d.some(5); for(int i=0;i<n;++i){ GiMovingLight l; l.key=uint64_t(9-i*2+d.some(3)); l.position=d.point(12); float3 c=d.point(1); l.color={std::fabs(c.x),std::fabs(c.y),std::fabs(c.z)}; bool far=d.some(30)==0; l.radius=far?90.f:float(1+d.some(9)); bool spot=d.some(2)==0; l.intensity=float(d.some(8)); l.direction={0,-1,0}; l.cosInner=spot?.9f:-2.f; l.cosOuter=spot?.5f:-2.f; o.push_back(l);} return o; }
GiEnvironmentLight sky(Dice& d){ GiEnvironmentLight e; e.sunDirection={.6f,.8f,0}; e.sunColor={1,.9f,.8f}; e.skyColor={.3f,.5f,1}; e.sunIntensity=float(d.some(4)); float b=float(d.some(4)); e.skyIntensity=b-float(d.some(9)==0?5:0); return e; }
void tick(Card& c,int lag){ if(lag<0){ c.healthy=false; return; } ++c.fence; c.completed=std::max(c.completed,c.fence>uint64_t(lag)+1?c.fence-1-uint64_t(lag):0); c.note("tick",{double(lag)}); }
void oldCard(Card& c,int seed,int64_t* out){
  Dice d{seed}; H h{out}; GiMainGpuBridge f;
  for(int life=0;life<2;++life){ GiGeometryScene s; GiMainCpuConfig q; q.nx=2+d.some(5); q.ny=1+d.some(4); q.nz=2+d.some(5); q.origin=d.point(8); q.cascades=1+d.some(3); q.scroll=d.some(2)==0; q.spacing=float(1+d.some(3)); q.traceDistance=float(3+d.some(9)); q.samples=8+8*d.some(3);
    h.put(f.initialize(c,q,float(d.some(3)*8))); float3 eye{};
    for(int step=0;step<220;++step){ int w=d.some(20);
      if(w<2)h.put(change(d,s,2900));
      if(w>=2&&w<4){ auto p=s.publish(f); h.put(p.published);h.put(p.fullReset);h.put(p.revision);h.put(p.chunks);h.put(p.changedRegions); }
      if(w==4)h.put(f.publishLights(lamps(d)));
      if(w==5)h.put(f.publishEnvironment(sky(d)));
      if(w==6)eye=d.point(14);
      if(w>=7&&w<13){ int m=d.some(40); h.put(f.updateFrame(eye,size_t(m))); }
      if(w==12)for(int i=0;i<30;++i){ h.put(f.updateFrame(eye,32,step%2==0?std::function<float(float3)>([](float3 p){return p.x*.5f;}):std::function<float(float3)>{})); h.put(f.borrowForFrame().id); tick(c,d.some(3)); }
      if(w==13){ if(d.some(40)==0)tick(c,-1);
        extern GiChunkedGeometrySnapshot snap(GiGeometryScene&); auto t=snap(s);
        for(int i=0;i<3;++i){ float3 a=d.point(30),b=d.point(1); float3 n{},col{}; GiChunkedGeometrySnapshot::QueryStats st; float r=t.distance(a,b,50,&n,&col,&st); h.f(r);h.f(n.x);h.f(n.y);h.f(col.z);h.put(st.nodes);h.put(st.chunks);} }
      if(w==14)h.put(f.borrowForFrame().id);
      if(w>14)tick(c,d.some(4));
 h.put(f.pendingProbes()); h.put(f.canPresent()); h.put(f.sourceBusy()); h.put(f.busy()); auto z=f.scrollStats(); h.put(z.scrolls);h.put(z.recycledProbes);h.put(z.residencyReplans);
      h.put(f.residency().relevantChunks);h.put(f.residency().relevantTriangles); auto& p=f.pageStats(); h.put(p.reused*1000+p.relocated*100+p.added*10+p.removed); h.put(p.physicalTriangles*10+p.freeNodeSlots); h.put(p.compacted);
      extern GiGpuSmallScene& card(GiMainGpuBridge&); auto u=card(f).lastGeometryUpload(); h.put(u.bytes*10+u.regions);
      out[1]+=f.canPresent();out[2]+=z.scrolls;out[3]+=p.compacted; extern uint64_t rev(GiMainGpuBridge&); out[4]+=rev(f);
    }
    tick(c,0); h.put(f.shutdownAfterGpuIdle()); }
}
void oldCpu(Card& c,int seed,int64_t* out){
  Dice d{seed}; H h{out}; GiMainCpuBridge f;
  for(int life=0;life<2;++life){ GiGeometryScene s; GiMainCpuConfig q; q.nx=2+d.some(5); q.ny=1+d.some(4); q.nz=2+d.some(5); q.origin=d.point(8); q.spacing=float(1+d.some(3)); q.traceDistance=float(3+d.some(9)); q.samples=8+8*d.some(3); q.cpuBudgetMs=1000; q.maxProbesPerFrame=16;
    h.put(f.initialize(c,q)); float3 eye{};
    for(int step=0;step<160;++step){ int w=d.some(20);
      if(w<3)h.put(change(d,s,60));
      if(w>=3&&w<5){ auto p=s.publish(f); h.put(p.published);h.put(p.fullReset);h.put(p.changedRegions); }
      if(w==5){ auto l=lamps(d); bool ok=false; try{ok=f.publishLights(l);}catch(const std::exception&){} h.put(ok);}
      if(w==6){ auto l=sky(d); bool ok=false; try{ok=f.publishEnvironment(l);}catch(const std::exception&){} h.put(ok);}
      if(w==7)eye=d.point(14);
      if(w==8)h.put(f.flushAll());
      if(w>8&&w<17){ auto r=f.updateFrame(eye); h.put(r.pending);h.put(r.traced);h.put(r.published);h.put(r.uploaded);h.put(r.canPresent); }
      if(w==17)h.put(f.borrowedAtlas().id);
      if(w>17)tick(c,d.some(4));
      h.put(f.ready()); for(auto& k:f.reference().coefficients())for(auto& r:k.irradiance)h.f(r.x);
      out[1]+=f.borrowedAtlas().valid(); extern uint64_t rev(GiMainCpuBridge&); out[4]+=rev(f);
    }
    tick(c,0); h.put(f.shutdownAfterGpuIdle()); }
}
void oldPages(int seed,int64_t* out){
  Dice d{seed}; H h{out}; GiGpuPagedCasterPacket p; std::vector<GiGpuBvhTri> t;
  for(int step=0;step<12;++step){ int n=1+d.some(9000);
    if(d.some(3)==0||step==0){ t.clear(); for(int i=0;i<n;++i){ float3 a=d.point(40),b=d.point(40),c=d.point(40); GiGpuBvhTri x{}; x.a={a.x,a.y,a.z,0};x.b={b.x,b.y,b.z,0};x.c={c.x,c.y,c.z,0};x.albedo={.5f,.25f,float(i%3),0}; t.push_back(x);} }
    else for(int i=0;i<3;++i){ int k=d.some(int64_t(t.size())); t[size_t(k)].a.x=d.number(30); }
    if(d.some(9)==0)t[0].albedo.x=-1; bool yes=d.some(4)!=0;
    h.put(p.publish(t,[&](const GiGpuBvh& b){ for(auto&x:b.triangles)h.f(x.a.x); for(auto&x:b.triangles)h.f(x.albedo.z); for(auto&x:b.nodes){h.f(x.lo.x);h.put(int64_t(int32_t(x.meta[0]))*1000000+int32_t(x.meta[2]));h.put(int64_t(int32_t(x.meta[1]))*100+int32_t(x.meta[3]));} return yes; }));
    t[0].albedo.x=.5f; auto&s=p.stats(); h.put(s.reused*1000+s.rewritten*100+s.relocated*10+s.added);h.put(s.removed*100000+s.freeTriangleSlots);h.put(s.tlasNodes*100000+s.physicalNodes);h.put(p.triangleCount()); }
}
int main(int n,char** v){
  int from=n>1?atoi(v[1]):1,to=n>2?atoi(v[2]):120; int64_t sum[6]{};
  auto test=[&](const char* what,int s,auto a,auto b){ auto& c=*new Card,& e=*new Card; for(auto* k:{&c,&e}){ k->about.backend=gfx::Backend(s%2?3:0); k->fails=s%3==0?30:0; } int64_t x[6]{7},y[6]{7}; a(c,x); b(e,y);
    if(memcmp(x,y,sizeof x)||c.hash!=e.hash){ printf("%s %d DIFFERENT %lld %lld trace %llx %llx calls %llu %llu\n",what,s,(long long)x[0],(long long)y[0],(unsigned long long)c.hash,(unsigned long long)e.hash,(unsigned long long)c.calls,(unsigned long long)e.calls); exit(1);} for(int i=1;i<5;++i)sum[i]+=x[i]; sum[5]+=c.calls; };
  auto say=[&](const char* w){ printf("%s: same, shown %lld scrolls %lld compacted %lld revisions %lld calls %lld\n",w,(long long)sum[1],(long long)sum[2],(long long)sum[3],(long long)sum[4],(long long)sum[5]); memset(sum,0,sizeof sum); };
  for(int s=from;s<to;++s)test("card",s,[&](Card&c,int64_t*o){oldCard(c,s,o);},[&](Card&c,int64_t*o){ gfx::DeviceDoor door(c); auto k=compute::bounced_light::bounce(); gi_trial_card(door.door(),(void*)&k,s,{[](void*u,int32_t l){tick(*(Card*)u,l);},&c},{o,6}); }); say("card");
  for(int s=from;s<to;++s)test("cpu",s,[&](Card&c,int64_t*o){oldCpu(c,s,o);},[&](Card&c,int64_t*o){ gfx::DeviceDoor door(c); gi_trial_cpu(door.door(),s,{[](void*u,int32_t l){tick(*(Card*)u,l);},&c},{o,6}); }); say("cpu");
  for(int s=from;s<to/4+from;++s)test("pages",s,[&](Card&,int64_t*o){oldPages(s,o);},[&](Card&,int64_t*o){ gi_trial_pages(s,{o,6}); }); say("pages");
}
GiChunkedGeometrySnapshot snap(GiGeometryScene& s){ return s.builder_.publish(); }
GiGpuSmallScene& card(GiMainGpuBridge& b){ return b.gpu_; }
uint64_t rev(GiMainGpuBridge& b){ return b.revision_; }
uint64_t rev(GiMainCpuBridge& b){ return b.geometryRevision_; }

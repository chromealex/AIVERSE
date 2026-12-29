#include "tests/fledge/trace_device.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/compute/shaders/generated/bounced_light.h"
#include "engine/render/DynamicGiHost.h"
#include "engine/render/Lights.h"
#include "engine/render/GiGeometryScene.h"
#include "gi_trial.h"
#include <cmath>
using namespace nemi; using namespace nemi::render;
struct Card : TraceDevice {
  bool resident=true, waits=true;
  bool waitForSubmittedGpuWork() override { note("wait"); if(waits)completed=fence; return waits; }
  bool supportsStorageUniformCompute(uint32_t) const override { return true; }
  bool supportsResidentCompute() const override { return resident; }
  bool canUpdateSharedBuffers() const override { return true; }
};
struct Dice { int64_t x; int64_t next(){ x=(x*1103515245+12345)&0x7FFFFFFF; return x>>4; } int some(int64_t n){ return int(next()%n); }
 float number(int s){ return float(some(2*s*1000+1)-s*1000)*0.001f; } float3 point(int s){ float x=number(s),y=number(s),z=number(s); return {x,y,z}; } };
struct H { int64_t* h; void put(int64_t n){ h[0]=int64_t((uint64_t(h[0])*1000003+(uint64_t(n)&0xFFFFFFFFFFull))&0xFFFFFFFFFFFull);} void f(float x){ uint32_t w; memcpy(&w,&x,4); put(x==0?0:w);} void s(const char*c){for(;*c;++c)put(uint8_t(*c));} };
std::vector<GiMovingLight> lamps(Dice& d){ std::vector<GiMovingLight> o; int n=d.some(5); for(int i=0;i<n;++i){ GiMovingLight l; l.key=uint64_t(9-i*2+d.some(3)); l.position=d.point(12); float3 c=d.point(1); l.color={std::fabs(c.x),std::fabs(c.y),std::fabs(c.z)}; bool far=d.some(30)==0; l.radius=far?90.f:float(1+d.some(9)); bool spot=d.some(2)==0; l.intensity=float(d.some(8)); l.direction={0,-1,0}; l.cosInner=spot?.9f:-2.f; l.cosOuter=spot?.5f:-2.f; o.push_back(l);} return o; }
GiEnvironmentLight sky(Dice& d){ GiEnvironmentLight e; e.sunDirection={.6f,.8f,0}; e.sunColor={1,.9f,.8f}; e.skyColor={.3f,.5f,1}; e.sunIntensity=float(d.some(4)); float b=float(d.some(4)); e.skyIntensity=b-float(d.some(9)==0?5:0); return e; }
void tick(Card& c,int lag){ if(lag<0){ c.healthy=false; return; } ++c.fence; c.completed=std::max(c.completed,c.fence>uint64_t(lag)+1?c.fence-1-uint64_t(lag):0); c.note("tick",{double(lag)}); }

using Tris=std::vector<StaticShadowGeometry::Triangle>;
Tris tris(Dice& d,int n){ Tris t; for(int i=0;i<n;++i){ float3 m=d.point(24); float3 a=m+d.point(2),b=m+d.point(2),c=m+d.point(2); t.push_back({a,b,c,uint32_t(d.some(2))}); } return t; }
struct Err{std::string s;};
const std::vector<float3> colors{{.5f,.25f,1},{.75f,.75f,.75f}};
int shown(DynamicGiHost& f){ // attach, with a renderer that takes everything
  if(!f.enabled)return 1;
  if(f.relighting&&!f.converged){ if(!f.useGpu)return 2; return f.gpu.canPresent()?3:1; }
  if(!f.converged&&f.showWhileConverging){ if(!f.useGpu)return f.published?2:1; return f.gpu.canPresent()?3:1; }
  return !f.converged?0:f.useGpu?3:2; }
void life(Dice& d,DynamicGiHost& f,Card& c,const std::string& text,H& h,int64_t* out){
  StaticShadowGeometry g; g.albedos=colors; g.triangles=tris(d,5+d.some(200)); std::vector<PointLight> ls;
  for(auto& l:lamps(d)){ PointLight p; p.pos=l.position;p.radius=std::min(l.radius,9.f);p.color=l.color;p.intensity=l.intensity;p.dir=l.direction;p.cosInner=l.cosInner;p.cosOuter=l.cosOuter; ls.push_back(p);}
  f.initialize(c,Json::parse(text),g,ls); extern size_t chunks(const GiChunkedGeometrySnapshot&); h.put(chunks(*f.scene));
  float3 eye{}; uint64_t revision=1;
  for(int step=0;step<200;++step){ int w=d.some(24);
    if(w==0){ revision+=d.some(3); Tris t=tris(d,5+d.some(90)); std::map<uint64_t,Tris> cells; for(auto& x:t){ float3 m=(x.a+x.b+x.c)*(1.f/3.f); auto ax=[](float v){return uint64_t(int64_t(std::floor(double(v)/8.0))+1048576)&0x1FFFFF;}; cells[(ax(m.x)<<42)|(ax(m.y)<<21)|ax(m.z)].push_back(x);} GiChunkedGeometryBuilder b; for(auto&[k,v]:cells)b.replace(k+1,v,colors);
      f.replaceGeometry(c,std::make_shared<GiChunkedGeometrySnapshot>(b.publish()),revision); }
    if(w==1)h.put(f.setEnvironment(c,sky(d)));
    if(w==2){ std::vector<float> s(f.lights.size()); for(auto& x:s){ int a=d.some(9); x=float(a-(d.some(9)==0?9:0))*.25f;} h.put(f.setLightScales(c,s)); }
    if(w==3)eye=d.point(14);
    if(w>3&&w<14)for(int i=0;i<(w==4?25:1);++i){ h.put(f.update(c,eye,step%2==0)); tick(c,d.some(3)); }
    if(w>13&&w<20){ int s=shown(f); h.put(s); if(s==3)h.put(f.gpu.borrowForFrame().id); out[1]+=s==3;out[2]+=s==2; }
    if(w>19)tick(c,d.some(4));
    h.put(f.converged);h.put(f.relighting);h.put(int64_t(f.progress()*1000.0));h.put(f.geometryRevision); out[3]+=f.deferredPending();
  }
  out[4]+=1;
}
std::string settings(Dice& d){ char b[900]; auto one=[&](const char* k,const std::string& v){ return std::string(",\"")+k+"\":"+v; }; auto v3=[&](int s){ float3 p=d.point(s); snprintf(b,sizeof b,"[%.3f,%.3f,%.3f]",p.x,p.y,p.z); return std::string(b); }; auto n=[](double x){ char q[40]; snprintf(q,40,"%.3f",x); return std::string(q); };
  int bad=d.some(60); std::string s="{\"origin\":"+(bad==1?std::string("[1,2]"):v3(8)); int x=2+d.some(5),y=1+d.some(4),z=2+d.some(5);
  s+=one("dimensions","["+std::to_string(x)+(bad==2?".5":"")+","+std::to_string(bad==3?300:y)+","+std::to_string(z)+"]"); s+=one("cpuBudgetMs","1000");
  if(d.some(4))s+=one("spacing",bad==4?"0":n(1+d.some(3))); if(d.some(4))s+=one("distance",bad==5?"\"far\"":n(3+d.some(9))); s+=one("samples",std::to_string(bad==6?9000:bad==7?7:8+d.some(3)*8));
  if(d.some(3)==0)s+=one("maxProbesPerFrame",bad==8?"0":std::to_string(1+d.some(60))); if(d.some(2))s+=one("indirectIntensity",bad==9?"17":n(d.some(30)*.1)); if(d.some(2))s+=one("showWhileConverging",d.some(4)?"true":"1");
  if(d.some(2))s+=one("cascades",std::to_string(bad==10?4:1+d.some(3))); if(d.some(2))s+=one("scroll","true"); if(d.some(2))s+=one("sunDirection",v3(2)); if(d.some(2))s+=one("sunColor",d.some(9)?"[1,0.5,0.25]":v3(1)); if(d.some(2))s+=one("skyColor","[0.2,0.3,0.9]"); if(d.some(2))s+=one("sunIntensity",n(d.some(5))); if(d.some(2))s+=one("skyIntensity",bad==11?"-1":n(d.some(5)));
  int k=d.some(5); if(k)s+=one("backend",bad==12?"\"both\"":k==1?"\"cpu\"":k==2?"\"gpu\"":"\"auto\""); return s+"}"; }
void oldHost(Card& c,int seed,const std::string& text,int64_t* out){
  Dice d{seed}; H h{out}; DynamicGiHost f;
  try{ life(d,f,c,text,h,out); h.put(1); }catch(const std::exception& e){ h.s(e.what()); }
  h.s(f.fallback.c_str()); tick(c,0); if(!f.enabled&&!f.scene){h.put(1);} else if(!c.waitForResourceIdle())h.put(0); else h.put(f.gpu.shutdownAfterGpuIdle()&&f.cpu.shutdownAfterGpuIdle());
}
int main(int n,char** v){
  int from=n>1?atoi(v[1]):1,to=n>2?atoi(v[2]):120; int64_t sum[6]{};
  for(int s=from;s<to;++s){ Dice q{s*7919}; std::string text=settings(q); auto& c=*new Card,& e=*new Card; for(auto* k:{&c,&e}){ k->about.backend=gfx::Backend(s%2?3:0); k->fails=s%3==0?30:0; k->resident=s%7!=0; k->waits=s%5!=0; }
    int64_t x[6]{7},y[6]{7}; oldHost(c,s,text,x); { gfx::DeviceDoor door(e); auto k=compute::bounced_light::bounce(); gi_trial_host(door.door(),(void*)&k,s,{text.c_str(),text.size()},{[](void*u,int32_t l){tick(*(Card*)u,l);},&e},{y,6}); }
    int64_t said=y[5]; y[5]=0; if(memcmp(x,y,sizeof x)||c.hash!=e.hash){ printf("host %d DIFFERENT %lld %lld done %lld %lld calls %llu %llu\n%s\n",s,(long long)x[0],(long long)y[0],(long long)x[4],(long long)y[4],(unsigned long long)c.calls,(unsigned long long)e.calls,text.c_str()); return 1; }
    for(int i=1;i<5;++i)sum[i]+=x[i]; sum[5]+=c.calls; sum[0]+=said; }
  printf("host: same, card shown %lld cpu shown %lld waited %lld whole lives %lld calls %lld said %lld\n",(long long)sum[1],(long long)sum[2],(long long)sum[3],(long long)sum[4],(long long)sum[5],(long long)sum[0]); }
size_t chunks(const GiChunkedGeometrySnapshot& s){ return s.chunkCount(); }

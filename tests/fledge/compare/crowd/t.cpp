#include "tests/fledge/trace_device.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/nav/OrcaGpuBatch.h"
#include "engine/fledge/Crowd.h"
#include "engine/gfx/vulkan/Vulkan.h"
#include "gi_trial.h"
using namespace nemi;
struct Card : TraceDevice {
  bool supportsStorageUniformCompute(uint32_t) const override { return true; }
  bool readBuffer(gfx::BufferHandle b, void* p, size_t n) override { note("read", {double(b.id), double(n)}); uint32_t x=uint32_t(calls); for(size_t i=0;i<n/4;i++) ((uint32_t*)p)[i]= x=x*69069+1; return good(); }
  bool waitForSubmittedGpuWork() override { note("wait"); return good(); }
  void beginFrame(int a,int b) override { note("begin frame",{double(a),double(b)}); ++fence; }
  void endFrame() override { note("end frame"); }
};
uint64_t X; uint64_t nxt(){ X=(X*1103515245+12345)&0x7FFFFFFF; return X>>4; }
Real rl(int64_t lo,int64_t hi){ return fromQ16(lo*65536+int64_t(nxt()%uint64_t((hi-lo)*65536))); }
Vec2 pr(int lo,int hi){ Real x=rl(lo,hi); Real y=rl(lo,hi); return {x,y}; }
int64_t H; void put(int64_t n){ H=int64_t((uint64_t(H)*1000003+(uint64_t(n)&0xFFFFFFFFFFull))&0xFFFFFFFFFFFull); }
int64_t old(gfx::Device& d,int seed,int how,int64_t* s){
  X=seed; H=7; nav::OrcaGpuBatch batch; compute::ComputeProfiler p; p.start(100);
  for(int round=0;round<6;++round){
    int n=(int[]){16,600,40,2000,1,700}[round],k=(int[]){10,10,4,16,32,33}[round],span=(int[]){3,10,5,20,2,9}[round];
    Real th=Real::fromRatio(1,1+round%3),dt=Real::fromInt(10+10*(round%3));
    std::vector<nav::GpuOrcaAgent> ag; std::vector<uint32_t> nb;
    for(int i=0;i<n;++i){ Vec2 a=pr(-span,span),v=pr(-3,3),w=pr(-4,4); Real r=rl(0,1)+Real::fromRatio(1,4); Real sp=rl(0,4)+Real::fromRatio(1,8); ag.push_back(nav::packGpuOrcaAgent(a,v,r,sp,w)); }
    for(int a=0;a<n;++a){ uint32_t c=nxt()%(k+1); nb.push_back(c); for(int j=0;j<k;++j){ int b=nxt()%n; if(b==a)b=(b+1)%n; bool h=nxt()%3!=0; nb.push_back(uint32_t(j)<c?uint32_t(b)|(h?0x80000000u:0):0);} }
    std::vector<Vec2> out; bool ok=false;
    if(!how) ok=batch.run(d,&p,ag,nb,k,th,dt,out);
    else { auto slot=std::make_shared<nav::OrcaGpuBatch::AsyncResult>(); d.beginFrame(8,8); bool g=batch.submit(d,&p,ag,nb,k,th,dt,round,slot); d.endFrame();
      if(g){ for(int f=0;f<200&&!slot->done;++f){d.beginFrame(8,8);d.endFrame();} ok=slot->ok; out=slot->velocities; } }
    put(ok); if(ok){ s[1]++; for(auto&v:out){put(q16(v.x));put(q16(v.y));} }
    p.resolveGpu(d); p.endFrame(round);
  }
  batch.shutdown();
  for(int f=0;f<4;++f){d.beginFrame(8,8);d.endFrame();p.resolveGpu(d);}
  auto t=p.totals()[compute::computeTwinIndex("nav.orca")];
  s[3]=t.gpuCalls;s[4]=t.gpuTimed;s[5]=t.uploadBytes;s[6]=t.readbackBytes;s[7]=t.gpuUntimed; return H;
}
template<class A,class B> void both(const char* w,A mk,B tr,int seed,int how){
  int64_t a[8]{},b[8]{}; auto& d1=*new auto(mk()); auto& d2=*new auto(mk()); int64_t h1=old(*d1,seed,how,a),h2; { gfx::DeviceDoor door(*d2); auto k=compute::orca::velocities(); fl_arr_long sums{b,8}; h2=orca_trial(door.door(),(void*)&k,seed,how,sums); }
  bool same=h1==h2&&tr(*d1)==tr(*d2); for(int i:{1,3,4,5,6,7}) same&=a[i]==b[i];
  if(!same||w[0]=='V') { printf("%s seed %d how %d %s: %lld %lld trace %llx %llx |",w,seed,how,same?"same":"DIFFERENT",(long long)h1,(long long)h2,(unsigned long long)tr(*d1),(unsigned long long)tr(*d2)); for(int i=0;i<8;i++)printf(" %lld/%lld",(long long)a[i],(long long)b[i]); puts(""); if(!same&&w[0]!='V')exit(1); }
}
int main(){
  int n=0; for(int s=1;s<=60;++s) { both("trace",[&]{auto d=std::make_unique<Card>(); d->about.backend=gfx::Backend(s%2?3:0); d->fails=s%4*20; d->scopes=s%3!=0; return d;},[](Card&d){return d.hash;},s,0); ++n; }
  printf("%d trace runs the same\n",n);
  std::string e; for(int how:{0,1}) both("Vulkan",[&]{auto d=gfx::createVulkanDevice(gfx::VulkanWindow{},&e); if(!d){puts(e.c_str());exit(77);} return d;},[](gfx::Device&){return 0ull;},5,how);
}

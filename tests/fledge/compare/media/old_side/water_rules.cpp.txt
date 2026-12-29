#ifdef OLD
#include "engine/render/Math3D.h"
#include "old/NereidWaterGovernor.h"
#include "old/NereidRippleAtlas.h"
#include "old/NereidRippleFeedback.h"
#include "old/NereidWaveLodPolicy.h"
#include "old/NereidMobileLite.h"
#include "old/NereidRangeBounds.h"
#include "old/NereidRangeBatch.h"
#include "old/NereidCapturePolicy.h"
#include "old/NereidWaterReflectionPolicy.h"
#include "old/NereidSurfaceResident.h"
namespace R = old::render;
#else
#include "engine/render/NereidWaterGovernor.h"
#include "engine/render/NereidRippleAtlas.h"
#include "engine/render/NereidRippleFeedback.h"
#include "engine/render/NereidWaveLodPolicy.h"
#include "engine/render/NereidMobileLite.h"
#include "engine/render/NereidRangeBounds.h"
#include "engine/render/NereidRangeBatch.h"
#include "engine/render/NereidCapturePolicy.h"
#include "engine/render/NereidWaterReflectionPolicy.h"
#include "engine/render/NereidSurfaceResident.h"
namespace R = nemi::render;
#endif
#include <chrono>
#include <cstdio>
#include <limits>
#include <random>
using namespace std;
struct Sum { uint64_t h=1469598103934665603ull; void b(const void*p,size_t n){for(size_t i=0;i<n;++i)h=(h^((const uint8_t*)p)[i])*1099511628211ull;}
 template<class T> void one(const T&v){ if constexpr(is_enum_v<T>){int x=int(v);b(&x,4);} else b(&v,sizeof v);} template<class...T> void add(const T&...v){(one(v),...);} void s(const char*c){b(c,strlen(c)+1);} };
mt19937_64 rng(5);
uint64_t U(uint64_t n){return rng()%n;}
double D(double a,double b){return a+(b-a)*double(rng()>>11)/9007199254740992.0;}
float F(double a,double b){ switch(U(40)){case 0:return numeric_limits<float>::quiet_NaN();case 1:return numeric_limits<float>::infinity();case 2:return -0.f;default:return float(D(a,b));} }
double E(double a,double b){ switch(U(60)){case 0:return numeric_limits<double>::quiet_NaN();case 1:return numeric_limits<double>::infinity();case 2:return 0;default:return D(a,b);} }
struct V{float x=0,y=0,z=0,w=0;};
void bud(Sum&s,const R::NereidWaterBudget&b){s.add(b.tier,b.lodDistanceScale,b.footprintScale,b.distantRippleBudget,b.reflectionDivisor,b.distantRippleCapacity,b.reflectionWeight,b.reflectionSecondaryDivisor,b.reflectionSecondaryWeight,b.reflectionPairMaxBytes);}
int main(int c,char**v){
 const int n=c>1?atoi(v[1]):20000;
 {Sum s; for(int i=0;i<5;++i){bud(s,R::nereidWaterBudget(R::NereidWaterTier(i)));s.add(R::nereidWaterMarker(R::NereidWaterTier(i)));}
  for(int i=0;i<n;++i){R::NereidWaterBudget b;b.footprintScale=F(.5,2.5);b.distantRippleCapacity=F(-2,20);b.distantRippleBudget=uint32_t(U(20));s.add(R::nereidWaterMarker(b));
   s.add(R::nereidReflectionPairBytes(int(U(33000))-10,int(U(33000))-10,unsigned(U(6)),unsigned(U(6))),R::nereidDualReflectionHeadroom(int(U(260)),E(-1,40),U(4)!=0));
   auto p=R::nereidRipplePresentationBudget(F(-2,20));s.add(p.count,p.lastWeight);
   double x0=E(-50,50),x1=x0+D(-1,60),z0=E(-50,50),z1=z0+D(-1,60);auto q=R::nereidDistantRipplePresentationBudget(b,E(-90,90),E(-90,90),x0,x1,z0,z1);s.add(q.count,q.lastWeight);}
  printf("budget %016llx\n",(unsigned long long)s.h);}
 {Sum s; for(int k=0;k<n/100;++k){R::NereidWaterTransition t;R::NereidReflectionFade f;auto tier=R::NereidWaterTier(U(4));bool fades=U(2);uint64_t two=U(2)?U(1u<<30):0;
   for(int i=0;i<100;++i){if(U(9)==0)tier=R::NereidWaterTier(U(4));if(U(50)==0)fades=!fades;if(U(50)==0)two=U(2)*777;bud(s,t.advance(tier,U(80)!=0,fades,two));s.add(t.settled());if(U(200)==0)t.reset();
    if(U(20)==0)f.reset(unsigned(U(8)));f.advance(unsigned(U(6)==0?U(7):3));s.add(f.divisor(),f.weight(),f.settled());}}
  printf("change %016llx\n",(unsigned long long)s.h);}
 {Sum s; for(int k=0;k<n/200;++k){R::NereidWaterGovernor g;R::NereidWaterSampleQueue q;g.setTargetFps(int(U(300)));uint64_t serial=0;double base=D(1,60);vector<uint64_t> wait;
   for(int i=0;i<600;++i){if(U(150)==0)base=D(1,60);if(U(300)==0)g.setTargetFps(int(U(300)));serial+=U(20)?1:0;
     R::NereidWaterFrameSample e{serial,U(30)?g.revision():U(4),U(5)?E(base*.8,base*1.2):-1,U(3)?-1:E(base*.8,base*1.2),U(60)!=0};
     auto eat=[&](int cam,const R::NereidWaterFrameSample&z){s.add(cam,z.serial,g.observe(z),g.revision(),g.filteredMs(),g.dualReflectionHeadroom(),g.enabled(),g.targetFps());bud(s,g.budget());};
     bool w=U(3)==0;s.add(q.submit(int(U(4)),e,w,eat));if(w)wait.push_back(serial);
     if(!wait.empty()&&U(k%2?3:40)==0){size_t at=U(wait.size());s.add(q.resolve(wait[at],E(1,50)));wait.erase(wait.begin()+at);} if(U(5)==0)q.drain(eat);s.add(q.pending());}}
  printf("governor %016llx\n",(unsigned long long)s.h);}
 {Sum s;for(auto x:{"","auto","0","off","1","on","adaptive","no"}){s.add(R::parseRippleSchedulerMode(x),R::parseNereidWaveLodMode(x),R::parseNereidMobileLiteMode(x),R::rippleSchedulerAccepted(x),R::nereidWaveLodAccepted(x),R::nereidCombinedLodAccepted(x));}
  for(int i=0;i<18;++i){s.s(R::rippleSchedulerReasonName(R::RippleSchedulerReason(i)));} for(int i=0;i<5;++i)s.s(R::rippleSchedulerModeName(R::RippleSchedulerMode(i))); for(int i=0;i<10;++i)s.s(R::nereidWaveLodReasonName(R::NereidWaveLodReason(i)));for(int i=0;i<4;++i)s.s(R::nereidWaveLodModeName(R::NereidWaveLodMode(i)));
  printf("names %016llx\n",(unsigned long long)s.h);
  for(int i=0;i<n;++i){R::RippleSchedulerInput in;in.mode=U(3)?R::RippleSchedulerMode::Adaptive:R::RippleSchedulerMode(U(5));in.accepted=U(2);in.available=U(9)!=0;in.slotAvailable=U(9)!=0;in.events=uint32_t(U(270));in.uniqueQueries=uint32_t(U(90));in.eligibleRows=uint32_t(in.uniqueQueries+U(200))-uint32_t(U(20)==0);in.dispatchRows=uint32_t(in.eligibleRows+U(300))-uint32_t(U(20)==0);in.load={F(-.2,1.1),F(-.2,1.1)};
   auto d=R::chooseRippleScheduler(in);s.add(d.gpu,d.reason,d.candidatePairs,d.uploadBytes,R::rippleSchedulerRequestsProgram(in.mode,in.accepted));
   const char* cards[]={"Adreno (TM) 610","Apple M2","Mali-G52","" };string card=cards[U(4)];
   auto m=[&]{return R::NereidWaveLodMode(U(4));};bool gl=U(8)!=0,di=U(8)==0;
   auto w=U(2)?R::chooseNereidWaveLod(m(),gl,di,U(2),U(2)):R::chooseNereidWaveLodForDevice(m(),gl,di,card),o=U(2)?R::chooseNereidWaveLod(m(),gl,di,U(2),U(2)):R::chooseNereidOpticsLodForDevice(m(),gl,di,card),cc=R::chooseNereidCaptureForDevice(m(),gl,di,card);
   R::gateNereidCombinedLod(w,o,U(3)==0);for(auto&z:{w,o,cc})s.add(z.mode,z.reason,z.requestProgram);}
  printf("choices %016llx\n",(unsigned long long)s.h);}
 {Sum s;for(int k=0;k<n/200;++k){R::RippleFeedbackHistory h;double a=D(.1,4),b=D(.1,4);for(int i=0;i<900;++i){if(U(6))h.advance();if(U(300)==0)for(int j=0;j<250;++j)h.advance();if(U(200)==0){a=D(.1,4);b=D(.1,4);}
   R::RippleFeedbackKey key{uint32_t(U(k%3?2:40)),uint32_t(U(2)),1,2,3};R::RippleSchedulerDecision d{true,U(30)?R::RippleSchedulerReason::AdaptiveGpu:R::RippleSchedulerReason::ForcedGpu,5,6};
   auto r=h.choose(key,d,U(30)!=0);s.add(r.decision.gpu,r.decision.reason,r.decision.candidatePairs,r.cpuSamples,r.gpuSamples,r.cpuMs,r.gpuCostMs);
   uint64_t seen=h.epoch()-min<uint64_t>(h.epoch(),U(4)?U(3):U(260));bool gpu=U(2);s.add(h.record(key,gpu,U(20)?(gpu?b:a)*D(.9,1.1):E(-1,1100),seen));}}
  printf("times %016llx\n",(unsigned long long)s.h);}
 {Sum s;for(int k=0;k<n/200;++k){R::NereidRippleAtlas a;vector<array<array<V,16>,2>> known;int m=1+int(U(400));for(int i=0;i<m;++i){array<V,16> r{},q{};if(!known.empty()&&U(2)){auto&x=known[U(known.size())];r=x[0];q=x[1];if(U(9)==0)r[U(16)].x=-0.f;}else{int cnt=int(U(17));for(int j=0;j<cnt;++j){r[U(16)]={float(U(9)),F(-5,5),float(U(3)),U(4)?float(D(0,2)):F(-1,1)};q[j]={0,float(U(2)),1.35f,1};}known.push_back({r,q});}
    R::NereidRippleAtlasRange o{9,9};s.add(a.append(r,q,o),o.first,o.count);}
   s.add(a.eventCount(),a.uniquePackets(),a.height());for(auto&t:a.texels())s.add(t);for(auto&t:a.padded())s.add(t);
   array<R::NereidRippleAtlasSlotState,4> sl{};auto data=a.texels();for(auto&x:sl){x.allocated=U(3)!=0;x.valid=U(3)!=0;x.fence=U(5);x.shadow=data;if(U(4)==0)x.shadow.resize(U(data.size()+9));if(U(3)&&!x.shadow.empty())for(int j=0;j<int(U(20));++j)x.shadow[U(x.shadow.size())][U(4)]+=float(U(2));}
   for(uint64_t now=0;now<6;++now){auto z=R::selectRippleAtlasSlot(sl,data,now,U(5));s.add(z.slot,z.unchanged);}
   for(auto&x:sl){s.add(R::rippleAtlasIdentical(x,data));for(auto&z:R::rippleAtlasDirtySpans(x,data))s.add(z.x,z.y,z.width);}}
  printf("atlas %016llx\n",(unsigned long long)s.h);}
 {Sum s;for(int i=0;i<n;++i){R::NereidMobileLitePacket p;p.markedWater=U(9)!=0;p.cascade=U(9)==0;p.localFlowTexture=U(9)==0;p.debugView=U(9)==0;p.interiorVolumes=U(9)==0;p.rapidIntensity=U(2)?0:F(-.001,.003);p.currentX=F(-.01,.01);p.currentZ=F(-.01,.01);p.foamDepth=F(-.001,.003);s.add(R::nereidMobileLiteEligible(p));
   float r[64],q[64];for(float&x:r)x=F(-1,2);for(float&x:q)x=float(D(-1,1));s.add(R::nereidPackActiveRipples(r,q));for(int j=0;j<64;++j)if(r[j]==r[j])s.add(r[j],q[j]);else s.add(q[j]);
   uint32_t f=uint32_t(U(5))*3,cn=uint32_t(U(5))*3,nf=U(3)?f+cn:uint32_t(U(20)),nc=uint32_t(U(5))*3+uint32_t(U(9)==0);bool ok=R::extendNereidIndexRange(f,cn,nf,nc,uint32_t(U(40)));s.add(ok,cn);
   s.add(R::sameWaterReflectionPlane(F(0,.1),F(0,.1),U(2)?.025f:F(-.01,.1)));
  }
  printf("draws %016llx\n",(unsigned long long)s.h);}
 {Sum s;using nemi::render::mat4;for(int i=0;i<n;++i){R::NereidRangeBounds b;b.valid=U(9)!=0;b.lo={F(-9,9),F(-1,1),F(-9,9)};b.hi={b.lo.x+F(-.1,9),b.lo.y+F(-.1,3),b.lo.z+F(-.1,9)};mat4 m=mat4::translate({F(-9,9),F(-9,9),F(-9,9)});if(U(20)==0)m.m[U(16)]=F(-1,1);mat4 p{};for(float&x:p.m)x=float(D(-1,1));s.add(R::nereidRangeVisible(b,m,p,U(2)));
   nemi::lib::nereid::WaterSurfaceMesh w;w.vertices.resize(1+U(30));for(auto&x:w.vertices){x.x=float(D(-5,5));x.y=U(300)?float(U(2)):F(0,1);x.z=float(D(-5,5));}w.indices.resize(U(60));for(auto&x:w.indices)x=uint32_t(U(w.vertices.size()+(U(300)==0)));nemi::lib::nereid::WaterTileRange t;t.firstIndex=uint32_t(U(60));t.indexCount=uint32_t(U(40));
   auto z=R::nereidIndexedRangeBounds(w,t);s.add(z.valid,z.lo.x,z.lo.y,z.lo.z,z.hi.x,z.hi.y,z.hi.z);}
  printf("bounds %016llx\n",(unsigned long long)s.h);}
 auto time=[&](const char*what,int k,auto f){auto a=chrono::steady_clock::now();for(int i=0;i<k;++i)f(i);double ns=chrono::duration<double,nano>(chrono::steady_clock::now()-a).count()/k;fprintf(stderr,"%-10s %9.1f ns\n",what,ns);};
 R::NereidWaterBudget b;b.distantRippleCapacity=7.5f;float keep=0;for(int r=0;r<2;++r){
 time("share",1000000,[&](int i){keep+=R::nereidDistantRipplePresentationBudget(b,i,0,-50,50,-50,50).lastWeight;});
 {R::NereidWaterTransition t;time("change",1000000,[&](int i){keep+=t.advance(R::NereidWaterTier(i/20%4),true,true).lodDistanceScale;});}
 {R::NereidWaterGovernor g;g.setTargetFps(60);uint64_t k=0;time("governor",1000000,[&](int i){g.observe({++k,g.revision(),10.+i%9,-1,true});});}
 {array<array<V,16>,64> q{};for(auto&x:q)for(auto&y:x)y={float(D(0,9)),1,1,1};time("atlas 256",2000,[&](int){R::NereidRippleAtlas a;R::NereidRippleAtlasRange o;for(int i=0;i<256;++i){a.append(q[size_t(i)%64],q[0],o);keep+=float(o.first);}});}
 {vector<R::NereidRippleTexel> d(8192);R::NereidRippleAtlasSlotState st{true,true,0,d};d[77][1]=2;time("spans",20000,[&](int){keep+=float(R::rippleAtlasDirtySpans(st,d).size());});}
 {nemi::render::mat4 m=nemi::render::mat4::translate({1,2,3}),p{};R::NereidRangeBounds bb;bb.valid=true;bb.hi={1,1,1};time("box seen",1000000,[&](int){keep+=R::nereidRangeVisible(bb,m,p,true);});}
 {R::NereidMobileLitePacket p;p.markedWater=true;float r[64]{},q[64]{};r[7]=1;r[63]=1;time("lite",1000000,[&](int){keep+=R::nereidMobileLiteEligible(p);});time("to front",1000000,[&](int i){r[63]=float(i&1);keep+=float(R::nereidPackActiveRipples(r,q));});}
 }
 fprintf(stderr,"%g\n",keep);
}

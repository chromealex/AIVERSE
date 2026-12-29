#include "tests/fledge/trace_device.h"
#include "engine/fx/SpectraGpuVolumeRenderer.h"
#include <random>
#include <chrono>
using namespace nemi; using namespace nemi::spectra; using namespace nemi::spectra::volume;
namespace {
struct Dev:TraceDevice{std::vector<uint64_t>tags;bool shared=true;int uniforms=9;
 bool supportsStorageUniformCompute(uint32_t n)const override{return int(n)<=uniforms;}bool supportsStorageTexture(gfx::PixelFormat,gfx::TextureDimension)const override{return true;}
 bool canUpdateSharedBuffers()const override{return shared;}
 bool updateStorageBufferChecked(gfx::BufferHandle b,const void*p,size_t n,size_t at)override{if(told&&n<3000){for(size_t i=0;i<n/4;++i)fprintf(stderr,"%08x ",((const uint32_t*)p)[i]);fputs("\n",stderr);}return TraceDevice::updateStorageBufferChecked(b,p,n,at);}
 void setComputeUniforms(const void*p,size_t n)override{if(told){for(size_t i=0;i<n/4;++i)fprintf(stderr,"%08x ",((const uint32_t*)p)[i]);fputs("\n",stderr);}TraceDevice::setComputeUniforms(p,n);}
 bool beginGpuScope(uint64_t t)override{bool r=TraceDevice::beginGpuScope(t);if(r)tags.push_back(t);return r;}};
struct Rng{std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}float f(float a,float b){return a+(b-a)*float(r()%10007)/10006.f;}bool one(int n){return k(1,n)==1;}float3 v(float a,float b){float x=f(a,b),y=f(a,b),z=f(a,b);return{x,y,z};}};
functional::Definition def(Rng&q){using namespace functional;Definition d;d.origin=q.v(-3,3);d.drift=q.v(-.3f,.3f);d.scale=q.f(.3f,3);d.timeScale=q.f(.5f,2);d.strength={q.f(0,1),q.f(.5f,1),q.f(0,1),.5f};d.envelopeDuration=q.f(1,20);if(q.one(2)){d.transport.amplitude=q.f(0,.5f);d.transport.coupling=q.f(0,1);d.transport.sootYield=q.f(0,1);}
 d.maskCount=q.one(3)?q.k(1,3):0;for(uint32_t i=0;i<d.maskCount;++i){auto&m=d.masks[i];m.shape=MaskShape(q.k(0,1));m.center=q.v(-1,1);m.radius=q.v(.3f,2);m.invert=q.k(0,1);}
 d.globalMaskBits=d.maskCount&&q.one(2)?1:0;d.count=q.one(3)?q.k(24,64):q.k(q.one(9)?0:1,9);for(uint32_t i=0;i<d.count;++i){auto&p=d.parts[i];p.center=q.v(-2,2);p.radius=q.v(.05f,.9f);p.drift=q.v(-.5f,.5f);p.start=q.f(0,1);p.duration=q.f(.3f,6);p.period=q.one(2)?p.duration+q.f(0,3):0;p.density=q.f(0,3);p.temperature=q.f(0,2);p.emission=q.v(0,4);p.noise=q.f(0,1);p.frequency=q.f(1,6);p.shape=PartShape(q.k(0,5));p.minDetail=q.one(3)?q.k(0,3):0;p.maskBits=d.maskCount?q.k(0,(1<<d.maskCount)-1):0;p.seed=q.k(0,999);}
 if(q.one(25))d.scale=-1;return d;}
RenderSettings how(Rng&q,Dev&d,std::array<functional::ScreenQualityState,3>&st,bool batch){RenderSettings s;s.steps=q.k(1,128);s.shadowSteps=q.k(0,8);s.maxDistance=q.f(1,1000);s.ambient=q.f(0,2);s.shadowDistance=q.f(0,60);s.anisotropy=q.f(-.8f,.8f);s.scatterFill=q.f(0,1);s.adaptiveHotWeight=q.k(0,8);
 for(int n=q.k(0,4);n-->0;){PointLight p;p.position=q.v(-9,9);p.color=q.v(0,3);p.radius=q.f(.1f,30);p.intensity=q.f(0,9);if(q.one(60))p.radius=-1;s.pointLights.push_back(p);}
 auto&p=s.screenQuality;p.enabled=q.k(0,1);p.continuous=q.k(0,1);p.transition=q.f(.05f,.4f);if(q.one(3)){p.tier1Pixels=q.f(5,60);p.minSteps=q.k(1,30);p.maxSteps=q.k(30,128);p.maxTier=q.k(0,3);p.maxShadowSteps=q.k(0,8);}
 s.batchMinPrimarySteps=q.k(1,40);s.batchTileCulling=q.k(0,1);if(!batch||q.one(40)){s.spatialFunctionCulling=q.k(0,1);s.forceSpatialFunctionCulling=q.k(0,1);s.filteredContinuousLod=q.k(0,1);s.filteredFirstTransition=q.k(0,1);if(q.k(0,1))s.screenQualityState=&st[q.k(0,2)];}
 s.timingQuality.enabled=q.k(0,3)!=0;s.timingQuality.targetMs=q.one(9)?q.f(.1f,9):2;s.timingQuality.maxAge=q.one(9)?8:16;s.timingQualityKey=q.k(0,11);if(q.one(3))s.timingQualityKey=1+q.k(0,1);
 if(q.one(60))s.steps=q.one(2)?0:200;if(q.one(60))s.shadowSteps=9;if(q.one(60))s.maxDistance=0;if(q.one(80))p.tier1Pixels=-1;if(q.one(80))s.timingQuality.targetMs=0;if(q.one(80))s.anisotropy=NAN;return s;}
}
std::string RUN(unsigned seed,int steps){Rng q;q.r.seed(seed);Dev d;d.about.backend=q.one(20)?gfx::Backend::GL33:q.one(3)?gfx::Backend::Metal:gfx::Backend::Vulkan;if(q.one(30))d.uniforms=8;d.scopes=q.k(0,4)!=0;d.dice=seed*7+1;
 std::string log;const auto say=[&](const char*f,auto...a){char b[500];snprintf(b,500,f,a...);log+=b;};
 auto budget=d.acquireGpuAllocationBudget();if(q.one(6))budget->setLimit(size_t(q.k(1,60))<<20);
 GpuGasGrid grid;Config c;c.dimension=uint32_t(q.k(8,20));c.origin=q.v(-3,0);c.cellSize=q.f(.1f,.4f);bool there=grid.init(d,c);Source so;so.position=c.origin+float3{1,1,1};if(there)grid.setSources({so});
 std::array<gfx::TextureHandle,2>col,dep;std::array<int,2>W{q.k(1,900),q.k(200,900)},H{q.k(1,500),q.k(100,500)};for(int i=0;i<2;++i){gfx::TextureDesc t;t.width=W[i];t.height=H[i];t.format=q.one(30)?gfx::PixelFormat::RGBA8:gfx::PixelFormat::RGBA16F;col[i]=d.createTexture(t);t.format=gfx::PixelFormat::Depth;dep[i]=d.createTexture(t);}
 std::array<functional::ScreenQualityState,3>st{};d.fails=q.one(3)?q.k(1,80):0;
 std::vector<functional::Definition>defs;for(int i=0;i<4;++i)defs.push_back(def(q));Material mat;mat.smokeDetail=q.f(0,1);mat.emberIntensity=q.f(0,1);
 {GpuVolumeRenderer r;for(int n=0;n<steps;++n){
  if(there&&q.one(3))grid.step();
  render::PostFrame f{};int size=q.one(12)?q.k(0,1):1;f.width=W[size];f.height=H[size];if(q.one(60))f.width+=1;if(q.one(90))f.height=0;
  const float3 eye=q.v(-9,9);f.cameraPos=eye;auto p=render::mat4::perspective(q.f(.5f,1.4f),float(W[size])/float(H[size]),.1f,q.f(50,500),true);auto look=render::mat4::lookAt(eye,q.v(-2,2),{0,1,0});f.viewProj=p*look;f.hasRelativeViewProj=q.k(0,1);if(f.hasRelativeViewProj)f.relativeViewProj=p*render::mat4::lookAt({0,0,0},q.v(-2,2)-eye,{0,1,0});if(q.one(60))f.viewProj.m[3]=NAN;if(q.one(60))for(auto&x:f.viewProj.m)x=1;
  f.lighting.sunDir=q.v(-1,1);f.lighting.sunColor=q.v(0,3);f.lighting.sunIntensity=q.one(60)?-1:q.f(0,9);
  auto color=col[size],depth=dep[size];if(q.one(50))color={};if(q.one(50))depth=color;auto m=mat;if(q.one(50))m.extinction=-1;
  gfx::TextureHandle out;int op=q.k(0,9);bool batch=op>6;auto s=how(q,d,st,batch);float sec=q.one(40)?-1:q.f(0,9);
  if(op==9&&q.one(20)){r.shutdown();}else if(op==8&&q.one(20))r.releaseTimingQuality(q.k(0,3));
  else if(op<2)out=r.draw(d,grid,f,color,depth,m,s,q.one(40)?float3{2,1,1}:q.v(0,1));
  else if(op<5)out=r.drawFunctional(d,defs[q.k(0,3)],sec,q.k(0,q.one(30)?5:3),f,color,depth,m,s);
  else if(op<7){functional::HybridSettings h;h.gasDensity=q.f(0,1);h.flowSeconds=q.one(2)?0:.07f;if(q.one(40))h.heatWidth=-1;out=q.k(0,1)?r.drawHybridContinuous(d,grid,defs[q.k(0,3)],sec,q.f(0,3),f,color,depth,m,s,h):r.drawHybrid(d,grid,defs[q.k(0,3)],sec,q.k(0,3),f,color,depth,m,s);}
  else{functional::BatchSource b[9];int k=q.k(0,q.one(20)?9:5);for(int i=0;i<k;++i)b[i]={&defs[q.k(0,3)],q.f(0,9),q.f(0,3),q.one(2)};out=r.drawFunctionalBatch(d,b,k,f,color,depth,m,s);}
  Material tint;fx::LiveFxAppearance ap;ap.tint={q.f(0,1),q.f(0,1),q.f(0,1),q.f(0,1)};if(q.one(9))ap.size=2;bool ti=composeLiveVolumeMaterial(m,ap,tint);uint64_t th=0;if(ti){Dev z;z.bytes(&tint,sizeof tint);th=z.hash;}
  say("%d %d -> %u '%s' %zu %llu %llu %llu %d%u%d%u%d%u %d %llx | %llx\n",n,op,out.id,r.error().c_str(),r.allocatedBytes(),(long long)r.functionalUploads(),(long long)r.functionalBusyRejects(),(long long)r.dispatches(),st[0].initialized,st[0].tier,st[1].initialized,st[1].tier,st[2].initialized,st[2].tier,s.valid(),(long long)th,(long long)d.hash);
  auto bs=budget->stats();say("  %zu %zu %zu %llu\n",bs.active,bs.retiring,bs.peak,(long long)bs.denied);
  if(!q.one(4)){++d.fence;}if(d.fence>d.completed+1&&!q.one(3))d.completed=d.fence-1-q.k(0,int(std::min<uint64_t>(3,d.fence-d.completed-2)));if(q.one(200))d.fence=0;else if(!d.fence)d.fence=d.completed+1;if(q.one(150))d.healthy=!d.healthy;else if(!d.healthy)d.healthy=true;d.shared=!q.one(100);
  while(!d.tags.empty()&&!q.one(3)){d.times.push_back({d.tags.front(),q.one(20)?-1.:q.f(0,1)<.5f?q.f(.1f,1):q.f(2,9),!q.one(20)});d.tags.erase(d.tags.begin());}
 }}
 grid.shutdown();auto bs=budget->stats();say("end %zu %zu %llx\n",bs.active,bs.retiring,(long long)d.hash);return log;}
double CLOCK(int kind){Rng q;q.r.seed(5);Dev d;d.about.backend=gfx::Backend::Vulkan;GpuGasGrid grid;grid.init(d,{});grid.step();gfx::TextureDesc t;t.width=640;t.height=360;t.format=gfx::PixelFormat::RGBA16F;auto c=d.createTexture(t);t.format=gfx::PixelFormat::Depth;auto z=d.createTexture(t);auto e=def(q);while(!e.valid()||e.count<20)e=def(q);auto e2=e;e2.count=8;
 GpuVolumeRenderer r;render::PostFrame f{};f.width=640;f.height=360;f.viewProj=render::mat4::perspective(1,1.7f,.1f,100,true)*render::mat4::lookAt({0,1,9},{0,0,0},{0,1,0});RenderSettings s;s.screenQuality.enabled=kind>0;functional::BatchSource b[4]={{&e2,1,3},{&e2,2,2},{&e2,3,3},{&e2,1.5f,3}};
 double best=1e9;for(int k=0;k<30;++k){auto a=std::chrono::steady_clock::now();for(int i=0;i<200;++i){++d.fence;d.completed=d.fence-1;kind==0?r.draw(d,grid,f,c,z,{},s):kind==1?r.drawFunctional(d,e,1.5f,3,f,c,z,{},s):kind==2?r.drawHybrid(d,grid,e,1.5f,3,f,c,z,{},s):r.drawFunctionalBatch(d,b,4,f,c,z,{},s);}best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/200);}if(!r.error().empty())puts(r.error().c_str());return best;}

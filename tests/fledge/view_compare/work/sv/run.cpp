#include "tests/fledge/trace_device.h"
#include "engine/fx/SpectraSceneVolumeWorld.h"
#include "engine/fx/SpectraSharedSdfGpuCache.h"
#include <random>
#include <chrono>
#include <set>
using namespace nemi; using namespace nemi::spectra; using namespace nemi::spectra::volume;
namespace {
struct Dev:TraceDevice{std::vector<uint64_t>tags;bool shared=true;int uniforms=9;
 bool supportsStorageUniformCompute(uint32_t n)const override{return int(n)<=uniforms;}bool supportsStorageTexture(gfx::PixelFormat,gfx::TextureDimension)const override{return true;}
 bool canUpdateSharedBuffers()const override{return shared;}
 bool beginGpuScope(uint64_t t)override{bool r=TraceDevice::beginGpuScope(t);if(r)tags.push_back(t);return r;}};
struct Rng{std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}float f(float a,float b){return a+(b-a)*float(r()%10007)/10006.f;}bool one(int n){return k(1,n)==1;}float3 v(float a,float b){float x=f(a,b),y=f(a,b),z=f(a,b);return{x,y,z};}};
functional::Definition def(Rng&q){using namespace functional;Definition d;d.origin=q.v(-3,3);d.drift=q.v(-.3f,.3f);d.scale=q.f(.3f,3);d.timeScale=q.f(.5f,2);d.strength={q.f(0,1),q.f(.5f,1),q.f(0,1),.5f};d.envelopeDuration=q.f(1,20);
 d.maskCount=0;d.count=q.k(1,9);for(uint32_t i=0;i<d.count;++i){auto&p=d.parts[i];p.center=q.v(-2,2);p.radius=q.v(.05f,.9f);p.drift=q.v(-.5f,.5f);p.start=q.f(0,1);p.duration=q.f(.3f,6);p.density=q.f(0,3);p.temperature=q.f(0,2);p.emission=q.v(0,4);p.noise=q.f(0,1);p.frequency=q.f(1,6);p.shape=PartShape(q.k(0,5));p.seed=q.k(0,999);}
 if(q.one(30))d.scale=-1;return d;}
Source src(Rng&q){Source s;s.position=q.v(-1,3);s.radius=q.f(.2f,1);s.smoke=q.f(0,20);s.temperature=q.f(0,4);if(q.one(80))s.radius=-1;return s;}
Asset ass(Rng&q){Asset a;auto&c=a.simulation;c.dimension=uint32_t(q.k(8,14));c.origin=q.v(-3,0);c.cellSize=q.f(.1f,.5f);c.pressureIterations=uint32_t(q.k(0,6));c.wind=q.v(-1,1);c.gravity=q.v(-2,1);if(q.one(40))c.cellSize=0;
 for(int n=q.k(0,q.one(20)?5:3);n-->0;){AuthoredLight l;l.position=q.v(-3,3);l.color=q.v(0,2);l.radius=q.f(.2f,9);l.intensity=q.f(0,5);if(q.one(60))l.radius=-1;a.lights.push_back(l);}
 for(int n=q.one(30)?q.k(14,17):q.k(0,4);n-->0;)a.sources.push_back(src(q));if(q.k(0,1))a.impulse=src(q);a.impulseSeconds=q.one(40)?2:q.f(.01f,1);if(q.one(5))a.obstacle=q.one(5)?"content/bad.sdfbin":q.one(3)?"content/none.sdfbin":"content/ok.sdfbin";
 a.physisWindResponse=q.k(0,1)?q.f(0,3):0;a.physisGravityBlend=q.k(0,1)?q.f(0,1):0;if(q.one(60))a.physisWindResponse=-1;a.attachment=q.one(50)?"none":q.one(3)?"world":q.k(0,1)?"follow":"trail";return a;}
fx::StaticSdfVolume field(Rng&q,int n){fx::StaticSdfVolume s;s.dimension=uint32_t(n);s.origin=q.v(-3,0);s.spacing=q.f(.2f,.8f);s.samples.resize(size_t(n)*n*n);for(auto&x:s.samples)x=q.f(-1,2);return s;}
std::string jparts(Rng&q,bool deep){char b[900];snprintf(b,900,R"({"version":2,"nodes":[{"id":"spawn","type":"Spawn","properties":{"burst":%d}},{"id":"init","type":"Initialize","properties":{"life":%.2f,"speed":%.1f,"size":0.3,"spread":0%s}},{"id":"out","type":"VolumetricParticleOutput","properties":{"density":%.2f,"emission":%.2f,"steps":%d,"depthAware":%s}}],"links":[{"from":"spawn","to":"init"},{"from":"init","to":"out"}],"outputs":["out"]})",
  q.k(1,64),q.f(.03f,1),q.f(0,3),q.one(12)?R"(,"texture":"fire.png")":"",q.f(1,4),q.f(0,3),q.k(4,16),deep?"true":"false");return b;}
unsigned bit(float x){unsigned u;memcpy(&u,&x,4);return x==0?0:u;}
struct Bench{Dev d;Rng q;std::string log;std::shared_ptr<gfx::GpuAllocationBudget>budget;gfx::TextureHandle col,dep;int W=320,H=200;
 void say(const char*f,...){char b[900];va_list a;va_start(a,f);vsnprintf(b,900,f,a);va_end(a);log+=b;}
 Bench(unsigned seed){q.r.seed(seed);d.dice=seed*7+1;d.about.backend=q.one(60)?gfx::Backend::GL33:q.one(3)?gfx::Backend::Metal:gfx::Backend::Vulkan;d.scopes=q.k(0,3)!=0;budget=d.acquireGpuAllocationBudget();if(q.one(8))budget->setLimit(size_t(q.k(1,60))<<20);
  gfx::TextureDesc t;t.width=W;t.height=H;t.format=gfx::PixelFormat::RGBA16F;col=d.createTexture(t);t.format=gfx::PixelFormat::Depth;dep=d.createTexture(t);}
 void odds(){d.fails=q.one(4)?q.k(1,40):0;}
 void frame(){auto bs=budget->stats();say("  %zu %zu %zu %llu %llx\n",bs.active,bs.retiring,bs.peak,(long long)bs.denied,(long long)d.hash);
  if(!q.one(4))++d.fence;if(d.fence>d.completed+1&&!q.one(3))d.completed=d.fence-1-q.k(0,int(std::min<uint64_t>(3,d.fence-d.completed-2)));if(q.one(200))d.fence=0;else if(!d.fence)d.fence=d.completed+1;if(q.one(150))d.healthy=!d.healthy;else if(!d.healthy)d.healthy=true;d.shared=!q.one(60);
  while(!d.tags.empty()&&!q.one(3)){d.times.push_back({d.tags.front(),q.f(.1f,5),!q.one(20)});d.tags.erase(d.tags.begin());}}
 render::PostFrame post(){render::PostFrame f{};f.width=W;f.height=H;if(q.one(60))f.width+=1;if(q.one(90))f.height=0;const float3 eye=q.v(-14,14);f.cameraPos=eye;f.viewProj=render::mat4::perspective(q.f(.5f,1.4f),1.6f,.1f,200,true)*render::mat4::lookAt(eye,q.v(-2,2),{0,1,0});if(q.one(90))f.viewProj.m[3]=NAN;f.lighting.sunDir=q.v(-1,1);f.lighting.sunIntensity=q.f(0,4);return f;}
 fx::SpectraFxView view(){auto p=render::mat4::perspective(1,1.6f,.1f,200,true);fx::SpectraFxView v;v.eye=q.v(-9,9);v.right={1,0,0};v.up={0,1,0};v.viewProj=p*render::mat4::lookAt(v.eye,{0,0,0},{0,1,0});v.width=W;v.height=H;if(q.one(60))v.width=0;return v;}
 fx::LiveFxAppearance look(){fx::LiveFxAppearance a;if(q.one(4))return a;a.tint={q.f(0,1),q.f(0,1),q.f(0,1),q.f(0,1)};if(q.one(4))a.size=q.f(.5f,2);if(q.one(20))a.tint[0]=2;return a;}
 void targets(const std::vector<fx::LiveFxTarget>&l){for(auto&t:l)say("  T %llu %llu %u %u %s %x\n",(long long)t.publication,(long long)t.version,t.particles,t.cells,t.name.c_str(),bit(t.appearance.tint[1]));}
};
}
void SDF(Bench&b,int steps){auto&q=b.q;std::vector<std::vector<uint32_t>>kinds;for(int i=0;i<14;++i){int n=q.one(6)?q.k(20,40):q.k(3,14);std::vector<uint32_t>w(9+size_t(n)*n*n);for(size_t k=0;k<w.size();k+=q.k(1,40))w[k]=q.r();w[4]=n;if(q.one(20))w[4]=q.k(0,70);if(q.one(40))w.resize(q.k(0,10));kinds.push_back(w);}
 SharedSdfGpuCache cache(b.d,q.k(0,3)!=0);std::vector<std::shared_ptr<SharedSdfGpuPayload>>held;
 for(int n=0;n<steps*3;++n){b.odds();for(int i=q.k(0,6);i-->0;){int op=q.k(0,9);if(op<4){auto p=cache.acquire(b.d,q.one(40)?nullptr:b.budget,kinds[q.k(0,13)]);b.say("a %d",bool(p));if(p){b.say(" %u %u %d %zu",p->buffer().id,p->offsetWords(),p->packed(),p->bytes());held.push_back(p);}b.say("\n");}
   else if(op<7&&!held.empty()){int k=q.k(0,int(held.size())-1);held[k]=held.back();held.pop_back();}else if(!held.empty()){auto&p=held[q.k(0,int(held.size())-1)];if(op==7)p->markUsed();else b.say("u %d\n",p->ensureUploaded());}}
  if(q.one(30))held.clear();b.say("%zu %zu %zu %zu %zu\n",cache.livePayloadBytes(),cache.atlasBytes(),cache.atlasPages(),cache.liveBytes(),cache.liveEntries());b.frame();}held.clear();b.frame();}
fx::SdfResourceReader reader(Rng&q){std::string ok;fx::encodeSdfBinary(field(q,q.k(3,9)),ok);return [ok](const std::string&p,std::string&o){if(p=="content/none.sdfbin")return false;o=p=="content/ok.sdfbin"?ok:"zzz";return true;};}
void CLOUDS(Bench&b,int steps){auto&q=b.q;auto read=reader(q);std::vector<Json>graphs;std::vector<bool>deep;for(int i=0;i<4;++i){deep.push_back(q.k(0,1));graphs.push_back(Json::parse(q.one(12)?std::string(R"({"version":2,"nodes":[]})"):jparts(q,deep.back())));}
 std::map<int,SceneVolumetricParticleSource>s;SceneVolumetricParticleWorld w;uint64_t old=0;
 for(int n=0;n<steps;++n){b.odds();for(int i=q.k(0,2);i-->0;){int id=q.k(0,q.one(6)?19:5);if(q.one(3)){s.erase(id);continue;}auto&r=s[id];int g=q.k(0,3);r.identity=q.one(60)?"":"e"+std::to_string(id);r.effect="fx"+std::to_string(q.k(0,2));r.revision=q.k(0,2);r.position=q.v(-4,4);if(q.one(40))r.position.x=NAN;r.direction=q.v(-1,1);r.graph=q.one(50)?nullptr:&graphs[g];r.depthAware=deep[g]!=q.one(20);r.scale=q.one(30)?2:1;r.parameters.clear();if(q.one(12))r.parameters["power"]=1;}
  if(q.one(20))for(int i=0;i<18;++i){auto&r=s[i];if(r.effect.empty()){r.identity="e"+std::to_string(i);r.effect="many";r.graph=&graphs[0];r.depthAware=deep[0];}}else if(s.size()>8&&q.one(2))s.clear();
  std::vector<SceneVolumetricParticleSource>l;for(auto&[k,r]:s)l.push_back(r);if(q.one(40)&&!l.empty())l.push_back(l[0]);if(q.k(0,1))std::reverse(l.begin(),l.end());
  w.synchronize(b.d,l,read);b.say("sync %d %d '%s'\n",w.active(),w.hasDepth(),w.error().c_str());
  w.prepare(b.view(),q.one(30)?-1:q.f(0,.05f));b.say("step '%s'\n",w.error().c_str());auto t=w.liveAppearanceTargets();b.targets(t);
  if(!t.empty()&&q.k(0,1)){auto&x=t[q.k(0,int(t.size())-1)];bool ok=w.publishLiveAppearance(q.one(9)?old:x.publication,x.version+(q.one(9)?1:0),b.look());old=x.publication;auto y=w.liveAppearanceTarget(x.publication);b.say("pub %d %d %llu\n",ok,bool(y),y?(long long)y->version:0);}
  gfx::PassDesc p;p.colorTarget=b.col;p.depthTarget=b.dep;b.d.beginPass(p);if(!q.one(9))w.drawInline();b.d.endPass();if(!q.one(9)){auto f=b.post();auto o=w.composeDepth(b.d,f,q.one(50)?gfx::TextureHandle{}:b.col,b.dep);b.say("out %u '%s'\n",o.id,w.error().c_str());}
  b.say("ready %d\n",w.liveAppearanceFrameReady());if(q.one(60)){w.clear();b.say("clear\n");}b.frame();}w.clear();b.frame();}
void SCENE(Bench&b,int steps){auto&q=b.q;auto read=reader(q);std::vector<Asset>assets;std::vector<functional::SceneFunctionalAsset>fields;std::vector<SceneHybridDefinition>hyb;
 for(int i=0;i<5;++i)assets.push_back(ass(q));for(int i=0;i<4;++i){functional::SceneFunctionalAsset a;a.definition=def(q);a.level=q.f(0,3);a.filtered=q.k(0,1);fields.push_back(a);bool deep=q.k(0,1);SceneHybridDefinition h{Json::parse(jparts(q,deep)),{},deep!=q.one(20)};h.coupling.drag=q.k(0,1)?q.f(0,4):0;if(q.k(0,1))h.coupling.deposit=q.v(0,1);hyb.push_back(h);}
 SceneVolumeWorld w;DataInterfaceRegistry reg;auto wind=std::make_shared<float>(1);reg.bind("physis",[wind](std::string_view c,render::float3 p,float&o){if(c=="wind_y"&&*wind<0)return false;if(c[0]=='g'&&*wind>.5f)return false;o=*wind*float(c.back()-'w')+p.x*.1f;return true;});
 for(int i=0;i<3;++i)b.say("reg %d\n",w.registerFunctionalAsset("f"+std::to_string(i),fields[i]));std::map<int,SceneVolumeSource>s;std::map<int,functional::SceneFunctionalSource>fs;uint64_t old=0;
 for(int n=0;n<steps;++n){b.odds();for(int i=q.k(0,2);i-->0;){int id=q.k(0,q.one(4)?7:3);if(q.one(4)){s.erase(id);continue;}bool is=s.count(id);auto&r=s[id];r.anchor=q.one(3)?q.v(-4,4):r.anchor+q.v(-.6f,.6f);if(q.one(90))r.anchor.x=NAN;if(is&&!q.one(5))continue;
    r.identity=q.one(60)?"":"e"+std::to_string(id);r.effect="fx"+std::to_string(q.k(0,2));r.revision=q.k(0,2);r.asset=q.one(50)?nullptr:&assets[q.k(0,4)];r.hybrid=q.k(0,1)?&hyb[q.k(0,3)]:nullptr;r.analytic=q.one(3)?&fields[q.k(0,3)]:nullptr;r.scale=q.one(4)?(q.one(9)?0:q.f(.3f,3)):1;r.direction=q.v(-1,1);r.parameters.clear();if(q.one(20))r.parameters["power"]=1;}
  std::vector<SceneVolumeSource>l;for(auto&[k,r]:s)l.push_back(r);if(q.one(40)&&!l.empty())l.push_back(l[0]);if(q.k(0,1))std::reverse(l.begin(),l.end());
  w.synchronize(b.d,l,read);b.say("sync %zu %d %d %d %zu '%s'\n",w.size(),w.active(),w.renderable(),w.hasDepthParticles(),w.bytes(),w.error().c_str());
  if(q.one(3)){for(int i=q.k(0,3);i-->0;){int id=q.k(0,11);if(q.one(3))fs.erase(id);else fs[id]={"f"+std::to_string(id),"f"+std::to_string(q.k(0,q.one(20)?3:2)),uint32_t(q.k(0,1)),q.v(-6,6),q.f(.5f,2)};}std::vector<functional::SceneFunctionalSource>k;for(auto&[i,r]:fs)k.push_back(r);bool ok=w.synchronizeFunctional(k);b.say("fields %d '%s'\n",ok,w.error().c_str());}
  if(q.one(15)){Material m;m.extinction=q.one(5)?-1:q.f(1,9);RenderSettings r;r.steps=q.k(8,100);r.screenQuality.enabled=q.k(0,1);r.screenQuality.minSteps=q.k(1,40);r.batchMinPrimarySteps=q.k(1,40);if(q.one(9))r.filteredContinuousLod=true;b.say("set %d\n",w.setFunctionalSettings(m,r));}
  *wind=q.f(-1,1);w.applyEnvironment(q.one(4)?nullptr:&reg);if(q.k(0,1))w.setView(b.view());if(q.one(3))b.say("dep %d\n",w.deposit("e"+std::to_string(q.k(0,4)),src(q)));
  w.step(q.one(40)?-1:q.one(30)?1:q.f(0,.06f));auto gv=w.view("e"+std::to_string(q.k(0,4)));b.say("step %zu '%s' view %d %u %llu %x\n",w.bytes(),w.error().c_str(),gv.valid(),gv.cells.id,(long long)gv.tick,bit(gv.origin.x));
  auto t=w.liveAppearanceTargets();b.targets(t);if(!t.empty()&&q.k(0,1)){auto&x=t[q.k(0,int(t.size())-1)];bool ok=w.publishLiveAppearance(q.one(9)?old:x.publication,x.version+(q.one(9)?1:0),b.look());old=x.publication;auto y=w.liveAppearanceTarget(x.publication);b.say("pub %d %d %llu\n",ok,bool(y),y?(long long)y->version:0);}
  gfx::PassDesc p;p.colorTarget=b.col;p.depthTarget=b.dep;b.d.beginPass(p);if(!q.one(9))w.drawParticles();b.d.endPass();
  for(int v=q.one(6)?0:q.one(4)?q.k(2,6):1;v-->0;){auto f=b.post();auto o=w.compose(b.d,f,q.one(50)?gfx::TextureHandle{}:b.col,b.dep,uint64_t(v));auto&a=w.functionalStats();b.say("out %u '%s' %zu %zu %zu %zu\n",o.id,w.error().c_str(),a.tracked,a.visible,a.admitted,a.deferred);}
  if(q.one(9)){std::set<uint64_t>k;if(q.k(0,1))k.insert(1);w.retainViews(k);}
  for(auto&[k,e]:w.effectErrors())b.say("  E %s '%s'\n",k.c_str(),e.c_str());b.say("ready %d\n",w.liveAppearanceFrameReady());if(q.one(60)){w.clear();b.say("clear\n");}b.frame();}w.clear();b.frame();}
void ONE(Bench&b,int steps){auto&q=b.q;auto read=reader(q);VolumeInstance v;for(int n=0;n<steps;++n){b.odds();if(n==0||q.one(12)){auto a=ass(q);functional::SceneFunctionalAsset f;f.definition=def(q);bool ok=v.init(b.d,a,q.v(-3,3),q.one(9)?fx::SdfResourceReader{}:read,q.one(3)?q.f(.3f,3):1,q.one(3)?&f:nullptr);b.say("init %d\n",ok);}
  int op=q.k(0,12);bool ok=true;if(op<4)ok=v.step();else if(op<6)ok=v.follow(q.v(-4,4));else if(op==6)ok=v.trigger();else if(op==7&&q.one(3))ok=v.clear(q.k(0,1));else if(op==8)ok=v.deposit(src(q));else if(op==9&&q.one(6)){v.shutdown();}
  else{auto f=b.post();gfx::TextureHandle o;if(op==10){functional::SceneFunctionalAsset fa;fa.definition=def(q);fa.level=q.f(0,3);fa.filtered=q.k(0,1);o=v.drawMixed(b.d,f,b.col,b.dep,fa,q.f(0,4),q.k(0,2));}else o=v.draw(b.d,f,b.col,b.dep,q.k(0,6));b.say("out %u\n",o.id);}
  auto c=v.center();b.say("%d %d '%s' %zu %d %d %x %x\n",op,ok,v.error().c_str(),v.bytes(),v.hasImpulse(),v.published(),bit(c.x),bit(c.z));for(auto&p:v.renderSettings().pointLights)b.say(" L%x",bit(p.position.y));b.frame();}}
std::string RUN(unsigned seed,int steps){Bench b(seed);switch(seed%4){case 0:SDF(b,steps);break;case 1:CLOUDS(b,steps);break;case 2:SCENE(b,steps);break;default:ONE(b,steps);}auto bs=b.budget->stats();b.say("end %zu %zu %llx\n",bs.active,bs.retiring,(long long)b.d.hash);return b.log;}
double CLOCK(int kind){Bench b(kind==0?900:kind==1?901:902);b.d.about.backend=gfx::Backend::Vulkan;b.d.fails=0;Rng&q=b.q;q.r.seed(3);std::vector<Asset>as(4);for(int i=0;i<4;++i){as[i].simulation.dimension=8;as[i].attachment="follow";as[i].sources={Source{}};}Json g=Json::parse(jparts(q,true));
 SceneVolumeWorld w;SceneVolumetricParticleWorld c;std::vector<SceneVolumeSource>l;std::vector<SceneVolumetricParticleSource>m;for(int i=0;i<4;++i){SceneVolumeSource s;s.identity="e"+std::to_string(i);s.effect="x";s.asset=&as[i];l.push_back(s);}for(int i=0;i<16;++i){SceneVolumetricParticleSource s;s.identity="e"+std::to_string(i);s.effect="x";s.graph=&g;s.depthAware=true;m.push_back(s);}
 auto f=b.post();f.width=b.W;f.height=b.H;double best=1e9;for(int k=0;k<12;++k){auto a=std::chrono::steady_clock::now();for(int i=0;i<60;++i){++b.d.fence;b.d.completed=b.d.fence-1;if(kind==0){for(auto&s:l)s.anchor.x+=.01f;w.synchronize(b.d,l,{});w.applyEnvironment(nullptr);w.step(1/60.f);}else if(kind==1){w.synchronize(b.d,l,{});w.step(1/60.f);w.compose(b.d,f,b.col,b.dep);}else{c.synchronize(b.d,m,{});c.prepare(b.view(),1/60.f);c.composeDepth(b.d,f,b.col,b.dep);}}best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-a).count()/60);}if(!w.error().empty()||!c.error().empty())puts((w.error()+c.error()).c_str());return best;}

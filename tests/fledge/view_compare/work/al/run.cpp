#include "tests/fledge/trace_device.h"
#include "engine/fx/SpectraGpuVmDispatch.h"
#include "engine/fx/SpectraGpuParticleSlots.h"
#include "engine/fx/SpectraFunctionAssets.h"
#include "engine/fx/SpectraFxGpuEmitterLibrary.h"
#include "engine/fx/VfxGraph.h"
#include <random>
#include <chrono>
using namespace nemi; using namespace nemi::spectra; using namespace nemi::spectra::gpu_program;
namespace {
struct Dev:TraceDevice{bool shared=true;int uniforms=9;bool supportsStorageUniformCompute(uint32_t n)const override{return int(n)<=uniforms;}bool canUpdateSharedBuffers()const override{return shared;}void dispatch(uint32_t x,uint32_t y)override{dispatchChecked(x,y);}};
struct Rng{std::mt19937 r;int k(int a,int b){return a+int(r()%unsigned(b-a+1));}float f(float a,float b){return a+(b-a)*float(r()%10007)/10006.f;}bool one(int n){return k(1,n)==1;}};
Rng q;std::string lg;
void say(const char*f,...){char b[1500];va_list a;va_start(a,f);vsnprintf(b,1500,f,a);va_end(a);lg+=b;}
std::array<float,8>vals(){std::array<float,8>v;for(auto&x:v)x=q.one(4)?0.f:q.one(9)?-0.f:q.f(-9,9);if(q.one(25))v[q.k(0,7)]=q.one(2)?NAN:2e7f;return v;}
template<class I>I spoil(I i){if(q.one(12))i.generation+=q.k(-1,1);if(q.one(40))i={};if(q.one(60))i.slot=q.k(0,40);return i;}
uint64_t mix(const SourceParameters&p){TraceDevice d;d.bytes(p.particleBuffer().data(),p.particleBuffer().size()*48);return d.hash;}
void slots(int steps){Dev d;d.about.backend=q.one(15)?gfx::Backend::GL33:q.k(0,1)?gfx::Backend::Metal:gfx::Backend::Vulkan;d.uniforms=q.one(15)?8:9;d.dice=q.r();
 const int S=q.k(0,6),P=q.k(1,24);ParticleSlots s(S,P);std::vector<SourceId>src;std::vector<ParticleId>pa;VmPass pass;gfx::BufferDesc bd;bd.type=gfx::BufferType::Storage;bd.size=64*30;auto states=d.createBuffer(bd);
 if(q.one(3))for(int i=0;i<P;++i)if(q.one(3)){
#ifdef OLD
  s.slots_[i].generation=~0u-q.k(0,1);
#else
  s.places_[i*2]=~0u-q.k(0,1);
#endif
 }
 if(q.one(3))for(int i=0;i<S;++i)if(q.one(2)){
#ifdef OLD
  s.parameters_.sources_[i].generation=~0u-q.k(0,1);
#else
  s.parameters_.sources_[i*10+8]=~0u-q.k(0,1);
#endif
 }
 for(int n=0;n<steps;++n){auto&p=s.parameters();int op=q.k(0,15);d.fails=q.one(5)?q.k(1,300):0;d.healthy=!q.one(30);d.shared=!q.one(30);
  if(op<2){auto i=p.create(vals());say("c %d %d %u\n",i.valid(),int(i.slot),i.generation);if(i.valid())src.push_back(i);}
  else if(op<6&&!src.empty()){auto i=s.acquire(spoil(src[q.k(0,int(src.size())-1)]));say("a %d %u\n",int(i.slot),i.generation);if(i.valid())pa.push_back(i);}
  else if(op==6&&!src.empty()){auto i=spoil(src[q.k(0,int(src.size())-1)]);auto v=p.values(i);say("r %d %d %d %g\n",p.contains(i),bool(v),p.retire(i),v?(*v)[3]:0.);}
  else if(op==7&&!src.empty()){auto i=spoil(src[q.k(0,int(src.size())-1)]);int k=q.k(0,q.one(9)?9:7);float v=vals()[2];bool all=q.k(0,1);say("s %d\n",p.set(i,k,v,all));}
  else if(op==8&&!src.empty()){auto i=spoil(src[q.k(0,int(src.size())-1)]);auto v=vals();bool all=q.k(0,1);say("S %d\n",p.setAll(i,v,all));}
  else if(op<11&&!pa.empty()){auto i=spoil(pa[q.k(0,int(pa.size())-1)]);say("p %d %d %d\n",s.alive(i),s.needsSpawn(i),op==9?s.markSpawnSubmitted(i):s.release(i));}
  else if(op==11&&q.one(4)){int k=q.k(0,25);int w=q.k(0,3);auto i=src.empty()?SourceId{}:src[0];say("d %d\n",w==0?p.kill(k):w==1?p.acknowledgeSpawn(k):w==2?p.spawn(k,i):(p.clearParticles(),true));}
  else if(op==12&&q.one(3)){Payload c;c.statementCount=q.k(0,q.one(9)?66:9);c.instructionCount=q.k(0,q.one(9)?514:9);if(q.one(20))c.abiVersion=2;for(auto&x:c.statements)x={uint32_t(q.k(0,1)),uint32_t(q.k(0,4)),uint32_t(q.one(60)?q.k(0,40):q.k(0,15)),0,1,{}};for(auto&x:c.instructions)x={uint32_t(q.k(0,9)),uint32_t(q.one(60)?q.k(0,40):q.k(24,31)),q.f(0,1),0};uint32_t most=q.one(20)?0:q.one(20)?70000:q.k(1,30);if(q.one(20))d.fails=300;bool ok=pass.init(q.one(40)?nullptr:&d,c,most);say("i %d '%s'\n",ok,pass.reason().c_str());}
  else if(op>12){uint32_t n=q.k(0,q.one(9)?30:P);auto st=q.one(40)?program::Stage(2):program::Stage(q.k(0,1));float dt=q.one(30)?-1:q.one(40)?NAN:q.f(0,.1f);auto h=q.one(50)?gfx::BufferHandle{}:states;auto v=vals();bool ok=op==13?pass.dispatch(h,n,st,dt,v):pass.dispatchSources(h,n,st,dt,p);say("x %d %d '%s'\n",ok,pass.ready(),ok?"":pass.reason().c_str());uint32_t e=0;say(" e %d %u\n",pass.readErrors(e),pass.errorCounter().id);if(q.one(40)){pass.shutdown();say("down\n");}}
  say(" %u %u %u %llu %llx %llx\n",s.activeCount(),s.physicalPrefix(),s.capacity(),(long long)p.revision(),(long long)mix(p),(long long)d.hash);}
 pass.shutdown();say("end %llx\n",(long long)d.hash);}
const char*kFn[]={R"({"parameters":{"x":1},"nodes":[{"id":"x","type":"Parameter","name":"x"},{"id":"y","type":"Multiply","properties":{"a":{"$node":"x"},"b":2}}],"output":"y"})",R"({"parameters":{"x":1},"nodes":[{"id":"x","type":"Parameter","name":"x"},{"id":"y","type":"Multiply","properties":{"a":{"$node":"x"},"b":2.5}}],"output":"y"})",R"({"parameters":{},"nodes":[{"id":"c","type":"FunctionCall","properties":{"function":"f0","arguments":{"x":3}}}],"output":"c"})",R"({"parameters":{},"nodes":[{"id":"c","type":"FunctionCall","properties":{"function":"f1"}}],"output":"c"})",R"({"parameters":{},"nodes":[],"output":"y"})","7",R"({"parameters":{"x":1},"nodes":[{"id":"x","type":"Parameter","name":"q"}],"output":"x","returns":"number"})",R"({"parameters":{"x":1},"nodes":[{"id":"x","type":"SpriteOutput"}],"output":"x"})",R"({"parameters":{"x":[1,2]},"nodes":[{"id":"x","type":"Parameter","name":"x"}],"output":"x","returns":"vec2"})"};
std::string funs(int most){std::string s="{";int n=q.one(40)?q.k(30,34):q.k(0,most);for(int i=0;i<n;++i)s+=(i?",":"")+std::string("\"f")+std::to_string(n>9?i:q.one(5)?i+3:i)+"\":"+kFn[n>9?0:q.one(4)?q.k(3,8):q.k(0,2)];return s+"}";}
std::string lib(){std::string s="{\"version\":"+std::string(q.one(25)?"2":q.one(25)?"1.5":q.one(25)?"\"1\"":"1");if(!q.one(25))s+=",\"functions\":"+(q.one(25)?std::string("[]"):funs(4));if(q.one(5))s+=",\"description\":\"a\\u0042 я\"";if(q.one(20))s+=",\"zap\":1";if(q.one(20))s+=",\"it's\":1";return s+"}";}
const char*names[]={"a","fire-1","B_2","bad name","","../x"};
void libs(int steps){std::map<std::string,std::string>files;std::string asked;auto read=[&](const std::string&p,std::string&o){asked+=p+";";auto i=files.find(p);if(i==files.end())return false;o=i->second;return true;};
 FunctionLibraryAssets a(q.one(40)?FunctionLibraryAssets::Reader{}:read);fx::SpectraFxGpuEmitterLibrary g(q.one(40)?fx::SpectraFxGpuEmitterLibrary::FileReader{}:read);
 for(int n=0;n<steps;++n){int op=q.k(0,9);std::string name=names[q.one(8)?q.k(0,5):q.k(0,2)];
  if(op<2){files["fx/functions/"+name+".vfxfn.json"]=q.one(9)?"{\"version\":":q.one(60)?std::string(1100000,' '):lib();}else if(op==2){static const char*k[]={R"({"spawn":{"rate":5}})","{}","{","[]",R"({"version":1,"spawn":{"ratePerSecond":-4}})",R"({"version":1})",R"({"version":1,"lod":{"near":3}})",R"({"version":1,"backend":{}})"};files["fx/gpu/"+name+".gpu.json"]=k[q.k(0,7)];if(q.one(5))files.erase("fx/gpu/"+name+".gpu.json");}
  else if(op<5){auto r=a.load(name);say("f %d%d%d %s %zu\n",r.loaded,r.reloaded,r.lastGoodFallback,r.library.dump(-1).substr(0,300).c_str(),a.size());for(auto&e:r.errors)say("  '%s'\n",e.c_str());}
  else if(op==5&&q.one(3)){q.k(0,1)?a.invalidate(name):a.invalidate();q.k(0,3)?g.invalidate(name):g.invalidateAll();if(q.one(12))g.clear();}
  else if(op<8){auto r=g.load(name);auto f=g.find(name);say("g %d%d%d %llu '%s' %zu %d %g\n",r.valid,r.reloaded,r.fallback,(long long)r.revision,r.error.c_str(),g.size(),bool(f),f?double(f->config.spawning.particlesPerSecond):-1);if(q.k(0,1))g.invalidate(name);}
  else{Json graph=Json::parse("{\"version\":"+std::string(q.one(20)?"1":"2")+(q.one(4)?"":",\"functions\":"+(q.one(20)?std::string("3"):funs(3)))+",\"nodes\":[1.50]}");if(q.one(40))graph=Json::parse("[]");std::vector<std::string>e{"old"};Json l=Json::parse(lib());bool ok=op==8?mergeFunctionLibrary(graph,l,e,q.k(0,1)):validateFunctionLibrary(l,e);say("m %d %s\n",ok,graph.dump(-1).substr(0,900).c_str());for(auto&x:e)say("  '%s'\n",x.c_str());}
  if(!asked.empty())say(" asked %s\n",asked.c_str());asked.clear();}}
}
std::string RUN(unsigned seed,int steps){lg.clear();q.r.seed(seed);seed%2?slots(steps*2):libs(steps);return lg;}
double CLOCK(int kind){q.r.seed(1);Dev d;d.about.backend=gfx::Backend::Vulkan;ParticleSlots s(8,4096);auto a=s.parameters().create({});for(int i=0;i<4000;++i)s.acquire(a);VmPass p;p.init(&d,{},4096);std::vector<ParticleId>ids;
 Json l=Json::parse(std::string("{\"version\":1,\"functions\":{\"f0\":")+kFn[0]+",\"f1\":"+kFn[2]+"}}");std::vector<std::string>e;fx::SpectraFxGpuEmitterLibrary g([](const std::string&,std::string&o){o="{\"version\":1}";return true;});g.load("a");
 double best=1e9;for(int k=0;k<20;++k){auto t=std::chrono::steady_clock::now();int n=kind==0?2000:kind==3?100:200;for(int i=0;i<n;++i){if(kind==0){auto x=s.acquire(a);s.markSpawnSubmitted(x);s.release(x);}else if(kind==1)p.dispatchSources({5},4000,program::Stage::Update,.1f,s.parameters());else if(kind==2)g.load("a");else validateFunctionLibrary(l,e);}best=std::min(best,std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-t).count()/n);}return best;}

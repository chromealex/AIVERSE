#include "fake.h"
#include "engine/fx/ParticleSystem.h"
#include "engine/data/Json.h"
#include "engine/render/GpuResourceRetirement.h"
#include <random>
#include <memory>
namespace nemi { namespace {
using namespace fx;using render::float3;using render::float4;using U=unsigned long long;
struct R{std::mt19937 g;float f(float a,float b){return a+(b-a)*float(g()%100001)/100000.f;}int n(int k){return int(g()%unsigned(k));}float3 v(float a){float x=f(-a,a),y=f(-a,a),z=f(-a,a);return {x,y,z};}
 std::string num(float a,float b){char c[40];snprintf(c,40,"%g",f(a,b));return c;}
 std::string range(float a,float b){if(n(2))return num(a,b);float m=(a+b)/2;std::string x=num(a,m);return "["+x+","+num(m,b)+"]";}};
const char* names[]={"a","bird","cloud","dust","ember","none","bad"};
const char* pics[]={"builtin:soft","builtin:spark","builtin:ring","builtin:smoke","one","two","lost","builtin:odd"};
const char* forms[]={"builtin:cube","builtin:sphere","builtin:capsule","builtin:plane","builtin:quad","builtin:cylinder","rock","open","builtin:odd","gone"};
extern std::string graphOf(R&);
std::string emitter(R& r){std::string s="{";auto put=[&](std::string k,std::string v){if(s.size()>1)s+=",";s+="\""+k+"\":"+v;};auto q=[](std::string x){return "\""+x+"\"";};
 const char* shapes[]={"point","sphere","cone","box","disc","mesh","line","donut","hemisphere","ring"};int sh=r.n(10);put("shape",q(shapes[sh]));if(sh==5)put("mesh",q(forms[r.n(10)?r.n(8):r.n(10)]));
 put("radius",r.num(.1f,1));put("spread",r.num(0,90));if(1)put("burst",std::to_string(1+r.n(12)));if(r.n(2))put("rate",r.num(5,80));if(r.n(4)==0)put("perMeter",r.num(1,8));
 if(r.n(3)==0)put("delay",r.range(0,.2f));put("duration",r.num(.1f,1.5f));if(r.n(3)==0){put("loop","true");if(r.n(3)==0)put("prewarm","true");}
 put("life",r.range(.1f,1.2f));put("speed",r.range(0,5));put("size",r.range(.05f,.6f));if(r.n(2))put("rotation",r.range(0,360));if(r.n(3)==0)put("spin",r.range(-90,90));
 if(r.n(2))put("gravity","[0,"+r.num(-9,2)+",0]");if(r.n(3)==0)put("drag",r.num(0,2));if(r.n(4)==0)put("stretch",r.num(0,.5f));
 const char* bl[]={"alpha","additive","premultiplied","multiply","subtract","opaque"};int b=r.n(3)?r.n(3):r.n(6);put("blend",q(bl[b]));if(b==1&&r.n(3)==0)put("blendSpace",q("display"));
 const char* al[]={"camera","velocity","ground","upright","world","local"};if(r.n(3)==0)put("align",q(al[r.n(6)]));
 put("texture",q(pics[r.n(15)?r.n(6):r.n(8)]));if(r.n(5)==0){put("frames","["+std::to_string(1+r.n(4))+","+std::to_string(1+r.n(4))+"]");put("fps",r.num(0,20));}
 if(r.n(4)==0){std::string l="[";int m=1+r.n(3);for(int i=0;i<m;++i)l+=(i?",":"")+q(pics[r.n(6)]);put("sprites",l+"]");}
 if(r.n(5)==0){std::string l="[";int m=1+r.n(3);for(int i=0;i<m;++i)l+=(i?",":"")+q(forms[r.n(10)?r.n(7):r.n(10)]);put("meshes",l+"]");}
 if(r.n(4)==0)put("trail","{\"time\":"+r.num(.05f,.5f)+",\"width\":"+r.num(.02f,.3f)+(r.n(3)==0?",\"mode\":\"ribbon\",\"ribbons\":2":"")+(r.n(3)==0?",\"dieWithParticles\":false":"")+",\"texture\":"+q(pics[r.n(6)])+"}");
 if(r.n(4)==0)put("light","{\"radius\":"+r.num(1,6)+",\"intensity\":"+r.num(0,3)+",\"ratio\":"+r.num(.3f,1)+"}");
 if(r.n(4)==0)put("noise","{\"strength\":"+r.num(0,2)+",\"frequency\":"+r.num(.1f,1)+",\"octaves\":"+std::to_string(1+r.n(3))+"}");
 if(r.n(3)==0)put("collision","{\"bounce\":"+r.num(0,1)+",\"dampen\":"+r.num(0,.5f)+(r.n(2)?",\"scene\":true":"")+(r.n(4)==0?",\"ground\":false":"")+"}");
 if(r.n(3)==0){const char* on[]={"birth","death","collision","manual","trigger"};std::string l="[";int m=1+r.n(2);for(int i=0;i<m;++i)l+=std::string(i?",":"")+"{\"on\":"+q(on[r.n(5)])+",\"effect\":"+q(names[r.n(7)])+(r.n(2)?",\"inheritColor\":true":r.n(2)?",\"inherit\":[\"size\",\"rotation\",\"lifetime\",\"duration\"]":"")+(r.n(3)==0?"":"")+(r.n(3)==0?",\"chance\":0.5":"")+"}";put("subEmitters",l+"]");}
 if(r.n(4)==0)put("space",q("local"));if(r.n(6)==0)put("externalForces","1");if(r.n(8)==0)put("hidden","true");if(r.n(8)==0){put("ringBuffer","true");if(r.n(9))put("maxParticles",std::to_string(1+r.n(9)));}else if(r.n(6)==0)put("maxParticles",std::to_string(1+r.n(20)));
 if(r.n(4)==0)put("shaderGraph",graphOf(r));if(r.n(5)==0){const char* in[]={"age","lifetime","random","zero","attribute3","param2"};std::string l="[";for(int i=0;i<4;++i)l+=(i?",":"")+q(in[r.n(6)]);put("graphInputs",l+"]");}
 if(r.n(4)==0)put("particleProgram",r.n(8)?R"({"version":1,"spawn":[{"target":"size","op":"multiply","value":{"var":"param1"}}],"update":[{"target":"velocity.y","op":"addRate","value":{"op":"sin","a":{"var":"age"}}}]})":R"({"version":1,"update":[{"target":"nothing","value":1}]})");
 return s+"}";}
std::string effect(R& r){if(r.n(30)==0)return "{\"emitters\":[]}";if(r.n(30)==0)return "{no";std::string s="{\"emitters\":[";int m=r.n(4)?1+r.n(3):1+r.n(18);for(int i=0;i<m;++i)s+=(i?",":"")+emitter(r);s+="]";if(r.n(8)==0)s+=",\"model\":{\"source\":\"walk.glb\",\"duration\":0.4"+std::string(r.n(2)?",\"loop\":true":"")+"}";if(r.n(8)==0)s+=",\"forceFields\":[{\"position\":[0,1,0],\"radius\":3,\"gravity\":2}]";return s+"}";}
const char* kGraphs[]={R"({"version":1,"domain":"particle","nodes":[{"id":"src","op":"input"}],"outputs":{"color":"src"}})",
R"({"version":1,"domain":"particle","nodes":[{"id":"u","op":"uv"},{"id":"src","op":"sampleTexture","texture":"one","inputs":["u"]}],"outputs":{"color":"src"}})",
R"({"version":1,"domain":"particle","nodes":[{"id":"u","op":"uv"},{"id":"a","op":"sampleTexture","texture":"two","inputs":["u"]},{"id":"b","op":"sampleTexture","texture":"one","inputs":["u"]},{"id":"src","op":"add","inputs":["a","b"]}],"outputs":{"color":"src"}})",
R"({"version":1,"domain":"particle","nodes":[{"id":"u","op":"uv"},{"id":"src","op":"sampleTexture","texture":"lost","inputs":["u"]}],"outputs":{"color":"src"}})",
R"({"version":1,"domain":"particle","nodes":[]})"};
std::string graphOf(R& r){return kGraphs[r.n(int(std::size(kGraphs)))];}
}
void play_run(unsigned x,std::string& log){R r{std::mt19937(x)};Fake d;d.log=&log;std::string trash;
 bool headless=r.n(10)==0,retires=r.n(3)==0;render::GpuResourceRetirement bin;auto P=std::make_unique<ParticleSystem>();
 gfx::TextureDesc td;td.width=128;td.height=64;td.label="one";gfx::TextureHandle one=d.createTexture(td);td.width=50;auto two=d.createTexture(td);
 std::map<std::string,std::string> files;for(auto n:names)if(std::string(n)!="none"&&std::string(n)!="bad")files[n]=effect(r);files["bad"]="{\"emitters\":[{\"speeed\":1}]}";
 int throwing=0;auto boom=[&]{if(throwing&&--throwing==0)throw std::runtime_error("host");};
 auto textures=[&](const std::string& n,FxTexture& t){d.add("load %s",n.c_str());boom();if(n=="one"){t.tex=one;return true;}if(n=="two"){t.tex=two;t.u0=.25f;t.v1=.5f;return true;}return false;};
 auto meshes=[&](const std::string& n,FxMesh& m){d.add("mesh %s",n.c_str());boom();if(n=="gone")return false;m.pos={{0,0,0},{1,0,0},{0,1,0},{0,0,1}};m.idx={0,2,1,0,1,3,0,3,2};if(n=="rock"){m.nrm={{0,1,0},{1,0,0},{0,0,1},{0,1,0}};m.uv={{0,0},{1,0},{0,1},{1,1}};}else{m.idx.push_back(r.n(2)?1:9);if(r.n(2)==0)m.uv={{0,0}};}return true;};
 auto say=[&](const char* w,int k){auto& p=*P;const auto& s=p.stats();d.add("%s %d [%s] %d %d %d %d %d %d %d %d %d %.9g %llu",w,k,p.lastError().c_str(),s.particles,s.instances,s.drawn,s.batches,s.drawCalls,s.trailQuads,s.meshVerts,s.dropped,s.culled,s.fill,(U)p.telemetryUpdateSerial());for(auto& e:p.errors())d.add(" ! %s",e.c_str());p.clearErrors();};
 auto tryIt=[&](const char* w,auto f){int k=-7;try{k=int(f());}catch(const std::exception& e){d.add("threw %s",e.what());}say(w,k);return k;};
 auto start=[&]{P->setGpuResourceRetirement(retires?&bin:nullptr);int fuse=r.n(12)==0?1+r.n(20):0;if(fuse){d.fuse=d.at+fuse;d.log=&trash;}bool k=P->init(headless?nullptr:&d);d.fuse=0;d.log=&log;say("init",k);auto m=P->ownedGpuMemoryStats();d.add("own %d %d %llu",int(m.buffers),int(m.textures),(U)m.bufferKnownBytes);};
 P->setFileReader([&](const std::string& path,std::string& o){d.add("file %s",path.c_str());auto i=files.find(path.substr(3,path.size()-8));if(i==files.end())return false;o=i->second;return true;});
 if(r.n(8))tryIt("quality",[&]{P->setQuality(FxQuality(r.n(3)?3:r.n(4)));return 1;});if(r.n(9))start();if(r.n(9))tryIt("pictures",[&]{P->setTextureLoader(textures);return 1;});if(r.n(9))tryIt("meshes",[&]{P->setMeshLoader(meshes);return 1;});
 P->resetDeterministicSeed(r.n(9)?x:0);std::vector<FxHandle> hs;d.beginFrame(64,32);
 auto h=[&]()->FxHandle{if(hs.empty()||r.n(30)==0)return {uint32_t(r.n(4))<<16|uint32_t(r.n(5))};return hs[r.n(int(hs.size()))];};
 auto reg=std::make_shared<SceneCollisionRegistry>();reg->bind(7,[](const SceneCollisionQuery& q,SceneCollisionHit& h){if(q.to.y>.3f||q.from.y<q.to.y)return false;h.fraction=.5f;h.normal={0,1,0};h.penetration=q.radius*.1f;return true;});
 float3 at{0,2,8};int W=64,H=32;
 for(int k=0;k<140;++k){auto& p=*P;int op=r.n(34);switch(op){
 case 0:case 1:case 2:case 3:{auto n=names[r.n(20)?r.n(5):r.n(7)];auto a=r.v(3),b=r.n(3)?float3{0,1,0}:r.v(1);float s=r.f(.2f,2);float4 t{r.f(0,1),1,r.f(0,1),r.f(.2f,1)};FxHandle q;tryIt("play",[&]{q=p.play(n,a,b,s,t);return q.id;});if(q.valid()){hs.push_back(q);if(hs.size()>12)hs.erase(hs.begin());}break;}
 case 4:{std::array<float,8> v{};for(auto& w:v)w=r.f(0,2);if(r.n(20)==0)v[3]=0.f/0.f;auto q=p.playWithProgramParameters(r.n(9)-1,r.v(2),{0,0,0},1,{1,1,1,1},v);say("params",q.id);if(q.valid())hs.push_back(q);break;}
 case 5:case 6:{auto q=h();auto a=r.v(4);if(r.n(2))p.move(q,a);else p.move(q,a,r.v(1));break;}
 case 7:{auto q=h();switch(r.n(5)){case 0:p.stop(q);break;case 1:p.kill(q);break;case 2:p.finish(q,r.v(3));break;case 3:p.emitManual(q);break;default:d.add("par %d",p.setProgramParameter(q,r.n(9),r.n(20)?r.f(0,3):0.f/0.f,r.n(2)));}say("tell",r.n(2));break;}
 case 8:{auto q=h();auto t=p.instanceTelemetry(q);d.add("is %d%d %llu %d %u %d %.9g",p.alive(q),p.playing(q),(U)t.serial,t.effect,t.particles,t.emitting,t.time);break;}
 case 9:if(r.n(3)==0){auto n=names[r.n(5)];EffectDef e;std::vector<std::string> er;auto s=effect(r);bool ok=false;try{ok=parseEffectText(s,"x",e,er);}catch(...){}if(ok||r.n(3)==0)tryIt("define",[&]{return p.define(n,e);});}break;
 case 10:if(r.n(6)==0){int i=r.n(8)-1;say("undefine",p.undefine(i));d.add("name %s %d",p.effectName(i).c_str(),p.def(i)!=nullptr);}break;
 case 11:if(r.n(6)==0)tryIt("reload",[&]{p.reloadAll();return 1;});break;
 case 12:if(r.n(4)==0)tryIt("quality",[&]{p.setQuality(FxQuality(r.n(4)));return 1;});break;
 case 13:if(r.n(4)==0)tryIt("budget",[&]{p.setParticleBudgets({r.n(3)*30-1,r.n(3)*50-1,r.n(3)?-1:r.n(200)});return 1;});break;
 case 14:p.setWind(r.v(3));if(r.n(2))p.setLightDir(r.n(5)?r.v(1):float3{});break;
 case 15:{if(r.n(2))p.setGroundHeight(r.n(3)?std::function<float(float,float)>([&](float a,float b){return a*.1f-b*.05f;}):nullptr);if(r.n(3)==0)p.setUpFunction(r.n(2)?std::function<float3(float3)>([](float3 q){return render::normalize(float3{q.x*.1f,1,q.z*.2f});}):nullptr);if(r.n(3)==0)p.setAltitudeFunction(r.n(2)?std::function<float(float3)>([](float3 q){return q.y+1;}):nullptr);break;}
 case 16:{p.setSceneCollisionRegistry(r.n(3)?reg:nullptr,r.n(2)?8192:r.n(20));break;}
 case 17:{if(r.n(3)==0)p.setViewSpace(nullptr);else{auto m=render::mat4{};for(int i=0;i<16;++i)m.m[i]=(i%5==0?1.f:0.f)+(i%4<3?r.f(-.2f,.2f):0);p.setViewSpace(&m);}break;}
 case 18:{size_t lim=r.n(4)?24:r.n(4);for(auto& t:p.liveAppearanceTargets(lim)){d.add("look %d %llu %llu %g %g %u %s",t.effect,(U)t.publication,(U)t.version,t.appearance.size,t.appearance.tint[1],t.particles,t.name.c_str());LiveFxAppearance a;a.size=r.f(.2f,4);a.tint={r.f(0,1),r.f(0,1),1,r.f(0,1)};d.add("publish %d",p.publishLiveAppearance(t.effect,r.n(9)?t.publication:1,r.n(9)?t.version:7,a));}int i=r.n(8)-1;auto o=p.liveAppearanceTarget(i);d.add("one %d %llu",bool(o),o?(U)o->version:0);break;}
 case 19:{std::vector<FxImportedParticle> v(size_t(r.n(9)));for(auto& q:v){q.pos=r.v(2);q.vel=r.v(1);q.lifetime=r.f(.2f,1);q.age=r.f(0,.21f);q.size=r.f(0,.5f);q.tint={r.f(0,1),1,1,1};for(auto& w:q.programParams)w=r.f(0,1);for(auto& w:q.customAttributes)w=r.f(0,1);if(r.n(60)==0)q.pos.y=1e9f;}say("import",p.importLiveParticles(r.n(7)-1,v));break;}
 case 20:if(r.n(12)==0){p.clear();say("clear",1);}else if(r.n(12)==0){p.resetDeterministicSeed(r.n(2)?r.g():0);say("seed",1);}else p.resetStats();break;
 case 21:if(r.n(14)==0){if(r.n(2)){p.shutdown();say("gone",1);}else start();}break;
 case 22:if(r.n(8)==0)tryIt("pictures",[&]{p.setTextureLoader(r.n(3)?TextureLoader(textures):nullptr);return 1;});else if(r.n(8)==0)tryIt("meshes",[&]{p.setMeshLoader(r.n(3)?MeshLoader(meshes):nullptr);return 1;});break;
 case 23:{std::vector<ParticleSystem::ModelInstance> m;p.modelInstances(m);d.add("models %zu",m.size());for(auto& i:m)d.add(" %u %d %.9g %llx %g",i.handle.id,i.effect,i.time,(U)d.h(&i.world,64),i.tint.x);break;}
 default:{SpectraFxView v;at=at+r.v(.3f);v.eye=at;v.forward=render::normalize(float3{-at.x,1-at.y,-at.z});v.up=r.n(6)?float3{0,1,0}:r.v(1);v.right={1,0,0};if(r.n(8)==0)W=32+r.n(3)*32;auto m=render::mat4{};float3 f=v.forward,s=render::normalize(render::cross(f,{0,1,0})),u=render::cross(s,f);
   float rows[4][4]={{s.x,s.y,s.z,-render::dot(s,at)},{u.x,u.y,u.z,-render::dot(u,at)},{f.x,f.y,f.z,-render::dot(f,at)-.1f},{f.x,f.y,f.z,-render::dot(f,at)}};for(int c=0;c<4;++c)for(int q=0;q<4;++q)m.m[c*4+q]=rows[q][c];v.viewProj=m;v.projectionYScale=r.n(5)?1:r.f(.5f,3);v.width=r.n(40)?W:0;v.height=H;if(r.n(20))p.setView(v);
   int turns=1+r.n(4);for(int i=0;i<turns;++i)tryIt("update",[&]{p.update(r.n(12)?r.f(.005f,.06f):r.n(2)?0:3);return 1;});auto c=p.sceneCollisionStats();d.add("hits %u %u %u",c.queries,c.budgetDenied,c.hits);
   if(r.n(2)){std::vector<FxParticleInfo> o;p.snapshot(o);std::string b;for(auto& q:o){b.append((char*)&q,sizeof q);}d.add("seen %zu %llx",o.size(),(U)d.h(b.data(),b.size()));if(o.size()){auto& q=o[o.size()/2];d.add(" %.9g %.9g %.9g v %.9g %.9g %.9g s %.9g a %.9g l %.9g r %.9g c %.9g %.9g %d %d",q.pos.x,q.pos.y,q.pos.z,q.vel.x,q.vel.y,q.vel.z,q.size,q.age,q.life,q.rotation,q.color.x,q.color.w,q.effect,q.emitter);}}
   FxFog fog;fog.density=r.f(0,.1f);fog.color=r.n(2)?fog.color:float3{r.f(0,1),1,.5f};bool later=r.n(3)!=0;p.render(fog,later);say("draw",later);
   d.add("covers %d %u",p.hasReactiveGeometry(),p.renderReactive(d,r.n(20)?one:gfx::TextureHandle{},r.n(9)?W:7,H));d.add("over %u",p.renderDisplay(d,r.n(20)?one:gfx::TextureHandle{},r.n(9)?W:99,H));if(r.n(4)==0)d.add("over %u",p.renderDisplay(d,one,W,H));
   std::vector<FxPointLight> l;p.collectLights(l,r.n(3)?32:r.n(5));for(auto& q:l)d.add("light %.9g %.9g %.9g %.9g %.9g %u",q.pos.x,q.pos.y,q.radius,q.intensity,q.color.x,q.uid);
   d.endFrame();d.beginFrame(64,32);}
 }}
 if(r.n(2))P->shutdown();say("end",1);P.reset();bin.abandonAll();}
}

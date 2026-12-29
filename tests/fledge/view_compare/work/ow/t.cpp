#include "engine/fx/ParticleSystem.h"
#include "engine/fx/SpectraSdfBinary.h"
#include "engine/fx/fledge/EffectFile.h"
#include "engine/compute/fledge/DeviceDoor.h"
#include "engine/render/GpuResourceRetirement.h"
#include "engine/render/shaders/generated/particle_display.h"
#include "engine/render/shaders/generated/particle_graph.h"
#include "engine/render/shaders/generated/particle_graph_display.h"
#include "engine/render/shaders/generated/particle_multiply.h"
#include "engine/render/shaders/generated/particle_quads.h"
#include "engine/render/shaders/generated/sprite_reactive.h"
#include "engine/fledge/Call.h"
#include "tests/fledge/trace_device.h"
#include <fstream>
#include <sstream>
#include <random>
#include <chrono>
#include <filesystem>
#include <unistd.h>
using namespace nemi; using namespace nemi::fx; using render::float3; using render::float4;
using U=unsigned long long;
static int hashOf(const std::string&s){int h=7;for(unsigned char c:s)h=int((long(h)*31+c)%100003);return h;}
struct Files{std::vector<std::string> names,texts;};
static fl_str fs(const std::string&s){return {(s.data()),int64_t(s.size())};}
static bool clean=false;
struct Strs{std::vector<std::string> own;std::vector<fl_str> v;Strs(std::vector<std::string> l):own(std::move(l)){for(auto&s:own)v.push_back(fs(s));}operator fl_arr_str(){return {v.data(),int64_t(v.size())};}};
struct Side{virtual ~Side()=default;virtual int64_t op(int w,int64_t a,int64_t b,float*v)=0;virtual std::string dump(int w,int64_t r)=0;TraceDevice dev;};
struct Old:Side{ParticleSystem s;const Files&f;std::vector<LiveFxTarget> looks;bool on=false;std::vector<std::string> own;
 Old(const Files&f):f(f){s.setFileReader([&f](const std::string&p,std::string&o){for(size_t i=0;i<f.names.size();++i)if(f.names[i]==p){o=f.texts[i];return true;}return false;});
  tex();mesh();}
 void tex(){s.setTextureLoader([](const std::string&n,FxTexture&t){int h=hashOf(n);if(h%7==0)return false;t.tex.id=h%11==0?0:1000+h%5;t.u0=.25f;t.v0=0;t.u1=.5f;t.v1=float(h%3+1)/4;return true;});}
 void mesh(){s.setMeshLoader([](const std::string&n,FxMesh&m){int h=hashOf(n);if(h%5==0)return false;for(int i=0;i<4+h%9;++i){auto p=[&](int k){return float((h+i*37+k*k*11)%17)/8-1;};m.pos.push_back({p(0),p(1),p(2)});
   if(h%2==0)m.nrm.push_back({i%3==0?1.f:0.f,i%3==1?1.f:0.f,i%3==2?1.f:0.f});if(h%3==0)m.uv.push_back({float(i%4)/4,float((i+1)%4)/4});}
   for(int i=0;i<3*(2+h%5);++i)m.idx.push_back((i*7+h)%(4+h%9));return true;});}
 int64_t op(int w,int64_t a,int64_t b,float*v)override{float3 p{v[0],v[1],v[2]},d{v[3],v[4],v[5]};float4 c{v[7],v[8],v[9],v[10]};FxHandle h{uint32_t(a)};
  switch(w){
  case 0:{bool r=s.init(&dev);on=true;return r;}
  case 1:{auto&n=f.names[size_t(a)];return s.play(n.substr(3,n.size()-8),p,d,v[6],c).id;}
  case 2:{std::array<float,8> q;std::copy_n(v+11,8,q.begin());return s.playWithProgramParameters(int(a),p,d,v[6],c,q).id;}
  case 3:s.move(h,p);break;case 4:s.move(h,p,d);break;case 5:s.finish(h,p);break;case 6:s.stop(h);break;case 7:s.kill(h);break;
  case 8:return s.alive(h)*2+s.playing(h);case 9:s.emitManual(h);break;
  case 10:{tele=s.instanceTelemetry(h);return tele.serial!=0;}
  case 11:s.modelInstances(models);return int64_t(models.size());
  case 12:s.snapshot(info);return int64_t(info.size());
  case 13:s.clear();break;case 14:s.resetDeterministicSeed(uint32_t(a));break;
  case 15:{SpectraFxView V;std::copy_n(v,16,V.viewProj.m);V.eye={v[16],v[17],v[18]};V.forward={v[19],v[20],v[21]};V.up={v[22],v[23],v[24]};V.right=render::cross(V.forward,V.up);V.projectionYScale=v[25];V.width=int(a);V.height=int(b);if(!V.valid())puts("bad view");s.setView(V);break;}
  case 16:s.update(v[0]);break;
  case 17:s.render({p,v[3]},a!=0);break;
  case 18:return s.hasReactiveGeometry()?1+s.renderReactive(dev,{9},int(a),int(b)):0;
  case 19:return 0;
  case 20:lights.clear();s.collectLights(lights,int(a));return int64_t(lights.size());
  case 21:s.resetStats();break;case 22:s.setQuality(FxQuality(a));break;case 23:s.setParticleBudgets({int(v[0]),int(v[1]),int(v[2])});break;
  case 24:s.setUpFunction(a&1?[](float3 p){return render::normalize(float3{p.x*.1f,1,p.z*.1f});}:std::function<float3(float3)>{});
   s.setAltitudeFunction(a&2?[](float3 p){return p.y-.25f;}:std::function<float(float3)>{});
   s.setGroundHeight(a&4?[](float x,float z){return x*.0625f-z*.03125f;}:std::function<float(float,float)>{});break;
  case 25:s.setWind(p);break;case 26:s.setLightDir(p);break;
  case 27:{render::mat4 m;std::copy_n(v,16,m.m);s.setViewSpace(a?&m:nullptr);break;}
  case 28:if(a)tex();if(b)mesh();break;
  case 29:return s.undefine(int(a));
  case 30:{EffectDef e;std::vector<std::string> er;if(!parseEffectText(f.texts[size_t(a)],"d",e,er,{})&&!er.empty()){} return s.define("own"+std::to_string(b),e);}
  case 31:{auto&n=f.names[size_t(a)];return s.effect(n.substr(3,n.size()-8));}
  case 32:s.reloadAll();break;
  case 33:looks=s.liveAppearanceTargets(size_t(a));return int64_t(looks.size());
  case 34:{if(looks.empty())return -1;auto&x=looks[size_t(a)%looks.size()];x.appearance.size=v[0];x.appearance.tint[0]=v[1];x.appearance.tint[3]=v[2];return s.publishLiveAppearance(x.effect,x.publication,x.version,x.appearance);}
  case 35:return s.setProgramParameter(h,uint32_t(b>>1),v[0],b&1);
  case 36:{std::vector<FxImportedParticle> q(static_cast<size_t>(b));for(auto&x:q)std::memcpy(&x,v,29*4);return s.importLiveParticles(int(a),q);}
  case 37:s.shutdown();break;
  }
  return 0;}
 ParticleSystem::InstanceTelemetry tele;std::vector<ParticleSystem::ModelInstance> models;std::vector<FxParticleInfo> info;std::vector<FxPointLight> lights;
 std::string dump(int w,int64_t r)override{std::ostringstream o;o.precision(9);auto n=[&](float x){o<<(x==0?0.f:x)<<' ';};
  if(w==10&&r){o<<tele.serial<<' '<<tele.effect<<' '<<tele.particles<<' '<<tele.emitting<<' ';n(tele.time);}
  if(w==11)for(auto&m:models){for(float x:m.world.m)n(x);n(m.time);n(m.tint.x);n(m.tint.y);n(m.tint.z);n(m.tint.w);o<<m.handle.id<<' '<<m.effect<<';';}
  if(w==12)for(auto&p:info){for(float x:{p.pos.x,p.pos.y,p.pos.z,p.vel.x,p.vel.y,p.vel.z,p.size,p.age,p.life,p.rotation,p.color.x,p.color.y,p.color.z,p.color.w})n(x);o<<p.effect<<' '<<p.emitter<<';';}
  if(w==20)for(auto&l:lights){for(float x:{l.pos.x,l.pos.y,l.pos.z,l.color.x,l.color.y,l.color.z,l.radius,l.intensity})n(x);o<<l.uid<<';';}
  if(w==99){auto&t=s.stats();o<<t.particles<<' '<<t.instances<<' '<<t.dropped<<' '<<t.culled<<' '<<s.telemetryUpdateSerial()<<" e";for(auto&e:s.errors())o<<' '<<hashOf(e);o<<" x"<<(clean||s.lastError().empty()?7:hashOf(s.lastError()));
   o<<" d"<<t.drawn<<' '<<t.batches<<' '<<t.drawCalls<<' '<<t.trailQuads<<' '<<t.meshVerts;}
  return o.str();}
};
struct New:Side{decltype(nemi_fdg_x_make({},{},{},{},{},{})) f;fl_memory*m=nemi_fdg_memory_new(0);bool drawn=false;
 New(const Files&F){namespace r=render;fl_memory*b=nemi_fdg_memory_use(m);gfx::DeviceDoor door(dev);Strs n(F.names),t(F.texts);
  Strs V({r::particle_quads::kVertex,r::particle_multiply::kVertex,r::sprite_reactive::kVertex,r::particle_display::kVertex,r::particle_graph::kVertex,r::particle_graph_display::kVertex});
  Strs P({r::particle_quads::kFragment,r::particle_multiply::kFragment,r::sprite_reactive::kFragment,r::particle_display::kFragment,r::particle_graph::kFragment,r::particle_graph_display::kFragment});
  Strs M({r::particle_quads::kMetal,r::particle_multiply::kMetal,r::sprite_reactive::kMetal,r::particle_display::kMetal,r::particle_graph::kMetal,r::particle_graph_display::kMetal});
  std::vector<std::string> keep;(void)keep;
  f=nemi_fdg_x_make(door.door(),n,t,V,P,M);nemi_fdg_memory_use(b);}
 ~New(){op(49,0,0,nullptr);nemi_fdg_memory_free(m);}
 int64_t op(int w,int64_t a,int64_t b,float*v)override{if(w==0){drawn=false;}auto*u=nemi_fdg_memory_use(m);gfx::DeviceDoor door(dev);auto r=f.fn(f.ctx,w,door.door(),a,b,v);nemi_fdg_memory_use(u);return r;}
 int64_t q(int w,int64_t a=0){return op(w,a,0,nullptr);}
 std::string dump(int w,int64_t r)override{std::ostringstream o;o.precision(9);auto n=[&](float x){o<<(x==0?0.f:x)<<' ';};auto*F=(const float*)q(43);auto*L=(const int64_t*)q(44);
  if(w==10&&r){for(int i=0;i<4;++i)o<<L[i]<<' ';n(F[0]);}
  if(w==11)for(int i=0;i<r;++i){for(int k=0;k<21;++k)n(F[21*i+k]);o<<L[2*i]<<' '<<L[2*i+1]<<';';}
  if(w==12)for(int i=0;i<r;++i){for(int k=0;k<14;++k)n(F[14*i+k]);o<<L[2*i]<<' '<<L[2*i+1]<<';';}
  if(w==20)for(int i=0;i<r;++i){for(int k=0;k<8;++k)n(F[8*i+k]);o<<L[i]<<';';}
  if(w==99){o<<q(45,5)<<' '<<q(45,6)<<' '<<q(45,3)<<' '<<q(45,4)<<' '<<q(45,1)<<" e";for(int i=0,c=int(q(40));i<c;++i)o<<' '<<q(41,i);o<<" x"<<(clean?7:q(42));
   o<<" d";for(int k=7;k<12;++k)o<<q(45,k)<<(k<11?" ":"");}
  return o.str();}
};

static long rss(){long a,b=0;FILE*f=fopen("/proc/self/statm","r");if(fscanf(f,"%ld %ld",&a,&b)!=2)b=0;fclose(f);return b*4;}
static std::string hexed(const std::string&s){std::string o;for(unsigned char c:s){o+=char(65+c/16);o+=char(65+c%16);}return o;}
static std::string sample(int side,float add){StaticSdfVolume v;v.dimension=uint32_t(side);v.spacing=.25f;v.origin={-1,-1,-1};for(int i=0;i<side*side*side;++i)v.samples.push_back(add+float(i%7)*.125f);std::string o;if(!encodeSdfBinary(v,o))puts("no sdf");return o;}
static int files(int c,char**v){std::vector<std::string> names{"sdf/a.sdfbin","sdf/big.sdfbin","sdf/bad.sdfbin","sdf/none.sdfbin","../x.sdfbin"},data{sample(5,0),sample(40,1),sample(4,0)};data[2][50]^=1;std::vector<std::string> hx;for(auto&d:data)hx.push_back(hexed(d));
 std::vector<std::string> t;for(int i=3;i<c;++i){std::ifstream f(v[i]);std::stringstream s;s<<f.rdbuf();t.push_back(s.str());}
 std::vector<std::string> graphs;for(auto&x:t){auto p=x.find("\"nodes\"");(void)p;}
 int bad=0,good=0,both=0;std::mt19937 g(5);auto R=[&](int n){return int(g()%unsigned(n));};size_t made=0;
 for(int k=0;k<atoi(v[2]);++k){std::string x=t[size_t(R(int(t.size())))];if(x.size()>60000)continue;Json j;try{j=Json::parse(x);}catch(...){continue;}
  if(!j.isObject()||!j.has("emitters"))continue;auto*L=j.find("emitters");if(!L->isArray())continue;auto&es=L->itemsMut();
  for(auto&e:es){if(!e.isObject())continue;if(R(3)==0){Json c=Json::object(),s;c.set("staticSdf",Json::parse(R(4)?"\""+names[size_t(R(5))]+"\"":"\"\""));e.set("collision",std::move(c));}
   if(R(4)==0)e.set("particleProgram",Json::parse(R(3)?"{\"version\":1,\"spawn\":[{\"target\":\"size\",\"value\":2.5}],\"update\":[]}":"{\"version\":2}"));
   if(R(4)==0)e.set("shaderGraph",Json::parse(R(3)?"{\"version\":1,\"domain\":\"particle\",\"nodes\":[{\"id\":\"a\",\"op\":\"constant\",\"value\":[1,0.5,0.123456789,1]}],\"outputs\":{\"color\":\"a\"}}":"{\"version\":1}"));
   if(R(4)==0)e.set("graphInputs",Json::parse(R(3)?"[\"age\",\"param2\",\"zero\",\"attribute7\"]":"[\"age\",1]"));}
  if(R(5)==0)es.insert(es.begin()+R(int(es.size())+1),Json::parse("3"));
  std::string text=j.dump(R(2)?-1:2);if(R(6)==0)text="// a comment\n"+text;if(R(12)==0)text.resize(text.size()-size_t(R(20)));
  EffectDef d;std::vector<std::string> er;std::string say;bool ok=false;try{ok=parseEffectText(text,"fx/q.json",d,er,[&](const std::string&p,std::string&o){for(size_t i=0;i<data.size();++i)if(names[i]==p){o=data[i];return true;}return false;});}catch(std::exception&e){say=e.what();}
  bool dist=R(2);const fledge::detail::ThreadMemory mem;Strs N(std::vector<std::string>(names.begin(),names.begin()+3)),H(hx);auto r=nemi_fdg_x_file(fs(text),fs("fx/q.json"),N,H,dist);
  if(!say.empty()){if(r.len){++bad;printf("only old refuses: %s\n",say.c_str());}else ++both;continue;}
  if(!r.len){++bad;printf("only new refuses %s\n%.300s\n",nemi_fdg_error()?nemi_fdg_error():"",text.c_str());continue;}
  std::string all((const char*)r.ptr,size_t(r.len));const char*p=all.data();auto n4=[&]{uint32_t n;memcpy(&n,p,4);p+=4;return n;};auto str=[&]{uint32_t n=n4();std::string s(p,n);p+=n;return s;};
  std::vector<std::string> e2;for(uint32_t n=n4();n;--n)e2.push_back(str());
  auto bytes=fledge::effectBytes(d);size_t left=size_t(all.data()+all.size()-p);bool same=er==e2;
  // the first six bytes of an emitter are its place and what it has: known only to the new one; so compare what comes back as JSON and the parts.
  std::string back=all.substr(0);{ // the text is last
   std::string want;try{want=effectToJson(d,dist).dump(-1);}catch(std::exception&x){want=std::string("!")+x.what();}
   std::string got;for(size_t s=4;s<left;++s){uint32_t n;memcpy(&n,all.data()+all.size()-s,4);if(n+4==s){got=all.substr(all.size()-n);if(!got.empty()&&(got[0]=='{'||got[0]=='!'))break;}}
   if(got[0]=='{')got=Json::parse(got).dump(-1);if(want!=got){same=false;size_t q=0;while(q<want.size()&&q<got.size()&&want[q]==got[q])++q;q=q>60?q-60:0;printf("o %.200s\nn %.200s\n",want.c_str()+q,got.c_str()+q);}
   if(want[0]=='!')++good;}
  if(ok&&!e2.empty())same=false;if(left<bytes.size())same=false;
  float tm[2]={-1,-1};if(er.empty()){nemi_fdg_x_times(fs(text),{tm,2});if(tm[0]!=d.lifetime()||(tm[1]!=0)!=d.looping()){same=false;printf("time %g %g\n",tm[0],d.lifetime());}}
  ++made;if(!same){++bad;for(auto&e:er)printf(" o %s\n",e.c_str());for(auto&e:e2)printf(" n %s\n",e.c_str());if(bad>5)break;}
 }
 printf("files %zu, both refuse %d, no export %d, bad %d\n",made,both,good,bad);return bad;}
int main(int c,char**v){
 if(!strcmp(v[1],"files"))return files(c,v);Files F;int from=atoi(v[1]),to=atoi(v[2]);int verbose=getenv("V")!=nullptr;
 for(int i=3;i<c;++i){std::ifstream f(v[i]);std::stringstream s;s<<f.rdbuf();std::string t=s.str();if(t.size()>200000)continue;F.names.push_back("fx/"+std::filesystem::path(v[i]).stem().string()+"_"+std::to_string(i)+".json");F.texts.push_back(t);}
 // Some that start others, some that are broken.
 for(int i=0;i<12&&!F.names.empty();++i){auto o=[&](int k){auto&n=F.names[size_t(i*7+k)%F.names.size()];return n.substr(3,n.size()-8);};F.names.push_back("fx/sub_"+std::to_string(i)+".json");
  F.texts.push_back("{\"emitters\":[{\"burst\":"+std::to_string(3+i)+",\"life\":[0.1,0.4],\"meshes\":[\"m"+std::to_string(i)+"\"],\"texture\":\"t"+std::to_string(i)+"\",\"collision\":{\"height\":0,\"scene\":"+(i%2?"true":"false")+"},\"subEmitters\":[{\"on\":\"death\",\"effect\":\""+o(1)+"\"},{\"on\":\"birth\",\"effect\":\""+o(2)+"\"},{\"on\":\"manual\",\"effect\":\"none"+std::to_string(i%3)+"\"}]}]}");}
 if(getenv("MEM")){std::string M=getenv("MEM");Old A(F);New N(F);Side&B=M.find('o')!=M.npos?(Side&)A:(Side&)N;float w[32]{};w[6]=1;w[7]=w[8]=w[9]=w[10]=1;w[4]=1;B.op(0,0,0,w);B.op(24,7,8192,w);auto has=[&](char c){return M.find(c)!=M.npos;};for(int i=0;i<atoi(v[1]);++i){if(i%2000==0)printf("rss %ld\n",rss()),fflush(stdout);if(i%10==0)B.op(1,i/10%int64_t(F.names.size()),0,w);float q[32]{.016f};B.op(16,0,0,q);float z[32]{};if(has('d'))B.op(17,i%2,0,z);if(has('l'))B.op(20,8,0,z);if(has('s'))B.op(12,0,0,z);if(has('m'))B.op(11,0,0,z);if(has('k'))B.op(33,24,0,z);}printf("rss %ld\n",rss());return 0;}
 int bad=0;U steps=0;double tOld=0,tNew=0;std::map<int,int> hits;
 for(int seed=from;seed<to&&bad<6;++seed){std::mt19937 g{unsigned(seed)};auto R=[&](int n){return int(g()%unsigned(n));};auto X=[&](float a,float b){return a+(b-a)*float(g()%4096)/4096;};
  Old A(F);New B(F);A.dev.fails=B.dev.fails=R(6)==0?20:0;std::vector<int64_t> plays;int effects=0;bool on=false;clean=false;
  std::vector<int> pick;for(int i=0;i<4+R(8);++i)pick.push_back(R(int(F.names.size())));
  for(int i=0,n=60+R(300);i<n;++i){float w[32];for(float&x:w)x=X(-3,3);w[6]=X(.2f,2);for(int k=7;k<11;++k)w[k]=X(0,1);int op;int64_t a=0,b=0;int r=i==0?R(5)?0:16:R(100);
   if(i&&r<30)op=16,w[0]=X(0,.06f);else if(i==0)op=r;else if(r<42)op=17,a=R(2),w[0]=w[1]=w[2]=.5f,w[3]=X(0,.1f);else if(r<52)op=1,a=pick[size_t(R(int(pick.size())))];else if(r<58)op=2,a=R(effects+3);
   else if(r<76){op=std::array{3,4,5,6,7,8,9,10,35}[size_t(R(9))];a=plays.empty()?R(5):plays[size_t(R(int(plays.size())))];b=op==35?R(18):0;}
   else op=std::array{11,12,13,14,15,18,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,36,37,0,15,12,20,34,33}[size_t(R(29))];
   if((op==13||op==32||op==37||op==0)&&R(3)&&i)op=16,w[0]=.03f;
   if(op==14)a=R(1000);if(op==15){float3 e{X(-4,4),X(0,6),X(6,14)},f=render::normalize(float3{0,1,0}-e),rr=render::normalize(render::cross(f,{0,1,0})),u=render::cross(rr,f);render::mat4 V;for(int k=0;k<16;++k)V.m[k]=k%5?0:1;
     float a1[3]={rr.x,rr.y,rr.z},b1[3]={u.x,u.y,u.z},c1[3]={f.x,f.y,f.z};for(int k=0;k<3;++k){V.at(0,k)=a1[k];V.at(1,k)=b1[k];V.at(2,k)=-c1[k];}V.at(0,3)=-render::dot(rr,e);V.at(1,3)=-render::dot(u,e);V.at(2,3)=render::dot(f,e);
     render::mat4 P;for(float&x:P.m)x=0;P.at(0,0)=1;P.at(1,1)=1.7f;P.at(2,2)=-1;P.at(2,3)=-.1f;P.at(3,2)=-1;P=P*V;std::copy_n(P.m,16,w);float z[]={e.x,e.y,e.z,f.x,f.y,f.z,u.x,u.y,u.z,1.7f};std::copy_n(z,10,w+16);a=1280;b=720;}
   if(op==18)a=640,b=360;if(op==20)a=R(40);if(op==22)a=R(4);if(op==23)for(int k=0;k<3;++k)w[k]=float(R(3000)-1);if(op==24)a=R(8),b=8192;if(op==27)a=R(2);if(op==28)a=R(2),b=1-a;if(op==29)a=R(effects+2);
   if(op==30)a=pick[size_t(R(int(pick.size())))],b=R(4);if(op==31)a=pick[size_t(R(int(pick.size())))];if(op==33)a=R(30);if(op==34)a=R(24),w[0]=X(.1f,4.2f),w[1]=X(-.05f,1),w[2]=X(0,1.05f);if(op==36){a=R(effects+1);b=R(40);w[6]=0;w[7]=1;w[8]=.5f;for(int k=9;k<29;++k)w[k]=.5f;}
   if(op==0)on=true;if(op==37)on=false;(void)on;
   auto t0=std::chrono::steady_clock::now();int64_t p=A.op(op,a,b,w);auto t1=std::chrono::steady_clock::now();int64_t q=B.op(op,a,b,w);auto t2=std::chrono::steady_clock::now();tOld+=std::chrono::duration<double>(t1-t0).count();tNew+=std::chrono::duration<double>(t2-t1).count();++steps;++hits[op];
   if(op==0)clean=p!=0;
   std::string x=A.dump(op,p),y=B.dump(op,q),x9=A.dump(99,0),y9=B.dump(99,0);
   if(verbose)printf("%d %d op%d %lld %lld -> %lld\n   %s\n",seed,i,op,(long long)a,(long long)b,(long long)p,x9.c_str());
   if(p!=q||x!=y||x9!=y9||A.dev.hash!=B.dev.hash||A.dev.calls!=B.dev.calls){++bad;printf("seed %d step %d op %d a %lld b %lld: %lld %lld calls %llu %llu %s\n o %.400s\n n %.400s\n O %.600s\n N %.600s\n",seed,i,op,(long long)a,(long long)b,(long long)p,(long long)q,(U)A.dev.calls,(U)B.dev.calls,A.dev.hash==B.dev.hash?"":"DEVICE",x.c_str(),y.c_str(),x9.c_str(),y9.c_str());for(auto&e:A.s.errors())puts(e.c_str());puts("-");for(int k=0;k<int(B.q(40));++k)B.op(52,k,0,nullptr);break;}
   if((op==1||op==2)&&p)plays.push_back(p);if(op==1||op==30||op==31)effects=std::min(effects+1,40);if(op==32)effects=0;}
 }
 printf("steps %llu bad %d  old %.3f new %.3f s;",steps,bad,tOld,tNew);for(auto&[k,n]:hits)printf(" %d:%d",k,n);puts("");return bad!=0;}
namespace nemi::fx{bool validSdfResourcePath(std::string_view p){return nemi_fdg_volume_path({(p.data()),int64_t(p.size())},{(".sdfbin"),7});}}

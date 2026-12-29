#include <deque>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_map>
#include <map>
#include <functional>
#include <memory>
#include <optional>
#include <span>
#include <array>
#include <queue>
#include <set>
#include <mutex>
#include <atomic>
#include <thread>
#include <condition_variable>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <cstring>
#include "engine/fx/SpectraFxGpuRoutes.h"
#include "iface.h"
namespace F=nemi::fx;namespace R=nemi::render;
static void bits(std::string&o,double v){if(v!=v){o+="nan ";return;}char b[30];snprintf(b,30,"%.9g ",v);o+=b;}
static F::SpectraFxGpuSpawnSettings setOf(const BIn&i){F::SpectraFxGpuSpawnSettings s;s.particlesPerSecond=i.rate;s.particlesPerMeter=i.way;s.startupBurst=i.burst;s.lifetime=i.life;s.speed=i.speed;s.spread=i.spread;s.seed=i.seed;s.maxSpawnsPerFrame=i.most;s.shape=F::FxShape(i.shape);s.radius=i.radius;return s;}
static std::string births(const BIn&i){std::string o;F::SpectraFxGpuSpawnScheduler s;if(!s.configure(setOf(i)))return "!";int c=0;for(int k=0;k<i.steps;++k){if(k==5)s.pauseDistanceTracking({1,2,3});if(k==9)s.reset();bool ok=s.tick(i.dt[k],{i.p[k][0],i.p[k][1],i.p[k][2]},{i.d[0],i.d[1],i.d[2]},i.share[k],[&](R::float3 p,R::float3 v,float l){for(float x:{p.x,p.y,p.z,v.x,v.y,v.z,l})bits(o,x);return ++c%7!=0;});o+=ok?"+":"-";auto t=s.stats();o+=std::to_string(t.requested)+" "+std::to_string(t.accepted)+" "+std::to_string(t.dropped)+"\n";}return o;}
struct Twin{std::vector<R::float4>a,v,to;std::vector<uint32_t>order;};
static Twin twinOf(const TIn&i){Twin t;for(int k=0;k<i.n;++k){t.a.push_back({i.a[4*k],i.a[4*k+1],i.a[4*k+2],i.a[4*k+3]});t.v.push_back({i.v[4*k],i.v[4*k+1],i.v[4*k+2],i.v[4*k+3]});}t.to.resize(i.n);t.order.resize(i.n);return t;}
static F::SpectraFxEvolutionParams parOf(const TIn&i){F::SpectraFxEvolutionParams p;p.dt=i.dt;p.damping=i.keep;p.acceleration={i.pull[0],i.pull[1],i.pull[2]};p.collideGround=i.ground;p.groundHeight=i.h;p.restitution=i.bounce;p.tangentRetention=i.slide;return p;}
static size_t move(Twin&,const F::SpectraFxEvolutionParams&,std::vector<uint32_t>&);static size_t draw(Twin&,R::float3,R::float3);
static std::string twin(const TIn&i){auto t=twinOf(i);auto p=parOf(i);std::string o;for(int s=0;s<i.steps;++s){std::vector<uint32_t>h;move(t,p,h);for(auto x:h)o+=std::to_string(x)+",";size_t n=draw(t,{i.eye[0],i.eye[1],i.eye[2]},{i.fwd[0],i.fwd[1],i.fwd[2]});o+="\n";for(size_t k=0;k<n;++k){o+=std::to_string(t.order[k])+":";for(float x:{t.to[k].x,t.to[k].y,t.to[k].z,t.to[k].w})bits(o,x);}for(auto&q:t.v)for(float x:{q.x,q.y,q.z,q.w})bits(o,x);}
 for(int k=0;k<i.n;++k){float r=0;bool h=F::spectraFxEvolveParticle(t.a[k],t.v[k],p,r);o+=h?"h":"-";bits(o,r);bits(o,t.a[k].y);}return o;}
static F::SpectraFxView viewOf(const SIn&i){F::SpectraFxView v;std::memcpy(&v.eye.x,i.view,48);v.projectionYScale=i.zoom;v.width=i.w;v.height=i.h;return v;}
static std::string score(const SIn&i){F::SpectraFxSignificance s;std::string o;if(!s.configure({true,i.c[0],i.c[1],i.c[2],i.c[3],i.c[4]}))o="!";s.setEventWeight(3,i.own);F::SpectraFxCue c;c.id=3;c.position={i.at[0],i.at[1],i.at[2]};c.scale=i.size;bits(o,s.score(c,viewOf(i)));return o;}
static std::string budget(const GIn&i){F::SpectraFxGpuBudgetGovernor g;if(!g.configure({i.c[0],i.c[1],i.c[2],i.c[3],i.c[4]}))return "!";std::string o;for(size_t k=0;k<i.ms.size();++k){g.observe(i.ms[k],i.dt[k]);auto&s=g.stats();o+=std::to_string(s.samples)+" "+std::to_string(s.throttles)+" "+std::to_string(s.recoveries)+" "+std::to_string(s.invalidSamples)+" ";bits(o,s.filteredFrameMs);bits(o,s.spawnScale);}return o;}
static std::string routes(const std::string&t,bool json){F::SpectraFxGpuRouteAsset::Routes r;std::string e="untouched";F::SpectraFxGpuBudgetGovernor::Config b;std::optional<F::FxQuality>q;F::SpectraFxSignificance::Config c;bool ok;if(json){nemi::Json j;try{j=nemi::Json::parse(t);}catch(...){return "!no json";}try{ok=F::SpectraFxGpuRouteAsset::read(j,r,&e,&b,&q,&c);}catch(...){return "!thrown";}}else ok=F::SpectraFxGpuRouteAsset::readText(t,r,&e,&b,&q,&c);
 std::string o=ok?"":"!"+e;for(float x:{b.targetFrameMs,b.minSpawnScale,b.throttlePerSecond,b.recoverPerSecond,b.smoothSeconds,c.nearDistance,c.farDistance,c.targetRadiusPixels,c.peripheralMultiplier,c.behindMultiplier})bits(o,x);o+=q?std::to_string(int(*q)):"none";o+=c.enabled?" rank ":" ";std::map<int,F::SpectraFxGpuEventRoute>m(r.begin(),r.end());for(auto&[k,x]:m){o+=std::to_string(k)+"="+std::to_string(x.eventType)+" "+x.playback.asset+" "+x.playback.sharedPool+" "+std::to_string(x.playback.sharedPoolCapacity)+(x.playback.enabled?" on ":" off ")+(x.ownPlayerOnly?"own ":"all ");bits(o,x.playback.oneShotSeconds);bits(o,x.importance);}return o;}
static std::string lod(const float*f,bool c){F::SpectraFxGpuLodSettings l{f[0],f[1],f[2],c};std::string o=l.validate()?"y":"n";bits(o,l.spawnScale(f[3]));o+=l.visible(f[3])?"y":"n";return o;}
static double sink;
static void timed(int w,int n,const std::string&t){
 static BIn b{600,0,0,2,3,.4f,7,256,0,0};static BIn d=[]{BIn x=b;x.shape=2;x.radius=2;return x;}();
 static TIn ti=[]{TIn i;i.n=4096;i.dt=1/60.f;i.keep=.99f;i.pull[0]=0;i.pull[1]=-9.8f;i.pull[2]=0;i.ground=true;i.h=0;i.bounce=.4f;i.slide=.8f;uint32_t s=9;auto u=[&]{s^=s<<13;s^=s>>17;s^=s<<5;return float(s&0xffff)/65536;};for(int k=0;k<4096;++k){for(int j=0;j<3;++j){i.a.push_back(u()*20);i.v.push_back(u()*8-4);}i.a.push_back(u());i.v.push_back(k%4?1e6f:0);}return i;}();
 static Twin tw=twinOf(ti);static auto par=parOf(ti);static F::SpectraFxGpuSpawnScheduler s1,s2,s3;static bool init=[]{s1.configure(setOf(b));s2.configure(setOf(d));BIn e=b;e.rate=10;s3.configure(setOf(e));return true;}();(void)init;
 static F::SpectraFxView vw;static F::SpectraFxSignificance sg;static F::SpectraFxCue cu;static F::SpectraFxGpuBudgetGovernor g;static bool i2=[]{sg.configure({true});g.configure({10});cu.position={3,2,-30};return true;}();(void)i2;static std::vector<uint32_t>h;
 for(int k=0;k<n;++k)switch(w){
 case 0:case 1:case 2:(w==0?s1:w==1?s2:s3).tick(1/60.f,{float(k&7),0,0},{0,1,0},1,[](R::float3 p,R::float3 v,float){sink+=p.x+v.y;return true;});break;
 case 3:h.clear();move(tw,par,h);sink+=h.size();break;
 case 4:sink+=draw(tw,{0,0,0},{0,0,0});break;
 case 5:{sink+=draw(tw,{0,0,0},{0.5f,0.1f,0.8f});break;}
 case 6:cu.position.x=float(k&15);sink+=sg.score(cu,vw);break;
 case 7:g.observe(8+(k&3),1/60.f);sink+=g.spawnScale();break;
 case 8:sink+=routes(t,false).size();break;
 case 9:{F::SpectraFxGpuLodSettings l{5,50};sink+=l.spawnScale(float(k&63));break;}
 case 10:{F::SpectraFxGpuRouteAsset::Routes r;sink+=F::SpectraFxGpuRouteAsset::readText(t,r);break;}
 case 11:{static R::float4 a{1,2,3,0},v{1,2,3,1e9f};float r;sink+=F::spectraFxEvolveParticle(a,v,par,r);a={1,2,3,0};v={1,2,3,1e9f};break;}
 }}

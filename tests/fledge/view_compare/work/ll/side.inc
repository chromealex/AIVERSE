#include "GameLights.h"
#include "engine/game/AbilityData.h"
#include "engine/data/Json.h"
#include "iface.h"
#include <cstring>
#include <chrono>
#include <cmath>
#include <random>
using namespace nemi; using namespace nemi::game; using render::float3;
namespace { std::vector<render::PointLight> got; }
#ifndef OLD
namespace nemi::render{ void LightSystem::add(const PointLight& l){ got.push_back(l);} }
#endif
namespace {
struct Out{std::string s; void n(double x){char b[40];std::snprintf(b,40,"%.6g ",x);s+=b;} void c(float3 f){n(f.x);n(f.y);n(f.z);}};
using GL=GameLights;
void glow(Out&o,const GL::Glow&g){o.c(g.color);for(float x:{g.radius,g.intensity,g.height,g.flicker,g.halo,g.angle,g.softness,g.pitch,g.yaw,g.sweep,g.sweepSpeed,g.beam,g.forward,g.side,g.rate})o.n(x);o.n(g.whileBuilding);o.n(g.spot);o.n(int(g.pattern));o.n(g.electric);o.n(g.nightOnly);}
void flash(Out&o,const GL::Flash&f){o.n(f.on);o.c(f.color);o.n(f.radius);o.n(f.intensity);o.n(f.time);o.n(f.halo);}
void lamp(Out&o,const render::PointLight&l){o.c(l.pos);o.n(l.radius);o.c(l.color);for(float x:{l.intensity,l.priority,l.halo,l.haloAlpha,l.cosOuter,l.cosInner,l.groundY,l.beam,l.rank})o.n(x);o.c({std::round(l.dir.x*1e4f),std::round(l.dir.y*1e4f),std::round(l.dir.z*1e4f)});o.n(l.key);}
void sky(Out&o,const render::Lighting&l){o.c(l.sunDir);o.n(l.sunIntensity);o.c(l.sunColor);o.c(l.skyColor);o.c(l.groundColor);o.c(l.fogColor);for(float x:{l.fogDensity,l.shadowSoftness,l.zenithHeight,l.sunGlow,l.snowCoat})o.n(x);o.c(l.zenithColor);o.c(l.sunGlowColor);o.n(l.tonemap);o.n(l.srgbModels);o.n(l.skyDome);o.n(l.sunDisc);}
Rules makeRules(const Json& views,unsigned seed){std::mt19937 r(seed);Rules R;for(auto&v:views.items()){UnitType t;t.view=v;t.structure=r()%2;t.resourceNode=r()%4?-1:0;t.footprintW=1+int(r()%4);t.footprintH=1+int(r()%4);
  for(unsigned i=0,n=r()%3;i<n;++i){WeaponDef w;w.projectileSpeed=Real::fromInt(int(r()%2));w.range=Real::fromInt(int(r()%5));w.splash=Real::fromInt(int(r()%2));t.weapons.push_back(w);}
  for(unsigned i=0,n=r()%4;i<n;++i){AbilityDef a;a.id=std::string(1,char('a'+i));for(unsigned j=0,m=r()%4;j<m;++j){EffectDef e;e.kind=EffectKind(r()%20);e.radius=Real::fromRatio(int(r()%30),4);a.effects.push_back(e);}t.abilities.push_back(a);}
  R.types.push_back(std::move(t));}return R;}
struct Obj{float3 g;float yaw,scale,ph,hp;bool pow;unsigned type,idx;};
std::vector<Obj> objs(unsigned seed,int n,int types){std::mt19937 r(seed);std::uniform_real_distribution<float>u(0,64);std::vector<Obj>v;for(int i=0;i<n;++i){Obj o;o.g.x=u(r);o.g.y=u(r)*.1f;o.g.z=u(r);o.yaw=u(r)*.1f;o.scale=.5f+u(r)*.03f;o.ph=o.g.x*1.7f+o.g.z*2.3f;o.hp=u(r)/64;o.pow=r()%3;o.type=r()%unsigned(types);o.idx=unsigned(i);v.push_back(o);}return v;}
// one picture of lamps
void picture(GL&L,const std::vector<Obj>&os,float tt,double sec,float cycle,bool baked){got.clear();
#ifdef OLD
  auto add=[&](const render::PointLight&l){got.push_back(l);};
  const float n=L.night_,d=L.dusk_;const bool cyc=L.cycle_||L.preview_||cycle>=0;const float glowK=cyc?0.55f+0.45f*std::max(n,d):1.0f,haloK=cyc?0.15f+0.85f*std::max(n,d*0.7f):0.35f;
  for(auto&o:os){auto&T=L.types_[o.type];const float scale=float(L.rules_->types[o.type].view.getFx("scale", Real::fromInt(1)).toDouble());
   for(size_t gi=0;gi<T.glows.size();++gi){auto&g=T.glows[gi];render::PointLight l=GL::glowLight(g,o.g,o.yaw,scale,tt,o.ph);const float lvl=GL::glowLevel(g,tt,o.ph+float(gi),o.hp,o.pow,std::max(n,d));if(lvl<=0.01f)continue;
    l.intensity*=lvl;l.halo*=std::sqrt(lvl);l.key=o.idx*8u+1u+uint32_t(gi);l.haloAlpha=haloK*std::min(l.intensity/std::max(g.intensity,0.01f),1.3f);l.beam=g.spot?g.beam*haloK*lvl:0.0f;l.intensity*=glowK;add(l);}}
  uint32_t nextKey=0x40000000u;if(L.mapLights_)L.mapLights_->eachExistingConst<GL::Light>([&](Entity,const GL::Light&m){const auto key=nextKey++;const float mph=m.x*1.7f+m.z*2.3f;const float lvl=GL::glowLevel(m,tt,mph,1.0f,true,std::max(n,d));if(lvl<=0.01f)return;
    render::PointLight l=GL::glowLight(m,{m.x,m.x*.1f,m.z},0.0f,1.0f,tt,mph);l.intensity*=lvl;l.halo*=std::sqrt(lvl);l.intensity*=glowK;if(m.bake==2&&baked)l.intensity=0;l.priority=0.3f;l.key=key;l.haloAlpha=haloK;l.beam=m.spot?m.beam*haloK*lvl:0.0f;add(l);});
#else
  auto m=L.mood(sec,tt,cycle);const float night=std::max(L.now_.night,L.now_.dusk);static char buf[8];auto&ls=*reinterpret_cast<render::LightSystem*>(buf);L.places_.clear();
  for(auto&o:os){auto&T=L.types_[o.type];for(size_t gi=0;gi<T.glows.size();++gi)L.places_.push_back({o.g,o.yaw,T.scale,o.ph,float(gi),o.hp,T.firstGlow+int32_t(gi),o.pow,o.idx*8u+1u+uint32_t(gi),0});}
  GL::addLamps(ls,L.typeGlows_,L.places_,tt,night,m,false);L.places_.clear();L.mapGlows_.clear();uint32_t nextKey=0x40000000u;
  if(L.mapLights_)L.mapLights_->eachExistingConst<GL::Light>([&](Entity,const GL::Light&l){const auto key=nextKey++;L.places_.push_back({{l.x,l.x*.1f,l.z},0,1,l.x*1.7f+l.z*2.3f,0,1,int32_t(L.mapGlows_.size()),1,key,l.bake==2&&baked});L.mapGlows_.push_back(l);});
  GL::addLamps(ls,L.mapGlows_,L.places_,tt,night,m,true);
#endif
}
void moodOf(Out&o,GL&L,double sec,double time,float cycle){
#ifdef OLD
  auto mix3=[](float3 a,float3 b,float t){return a+(b-a)*t;};o.n(L.night_*1.5f+L.dusk_*0.4f);const float3 t=mix3(mix3({1,1,1},{1.0f,0.84f,0.7f},L.dusk_),{0.3f,0.34f,0.52f},L.night_*0.9f);o.c(L.lightning_>0?mix3(t,{1,1,1.05f},L.lightning_):t);
  const float clouds=L.preview_?L.previewClouds_:L.clouds_,storm=L.preview_?L.previewStorm_:L.storm_;const float cover=(L.cycle_||L.preview_)?std::max(clouds,storm*0.85f):0.0f;const float tt=float(L.preview_&&sec==0?time:sec);
  for(float x:{cover,std::min(L.cloudStrength_+storm*0.3f,0.9f),L.cloudScale_,-L.windX_*tt,-L.windZ_*tt})o.n(x);o.n(L.waterRefl_);o.n(L.combatFlashes_);
#else
  auto m=L.mood(sec,time,cycle);o.n(m.nightGlow);o.c(m.tint);for(float x:{m.cover,m.cloudStrength,m.cloudScale,m.driftX,m.driftZ})o.n(x);o.n(L.rulesOfSky_.waterReflections);o.n(L.rulesOfSky_.combatFlashes);
#endif
}
template<class F>double best(F f,int k){double b=1e9;for(int r=0;r<25;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<k;++i)f();b=std::min(b,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count()/k*1e6);}return b;}
}
// docs: views of types, lighting of game, of map, lights
std::string SIDE(int,const VS& d,unsigned seed){Out o;std::mt19937 r(seed);auto u=[&](float a,float b){return a+(b-a)*float(r()%100000)/1e5f;};
  auto R=makeRules(Json::parse(d[0]),seed);GL L;L.init(R);
  for(size_t i=0;i<R.types.size();++i){auto&t=L.typeLights(uint16_t(i));o.s+="T";for(auto&g:t.glows)glow(o,g);o.n(t.contact);o.n(t.contactBox);flash(o,t.attack);flash(o,t.projectile);flash(o,t.hit);flash(o,t.death);for(auto&f:t.abilities)flash(o,f);}
  Json g=Json::parse(d[1]),m=Json::parse(d[2]),l=Json::parse(d[3]);
  render::Lighting now;for(int turn=0;turn<3;++turn){L.configure(turn==1?m:g,turn==1?g:m,l);o.s+="\nC"+L.preset()+" ";if(r()%4==0){float n=u(-.5f,1);L.setNight(n);}
   for(auto&x:L.mapLights()){glow(o,x);o.n(x.x);o.n(x.z);o.n(x.bake);o.n(double(x.sourceIndex));}
   for(int i=0;i<6;++i){double sec=r()%5==0?0:u(0,3000);float cyc=r()%3?-1.f:u(0,1);float a=u(-1,3),b=u(0,1),c=u(0,1);L.setPreview(r()%4==0,a,b,c);if(r()%3==0)now.snowCoat=u(0,1.5f);L.updateSky(now,sec,cyc);o.s+="\nS";sky(o,now);o.n(L.night());o.n(L.lightning());if(L.timeOfDay()!=0.5f)o.n(L.timeOfDay());moodOf(o,L,sec,sec+3,cyc);
    if(!R.types.empty()){picture(L,objs(seed+unsigned(i),7,int(R.types.size())),float(sec),sec,cyc,i%2);o.s+="\nL";for(auto&x:got)lamp(o,x);}}}
  return o.s;}
double SIDET(int k,const VS& d,int n){Rules R=makeRules(Json::parse(d[0]),7);GL L;L.init(R);Json g=Json::parse(d[1]),m=Json::parse(d[2]),l=Json::parse(d[3]);L.configure(g,m,l);render::Lighting now;L.updateSky(now,5);
  if(k==0)return best([&]{L.init(R);},3);if(k==1)return best([&]{L.configure(g,m);},100);if(k==2)return best([&]{GL::parseMapLights(l);},20);
  if(k==3){double s=0;return best([&]{L.updateSky(now,s+=.1);},300);}
  Json none=Json::array();if(k==4){L.configure(g,m,none);auto os=objs(3,n,int(R.types.size()));float t=0;return best([&]{picture(L,os,t+=.016f,5,-1,false);},n>100?10:100);}
  static volatile float sink;double t=0;return best([&]{sink=GL::lightningAt(t+=.13,.7f);},1000);}

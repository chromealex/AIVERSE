#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <chrono>
#include <cstring>
#include <functional>
#include "engine/view/game/GameView.h"
#include "engine/view/ModelPublicationEpoch.h"
#include "iface.h"
using namespace nemi; using namespace nemi::game; using namespace nemi::render;
#ifdef OLD
namespace nemi::render{int Model::findClip(const std::string&n)const{for(size_t i=0;i<clips.size();++i)if(clips[i].name==n)return int(i);return -1;}int Model::findNode(const std::string&n)const{for(size_t i=0;i<nodes.size();++i)if(nodes[i].name==n)return int(i);return -1;}}
#else
namespace nemi::render{int Model::findClip(const std::string&n)const{for(size_t i=0;i<clips.size();++i)if(clips[i].name==n)return int(i);return -1;}int Model::findNode(const std::string&n)const{for(size_t i=0;i<nodes.size();++i)if(nodes[i].name==n)return int(i);return -1;}}
namespace nemi::game{int Rules::findResource(const std::string& id) const{for(size_t i=0;i<resources.size();++i)if(resources[i].id==id)return int(i);return -1;}}
#endif
namespace {
struct Out{std::string s; void n(float x){char b[40];uint32_t u;std::memcpy(&u,&x,4);std::snprintf(b,40,"%.9g ",x);s+=b;} void i(long x){s+=std::to_string(x)+" ";} void t(const std::string&x){s+="'"+x+"' ";} void v(render::float3 a){n(a.x);n(a.y);n(a.z);}};
void list(const std::string&s,auto f){size_t a=0;while(a<s.size()){size_t b=s.find('\n',a);if(b==std::string::npos)b=s.size();f(s.substr(a,b-a));a=b+1;}}
struct Place{Rules rules;Model model,shield;UnitType t;Json view;std::vector<std::string> warned;
 Place(const In&in){view=Json::parse(in.view);t.view=view;t.structure=in.structure;t.speed=Real::fromRatio(int64_t(in.speed*512),512);for(auto n:{"gun","rocket","default"}){t.weapons.emplace_back();t.weapons.back().id=n;}
  for(auto n:{"gold","wood"}){rules.resources.emplace_back();rules.resources.back().id=n;}
  model.path="units/a.glb";list(in.clips,[&](std::string n){model.clips.emplace_back();model.clips.back().name=n;});list(in.nodes,[&](std::string n){model.nodes.emplace_back();model.nodes.back().name=n;});
  for(auto n:{"TeamColour","steel","myteam"}){shield.materials.emplace_back();shield.materials.back().name=n;}}
 bool lost=false;Model* load(const std::string&n){if(n!="shield.glb"&&n!="flag.glb")lost=true;return n=="shield.glb"||n=="flag.glb"?&shield:nullptr;}
};
void clips(Out&o,const GameView::ModelChoice&c){for(int k=0;k<12;++k){auto&s=c.clips[k];o.s+="K";o.i(c.hasClip[k]);for(int x:s.clips)o.i(x);o.s+="|";o.n(s.speed);o.n(s.speedRef);o.n(s.fade);o.i(s.layer);o.i(s.mask);o.i(s.loop);for(auto&e:s.events){o.n(e.first);o.t(e.second);}for(auto&b:s.blend){o.i(b.clip);o.n(b.speed);}}o.s+="\n";}
void moves(Out&o,const GameView::ModelChoice&c){for(auto&p:c.procs){o.t(p.nodeName);o.i(p.node);o.i(p.channel);o.v(p.axis);o.n(p.amp);o.i(p.wave);o.n(p.freq);o.i(p.by);o.n(p.phase);o.i(p.randomPhase);o.n(p.spin);o.i(p.on);o.n(p.attack);o.n(p.decay);o.i(p.when);o.n(p.fade);o.i(p.special);o.n(p.limit);o.n(p.turnSpeed);o.i(p.scaleBySpeed);o.n(p.speedRef);o.i(p.wheel);o.s+="\n";}}
void parts(Out&o,const GameView::ModelChoice&c){for(auto&a:c.attach){o.t(a.weapon);o.i(a.model!=nullptr);for(auto&m:a.materials)o.i(int(m.team));o.i(a.node);for(int i=0;i<16;++i)o.n(reinterpret_cast<const float*>(&a.local)[i]);o.i(a.when);o.i(a.carry);o.i(a.socketValid);}o.i(c.attachmentsComplete);o.s+="\nP";
 for(auto&p:c.weaponPoses){o.t(p.weapon);o.i(p.hold);o.i(p.aim);o.i(p.attack);}o.i(c.weaponMask);for(auto&x:c.weaponClipSets)o.t(x);o.i(c.muzzle);o.v(c.muzzleOffset);o.s+="\nF";for(auto&f:c.fx){o.t(f.effect);o.i(f.node);o.v(f.offset);o.i(f.when);o.n(f.hpBelow);o.n(f.intensity);}for(auto&a:c.additive){o.i(a.clip);o.i(a.when);o.n(a.weight);}for(auto&l:c.legs){o.i(l.hip);o.i(l.knee);o.i(l.foot);}o.s+="\n";}
void look(Out&o,const GameView::TypeLook&L){o.n(L.scale);o.n(L.tint.x);o.n(L.tint.y);o.n(L.tint.z);o.n(L.tint.w);o.i(L.tracer);for(float x:L.projectileScale)o.n(x);o.n(L.impactHeight);o.n(L.projectileScaleDefault);o.n(L.corpse);o.n(L.corpseFade);o.n(L.turnSpeed);o.n(L.flyHeight);o.i(int(L.construction));o.n(L.hitFlashStrength);o.n(L.hitFlashDuration);o.i(L.hitFlashColor);o.i(L.dissolveSpawn);o.i(L.dissolveDeath);o.i(L.transparent);o.s+="\nS";auto&s=L.shadow;o.t(s.image);if(!s.image.empty()){for(float x:{s.w,s.d,s.ox,s.oz,s.lift})o.n(x);o.i(s.rgba);o.i(s.flipU);o.i(s.flipV);}o.s+="\n";}
template<class F>double best(F f,int k){double b=1e9;for(int r=0;r<60;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<k;++i)f();b=std::min(b,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count()/k*1e6);}return b;}
void told(Out&o,std::vector<std::string> w,bool all){if(!all)std::erase_if(w,[](auto&x){return x.starts_with("attach:");});std::sort(w.begin(),w.end());w.erase(std::unique(w.begin(),w.end()),w.end());for(auto&x:w)o.s+="! "+x+"\n";}
}

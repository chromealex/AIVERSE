#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstring>
#include <map>
#include "engine/view/game/GameView.h"
#include "engine/core/HashPrimitives.h"
#include "engine/game/GameCore.h"
#include "iface.h"
using namespace nemi; using namespace nemi::game; using namespace nemi::render;
namespace nemi::render{int Model::findClip(const std::string&n)const{for(size_t i=0;i<clips.size();++i)if(clips[i].name==n)return int(i);return -1;}int Model::findNode(const std::string&n)const{for(size_t i=0;i<nodes.size();++i)if(nodes[i].name==n)return int(i);return -1;}}
namespace{
struct Rnd{uint64_t s;uint32_t n(){s=s*6364136223846793005ull+1442695040888963407ull;return uint32_t(s>>33);}int R(int k){return int(n()%unsigned(k));}float f(){return float(n()%100000)/100000.f;}};
struct Out{std::string s; void n(float x){char b[40];std::snprintf(b,40,"%.9g ",x);s+=b;} void i(long x){s+=std::to_string(x)+" ";} void v(float3 a){n(a.x);n(a.y);n(a.z);}};
using G=GameView;
struct Spec{std::vector<int>clips;std::vector<std::pair<float,std::string>>events;std::vector<std::pair<int,float>>blend;float speed,ref,fade;int layer,mask;bool loop;};
struct Stage{Model model;G::TypeLook look;std::map<std::string,float> params;bool control;
 Stage(Rnd&g){int nc=g.R(8)?2+g.R(9):0;for(int i=0;i<nc;++i){model.clips.emplace_back();model.clips.back().name=i==1?"Hold_a":i==2?"Shoot_a":i==3?"Aim_b":"c"+std::to_string(i);model.clips.back().duration=g.R(12)?.1f+g.f()*2:0;}
  for(auto n:{"root","Spine","arm"}){model.nodes.emplace_back();model.nodes.back().name=n;model.nodes.back().parent=int(model.nodes.size())-2;}
  look.models.emplace_back();auto&c=look.models[0];c.model=&model;look.structure=g.R(5)==0;look.air=g.R(5)==0;look.turnSpeed=g.R(4)?g.f()*12:0;
  Spec s[12];int ev=0;for(int k=0;k<12;++k){auto&x=s[k];x.speed=.5f+g.f();x.ref=g.R(2)?g.f()*3:0;x.fade=g.R(4)?g.f()*.4f:0;x.layer=k==8?2:k==11||k==2?g.R(2):0;if(g.R(9)==0)x.layer=g.R(3);x.mask=x.layer?g.R(3)-1:-1;x.loop=!(k==2||k==6||k==7||k==8||k==11);if(g.R(12)==0)x.loop=!x.loop;
   if(nc&&g.R(4)){int n=1+(g.R(3)==0?g.R(3):0);for(int i=0;i<n;++i)x.clips.push_back(g.R(nc));}if(g.R(3)==0)for(int i=g.R(3);i>=0;--i)x.events.push_back({g.f()*1.5f,"e"+std::to_string(ev++)});if(nc&&g.R(2)&&(k==1||k==5)){float v=0;for(int i=g.R(4);i>=0;--i){v+=g.f()*2;x.blend.push_back({g.R(nc),v});}}}
  put(c,s);for(int i=g.R(3);nc&&i>0;--i)c.additive.push_back({g.R(nc),g.R(2)?uint32_t(1<<g.R(10)):0u,g.f()});
  if(g.R(3)==0)c.weaponClipSets={"_a","_b"};control=g.R(3)==0;if(control){if(g.R(3)==0)params["locomotionSpeed"]=g.f()*4;if(g.R(2))params["strideScale"]=g.f()*1.2f;if(g.R(2))params["weaponClipSet"]=float(g.R(4)-1);params["weaponAiming"]=float(g.R(2));}}
 static void put(G::ModelChoice&c,Spec*s);};
struct Walk{SceneObject o;float3 dir{1,0,0};
 float step(Rnd&g,int i,auto&st,const G::TypeLook&){if(i==0){o.type=0;o.pos={g.f()*50,0,g.f()*50};st.lastPos=o.pos;st.yaw=g.f()*6-3;st.phase=g.f();}
  if(g.R(10)==0)o.moving=!o.moving;if(g.R(15)==0){float a=g.f()*7;dir={std::cos(a),0,std::sin(a)};o.facing=dir;}float dt=g.R(20)?.004f+g.f()*.03f:g.R(2)?0:.3f;float v=o.moving?g.f()*4*dt:0;o.pos=o.pos+dir*v;if(g.R(80)==0)o.pos.x+=9;o.pos.y=g.f();
  if(g.R(20)==0)o.order=uint8_t(g.R(12));if(g.R(20)==0)o.hasTarget=g.R(2);if(g.R(20)==0)o.carry=float(g.R(2));if(g.R(20)==0)o.build=g.R(2)?1:.5f;if(g.R(20)==0)o.producing=g.R(2);
  if(g.R(25)==0){st.eventAge[0]=0;if(g.R(2))st.attackDirection={g.f()-.5f,0,g.f()-.5f};}if(g.R(25)==0)st.eventAge[1]=0;if(g.R(60)==0)st.eventAge[2]=0;if(g.R(40)==0)st.castAge=0;if(g.R(120)==0)st.dead=!st.dead;if(st.dead)st.deathAge+=dt;return dt;}};
void state(Out&o,auto&st,uint32_t s,bool mv){o.v(st.lastPos);o.n(st.yaw);o.n(st.speed);o.n(st.distance);o.n(st.turnRate);o.n(st.accel);for(float a:st.eventAge)o.n(a);o.n(st.castAge);o.i(st.baseKind);o.i(s);o.i(mv);for(int l=0;l<3;++l){auto&y=st.anim.playback_.layers_[l];for(auto*t:{&y.cur,&y.prev}){o.i(t->clip);o.n(t->time);o.n(t->speed);o.i(t->loop);o.i(t->clip2);o.n(t->w2);}o.n(y.fade);o.n(y.fadeDur);o.n(y.weight);o.n(y.target);o.n(y.weightRate);for(auto b:y.mask)o.i(b);o.i(st.prevClip[l]);o.n(st.prevTime[l]);}for(auto&a:st.anim.playback_.additive_){o.i(a.clip);o.n(a.time);o.n(a.weight);o.n(a.target);o.n(a.rate);}}
template<class F>double best(F f){double b=1e9;for(int r=0;r<200;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<200;++i)f();b=std::min(b,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count()/200*1e6);}return b;}
struct Plain{Model model;G::TypeLook look;Plain(int k){for(int i=0;i<4&&k;++i){model.clips.emplace_back();model.clips.back().duration=1.f+i;}model.nodes.emplace_back();look.models.emplace_back();look.models[0].model=&model;Spec s[12];for(auto&x:s)x={{},{},{},1,0,.2f,0,-1,true};if(k){s[0].clips={0};s[1].clips={1};s[2].clips={2};s[2].loop=false;s[1].blend={{1,1.f},{3,4.f}};if(k==2)s[1].events={{.5f,"step"}};}Stage::put(look.models[0],s);}};
}

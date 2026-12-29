#include "engine/fledge/generated/nemi_fdg.h"
#include <cstring>
#include "side.h"
#include "engine/render/shaders/generated/page_views.h"
PROTO
static fl_str T(const char* s){return {s,int64_t(strlen(s))};}
#define R(x) {x.data(),int64_t(x.size())}
#define SAY {[](void* e,int64_t x){static_cast<Host*>(e)->say(x);},&h}
#define REST {[](void* e,int32_t i){static_cast<Host*>(e)->rest(i);},&h}
#define MONEY {[](void* e,int64_t n)->bool{return static_cast<Host*>(e)->reserve(n);},&h},{[](void* e,int64_t n,int64_t f){static_cast<Host*>(e)->back(n,f);},&h}
using namespace nemi::render;
#define TX(n) T(page_views::n::kVertex),T(page_views::n::kFragment),T(page_views::n::kMetal)
void sceneNew(void* d,Reals& s,Reals& f,Reals& b,Host& h){ gi_trial_scene(d,TX(own),TX(copy),TX(merge),R(s),R(f),R(b),SAY,REST,{[](void* e,int64_t x,bool m)->bool{return static_cast<Host*>(e)->draw(x,m);},&h},MONEY); }
void sunsNew(void* d,Reals& s,Reals& f,Host& h){ gi_trial_suns(d,TX(own),TX(sun),R(s),R(f),SAY,REST,MONEY); }
void lampsNew(void* d,Reals& f,std::vector<int64_t>& n,std::vector<LocalShadowProjection>& v,Host& h){ std::vector<LampView> w; auto t=[](auto a){return vec3{a.x,a.y,a.z};}; for(auto& p:v){ LampView l{}; l.place=t(p.position),l.ahead=t(p.forward),l.up=t(p.up),l.right=t(p.right),l.near_end=p.nearPlane,l.far_end=p.farPlane,l.half=p.halfTangent; w.push_back(l); }
  gi_trial_lamps(d,TX(lamps),R(f),R(n),R(w),SAY,REST,MONEY); }

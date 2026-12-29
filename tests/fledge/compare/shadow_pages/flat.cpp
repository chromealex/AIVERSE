#include "engine/render/VirtualShadowLocalCasterPages.h"
#include "engine/render/VirtualShadowLightRegistry.h"
#include "engine/fledge/generated/nemi_fdg.h"
#include <vector>
#include <cstring>
#include "engine/render/shaders/generated/page_views.h"
PROTO
#include "side.h"
template<class T,class A> A arr(std::vector<T>& v){ using P=decltype(A{}.ptr); return A{v.empty()?nullptr:reinterpret_cast<P>(v.data()),int64_t(v.size()*sizeof(T)/sizeof(*A{}.ptr))}; }
static fl_str T(const char* s){return {s,int64_t(strlen(s))};}
#define A(T,x) arr<typename std::decay_t<decltype(x)>::value_type,fl_arr_##T>(x)
void playNew(void* door,Given& g,Host& h){
  gi_trial_play(door,T(nemi::render::page_views::clear::kVertex),T(nemi::render::page_views::clear::kFragment),T(nemi::render::page_views::clear::kMetal),A(int,g.rows),A(vec3,g.ways),A(ShadowCaster,g.records.list),A(int,g.ofParts),A(int,g.records.packets),{reinterpret_cast<float*>(g.records.packets.data()),int64_t(g.records.packets.size())},A(f32,g.records.looks),A(vec3,g.boxes),A(int,g.parts),A(ShadowLeaf,g.leaves),A(ShadowRange,g.held),A(ShadowWish,g.wishes),A(long,g.names),A(LampView,g.views),
   {[](void* e,int64_t x){static_cast<Host*>(e)->say(x);},&h},{[](void* e,int64_t a,int32_t b,int32_t c,int32_t d,int64_t m)->bool{return static_cast<Host*>(e)->draw(a,b,c,d,m);},&h},{[](void* e,int32_t i){static_cast<Host*>(e)->rest(i);},&h},
   {[](void* e)->int64_t{return static_cast<Host*>(e)->begin();},&h},{[](void* e){static_cast<Host*>(e)->end();},&h},{[](void* e,int64_t t){static_cast<Host*>(e)->cancel(t);},&h},{[](void* e){static_cast<Host*>(e)->poll();},&h},{[](void* e,int64_t t)->double{return static_cast<Host*>(e)->take(t);},&h},
   {[](void* e,int64_t n)->bool{return static_cast<Host*>(e)->reserve(n);},&h},{[](void* e,int64_t n,int64_t f){static_cast<Host*>(e)->back(n,f);},&h}); }
void seatsNew(std::vector<int32_t>& rows,std::vector<P3>& eyes,void* lamps,int n,int64_t* out){ gi_trial_choices(A(int,rows),A(vec3,eyes),{static_cast<LampSource*>(lamps),n},{out,2}); }
void putLamp(std::vector<char>& to,const nemi::render::VirtualShadowLightSource& l){ LampSource s; auto v=[](P3 a){return vec3{a.x,a.y,a.z};}; s.key=l.identity.key,s.lifetime=l.identity.lifetime,s.owner=int(l.identity.owner),s.kind=int(l.kind),s.place=v(l.position),s.way=v(l.direction),s.colour=v(l.color),s.radius=l.radius,s.power=l.intensity,s.rank=l.rank,s.wish=l.priority,s.outer=l.cosOuter; auto* p=reinterpret_cast<char*>(&s); to.insert(to.end(),p,p+sizeof s); }

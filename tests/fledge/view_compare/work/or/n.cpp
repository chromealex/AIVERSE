#include "engine/view/game/GameOverlays.cpp"
#define toF toF2
#define moduleOf moduleOf2
#include "engine/view/game/GameOverlaysDraw.cpp"
#undef toF
#undef moduleOf
#include "engine/view/fledge/OverlayRules.cpp"
#define all all2
#include "engine/view/fledge/OverlayShapes.cpp"
#undef all
#define NS nemi
#define NAME new_run
template<class O,class G,class D> void places(O& o,G& g,const D& d,size_t i,bool scr){o.i(g.gather(d,i));for(auto& p:g.spots_){o.v(p.pos);o.i(p.thing);o.i(p.kind);o.i(p.owner);o.i(p.ok);o.f(p.alpha);o.f(p.age);o.i(p.popup);for(float r:p.area)o.f(r);o.f(p.x);o.f(p.y);o.s(g.format(d,p));}}
template<class O,class G> void pops(O& o,G& g){size_t b=0;for(size_t i=0;i<g.popups_.size();++i){auto& p=g.popups_[i];o.i(p.item);o.v(p.pos);o.d(p.born);o.i(p.value);o.f(p.amount);o.i(p.resource>=3?-1:p.resource);o.i(p.owner);o.i(p.player);o.i(p.kind);o.i(p.event);o.i(p.critical);o.f(p.asideX);o.f(p.asideZ);for(;b<g.bounties_.size()&&g.bounties_[b].popup==int(i);++b){o.i(g.bounties_[b].resource);o.i(g.bounties_[b].amount);}} for(int i:g.eyes_.selected)o.i(i);o.i(g.eyes_.now.hovered);for(auto& b:g.bases_)o.v(b);}
template<class F> auto on(F f){return [f](const auto& d,size_t di,const auto& p){f(di,p.thing,p.x,p.y);};}
#include "common.inc"

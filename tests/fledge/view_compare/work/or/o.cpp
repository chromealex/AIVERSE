#include "engine/view/game/GameOverlays.cpp"
#define toF toF2
#define moduleOf moduleOf2
#include "engine/view/game/GameOverlaysDraw.cpp"
#undef toF
#undef moduleOf
#define NS oldn
namespace oldn::fledge{void OverlayRows::set(const std::vector<game::OverlayDef>&){}}
#define NAME old_run
template<class O,class G,class D> void places(O& o,G& g,const D& d,size_t i,bool scr){o.i(g.gather(d,i,scr));for(auto& p:g.insts_){o.v(p.pos);o.i(p.obj);o.i(p.type>=7?-1:p.type);o.i(p.owner);o.i(p.ok);o.f(p.alpha);o.f(p.age);o.i(p.popup);for(float r:p.rect)o.f(r);o.f(p.sx);o.f(p.sy);o.s(g.format(d,p));}}
template<class O,class G> void pops(O& o,G& g){for(auto& p:g.popups_){o.i(p.def);o.v(p.pos);o.d(p.born);o.i(p.value);o.f(p.amount);o.i(p.res>=3?-1:p.res);o.i(p.owner);o.i(p.player);o.i(p.type>=7?-1:p.type);o.i(p.kind);o.i(p.critical);o.f(p.jx);o.f(p.jz);for(auto& b:p.bounty){o.i(b.first);o.i(oldn::q16(b.second));}} for(int i:g.selected_)o.i(i);o.i(g.hovered_);for(auto& b:g.bases_)o.v(b);}
template<class F> auto on(F f){return [f](const auto& d,size_t di,const auto& p){f(di,p.obj,p.sx,p.sy);};}
#include "common.inc"

#define OLD
#include "common.inc"
namespace nemi::game{namespace{
#include "old.inc"
}}
using G=GameView;
static void setup(T&T_,Place&w){T_.rules_=&w.rules;T_.load=[&w](const std::string&n){return w.load(n);};}
static void motion(T&x,Place&w,G::TypeLook&L,G::ModelChoice&c){const Json&vv=w.view;if(!vv.has("procedural"))x.defaultProcedural(w.t,L,c);else{x.parseProcedural(w.t,vv["procedural"],c);if(vv.getBool("proceduralDefaults"))x.defaultProcedural(w.t,L,c);}}
std::string oldS(const In&in){Place w(in);Out o;T x;setup(x,w);G::TypeLook L;L.air=in.air;x.look(w.t,L,in.stages);look(o,L);
 G::ModelChoice c;c.model=&w.model;x.clips(w.t,w.view,c);clips(o,c);motion(x,w,L,c);moves(o,c);x.configureExtras(0,w.t,w.view,c);x.configureExtras(0,w.t,w.view["again"],c);parts(o,c);for(size_t i:initialModelChoices(w.view))o.i(i);for(int i=-1;i<13;++i)o.s+=x.animName(i);told(o,x.warnings_,!w.lost);return o.s;}
double oldT(int k,const In&in){Place w(in);T x;setup(x,w);G::TypeLook L;
 switch(k){case 0:return best([&]{G::TypeLook l;x.look(w.t,l,false);},50);case 1:return best([&]{G::ModelChoice c;c.model=&w.model;x.clips(w.t,w.view,c);},20);case 2:return best([&]{G::ModelChoice c;c.model=&w.model;motion(x,w,L,c);},20);
 case 3:return best([&]{G::ModelChoice c;c.model=&w.model;x.configureExtras(0,w.t,w.view,c);},20);case 4:return best([&]{initialModelChoices(w.view);},50);default:return best([&]{G::ModelChoice c;c.model=&w.model;},50);}}

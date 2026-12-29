#include "common.inc"
using G=GameView;
std::string newS(const In&in){Place w(in);Out o;std::vector<std::string> said;G::LookWarning say=[&](const std::string&m){said.push_back(m);};G::TypeLook L;L.air=in.air;
 bool ok=G::readLook(w.t,L,say);(void)ok;if(in.stages&&!w.view["construction"].isString())L.construction=G::Construction::Stages;look(o,L);
 G::ModelChoice c;c.model=&w.model;G::configureClips(w.t,w.view["animations"],c,say);clips(o,c);G::configureMotions(w.t,w.view,L,c,say);moves(o,c);
 auto load=[&](const std::string&n){return w.load(n);};G::fasten(w.view,w.rules,c,say,load);G::fasten(w.view["again"],w.rules,c,say,load);parts(o,c);for(size_t i:G::firstModels(w.view))o.i(i);for(int i=-1;i<13;++i)o.s+=G::animName(i);told(o,said,!w.lost);return o.s;}
double newT(int k,const In&in){Place w(in);G::LookWarning say=[&](const std::string&){};G::TypeLook L;auto load=[&](const std::string&n){return w.load(n);};G::ModelChoice ready;ready.model=&w.model;G::configureClips(w.t,w.view["animations"],ready,say);
 switch(k){case 0:return best([&]{G::TypeLook l;G::readLook(w.t,l,say);},50);case 1:return best([&]{G::ModelChoice c;c.model=&w.model;G::configureClips(w.t,w.view["animations"],c,say);},20);case 2:return best([&]{G::ModelChoice c;c.model=&w.model;G::configureMotions(w.t,w.view,L,c,say);},20);
 case 3:return best([&]{G::ModelChoice c;c.model=&w.model;G::fasten(w.view,w.rules,c,say,load);},20);case 4:return best([&]{G::firstModels(w.view);},50);default:return best([&]{G::ModelChoice c;c.model=&w.model;},50);}}

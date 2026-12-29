#include "GameOverlayData.h"
#include "engine/game/GameCore.h"
#include "engine/data/Json.h"
#include "iface.h"
#include <cstring>
#include <chrono>
using namespace nemi; using namespace nemi::game;
#define FIND(N,L) int Rules::N(const std::string& id) const{for(size_t i=0;i<L.size();++i)if(L[i].id==id)return int(i);return -1;}
namespace nemi::game{FIND(findType,types) FIND(findResource,resources) FIND(findStatus,statuses) uint64_t Rules::tagMask(const std::string&n)const{for(size_t i=0;i<tagNames.size();++i)if(tagNames[i]==n)return uint64_t(1)<<i;return 0;}}
namespace {
struct Out{std::string s; void n(double x){char b[40];std::snprintf(b,40,"%.9g ",x);s+=b;} void c(render::float4 f){n(f.x);n(f.y);n(f.z);n(f.w);} void t(const std::string&x){s+="'"+x+"' ";}};
void filter(Out&o,const OvFilter&f){o.s+="F";for(auto t:f.types)o.n(t);o.s+="|";for(auto t:f.statuses)o.n(t);o.s+=std::to_string(f.tags)+" ";o.n(f.relations);o.n(f.flagsOn);o.n(f.flagsOff);o.n(f.hpMin);o.n(f.hpMax);}
void cond(Out&o,const OvCondition&c){o.s+="C{";o.n(c.kind);o.n(c.want);filter(o,c.filter);for(auto k:c.keys)o.n(k);o.n(c.states);for(auto&n:c.names)o.t(n);o.n(c.cmp);o.n(c.value);o.n(c.lo);o.n(c.hi);o.n(c.entityScoped());for(auto&k:c.kids)cond(o,k);o.s+="}";}
void def(Out&o,const OverlayDef&d){o.t(d.id);o.n(d.enabled);o.n(d.builtin);o.n(d.order);cond(o,d.when);o.n(int(d.anchor));filter(o,d.anchorFilter);o.t(d.areaName);for(float x:d.rect)o.n(x);for(float x:d.point)o.n(x);o.n(d.snap);
 o.n(int(d.shape));o.n(int(d.pred));o.n(int(d.radiusFrom));o.n(d.radius);o.n(d.radiusAdd);o.n(d.radiusScale);o.n(d.index);for(float x:d.size)o.n(x);o.n(d.margin);o.n(d.square);o.n(d.highlightFootprint);o.t(d.text);o.t(d.image);o.n(int(d.value));o.n(d.barW);o.n(d.barWStructure);o.n(d.barH);o.n(int(d.to));for(float x:d.toPoint)o.n(x);o.n(d.head);
 auto&s=d.style;o.s+="S";o.c(s.color);o.n(s.playerColor);for(auto&c:s.colors)o.c(c);o.n(s.hasColor);for(auto&p:s.stops){o.n(p.first);o.c(p.second);}o.c(s.fillColor);o.c(s.lineColor);o.c(s.background);for(double x:{double(s.hasFill),double(s.hasLine),double(s.hasBackground),double(s.backgroundPlayer),double(s.backgroundShade),double(s.backgroundAlpha),double(s.alpha),double(s.thickness),double(s.dashOn),double(s.dashOff),double(s.scroll),double(s.pulse),double(s.pulseMin),double(s.rotate),double(s.fadeIn),double(s.fadeOut),double(s.lift),double(s.rounding),double(s.padX),double(s.padY),double(s.border),double(s.offsetX),double(s.offsetY),double(s.outerAlpha),double(s.segments),double(s.fill),double(s.outline),double(s.onTop),double(s.additive),double(s.shadow),double(s.falloff),double(s.space),double(s.ground)})o.n(x);
 o.s+="E";o.n(d.hasEvent);auto&e=d.event;for(auto k:e.kinds)o.n(k);for(float x:{e.lifetime,e.rise,e.grow,e.spread})o.n(x);o.n(e.by);o.n(e.on);filter(o,e.types);o.n(e.max);o.n(e.critical);o.n(e.bountyResource);o.s+=d.source.dump(-1)+"\n";}
const Rules& R(){static Rules r=[]{Rules r;for(auto n:{"barracks","tower","peasant"}){UnitType t;t.id=n;r.types.push_back(t);}for(auto n:{"gold","wood"}){r.resources.emplace_back();r.resources.back().id=n;}for(auto n:{"frozen","burn"}){r.statuses.emplace_back();r.statuses.back().id=n;}r.tagNames.resize(64,"?");r.tagNames[1]="defense";r.tagNames[63]="magic";return r;}();return r;}
template<class F>double best(F f,int k){double b=1e9;for(int r=0;r<40;++r){auto a=std::chrono::steady_clock::now();for(int i=0;i<k;++i)f();b=std::min(b,std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count()/k*1e6);}return b;}
}
std::string SIDE(int k,const VS&d){Out o;
 if(k==9){o.s=builtinOverlays().dump(-1)+overlayTemplates().dump(-1);const Json all=overlayTemplates();for(auto&t:all.items())try{def(o,parseOverlay(R(),t["overlay"]));}catch(const std::exception&e){o.s+=e.what();}for(int i=0;i<1100;++i){std::string n=overlayEventName(uint16_t(i));o.t(n);if(n.size())o.n(overlayEventKind(n));}return o.s;}
 Json a=Json::parse(d[0]),b=Json::parse(d[1]);
 try{def(o,parseOverlay(R(),a.isArray()&&a.size()?a[size_t(0)]:a));}catch(const std::exception&e){o.s+=e.what();o.s+="\n";}
 auto set=loadOverlaySet(R(),a,b);for(auto&x:set.defs)def(o,x);for(auto&w:set.warnings)o.t(w);
 try{validateOverlays(R(),b);o.s+="ok";}catch(const std::exception&e){o.s+=e.what();}
 Json m=a;mergeOverlayEntries(m,b);o.s+=m.dump(-1);
 o.t(configurePlayerColors(Json::parse(d[2])));for(int i=-1;i<10;++i)o.c(overlayPlayerColor(i));return o.s;}
double SIDET(int k,const VS&d){Json a=Json::parse(d[0]),b=Json::parse(d[1]),c=Json::parse(d[2]);static volatile size_t sink;R();Json one=a[size_t(0)],ring=Json::parse(R"({"id":"r","shape":"ring"})");
 switch(k){case 0:return best([&]{sink=loadOverlaySet(R(),Json(),Json()).defs.size();},5);case 1:return best([&]{sink=loadOverlaySet(R(),a,b).defs.size();},5);case 2:return best([&]{try{validateOverlays(R(),b);}catch(const std::exception&){}},5);case 3:return best([&]{Json m=a;mergeOverlayEntries(m,b);sink=m.size();},10);case 4:return best([&]{sink=parseOverlay(R(),one).event.kinds.size();},20);case 5:return best([&]{sink=parseOverlay(R(),ring).event.kinds.size();},50);case 6:return best([&]{sink=configurePlayerColors(c).size();},50);case 7:return best([&]{sink=size_t(overlayPlayerColor(3).x*10);},1000);default:return best([&]{sink=overlayTemplates().size();},5);}}
